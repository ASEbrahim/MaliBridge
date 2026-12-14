/* SPDX-License-Identifier: GPL-3.0-or-later
 *
 * vkbridge server entry point.
 *
 *   libvkbridge_server.so --socket <path> [--log <file>] [--vulkan <libvulkan>] [--cache-dir <dir>] [--selftest]
 *
 * Packaged as a "library" so Android extracts it into the native library directory, from where
 * the app executes it like proot. It loads the system Vulkan loader (on the device: the vendor's
 * Mali driver behind /system/lib64/libvulkan.so), runs a self-test that decides how mapped memory
 * is shared with the Linux side, then serves the session's Vulkan calls until it is killed or its
 * parent dies.
 */
#define _GNU_SOURCE
#include "vkb_server.h"

#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/un.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

#ifdef __ANDROID__
#include <android/log.h>
#elif defined(__GLIBC__)
#include <execinfo.h>
#endif

PFN_vkGetInstanceProcAddr vkb_gipa;
vkb_dispatch vkb_global_dt;
int vkb_verbose;

static FILE *log_file;
static int log_level = VKB_LOG_INFO;
static pthread_mutex_t log_lock = PTHREAD_MUTEX_INITIALIZER;

int vkb_log_level(void) { return log_level; }

void vkb_log(int level, const char *fmt, ...)
{
    if (level > log_level) return;
    char msg[2048];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);
    static const char *const tags[] = {"E", "W", "I", "D"};
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    struct tm tm;
    localtime_r(&ts.tv_sec, &tm);
    pthread_mutex_lock(&log_lock);
    FILE *f = log_file ? log_file : stderr;
    fprintf(f, "%02d:%02d:%02d.%03ld vkbridge-server %s %s\n", tm.tm_hour, tm.tm_min, tm.tm_sec,
            ts.tv_nsec / 1000000, tags[level & 3], msg);
    fflush(f);
    pthread_mutex_unlock(&log_lock);
    vkb_report_log(level, fmt, msg); /* errors and warnings by call site, for the session report */
#ifdef __ANDROID__
    static const int prio[] = {ANDROID_LOG_ERROR, ANDROID_LOG_WARN, ANDROID_LOG_INFO, ANDROID_LOG_DEBUG};
    __android_log_write(prio[level & 3], "vkbridge", msg);
#endif
}

extern __thread const char *vkb_srv_current_cmd;

/* A crash is almost always the driver's: say in which call, then die as we would have. On Android
 * the fault then goes to the handler that was there before (debuggerd), whose tombstone in logcat
 * carries the backtrace; our own exit would lose it (tablet run 7: a crash in
 * vkCreateGraphicsPipelines with nothing to go on). */
static struct sigaction crash_prev[32];

/* A line from the crash handler, as on_crash writes its own: the log, stderr, logcat. */
void vkb_crash_log_raw(const char *line, size_t n)
{
    if (log_file && write(fileno(log_file), line, n) < 0) {}
    if (write(2, line, n) < 0) {}
#ifdef __ANDROID__
    __android_log_write(ANDROID_LOG_ERROR, "vkbridge", line);
#endif
}

static void on_crash(int sig, siginfo_t *si, void *uc)
{
    /* Inside a guarded shader/pipeline compile (server_guard.c): that call fails instead. */
    uintptr_t pc = 0;
#if defined(__aarch64__)
    if (uc) pc = (uintptr_t)((ucontext_t *)uc)->uc_mcontext.pc;
#elif defined(__x86_64__) && defined(REG_RIP)
    if (uc) pc = (uintptr_t)((ucontext_t *)uc)->uc_mcontext.gregs[REG_RIP];
#endif
    if (sig != SIGABRT) vkb_guard_fault(sig, si ? si->si_addr : NULL, si ? si->si_code : 0, pc, uc);
    vkb_probe_mark_end(sig, 1); /* a startup probe in flight died of it (server_probe.c) */
    char buf[2048];
    const char *cmd = vkb_srv_current_cmd ? vkb_srv_current_cmd : "(no Vulkan call)";
    /* Where: the faulting pc as library + offset (logcat may not keep debuggerd's tombstone), and
     * inside a command buffer replay its position and the commands before it (after The412Banner's
     * crash detail on the DroidDeck test branch). dladdr is not async-signal-safe; the process is
     * going down anyway. */
    Dl_info di;
    memset(&di, 0, sizeof(di));
    int found = pc && dladdr((void *)pc, &di) && di.dli_fname;
    const char *lib = found ? strrchr(di.dli_fname, '/') : NULL;
    /* The driver's own thread faulting after a device was lost (a player log): stopped, the server goes
     * on (server_lost.c). Returns when that does not apply, or when its watchdog lets it die. */
    vkb_lost_fault(sig, si ? si->si_addr : NULL, pc, found ? di.dli_fname : NULL, found ? (lib ? lib + 1 : di.dli_fname) : NULL,
                   found ? (unsigned long)(pc - (uintptr_t)di.dli_fbase) : 0ul);
    /* A driver thread's abort() while a guarded compile was in flight (server_guard.c): the thread is stopped instead
     * of taking the server down, its compiles are crash suspects, its device goes lost. Returns when it does not
     * apply, or when the watchdog let the thread die after all; while the thread is parked it does not return. */
    vkb_guard_worker_abort(sig, si ? si->si_addr : NULL, pc, found ? di.dli_fname : NULL, found ? (lib ? lib + 1 : di.dli_fname) : NULL,
                           found ? (unsigned long)(pc - (uintptr_t)di.dli_fbase) : 0ul);
    /* Dying: the pipeline compiles in flight are written down as suspects first, so the next start gives them
     * the stand-in (server_guard.c; a player log: the driver's "mali-compiler" thread, which no arm covers). */
    vkb_guard_crash_suspects(sig, found ? di.dli_fname : NULL, vkb_srv_current_cmd != NULL);
    /* Whose call it was: the one server serves every program, and asynchronous calls (binds,
     * submits) carry no reply that would tie the death to a program (a player log). */
    const vkb_srv_proc *client = vkb_srv_crash_client();
    char who[64] = "";
    if (client) snprintf(who, sizeof(who), " from %s (pid %d)", client->comm[0] ? client->comm : "?", client->pid);
    int n = snprintf(buf, sizeof(buf), "vkbridge-server E crashed with signal %d (code %d, address %p) in %s%s, pc %p (%s+0x%lx)\n", sig,
                     si ? si->si_code : 0, si ? si->si_addr : NULL, cmd, who, (void *)pc,
                     found ? (lib ? lib + 1 : di.dli_fname) : "?", found ? (unsigned long)(pc - (uintptr_t)di.dli_fbase) : 0ul);
    if (vkb_srv_replay_cb && n > 0 && n < (int)sizeof(buf)) {
        uint32_t done = vkb_srv_replay_n, first = done > VKB_REPLAY_RING ? done - VKB_REPLAY_RING : 0;
        n += snprintf(buf + n, sizeof(buf) - (size_t)n, "vkbridge-server E   replaying command buffer %p, command %u of its stream; the last ones:",
                      (void *)vkb_srv_replay_cb, done);
        for (uint32_t i = first; i < done && n > 0 && n < (int)sizeof(buf) - 2; i++) {
            const char *name = vkb_srv_replay_ring[i % VKB_REPLAY_RING];
            n += snprintf(buf + n, sizeof(buf) - (size_t)n, " %s", name ? name : "?");
        }
        if (n > (int)sizeof(buf) - 2) n = (int)sizeof(buf) - 2;
        buf[n++] = '\n';
        buf[n] = 0;
    }
    if (n > 0 && n < (int)sizeof(buf) - 1) n += vkb_crashctx_where(buf + n, sizeof(buf) - (size_t)n, si ? si->si_addr : NULL);
    if (vkb_srv_crash_detail[0] && n > 0 && n < (int)sizeof(buf))
        n += snprintf(buf + n, sizeof(buf) - (size_t)n, "vkbridge-server E   %s\n", vkb_srv_crash_detail);
    /* The call's arguments and what they name (server_crashctx.c): images, memory, the bound pipeline. */
    if (n > 0 && n < (int)sizeof(buf) - 1) n += vkb_crashctx_describe(buf + n, sizeof(buf) - (size_t)n, cmd);
    if (n > (int)sizeof(buf) - 1) n = (int)sizeof(buf) - 1;
    if (log_file) {
        if (write(fileno(log_file), buf, (size_t)n) < 0) {}
    }
    if (write(2, buf, (size_t)n) < 0) {}
    /* Last and on its own: the other threads' calls (read from structures other threads change). */
    {
        char oth[768];
        int k = snprintf(oth, sizeof(oth), "vkbridge-server E   other calls in flight: ");
        int m = vkb_srv_crash_others(oth + k, sizeof(oth) - (size_t)k - 1);
        if (!m) m = snprintf(oth + k, sizeof(oth) - (size_t)k, "none");
        k += m;
        if (k > (int)sizeof(oth) - 2) k = (int)sizeof(oth) - 2;
        oth[k++] = '\n';
        if (log_file && write(fileno(log_file), oth, (size_t)k) < 0) {}
        if (write(2, oth, (size_t)k) < 0) {}
        if (n + k < (int)sizeof(buf)) {
            memcpy(buf + n, oth, (size_t)k);
            n += k;
            buf[n] = 0;
        }
    }
    /* Then every frame as module + offset + build id, in the tombstone's form (server_crashsym.c; a player log). Logcat gets
     * them in their own message: the account above already fills most of logcat's 4 KB line. The buffer is static (6 KB
     * is too much for a signal stack) and so one thread's: when several crash at once (a device loss's driver threads,
     * a player log) the first writes its frames and the others say in one line that theirs are skipped, then give it up to
     * 1 s to finish before they go on to die (the first of them to die takes the process, frames unwritten), so a fault
     * inside this cannot hang them (before, they all wrote into it at once: NUL bytes in the log, FIXES 47). */
    {
        static char fr[6144];
        static int fr_owner, fr_done; /* the thread id writing fr (0 while free); 1 once its frames are out */
        int me = (int)syscall(SYS_gettid), was = 0;
        if (__atomic_compare_exchange_n(&fr_owner, &was, me, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
            int k = vkb_crash_frames(fr, sizeof(fr), uc);
            if (k > 0) {
                if (log_file && write(fileno(log_file), fr, (size_t)k) < 0) {}
                if (write(2, fr, (size_t)k) < 0) {}
#ifdef __ANDROID__
                __android_log_write(ANDROID_LOG_FATAL, "vkbridge", fr);
#endif
            }
            __atomic_store_n(&fr_done, 1, __ATOMIC_RELEASE);
        } else {
            char sk[160];
            int k = snprintf(sk, sizeof(sk), "vkbridge-server E crash-frame: thread %d also crashed (frames skipped: thread %d writes its own)\n", me,
                             was);
            if (k > (int)sizeof(sk) - 1) k = (int)sizeof(sk) - 1;
            if (k > 0) vkb_crash_log_raw(sk, (size_t)k);
            struct timespec ts = {0, 10000000};
            for (int i = 0; i < 100 && !__atomic_load_n(&fr_done, __ATOMIC_ACQUIRE); i++) nanosleep(&ts, NULL);
        }
    }
#ifdef __ANDROID__
    __android_log_write(ANDROID_LOG_FATAL, "vkbridge", buf);
    if (sig > 0 && sig < 32) {
        const struct sigaction *p = &crash_prev[sig];
        int chained = (p->sa_flags & SA_SIGINFO) ? p->sa_sigaction != NULL : (p->sa_handler != SIG_DFL && p->sa_handler != SIG_IGN);
        if (chained && sigaction(sig, p, NULL) == 0) return; /* the fault repeats under the previous handler */
    }
#elif defined(__GLIBC__)
    void *frames[32];
    int nf = backtrace(frames, 32);
    backtrace_symbols_fd(frames, nf, 2);
    if (log_file) backtrace_symbols_fd(frames, nf, fileno(log_file));
#endif
    signal(sig, SIG_DFL);
    raise(sig);
    (void)uc;
}

/* In the app's process, ART's libsigchain interposes sigaction: this becomes the "user" handler,
 * run only after ART's own fault handler has declined the fault (not managed code), and what
 * crash_prev gets is the handler before it (debuggerd's), which on_crash hands unarmed faults
 * back to. sigchain calls the user handler outside its own bookkeeping, so jumping out of it
 * leaves no sigchain state behind; bionic gives every thread an alternate signal stack. */
static void catch_crash(int sig)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = on_crash;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    if (sig > 0 && sig < 32) sigaction(sig, &sa, &crash_prev[sig]);
}

static void *load_vulkan(const char *override)
{
    const char *names[] = {
        override,
#ifdef __ANDROID__
        "libvulkan.so",
#else
        "libvulkan.so.1",
        "libvulkan.so",
#endif
    };
    for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        if (!names[i]) continue;
        void *h = dlopen(names[i], RTLD_NOW | RTLD_LOCAL);
        if (h) {
            VKB_INFO("Vulkan loader: %s", names[i]);
            return h;
        }
        VKB_WARN("cannot open %s: %s", names[i], dlerror());
    }
    return NULL;
}

static int listen_on(const char *path)
{
    struct sockaddr_un a;
    if (strlen(path) >= sizeof(a.sun_path)) {
        VKB_ERR("socket path too long (%zu bytes): %s", strlen(path), path);
        return -1;
    }
    int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0) {
        VKB_ERR("socket: %s", strerror(errno));
        return -1;
    }
    memset(&a, 0, sizeof(a));
    a.sun_family = AF_UNIX;
    strcpy(a.sun_path, path);
    unlink(path);
    if (bind(fd, (struct sockaddr *)&a, sizeof(a)) < 0) {
        VKB_ERR("bind %s: %s", path, strerror(errno));
        close(fd);
        return -1;
    }
    chmod(path, 0600);
    if (listen(fd, 128) < 0) {
        VKB_ERR("listen: %s", strerror(errno));
        close(fd);
        return -1;
    }
    return fd;
}

/* Opens (or switches to) the log file; NULL keeps logging to stderr/logcat only. */
static void open_log(const char *path)
{
    FILE *f = path ? fopen(path, "ae") : NULL;
    if (path && !f) fprintf(stderr, "vkbridge-server: cannot open log %s: %s\n", path, strerror(errno));
    pthread_mutex_lock(&log_lock);
    FILE *old = log_file;
    log_file = f;
    pthread_mutex_unlock(&log_lock);
    if (old) fclose(old);
    vkb_report_session(path); /* the report goes beside the log */
}

/* Loads the Vulkan loader and runs the self-test; 0 when there is nothing to serve. */
#ifndef VKB_GIT
#define VKB_GIT "unknown"
#endif
static int server_init(const char *vk_lib, const char *cache_dir)
{
    /* the build and which of the two servers (libvkbridge_jni.so in the app's process, or the executable): a device run whose
     * override did not load shows it here (G925 11-11: the jni override without files/vkbridge/inapp ran the APK's own
     * executable, and nothing in the log said which build that was) */
#ifdef VKB_JNI
    const char *kind = "in the app's process";
#else
    const char *kind = "its own process";
#endif
    VKB_INFO("starting (pid %d, protocol %016llx, build %s, %s)", getpid(), (unsigned long long)VKB_PROTOCOL_HASH, VKB_GIT, kind);
    void *lib = load_vulkan(vk_lib);
    if (!lib) {
        VKB_ERR("no Vulkan loader; nothing to serve");
        return 0;
    }
    vkb_gipa = (PFN_vkGetInstanceProcAddr)dlsym(lib, "vkGetInstanceProcAddr");
    if (!vkb_gipa) {
        VKB_ERR("the Vulkan loader exports no vkGetInstanceProcAddr");
        return 0;
    }
    vkb_dispatch_load_instance(&vkb_global_dt, vkb_gipa, VK_NULL_HANDLE);
    vkb_pcache_set_dir(cache_dir);
    vkb_srv_env_reload(); /* <cache dir>/env: VKBRIDGE_FAKE_MISSING and the like reach the self-test */
    vkb_gipa = vkb_mem_imitate_gipa(vkb_gipa); /* host tests: another Mali's memory table (server_memory.c) */
    vkb_gipa = vkb_emu_imitate_gipa(vkb_gipa); /* host tests: the G715 r54p3's robustness2 (server_emu.c) */
    vkb_gipa = vkb_driverid_imitate_gipa(vkb_gipa); /* host tests: PanVK or Arm's driver by driverID (server_driverid.c) */
    vkb_mode_refresh();   /* logged with its source; the probe decides for both modes */
    vkb_selftest_all();
    if (vkb_npds == 0 && vkb_selftest_too_old) { /* a player log: nothing to serve; ends here, not at a NULL call later */
        VKB_ERR("the GPU driver is too old for MaliBridge (Vulkan 1.0); nothing to serve");
        return 0;
    }
    return 1;
}

#ifdef VKB_JNI
/*
 * In the app's own process (the default on the device): Android chooses the GPU driver, Samsung's
 * updatable one included, while the app starts up, and only for the app's process - a separate
 * executable gets the plain /vendor driver, which on the Tab S10+ lacked VK_EXT_robustness2 and
 * more that the app itself sees. Winlator's Vortek runs its server in-process for the same reason.
 * Started once and kept for the app's life; each session only points the log at its own folder.
 */
#include <jni.h>

static pthread_mutex_t jni_lock = PTHREAD_MUTEX_INITIALIZER;
static char jni_socket[256];
static int jni_state; /* 0 not started, 1 serving, -1 failed */

static void *serve_thread(void *arg)
{
    vkb_srv_serve((int)(intptr_t)arg);
    VKB_ERR("in-app server stopped serving");
    return NULL;
}

static char *jstr(JNIEnv *env, jstring s)
{
    if (!s) return NULL;
    const char *c = (*env)->GetStringUTFChars(env, s, NULL);
    char *r = c ? strdup(c) : NULL;
    if (c) (*env)->ReleaseStringUTFChars(env, s, c);
    return r;
}

JNIEXPORT jint JNICALL Java_com_droiddeck_launcher_gpu_VkBridgeNative_nativeStart(JNIEnv *env, jclass cls, jstring jsocket,
                                                                                jstring jlog, jstring jcache)
{
    (void)cls;
    char *sock = jstr(env, jsocket), *logp = jstr(env, jlog), *cache = jstr(env, jcache);
    /* Opt-in (a file "inapp" beside the socket): a driver crash in-process takes the app down
     * (tablet run 5), and the separate server got the same driver. */
    if (jni_state == 0 && sock) {
        char flag[300];
        snprintf(flag, sizeof(flag), "%s", sock);
        char *slash = strrchr(flag, '/');
        if (slash) snprintf(slash + 1, sizeof(flag) - (size_t)(slash + 1 - flag), "inapp");
        if (access(flag, F_OK) != 0) {
            free(sock);
            free(logp);
            free(cache);
            return 0;
        }
    }
    pthread_mutex_lock(&jni_lock);
    open_log(logp);
    if (getenv("VKBRIDGE_DEBUG")) {
        vkb_verbose = 1;
        log_level = VKB_LOG_DEBUG;
    }
    int ok = 0;
    if (jni_state == 1 && sock && !strcmp(sock, jni_socket) && access(sock, F_OK) == 0) {
        VKB_INFO("in-app server already serving at %s (pid %d); this session's log continues here", sock, getpid());
        vkb_srv_env_reload();
        int mode = vkb_pds_select_mode(); /* Setup's switch may have changed: <cache dir>/mode */
        VKB_INFO("mode: %s (%s) for this session", vkb_mode_name(mode), vkb_mode_source_name());
        vkb_log_summary();
        ok = 1;
    } else if (jni_state == 1) {
        VKB_ERR("in-app server serves %s, asked for %s (or its socket is gone)", jni_socket, sock ? sock : "(none)");
    } else if (jni_state == 0 && sock) {
        jni_state = -1;
        /* Before the self-test: the startup probe's faults are contained too (server_probe.c). SIGABRT is caught
         * as well: an abort on the calling thread is not unwound (it dies with debuggerd's tombstone, as before),
         * but one on a driver thread while a guarded compile is in flight is contained (server_guard.c
         * vkb_guard_worker_abort) - the app's process is the server here, and it must survive that. */
        catch_crash(SIGSEGV);
        catch_crash(SIGBUS);
        catch_crash(SIGILL);
        catch_crash(SIGFPE);
        catch_crash(SIGABRT);
        if (server_init(NULL, cache)) {
            int lfd = listen_on(sock);
            pthread_t t;
            if (lfd >= 0 && pthread_create(&t, NULL, serve_thread, (void *)(intptr_t)lfd) == 0) {
                pthread_detach(t);
                snprintf(jni_socket, sizeof(jni_socket), "%s", sock);
                jni_state = 1;
                ok = 1;
                VKB_INFO("listening on %s (in the app's process)", sock);
            }
        }
    }
    pthread_mutex_unlock(&jni_lock);
    free(sock);
    free(logp);
    free(cache);
    return ok;
}
#else
static void usage(void)
{
    fprintf(stderr, "usage: vkbridge-server --socket PATH [--log FILE] [--vulkan LIB] [--cache-dir DIR] [--selftest] [--verbose]\n");
}

static pid_t parent_pid;

static void *parent_watch(void *arg)
{
    (void)arg;
    for (;;) {
        sleep(1);
        if (getppid() != parent_pid) {
            VKB_INFO("the app (pid %d) is gone; exiting", (int)parent_pid);
            vkb_probe_mark_end(0, 0);
            _exit(0);
        }
    }
    return NULL;
}

/* A stop (the session's end, a shell's ^C): a startup probe in flight is run again at the next
 * start rather than taken for a crash (server_probe.c). */
static void on_stop(int sig)
{
    vkb_probe_mark_end(sig, 0);
    signal(sig, SIG_DFL);
    raise(sig);
}

static void start_parent_watch(void)
{
    parent_pid = getppid();
    if (parent_pid <= 1) return; /* started by init or a shell that already left: nothing to watch */
    pthread_t t;
    pthread_attr_t a;
    pthread_attr_init(&a);
    pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
    pthread_create(&t, &a, parent_watch, NULL);
    pthread_attr_destroy(&a);
}

int main(int argc, char **argv)
{
    const char *sock_path = getenv("VKBRIDGE_SOCKET");
    const char *log_path = getenv("VKBRIDGE_SERVER_LOG");
    const char *vk_lib = getenv("VKBRIDGE_SERVER_VULKAN");
    const char *cache_dir = getenv("VKBRIDGE_CACHE_DIR");
    int selftest_only = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--socket") && i + 1 < argc) sock_path = argv[++i];
        else if (!strcmp(argv[i], "--log") && i + 1 < argc) log_path = argv[++i];
        else if (!strcmp(argv[i], "--vulkan") && i + 1 < argc) vk_lib = argv[++i];
        else if (!strcmp(argv[i], "--cache-dir") && i + 1 < argc) cache_dir = argv[++i];
        else if (!strcmp(argv[i], "--selftest")) selftest_only = 1;
        else if (!strcmp(argv[i], "--verbose")) vkb_verbose = 1;
        else {
            usage();
            return 2;
        }
    }
    if (getenv("VKBRIDGE_DEBUG")) vkb_verbose = 1;
    if (vkb_verbose) log_level = VKB_LOG_DEBUG;
    open_log(log_path);
    signal(SIGPIPE, SIG_IGN);
    catch_crash(SIGSEGV);
    catch_crash(SIGBUS);
    catch_crash(SIGABRT);
    catch_crash(SIGILL);
    catch_crash(SIGFPE);
    signal(SIGTERM, on_stop);
    signal(SIGINT, on_stop);
    /* A hangup is not the session's end: the server has no terminal, and the app ends it itself
     * once the session's programs are gone (SIGKILL) or by going away (parent_watch). A hangup
     * reached the whole session at once - the server stopped with the session's programs, SIGHUP'd
     * together after a long background pause (2026-10-25, status 129), and gamescope and Xwayland,
     * still closing, got "device lost" from it. Ignored, the server stops last as the app orders. */
    signal(SIGHUP, SIG_IGN);
    vkb_probe_crash_marks(1);
    /* The server is the app's child: when the app dies, so does the session's GPU. Not with
     * PR_SET_PDEATHSIG: that fires when the parent THREAD exits, and Android's ProcessBuilder forks
     * from the session's start-up thread, which ends right after starting the guest (the server
     * was killed 6 ms into the first device run). The parent process is watched instead. */
    start_parent_watch();

    if (!server_init(vk_lib, cache_dir)) return 1;
    if (selftest_only) return vkb_npds > 0 ? 0 : 1;

    if (!sock_path) {
        usage();
        return 2;
    }
    int lfd = listen_on(sock_path);
    if (lfd < 0) return 1;
    VKB_INFO("listening on %s", sock_path);
    vkb_srv_serve(lfd);
    return 0;
}
#endif
