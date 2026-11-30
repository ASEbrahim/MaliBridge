/* SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Connections: one thread per client thread, requests executed in order, replies sent back.
 * A command buffer's recorded commands arrive in one message at vkEndCommandBuffer and are
 * replayed here.
 */
#define _GNU_SOURCE
#include "vkb_server.h"
#include "vkb_lostlog.h"
#include "server_emu.h"
#include "server_cores.h"
#include "vkb_emu_formats.h"

#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

static pthread_mutex_t tables_lock = PTHREAD_MUTEX_INITIALIZER;
/* Written under tables_lock, with release stores; read by vkb_table_get (every request on every connection)
 * with an acquire load and no lock: the connections' threads all took this one mutex per request (one atomic
 * exchange on a line two cores share, twice). A reader gets the pointer or NULL as before, and what t holds
 * when it was registered, as the lock gave. */
static vkb_srv_table *tables[VKB_MAX_TABLES];
static uint32_t next_table_id = 1;

static pthread_mutex_t procs_lock = PTHREAD_MUTEX_INITIALIZER;
static vkb_srv_proc *procs;

static __thread vkb_srv_table *tls_table;
static __thread vkb_srv_proc *tls_proc; /* the process this connection thread serves (its preset) */
static __thread vkb_srv_conn *tls_conn; /* the connection this thread serves (vkb_srv_parked) */
__thread const char *vkb_srv_current_cmd;
/* The command buffer being replayed and its last commands, for the crash line (server_main.c). */
__thread VkCommandBuffer vkb_srv_replay_cb;
__thread uint32_t vkb_srv_replay_n;
__thread const char *vkb_srv_replay_ring[VKB_REPLAY_RING];
__thread char vkb_srv_crash_detail[512];

void vkb_srv_note_pipeline_layout(const VkPipelineLayoutCreateInfo *ci)
{
    char *b = vkb_srv_crash_detail;
    size_t cap = sizeof(vkb_srv_crash_detail);
    int n = snprintf(b, cap, "pipeline layout: flags 0x%x, pNext %s, %u set layout(s):", ci->flags,
                     ci->pNext ? "set" : "none", ci->setLayoutCount);
    for (uint32_t i = 0; i < ci->setLayoutCount && n > 0 && (size_t)n < cap; i++)
        n += snprintf(b + n, cap - (size_t)n, " %#llx", (unsigned long long)(uintptr_t)ci->pSetLayouts[i]);
    if (n > 0 && (size_t)n < cap) n += snprintf(b + n, cap - (size_t)n, "; %u push constant range(s):", ci->pushConstantRangeCount);
    for (uint32_t i = 0; i < ci->pushConstantRangeCount && n > 0 && (size_t)n < cap; i++)
        n += snprintf(b + n, cap - (size_t)n, " stages 0x%x offset %u size %u", ci->pPushConstantRanges[i].stageFlags,
                      ci->pPushConstantRanges[i].offset, ci->pPushConstantRanges[i].size);
}

vkb_srv_table *vkb_srv_current_table(void) { return tls_table; }
void vkb_srv_set_current_table(vkb_srv_table *t) { tls_table = t; }
vkb_srv_proc *vkb_srv_current_proc(void) { return tls_proc; }
const vkb_srv_proc *vkb_srv_crash_client(void) { return tls_proc; }

/* Server side of the generated encoders' helpers: handles are already the server's values. */
uint64_t vkb_remote(const void *h) { return (uint64_t)(uintptr_t)h; }
int vkb_cb_begin_is_secondary(const VkCommandBufferBeginInfo *s) { (void)s; return 1; }

uint32_t vkb_table_register(vkb_srv_table *t)
{
    pthread_mutex_lock(&tables_lock);
    uint32_t id = 0;
    for (uint32_t tries = 0; tries < VKB_MAX_TABLES; tries++) {
        uint32_t cand = next_table_id++;
        if (next_table_id >= VKB_MAX_TABLES) next_table_id = 1;
        if (!tables[cand]) {
            id = cand;
            break;
        }
    }
    if (id) {
        t->id = id;
        __atomic_store_n(&tables[id], t, __ATOMIC_RELEASE);
    }
    pthread_mutex_unlock(&tables_lock);
    return id;
}

void vkb_table_unregister(vkb_srv_table *t)
{
    pthread_mutex_lock(&tables_lock);
    if (t->id && t->id < VKB_MAX_TABLES && tables[t->id] == t) __atomic_store_n(&tables[t->id], NULL, __ATOMIC_RELEASE);
    pthread_mutex_unlock(&tables_lock);
}

vkb_srv_table *vkb_table_get(uint32_t id)
{
    if (!id || id >= VKB_MAX_TABLES) return NULL;
    return __atomic_load_n(&tables[id], __ATOMIC_ACQUIRE);
}

void vkb_srv_reply_status(vkb_srv_call *c, uint32_t status)
{
    c->status = status;
}

void vkb_srv_bad_message(vkb_srv_call *c)
{
    VKB_ERR("malformed request");
    c->status = VKB_ST_BAD_MESSAGE;
}

void vkb_srv_missing(vkb_srv_call *c, const char *name)
{
    VKB_ERR("the driver has no %s", name);
    c->status = VKB_ST_MISSING;
}

/* The driver's own list (not what is hidden from apps): the loader's entry point for such a
 * command calls a NULL driver function on a device without the extension (a native run on RADV:
 * vkGetPhysicalDeviceExternalTensorPropertiesARM crashed at address 0, and the server with it). */
int vkb_srv_pd_has_ext(vkb_srv_call *c, VkPhysicalDevice pd, const char *list)
{
    vkb_srv_table *t = c->table;
    if (!t || !t->real.vkEnumerateDeviceExtensionProperties) return 0;
    uint32_t n = 0;
    if (t->real.vkEnumerateDeviceExtensionProperties(pd, NULL, &n, NULL) != VK_SUCCESS) return 0;
    VkExtensionProperties *e = calloc(n ? n : 1, sizeof(*e));
    if (!e) return 0;
    int found = 0;
    if (t->real.vkEnumerateDeviceExtensionProperties(pd, NULL, &n, e) >= 0)
        for (uint32_t i = 0; i < n && !found; i++) {
            size_t l = strlen(e[i].extensionName);
            for (const char *p = list; *p && !found;) {
                size_t k = strcspn(p, "|");
                found = k == l && !strncmp(p, e[i].extensionName, l);
                p += k + (p[k] == '|');
            }
        }
    free(e);
    return found;
}

void vkb_srv_unsupported(vkb_srv_call *c, const char *name, const char *list)
{
    static int told;
    if (__atomic_fetch_add(&told, 1, __ATOMIC_RELAXED) < 8) VKB_INFO("%s: the device has none of %s; not asked of the driver", name, list);
    c->status = VKB_ST_MISSING;
}

void vkb_srv_close_after_send(vkb_srv_call *c, int fd)
{
    if (c->nclose < VKB_MAX_FDS) c->close_after[c->nclose++] = fd;
}

/* ------------------------------------------------------------------ process cleanup */

/* A device its program left (at its exit, or under an instance it destroyed first): what vkDestroyDevice
 * would have done, beneath the program. t is off the table list already; the caller frees it. */
static void device_cleanup(vkb_srv_table *t)
{
    vkb_pldedup_device_destroy(t);
    vkb_async_device_destroy(t);
    vkb_timeline_device_quiesce(t); /* its queues' workers stop before anything of the device goes */
    vkb_vidyn_device_destroy(t); /* as vkDestroyDevice: off the server's list (, PR #39) */
    vkb_emu_device_quiesce(t);
    vkb_cbfail_device_destroy(t);
    vkb_syncfb_device_destroy(t);
    if (t->real.vkDeviceWaitIdle) t->real.vkDeviceWaitIdle(t->device);
    vkb_sparse_device_destroy(t);
    vkb_bvmap_device_destroy(t);
    vkb_gprof_device_destroy(t);
    vkb_trace_device_destroy(t);
    vkb_spvfix_device_destroy(t);
    vkb_dsmap_device_destroy(t);
    vkb_nulldesc_device_destroy(t);
    vkb_pools_device_destroy(t);
    vkb_pcache_device_destroy(t);
    vkb_emu_device_destroy(t);
    vkb_errata_device_destroy(t);
    vkb_timeline_device_destroy(t); /* as vkDestroyDevice: its fences and records (left here before) */
    vkb_promote_device_destroy(t); /* its SPIR-V lowering slot, kept by the device handle */
    vkb_hang_device_destroy(t);  /* its watcher thread calls the driver */
    vkb_guard_device_destroy(t); /* as vkDestroyDevice does: no table left pointing at t */
    vkb_report_device_destroy(t);
    vkb_mem_free_all(t);
    vkb_dab_device_destroy(t); /* as vkDestroyDevice (left here before) */
    vkb_lost_device_destroy(t);
    /* what the process left alive in the driver (pools, pipelines...): destroyed now, or
     * the driver keeps its memory in the server for the rest of the session (a player log) */
    vkb_children_device_destroy(t, 1);
    t->real.vkDestroyDevice(t->device, NULL);
    vkb_qlock_device_destroy(t); /* server_qlock.c: the device's queue locks */
    vkb_pvsusp_device_destroy(t); /* server_pvsusp.c: its totals */
}

void vkb_proc_cleanup(vkb_srv_proc *p)
{
    /* Devices first, then their instances. */
    for (int pass = 0; pass < 2; pass++) {
        for (uint32_t i = 1; i < VKB_MAX_TABLES; i++) {
            pthread_mutex_lock(&tables_lock);
            vkb_srv_table *t = tables[i];
            int mine = t && t->proc == p && t->is_device == (pass == 0);
            if (mine) __atomic_store_n(&tables[i], NULL, __ATOMIC_RELEASE);
            pthread_mutex_unlock(&tables_lock);
            if (!mine) continue;
            /* As in vkDestroyDevice, the call's table is the device's: the wrappers its teardown
             * calls through (the errata's on t->real) find their state by it. Without it they
             * took the last device made, gone once that one was destroyed: the dedicated_import
             * record of the null descriptors' buffer locked a NULL mutex (Tab S10+, v0.5.1 rc1). */
            vkb_srv_set_current_table(t);
            if (t->is_device ? vkb_lost_settle(t) : vkb_lost_stopped(t)) {
                /* stopped (server_lost.c): a driver thread of it faulted after its loss, a driver fault in its
                 * vkEndCommandBuffer was contained, or the memory fault watchdog ended its program: never touched again */
                if (t->is_device) vkb_guard_device_release_charge(t);
                VKB_WARN("process %d exited without destroying %s %u, which is left as it is (it was stopped after a driver fault)",
                         p->pid, t->is_device ? "device" : "instance", t->id);
                pthread_mutex_lock(&tables_lock);
                __atomic_store_n(&tables[i], t, __ATOMIC_RELEASE); /* vkb_table_get reads without the lock */
                pthread_mutex_unlock(&tables_lock);
                vkb_srv_set_current_table(NULL);
                continue;
            }
            if (t->is_device && vkb_syncfd_device_destroy(t)) {
                /* a sync-fd export still in the driver (server_syncfd.c): the device and t are left */
                vkb_guard_device_release_charge(t);
                VKB_WARN("process %d exited without destroying device %u, which is left alive (a sync-fd export in the driver)", p->pid,
                         t->id);
                pthread_mutex_lock(&tables_lock);
                __atomic_store_n(&tables[i], t, __ATOMIC_RELEASE); /* kept registered: its id is not reused under that call */
                pthread_mutex_unlock(&tables_lock);
                vkb_srv_set_current_table(NULL);
                continue;
            }
            if (t->is_device) {
                VKB_INFO("process %d exited without destroying device %u; cleaning up", p->pid, t->id);
                device_cleanup(t);
            } else {
                VKB_INFO("process %d exited without destroying instance %u; cleaning up", p->pid, t->id);
                t->real.vkDestroyInstance(t->instance, NULL);
            }
            vkb_srv_set_current_table(NULL);
            pthread_mutex_destroy(&t->lock);
            free(t);
        }
    }
}

/*
 * vkDestroyInstance with a device of it still alive (server_instance.c): the program skipped
 * vkDestroyDevice (invalid, but done: tests/divisor_check.c's early end, a game that tears down out of
 * order). The server's later cleanup of that device went through a loader that no longer knew it, and
 * the loader aborted ("vkDestroyDevice: Invalid device") - the one server, with every program on it.
 * Its devices are cleaned up first now, as at the program's exit. Returns 0 when one of them is to be
 * left as it is (stopped after a driver fault, a sync-fd export in the driver): the instance is then
 * left too.
 */
int vkb_srv_instance_orphans(vkb_srv_table *inst)
{
    int ok = 1;
    for (uint32_t i = 1; i < VKB_MAX_TABLES; i++) {
        pthread_mutex_lock(&tables_lock);
        vkb_srv_table *t = tables[i];
        int mine = t && t->is_device && t->parent == inst;
        int stopped = mine && vkb_lost_stopped(t);
        if (stopped) {
            ok = 0;
            mine = 0;
        }
        if (mine) __atomic_store_n(&tables[i], NULL, __ATOMIC_RELEASE);
        pthread_mutex_unlock(&tables_lock);
        if (stopped) {
            vkb_guard_device_release_charge(t);
            continue;
        }
        if (!mine) continue;
        if (vkb_lost_settle(t) || vkb_syncfd_device_destroy(t)) {
            /* a sync-fd export still in the driver: the device, and so the instance, are left alive */
            vkb_guard_device_release_charge(t);
            pthread_mutex_lock(&tables_lock);
            __atomic_store_n(&tables[i], t, __ATOMIC_RELEASE);
            pthread_mutex_unlock(&tables_lock);
            ok = 0;
            continue;
        }
        VKB_WARN("vkDestroyInstance %u with device %u still alive (pid %d): the device is destroyed first", inst->id, t->id,
                 t->proc ? t->proc->pid : 0);
        vkb_srv_table *was = vkb_srv_current_table();
        vkb_srv_set_current_table(t);
        device_cleanup(t);
        vkb_srv_set_current_table(was);
        pthread_mutex_destroy(&t->lock);
        free(t);
    }
    return ok;
}

static vkb_srv_proc *proc_join(uint64_t token, int pid)
{
    pthread_mutex_lock(&procs_lock);
    vkb_srv_proc *p = procs;
    int first = 0;
    while (p && p->token != token) p = p->next;
    if (!p) {
        first = !procs;
        p = calloc(1, sizeof(*p));
        p->token = token;
        p->pid = pid;
        pthread_mutex_init(&p->olock, NULL);
        pthread_cond_init(&p->ocond, NULL);
        p->next = procs;
        procs = p;
        VKB_INFO("client process %d connected", pid);
    }
    p->conns++;
    if (first) vkb_probe_clients_gone(0); /* under procs_lock: in order with proc_leave's */
    pthread_mutex_unlock(&procs_lock);
    return p;
}

static void proc_leave(vkb_srv_proc *p)
{
    pthread_mutex_lock(&procs_lock);
    int last = --p->conns == 0;
    if (last) {
        vkb_srv_proc **pp = &procs;
        while (*pp && *pp != p) pp = &(*pp)->next;
        if (*pp) *pp = p->next;
    }
    if (last && !procs) vkb_probe_clients_gone(1); /* before the cleanup: the app's kill may come during it */
    pthread_mutex_unlock(&procs_lock);
    if (last) {
        vkb_proc_cleanup(p);
        vkb_hitch_proc_gone(p); /* after its devices: no thread of theirs notes into it any more */
        VKB_INFO("client process %d gone", p->pid);
        uint64_t wr = __atomic_load_n(&p->wk_rpass, __ATOMIC_RELAXED), wb = __atomic_load_n(&p->wk_b2i, __ATOMIC_RELAXED),
                 wc = __atomic_load_n(&p->wk_bufs, __ATOMIC_RELAXED), ws = __atomic_load_n(&p->wk_submits, __ATOMIC_RELAXED);
        if (wr | wb | wc | ws) /* the run's totals (vkb_srv_count_work; the perf lines have them a window) */
            VKB_INFO("work: pid=%d comm=%s rpasses=%llu b2i_copies=%llu buf_creates=%llu submits=%llu (the whole run)", p->pid,
                     p->comm[0] ? p->comm : "?", (unsigned long long)wr, (unsigned long long)wb, (unsigned long long)wc,
                     (unsigned long long)ws);
        vkb_report_gone(p);
        pthread_mutex_destroy(&p->olock);
        pthread_cond_destroy(&p->ocond);
        if (tls_proc == p) tls_proc = NULL;
        vkb_preset_free(p);
        free(p);
    } else {
        pthread_mutex_lock(&p->olock);
        p->conn_closed = 1;
        pthread_cond_broadcast(&p->ocond);
        pthread_mutex_unlock(&p->olock);
    }
}

/* Every connection, for order_stall's look at what a stalled process is running. */
#define CONNS_MAX 512
static vkb_srv_conn *conns_all[CONNS_MAX];
static pthread_mutex_t conns_lock = PTHREAD_MUTEX_INITIALIZER;

/* Another connection's process: its own thread sets it at its hello, without conns_lock (ThreadSanitizer,
 * 11-05: vkb_srv_running_longest's read raced that write), so the scans read it as it was published. */
static inline const vkb_srv_proc *conn_proc(const vkb_srv_conn *c)
{
    return __atomic_load_n(&c->proc, __ATOMIC_ACQUIRE);
}

static void conns_track(vkb_srv_conn *c, int on)
{
    pthread_mutex_lock(&conns_lock);
    for (int i = 0; i < CONNS_MAX; i++)
        if (on ? !conns_all[i] : conns_all[i] == c) {
            conns_all[i] = on ? c : NULL;
            break;
        }
    pthread_mutex_unlock(&conns_lock);
}

/* Crash handler (server_main.c): the calls other connection threads are inside of, so that a driver
 * fault racing another thread's call on a shared object shows both. Reads without the lock: a
 * connection is untracked before it is freed, and a value read stale only misnames a call. */
int vkb_srv_crash_others(char *buf, size_t cap)
{
    int n = 0, listed = 0;
    int self = (int)syscall(SYS_gettid);
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC_COARSE, &ts);
    uint64_t now = (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
    buf[0] = 0;
    for (int i = 0; i < CONNS_MAX && n >= 0 && (size_t)n < cap; i++) {
        const vkb_srv_conn *c = __atomic_load_n(&conns_all[i], __ATOMIC_ACQUIRE);
        if (!c) continue;
        uint32_t run = __atomic_load_n(&c->running, __ATOMIC_ACQUIRE);
        int tid = __atomic_load_n(&c->tid, __ATOMIC_RELAXED);
        if (!run || run > VKB_CMD_COUNT || tid == self) continue;
        uint64_t since = __atomic_load_n(&c->running_ns, __ATOMIC_RELAXED);
        const vkb_srv_proc *p = conn_proc(c);
        n += snprintf(buf + n, cap - (size_t)n, "%s%s (pid %d, thread %d) %s %llu ms", listed++ ? "; " : "", p ? p->comm : "?",
                      p ? p->pid : 0, tid, vkb_cmd_names[run - 1], (unsigned long long)(now > since ? (now - since) / 1000000ull : 0));
    }
    if (n < 0) n = 0;
    if ((size_t)n >= cap) n = (int)cap - 1;
    return n;
}

/* The fault-time copy (vkb_crash_call, server_guard.c vkb_guard_fault): the same markers as vkb_srv_crash_others, read in the signal
 * handler. Each marker is read twice around its start time; a change between the reads marks the entry torn (never waited for).
 * A connection read here may be untracked meanwhile; it is freed only after that (as for vkb_srv_crash_others). */
int vkb_srv_crash_snap(vkb_crash_call *out, int max, int self, int *more)
{
    int n = 0;
    *more = 0;
    for (int i = 0; i < CONNS_MAX; i++) {
        const vkb_srv_conn *c = __atomic_load_n(&conns_all[i], __ATOMIC_ACQUIRE);
        if (!c) continue;
        uint32_t run = __atomic_load_n(&c->running, __ATOMIC_ACQUIRE);
        int tid = __atomic_load_n(&c->tid, __ATOMIC_RELAXED);
        if (!run || run > VKB_CMD_COUNT || tid == self) continue;
        uint64_t since = __atomic_load_n(&c->running_ns, __ATOMIC_ACQUIRE);
        uint32_t run2 = __atomic_load_n(&c->running, __ATOMIC_ACQUIRE);
        uint64_t since2 = __atomic_load_n(&c->running_ns, __ATOMIC_RELAXED);
        if (n >= max) {
            (*more)++;
            continue;
        }
        vkb_crash_call *o = &out[n++];
        const vkb_srv_proc *p = conn_proc(c);
        o->tid = tid;
        o->pid = p ? p->pid : 0;
        o->cmd = run;
        o->device = 0;
        o->since_ns = since;
        o->call = o->ctx = NULL;
        o->torn = run2 != run || since2 != since;
        size_t k = 0;
        for (; p && k < sizeof(o->comm) - 1 && k < sizeof(p->comm) && p->comm[k]; k++) o->comm[k] = p->comm[k];
        o->comm[k] = 0;
    }
    return n;
}

/* Coarse (a few ms): it is read for every request, and only stalls of seconds are reported. */
static uint64_t mono_now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC_COARSE, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

/* The commands before position `pos` (1-based) of a replay, oldest first: "A, B, C" (up to `want`, the ring holds 16). */
static int replay_before(const vkb_srv_conn *c, uint32_t pos, uint32_t want, char *buf, size_t cap)
{
    int n = 0;
    if (want > VKB_REPLAY_RING - 1) want = VKB_REPLAY_RING - 1;
    for (uint32_t k = want; k > 0; k--) {
        if (pos <= k) continue; /* before the first command */
        uint32_t id = __atomic_load_n(&c->replay_ring[(pos - k - 1) % VKB_REPLAY_RING], __ATOMIC_RELAXED);
        if (id >= VKB_CMD_COUNT || n >= (int)cap - 48) continue;
        n += snprintf(buf + n, cap - (size_t)n, "%s%s", n ? ", " : "", vkb_cmd_names[id]);
    }
    return n;
}

/*
 * Where a connection's vkEndCommandBuffer is: the command of the recorded stream it is replaying
 * ("inside vkCmdCopyBufferToImage, command 14 of 31 (after: ...)") or the driver's own End after
 * the stream. Written for a stall: the server's "running: vkEndCommandBuffer for 337 s" named the
 * whole request, and a player log (Galaxy S24+ and A56, Xclipse 940 and 540, Xwayland, the
 * driver's End not returning) could not say which of its commands the Samsung driver sat in.
 * Returns the length (0: not replaying).
 */
static int replay_where(const vkb_srv_conn *c, char *buf, size_t cap)
{
    uint32_t pos = __atomic_load_n(&c->replay_pos, __ATOMIC_RELAXED), total = __atomic_load_n(&c->replay_total, __ATOMIC_RELAXED);
    if (!pos || cap < 64) return 0;
    char before[256];
    int bn = replay_before(c, pos, 5, before, sizeof(before));
    before[bn < 0 ? 0 : bn] = 0;
    if (pos > total)
        return snprintf(buf, cap, "in the driver's own End, after the stream of %u command(s)%s%s", total, bn ? "; the last: " : "", before);
    uint32_t id = __atomic_load_n(&c->replay_ring[(pos - 1) % VKB_REPLAY_RING], __ATOMIC_RELAXED);
    return snprintf(buf, cap, "inside %s, command %u of %u%s%s", id < VKB_CMD_COUNT ? vkb_cmd_names[id] : "?", pos, total,
                    bn ? "; after: " : "", before);
}

/* The system calls a stalled thread is most likely in, by the kernel's numbers for this build. */
static const char *syscall_name(long nr)
{
#if defined(__aarch64__)
    switch (nr) {
    case 29: return "ioctl";
    case 98: return "futex";
    case 73: return "ppoll";
    case 63: return "read";
    case 64: return "write";
    case 101: return "nanosleep";
    case 115: return "clock_nanosleep";
    case 124: return "sched_yield";
    case 22: return "epoll_pwait";
    case 212: return "recvmsg";
    default: return NULL;
    }
#elif defined(__x86_64__)
    switch (nr) {
    case 16: return "ioctl";
    case 202: return "futex";
    case 7: return "poll";
    case 271: return "ppoll";
    case 0: return "read";
    case 1: return "write";
    case 35: return "nanosleep";
    case 230: return "clock_nanosleep";
    case 24: return "sched_yield";
    case 281: return "epoll_pwait";
    case 47: return "recvmsg";
    default: return NULL;
    }
#else
    (void)nr;
    return NULL;
#endif
}

/*
 * One look at a thread that has sat in a request for seconds, from another thread: whether it is
 * on a CPU (spinning in user space), asleep on a futex (a lock or condition inside the driver), or
 * in an ioctl (the kernel: a wait for the GPU), which file that ioctl is on, and where in which
 * library the thread's program counter is. /proc/self/task/<tid>/syscall is the process's own; a
 * kernel or SELinux that refuses it just gives no text. Used only by stall lines and the report,
 * never in a request. Returns the length (0: nothing).
 */
static int thread_probe(int tid, char *buf, size_t cap)
{
    if (tid <= 0 || cap < 96) return 0;
    char path[64], raw[320];
    snprintf(path, sizeof(path), "/proc/self/task/%d/syscall", tid);
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return 0;
    ssize_t got = read(fd, raw, sizeof(raw) - 1);
    close(fd);
    if (got <= 0) return 0;
    raw[got] = 0;
    int n = snprintf(buf, cap, "its thread (%d) ", tid);
    /* "running", or "-1 <sp> <pc>" (blocked outside a system call), or "<nr> <6 args> <sp> <pc>" */
    unsigned long long a[6] = {0}, sp = 0, pc = 0;
    long nr = -1;
    int have_pc = 0;
    if (!strncmp(raw, "running", 7)) {
        n += snprintf(buf + n, cap - (size_t)n, "is on a CPU (not waiting in the kernel)");
    } else {
        char *e = raw;
        nr = strtol(raw, &e, 0);
        if (nr < 0) {
            sp = strtoull(e, &e, 0);
            pc = strtoull(e, &e, 0);
            have_pc = pc != 0;
            n += snprintf(buf + n, cap - (size_t)n, "is in no system call");
        } else {
            for (int i = 0; i < 6; i++) a[i] = strtoull(e, &e, 0);
            sp = strtoull(e, &e, 0);
            pc = strtoull(e, &e, 0);
            have_pc = pc != 0;
            const char *nm = syscall_name(nr);
            n += nm ? snprintf(buf + n, cap - (size_t)n, "is in %s", nm) : snprintf(buf + n, cap - (size_t)n, "is in system call %ld", nr);
            int on_fd = nm && (!strcmp(nm, "ioctl") || !strcmp(nm, "read") || !strcmp(nm, "write") || !strcmp(nm, "recvmsg"));
            if (on_fd && n > 0 && (size_t)n < cap - 64) {
                char lp[48], tgt[96];
                snprintf(lp, sizeof(lp), "/proc/self/fd/%llu", a[0]);
                ssize_t l = readlink(lp, tgt, sizeof(tgt) - 1);
                if (l > 0) {
                    tgt[l] = 0;
                    n += snprintf(buf + n, cap - (size_t)n, " on fd %llu (%s)", a[0], tgt);
                }
                if (!strcmp(nm, "ioctl")) n += snprintf(buf + n, cap - (size_t)n, ", request 0x%llx", a[1]);
            }
        }
    }
    (void)sp;
    if (have_pc && n > 0 && (size_t)n < cap - 80) {
        Dl_info di;
        memset(&di, 0, sizeof(di));
        if (dladdr((void *)(uintptr_t)pc, &di) && di.dli_fname) {
            const char *lib = strrchr(di.dli_fname, '/');
            n += snprintf(buf + n, cap - (size_t)n, ", at %s+0x%lx", lib ? lib + 1 : di.dli_fname, (unsigned long)(pc - (uintptr_t)di.dli_fbase));
        }
    }
    /* CPU time used so far: a spinning thread has grown, a sleeping one has not (stat fields 14 and 15, in ticks) */
    snprintf(path, sizeof(path), "/proc/self/task/%d/stat", tid);
    fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd >= 0) {
        got = read(fd, raw, sizeof(raw) - 1);
        close(fd);
        char *q = got > 0 ? (raw[got] = 0, strrchr(raw, ')')) : NULL;
        if (q) {
            unsigned long ut = 0, st = 0;
            char state = 0;
            if (sscanf(q + 1, " %c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %lu %lu", &state, &ut, &st) == 3 && n > 0 && (size_t)n < cap - 64) {
                long hz = sysconf(_SC_CLK_TCK);
                if (hz <= 0) hz = 100;
                n += snprintf(buf + n, cap - (size_t)n, "; state %c, CPU %.1f s user + %.1f s system", state, (double)ut / (double)hz,
                              (double)st / (double)hz);
            }
        }
    }
    return n > 0 ? (n < (int)cap ? n : (int)cap - 1) : 0;
}

/*
 * A request of the process has waited `s` seconds for the process's earlier asynchronous ones:
 * which of them is still running, on which connection, and for how long (an async vkQueueSubmit
 * blocked in the driver stops every other thread of the process at its next call, and the app
 * then shows that call as the one stuck: a player log's Xwayland "in" vkGetSemaphoreFdKHR).
 */
static void order_stall(vkb_srv_proc *p, uint32_t cmd, int s, uint64_t barrier, uint64_t watermark)
{
    char line[1280];
    int n = 0;
    uint64_t now = mono_now_ns();
    pthread_mutex_lock(&conns_lock);
    for (int i = 0; i < CONNS_MAX && n < (int)sizeof(line) - 640; i++) {
        vkb_srv_conn *c = conns_all[i];
        if (!c || conn_proc(c) != p) continue;
        uint32_t r = __atomic_load_n(&c->running, __ATOMIC_ACQUIRE);
        uint64_t since = __atomic_load_n(&c->running_ns, __ATOMIC_RELAXED);
        if (!r || r - 1 >= VKB_CMD_COUNT) continue;
        double run_s = since && now > since ? (now - since) / 1e9 : 0.0;
        n += snprintf(line + n, sizeof(line) - (size_t)n, " %s for %.1f s", vkb_cmd_names[r - 1], run_s);
        /* A command buffer's replay: which recorded command it is in (a player log), and, once a request has
         * run 5 s, what its thread is doing (futex, ioctl on which file, CPU time) */
        char where[420], probe[300];
        int wn = r - 1 == VKB_CMD_vkEndCommandBuffer ? replay_where(c, where, sizeof(where)) : 0;
        if (wn > 0) n += snprintf(line + n, sizeof(line) - (size_t)n, " (%s)", where);
        if (run_s >= 5.0 && thread_probe(__atomic_load_n(&c->tid, __ATOMIC_RELAXED), probe, sizeof(probe)) > 0)
            n += snprintf(line + n, sizeof(line) - (size_t)n, " [%s]", probe);
        n += snprintf(line + n, sizeof(line) - (size_t)n, ";");
    }
    pthread_mutex_unlock(&conns_lock);
    if (s < 0)
        VKB_WARN("process %d (%s): %s waited %d ms for the process's earlier requests (up to %llu, %llu done), the deadline; "
                 "running:%s",
                 p->pid, p->comm, cmd < VKB_CMD_COUNT ? vkb_cmd_names[cmd] : "?", -s, (unsigned long long)barrier,
                 (unsigned long long)watermark, n ? line : " nothing (a request not yet arrived)");
    else
        VKB_WARN("process %d (%s): %s has waited %d s for the process's earlier requests (up to %llu, %llu done); running:%s",
                 p->pid, p->comm, cmd < VKB_CMD_COUNT ? vkb_cmd_names[cmd] : "?", s, (unsigned long long)barrier,
                 (unsigned long long)watermark, n ? line : " nothing (a request not yet arrived)");
}

/* The request of process `pid` that has been running longest, on any of its connections: its
 * seconds (0: none running) and its name. The report's line for a call the driver has not
 * returned from (a player log: Xwayland's vkGetSemaphoreFdKHR for 400 s on the Galaxy A55, while the
 * loading screen said only "Waiting for Steam's first frame"). */
double vkb_srv_running_longest(int pid, const char **name, char *detail, size_t cap)
{
    double best = 0;
    const vkb_srv_conn *bc = NULL;
    *name = NULL;
    if (detail && cap) detail[0] = 0;
    uint64_t now = mono_now_ns();
    pthread_mutex_lock(&conns_lock);
    for (int i = 0; i < CONNS_MAX; i++) {
        vkb_srv_conn *c = conns_all[i];
        const vkb_srv_proc *cp = c ? conn_proc(c) : NULL;
        if (!cp || cp->pid != pid) continue;
        uint32_t r = __atomic_load_n(&c->running, __ATOMIC_ACQUIRE);
        uint64_t since = __atomic_load_n(&c->running_ns, __ATOMIC_RELAXED);
        if (!r || r - 1 >= VKB_CMD_COUNT || !since || now <= since) continue;
        double s = (now - since) / 1e9;
        if (s > best) {
            best = s;
            *name = vkb_cmd_names[r - 1];
            bc = c;
        }
    }
    /* where inside it, under the lock (the connection is not freed while it is listed) */
    if (bc && detail && cap > 64) {
        char where[420], probe[300];
        int wn = __atomic_load_n(&bc->running, __ATOMIC_RELAXED) == VKB_CMD_vkEndCommandBuffer + 1 ? replay_where(bc, where, sizeof(where)) : 0;
        int pn = best >= 5.0 ? thread_probe(__atomic_load_n(&bc->tid, __ATOMIC_RELAXED), probe, sizeof(probe)) : 0;
        snprintf(detail, cap, "%s%s%s%s", wn > 0 ? where : "", wn > 0 && pn > 0 ? "; " : "", pn > 0 ? probe : "", "");
    }
    pthread_mutex_unlock(&conns_lock);
    return best;
}

/* Requests that wait by design (for the GPU, or under the compile watchdog of their own): never
 * taken as stuck by the memory-fault stall watchdog (server_guard.c). */
static int waits_by_design(uint32_t cmd)
{
    return cmd == VKB_CMD_vkWaitForFences || cmd == VKB_CMD_vkWaitSemaphores || cmd == VKB_CMD_vkQueueWaitIdle ||
           cmd == VKB_CMD_vkDeviceWaitIdle || cmd == VKB_CMD_vkGetQueryPoolResults || cmd == VKB_CMD_vkCreateGraphicsPipelines ||
           cmd == VKB_CMD_vkCreateComputePipelines;
}

/* The requests running for `min_s` seconds or more that do not wait by design, one per process
 * (its longest): what a driver lock left held at a contained fault would show (server_guard.c). */
int vkb_srv_stuck(double min_s, vkb_srv_stuck_req *out, int max)
{
    int n = 0;
    uint64_t now = mono_now_ns();
    pthread_mutex_lock(&conns_lock);
    for (int i = 0; i < CONNS_MAX; i++) {
        vkb_srv_conn *c = conns_all[i];
        const vkb_srv_proc *cp = c ? conn_proc(c) : NULL;
        if (!cp) continue;
        uint32_t r = __atomic_load_n(&c->running, __ATOMIC_ACQUIRE);
        uint64_t since = __atomic_load_n(&c->running_ns, __ATOMIC_RELAXED);
        if (!r || r - 1 >= VKB_CMD_COUNT || waits_by_design(r - 1) || !since || now <= since) continue;
        double sec = (now - since) / 1e9;
        if (sec < min_s) continue;
        int k = 0;
        while (k < n && out[k].pid != cp->pid) k++;
        if (k == n) {
            if (n == max) continue;
            n++;
            out[k].secs = 0;
        }
        if (sec <= out[k].secs) continue;
        out[k].pid = cp->pid;
        snprintf(out[k].comm, sizeof(out[k].comm), "%s", cp->comm);
        out[k].cmd = vkb_cmd_names[r - 1];
        out[k].secs = sec;
        out[k].probe[0] = 0;
        thread_probe(__atomic_load_n(&c->tid, __ATOMIC_RELAXED), out[k].probe, sizeof(out[k].probe));
    }
    pthread_mutex_unlock(&conns_lock);
    return n;
}

/* Ends a program's session without touching the driver: its devices are stopped (refused, never
 * destroyed: server_lost.c) and its connections shut down, so the program sees the server gone
 * and ends; a thread of it stuck in the driver stays where it is. Returns its devices stopped. */
int vkb_srv_end_proc(int pid, const char *why)
{
    int devs = 0;
    pthread_mutex_lock(&tables_lock);
    for (uint32_t i = 1; i < VKB_MAX_TABLES; i++) {
        vkb_srv_table *t = tables[i];
        if (t && t->is_device && t->proc && t->proc->pid == pid) {
            vkb_lost_stop(t, why);
            devs++;
        }
    }
    pthread_mutex_unlock(&tables_lock);
    pthread_mutex_lock(&conns_lock);
    for (int i = 0; i < CONNS_MAX; i++) {
        vkb_srv_conn *c = conns_all[i];
        const vkb_srv_proc *cp = c ? conn_proc(c) : NULL;
        if (cp && cp->pid == pid) shutdown(c->sock, SHUT_RDWR);
    }
    pthread_mutex_unlock(&conns_lock);
    return devs;
}

void vkb_srv_parked(int on)
{
    if (tls_conn) __atomic_store_n(&tls_conn->phase, on ? VKB_CONN_PARKED : VKB_CONN_BUSY, __ATOMIC_RELEASE);
}

/* 1: a connection of `p` is reading, running or answering a message, other than a request that waits by design
 * (for the GPU or its own compile, never for a request of the process); `what` names it. A request order_wait
 * misses can be in such a connection: running there, or arriving. A connection whose thread waits in order_wait
 * cannot hold it (a connection's messages come in sequence order; what follows a waiting message is later), nor
 * can an idle one. 2: none, but a request is parked (vkb_srv_parked): it waits for a later request of the
 * program, which the order holds back behind it; `what` names it. conns_lock: never taken with olock held. */
static int proc_busy(const vkb_srv_proc *p, char *what, size_t cap)
{
    int busy = 0;
    pthread_mutex_lock(&conns_lock);
    for (int i = 0; i < CONNS_MAX && busy != 1; i++) {
        vkb_srv_conn *c = conns_all[i];
        if (!c || c->proc != p) continue;
        uint32_t ph = __atomic_load_n(&c->phase, __ATOMIC_ACQUIRE);
        uint32_t r = __atomic_load_n(&c->running, __ATOMIC_ACQUIRE);
        int known = r && r - 1 < VKB_CMD_COUNT;
        if (ph == VKB_CONN_PARKED) {
            busy = 2;
            snprintf(what, cap, "%s", known ? vkb_cmd_names[r - 1] : "?");
            continue;
        }
        if (ph != VKB_CONN_BUSY || (known && waits_by_design(r - 1))) continue;
        busy = 1;
        snprintf(what, cap, "%s", known ? vkb_cmd_names[r - 1] : "a message being read or answered");
    }
    pthread_mutex_unlock(&conns_lock);
    return busy;
}

/* A program whose request never came (order_wait): its devices are taken as lost, so that the requests after the
 * missing one - a submit of a command buffer whose End never ran, a use of an object never made - do not reach the
 * driver on them (a player log: such a submit faulted inside Mali's vkQueueSubmit2 and took the server down). */
static int proc_lose(int pid, const char *why)
{
    int devs = 0;
    pthread_mutex_lock(&tables_lock);
    for (uint32_t i = 1; i < VKB_MAX_TABLES; i++) {
        vkb_srv_table *t = tables[i];
        if (t && t->is_device && t->proc && t->proc->pid == pid) {
            vkb_lost_mark(t, why);
            devs++;
        }
    }
    pthread_mutex_unlock(&tables_lock);
    return devs;
}

/* VKBRIDGE_ORDER_GAP=continue: a missing request is gone past as before 2026-11-05 (its devices not taken as lost,
 * and without the check that it is still running elsewhere): the A/B of the host test (asyncgap_test.sh). */
static int order_gap_old(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = vkb_srv_env_global("VKBRIDGE_ORDER_GAP");
        v = e && !strcmp(e, "continue");
        if (v) VKB_WARN("VKBRIDGE_ORDER_GAP=continue: a missing asynchronous request is gone past after 3 s, as before 2026-11-05");
    }
    return v;
}

/* Waits until every async request of the process up to `barrier` has run; with `ms` > 0 at most that
 * long (0 returned when it ran out).
 *
 * A connection of the process that ended may have taken a request's sequence number with it unsent: then the
 * request never comes and its waiters would wait forever. Such a gap is taken only when, for 3 s in a row, no
 * connection of the process is reading or running anything that may be it (proc_busy). Until 2026-11-05 any 3 s
 * wait after any connection of the process had ever ended (a thread that exits ends its own) was taken as one: a player log
 * (Dying Light, Mali-G1-Ultra) had an asynchronous vkEndCommandBuffer replay waiting over 3 s for its BC
 * transcoders, the submit of that command buffer was run beside the replay still under way, and Mali's
 * vkQueueSubmit2 faulted at 0x32, ending every program. A real gap now takes the process's devices as lost. */
static int order_wait(vkb_srv_proc *p, uint64_t barrier, uint32_t cmd, int ms)
{
    if (!p || !barrier) return 1;
    pthread_mutex_lock(&p->olock);
    int waited = 0, slow = 0, reached = 1;
    struct timespec until = {0, 0};
    if (ms > 0) {
        clock_gettime(CLOCK_REALTIME, &until);
        until.tv_sec += ms / 1000;
        until.tv_nsec += (long)(ms % 1000) * 1000000L;
        if (until.tv_nsec >= 1000000000L) until.tv_sec++, until.tv_nsec -= 1000000000L;
    }
    p->owaiters++;
    int gap = 0, held = 0;
    uint64_t missing = 0;
    char what[64] = "";
    while (p->watermark < barrier) {
        struct timespec ts;
        clock_gettime(CLOCK_REALTIME, &ts);
        if (ms > 0 && (ts.tv_sec > until.tv_sec || (ts.tv_sec == until.tv_sec && ts.tv_nsec >= until.tv_nsec))) {
            reached = 0;
            break;
        }
        ts.tv_sec += 1;
        if (ms > 0 && (ts.tv_sec > until.tv_sec || (ts.tv_sec == until.tv_sec && ts.tv_nsec > until.tv_nsec))) ts = until;
        int e = pthread_cond_timedwait(&p->ocond, &p->olock, &ts); /* past the deadline: the loop's top ends it */
        if (e != 0 && p->watermark < barrier && (++slow == 5 || (slow > 5 && slow % 60 == 0))) {
            uint64_t wm = p->watermark;
            pthread_mutex_unlock(&p->olock); /* conns_lock is never taken with olock held */
            order_stall(p, cmd, slow, barrier, wm);
            pthread_mutex_lock(&p->olock);
        }
        if (e != 0 && order_gap_old() && ++waited >= 3 && p->conn_closed) {
            VKB_WARN("process %d: async request %llu never arrived; continuing", p->pid, (unsigned long long)(p->watermark + 1));
            p->watermark = barrier;
            memset(p->done, 0, sizeof(p->done));
            break;
        }
        if (e != 0 && p->conn_closed && !order_gap_old()) {
            /* A connection of this process is gone, perhaps with a request it never sent. */
            pthread_mutex_unlock(&p->olock);
            int busy = proc_busy(p, what, sizeof(what));
            pthread_mutex_lock(&p->olock);
            if (p->watermark >= barrier) break;
            if (busy == 1) {
                if (++held == 3) {
                    static uint64_t says;
                    uint64_t k = __atomic_add_fetch(&says, 1, __ATOMIC_RELAXED);
                    if (k <= 8 || (k & (k - 1)) == 0)
                        VKB_INFO("process %d (%s): %s waits over 3 s for its asynchronous request %llu while %s runs on another "
                                 "connection; waiting for it (%llu so far)", p->pid, p->comm,
                                 cmd < VKB_CMD_COUNT ? vkb_cmd_names[cmd] : "?", (unsigned long long)(p->watermark + 1), what,
                                 (unsigned long long)k);
                }
                waited = 0;
                continue;
            }
            if (++waited < 3) continue;
            missing = p->watermark + 1;
            uint64_t span = barrier - p->watermark;
            for (uint64_t k = 1; k <= span && k <= VKB_SEQ_RING; k++) p->done[(p->watermark + k) % VKB_SEQ_RING] = 0;
            p->watermark = barrier;
            while (p->done[(p->watermark + 1) % VKB_SEQ_RING]) { /* later ones that already ran */
                p->done[(p->watermark + 1) % VKB_SEQ_RING] = 0;
                p->watermark++;
            }
            pthread_cond_broadcast(&p->ocond);
            gap = busy == 2 ? 2 : 1;
            break;
        }
    }
    p->owaiters--;
    uint64_t wm = p->watermark;
    pthread_mutex_unlock(&p->olock);
    if (gap == 2) {
        /* Not a lost request: one parked for a later one (an emulated timeline's wait-before-signal), which the order
         * held back; gone past as before 2026-11-05, the program's devices kept. */
        VKB_WARN("process %d (%s): %s waited 3 s for asynchronous request %llu while %s waits on the CPU for a later "
                 "request (an emulated timeline's wait-before-signal); continuing", p->pid, p->comm,
                 cmd < VKB_CMD_COUNT ? vkb_cmd_names[cmd] : "?", (unsigned long long)missing, what);
    } else if (gap) {
        int devs = proc_lose(p->pid, "an asynchronous request of its program never arrived");
        VKB_ERR("process %d (%s): asynchronous request %llu never arrived (a connection of the program ended without sending "
                "it, and nothing of the program ran for 3 s); %s goes on and its %d device(s) are taken as lost, so nothing "
                "after the missing request reaches the driver on them", p->pid, p->comm, (unsigned long long)missing,
                cmd < VKB_CMD_COUNT ? vkb_cmd_names[cmd] : "?", devs);
    }
    if (!reached) {
        static uint64_t ran_out;
        uint64_t n = __atomic_add_fetch(&ran_out, 1, __ATOMIC_RELAXED);
        if (n <= 8 || (n & (n - 1)) == 0) order_stall(p, cmd, -ms, barrier, wm);
    }
    return reached;
}

/* A request whose order wait ran out (vkb_syncfd_order_ms): what is still owed, for its handler. */
static __thread struct {
    vkb_srv_proc *p;
    uint64_t barrier;
    uint32_t cmd;
} order_owed;

int vkb_srv_order_skipped(void)
{
    return order_owed.p != NULL;
}

void vkb_srv_order_finish(void)
{
    vkb_srv_proc *p = order_owed.p;
    order_owed.p = NULL;
    if (p) order_wait(p, order_owed.barrier, order_owed.cmd, 0);
}

void vkb_srv_order_done(void)
{
    order_owed.p = NULL;
}

/*
 * VKBRIDGE_FAST_CREATE (VKB_F_FAST_CREATE; default on, 0 off - the game's preset, <cache dir>/env, the server's environment).
 * Every synchronous request waits until all asynchronous requests its process had queued have run (order_wait), so a
 * vkCreateImage on a game's thread waited for the whole replay queue of every other thread (dxvk-cs's 13-15k calls a second):
 * NieR's start-up set of ~1330 textures spent 380-490 ms of a 500-600 ms frame in such round trips (11-09),
 * 0.27-0.36 ms a create on the S11 Ultra, 0.23-1.26 ms on G57/G615 phones. A create depends on queued work only through state a
 * queued request changes: the bytes the BC rules weigh (budget, small decode) and
 * the sparse reservations, which queued destroys give back, and the dma-buf/external images' shapes. Every other one names only
 * its device (made synchronously), gets a handle the driver cannot give out while a queued destroy's image lives, and every
 * server layer drops its record of an image before the driver's destroy: it runs at once. The rest wait for the barrier first,
 * before any driver call, exactly as without the bit. vkCreateImage's reply also carries the image's requirements, as
 * vkGetImageMemoryRequirements2 would answer them right after (an image's requirements never change), so the client asks no
 * second round trip.
 */
static uint64_t mono_ns(void);
static __thread int fc_owed;  /* the running request is a create taken ahead of its barrier (its order owed in order_owed) */
static __thread int fc_tail;  /* a vkCreateImage sent with VKB_F_CREATE_REQS: its reply gets the requirements tail */
static __thread uint64_t fc_wait_ns; /* the order wait it did in vkb_srv_fast_create_pre (it was not of the safe kind) */
static __thread int fc_ahead;  /* 1: it ran ahead; 2: it waited (not of the safe kind); 3: waited (BC under a live-byte rule) */
static struct {
    uint64_t img, img_ahead, img_kind, img_bc, buf, buf_ahead, order_ns, order_max_ns, handler_ns, lines, last_ns;
} fc_st;

void vkb_srv_fast_create_set(vkb_srv_proc *p, int on)
{
    int was = 0;
    if (!p || !__atomic_compare_exchange_n(&p->fast_create, &was, on, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) return;
    static int told[3];
    if (!__atomic_exchange_n(&told[on], 1, __ATOMIC_RELAXED)) {
        if (on == 2)
            VKB_INFO("fast create: on - image and buffer creates run ahead of the program's queued work where nothing queued can change "
                     "them, and an image's requirements come with its create (VKBRIDGE_FAST_CREATE=0 turns it off)");
        else
            VKB_INFO("fast create: off (VKBRIDGE_FAST_CREATE=0): image and buffer creates wait for the program's queued work, as before");
    }
}

/* 0: nothing queued can change what the create makes; 2: not of that kind (a pNext the server does not know to be free of
 * shared state, sparse, not OPTIMAL); 3: a BC image while a live-byte rule is on */
static int fc_kind(vkb_srv_call *c, const VkImageCreateInfo *ici, const VkBufferCreateInfo *bci)
{
    if (bci) {
        if (bci->flags & (VK_BUFFER_CREATE_SPARSE_BINDING_BIT | VK_BUFFER_CREATE_SPARSE_RESIDENCY_BIT | VK_BUFFER_CREATE_SPARSE_ALIASED_BIT))
            return 2;
        for (const VkBaseInStructure *b = bci->pNext; b; b = b->pNext)
            if (b->sType != VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO && b->sType != VK_STRUCTURE_TYPE_BUFFER_USAGE_FLAGS_2_CREATE_INFO)
                return 2;
        return 0;
    }
    if (!ici || ici->tiling != VK_IMAGE_TILING_OPTIMAL ||
        (ici->flags & (VK_IMAGE_CREATE_SPARSE_BINDING_BIT | VK_IMAGE_CREATE_SPARSE_RESIDENCY_BIT | VK_IMAGE_CREATE_SPARSE_ALIASED_BIT)))
        return 2;
    for (const VkBaseInStructure *b = ici->pNext; b; b = b->pNext)
        if (b->sType != VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO && b->sType != VK_STRUCTURE_TYPE_IMAGE_STENCIL_USAGE_CREATE_INFO) return 2;
    vkb_emu_device *e = c->table ? c->table->emu : NULL;
    if (vkb_is_bc(ici->format) && e && (e->flags & VKB_EMU_BCN) && !vkb_emu_bcn_order_free(e)) return 3;
    return 0;
}

void vkb_srv_fast_create_pre(vkb_srv_call *c, const VkImageCreateInfo *ici, const VkBufferCreateInfo *bci)
{
    if (!fc_owed) return;
    fc_owed = 0;
    int k = fc_kind(c, ici, bci);
    if (!k) {
        vkb_srv_order_done();
        fc_ahead = 1;
        return;
    }
    uint64_t t0 = mono_ns();
    vkb_srv_order_finish(); /* the whole wait, before the driver's create, as without the bit */
    fc_wait_ns = mono_ns() - t0;
    fc_ahead = k;
}

void vkb_srv_fast_create_reply(vkb_srv_call *c, VkDevice device, VkResult r, const VkImage *image, const VkImageCreateInfo *ci)
{
    if (!fc_tail) return;
    fc_tail = 0;
    /* the reply's tail: 1, VkMemoryRequirements, prefers and requires dedicated; or 0 (the client asks as before) */
    VkMemoryDedicatedRequirements ded = {VK_STRUCTURE_TYPE_MEMORY_DEDICATED_REQUIREMENTS};
    VkMemoryRequirements2 req = {VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2, &ded};
    int have = r == VK_SUCCESS && image && *image && ci && c->table && c->table->api_version >= VK_API_VERSION_1_1 &&
               c->dt->vkGetImageMemoryRequirements2 &&
               !(ci->flags & (VK_IMAGE_CREATE_DISJOINT_BIT | VK_IMAGE_CREATE_SPARSE_BINDING_BIT));
    if (have) {
        VkImageMemoryRequirementsInfo2 info = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_REQUIREMENTS_INFO_2, NULL, *image};
        c->dt->vkGetImageMemoryRequirements2(device, &info, &req); /* what the app's vkGetImageMemoryRequirements2 reaches */
    }
    vkb_enc_u8(&c->r, (uint8_t)have);
    if (!have) return;
    vkb_enc_bytes(&c->r, &req.memoryRequirements, sizeof(req.memoryRequirements));
    vkb_enc_u32(&c->r, ded.prefersDedicatedAllocation);
    vkb_enc_u32(&c->r, ded.requiresDedicatedAllocation);
}

/* Both arms: image creates, their order waits and handlers, so far (one line at the 1st, 8th, 64th, 512th image create, then at most
 * every 10 s while creates come; at most 400 lines) - the split of a create's round trip the hitch lines cannot show. */
static void fc_note(uint32_t cmd, uint64_t order_ns, uint64_t handler_ns, int on)
{
    int ahead = fc_ahead;
    fc_ahead = 0;
    if (cmd == VKB_CMD_vkCreateBuffer) {
        __atomic_add_fetch(&fc_st.buf, 1, __ATOMIC_RELAXED);
        if (ahead == 1) __atomic_add_fetch(&fc_st.buf_ahead, 1, __ATOMIC_RELAXED);
        return;
    }
    uint64_t n = __atomic_add_fetch(&fc_st.img, 1, __ATOMIC_RELAXED);
    if (ahead == 1) __atomic_add_fetch(&fc_st.img_ahead, 1, __ATOMIC_RELAXED);
    if (ahead == 2) __atomic_add_fetch(&fc_st.img_kind, 1, __ATOMIC_RELAXED);
    if (ahead == 3) __atomic_add_fetch(&fc_st.img_bc, 1, __ATOMIC_RELAXED);
    __atomic_add_fetch(&fc_st.order_ns, order_ns, __ATOMIC_RELAXED);
    __atomic_add_fetch(&fc_st.handler_ns, handler_ns, __ATOMIC_RELAXED);
    for (uint64_t m = __atomic_load_n(&fc_st.order_max_ns, __ATOMIC_RELAXED);
         order_ns > m && !__atomic_compare_exchange_n(&fc_st.order_max_ns, &m, order_ns, 0, __ATOMIC_RELAXED, __ATOMIC_RELAXED);) {}
    uint64_t now = mono_ns(), last = __atomic_load_n(&fc_st.last_ns, __ATOMIC_RELAXED);
    int due = n == 1 || n == 8 || n == 64 || n == 512 ||
              (now - last >= 10000000000ull && __atomic_compare_exchange_n(&fc_st.last_ns, &last, now, 0, __ATOMIC_RELAXED, __ATOMIC_RELAXED));
    if (!due || __atomic_add_fetch(&fc_st.lines, 1, __ATOMIC_RELAXED) > 400) return;
    if (n <= 512) __atomic_store_n(&fc_st.last_ns, now, __ATOMIC_RELAXED);
    uint64_t ahead_n = fc_st.img_ahead, made_wait = fc_st.img_kind + fc_st.img_bc;
    VKB_INFO("fast create %s, so far: %llu image creates: %llu ran ahead of queued work, %llu sent to wait for it (not of the kind that "
             "may), %llu the server made wait (%llu not of that kind, %llu BC under a live-byte rule); order waits %.1f ms (longest %.2f), "
             "handlers %.1f ms (%.3f ms each); %llu buffer creates, %llu ran ahead", on ? "on" : "off", (unsigned long long)n,
             (unsigned long long)ahead_n, (unsigned long long)(n > ahead_n + made_wait ? n - ahead_n - made_wait : 0),
             (unsigned long long)made_wait, (unsigned long long)fc_st.img_kind, (unsigned long long)fc_st.img_bc, fc_st.order_ns / 1e6,
             fc_st.order_max_ns / 1e6, fc_st.handler_ns / 1e6, fc_st.handler_ns / 1e6 / (double)n, (unsigned long long)fc_st.buf,
             (unsigned long long)fc_st.buf_ahead);
}

static void order_done(vkb_srv_proc *p, uint64_t seq)
{
    if (!p || !seq) return;
    pthread_mutex_lock(&p->olock);
    if (seq > p->watermark) {
        p->done[seq % VKB_SEQ_RING] = 1;
        while (p->done[(p->watermark + 1) % VKB_SEQ_RING]) {
            p->done[(p->watermark + 1) % VKB_SEQ_RING] = 0;
            p->watermark++;
        }
        /* Only when someone waits: bionic's broadcast is a futex syscall even with no waiter, one
         * per asynchronous message (~75k/s in Subnautica, 2026-10-12). */
        if (p->owaiters) pthread_cond_broadcast(&p->ocond);
    }
    pthread_mutex_unlock(&p->olock);
}

/* ------------------------------------------------------------------ command buffer replay */

/* Command buffers the driver would not record: their vkBeginCommandBuffer refused (out of memory:
 * Cyberpunk 2077 on the XRing O3, 2026-10-22), their begin not decoded, or the driver's
 * vkEndCommandBuffer failed. Their recorded commands are not replayed - recording into a command
 * buffer that is not recording took the driver, and the server with every game in it, down - and a
 * submit leaves them out, as does a primary's vkCmdExecuteCommands, so the submit's semaphores and
 * fence are still signalled and the app sees a frame dropped rather than a lost session. A later
 * recording of the same handle that begins and ends clears it; so do vkFreeCommandBuffers and the
 * device's end. VKBRIDGE_TEST_BEGIN_FAIL=<n> / VKBRIDGE_TEST_END_FAIL=<n> fail the n-th begin / end
 * as the driver did (host tests). */
typedef struct failed_cb {
    VkCommandBuffer cb;
    uint32_t table; /* the device's table id: its end forgets them */
} failed_cb;
static failed_cb *failed_cbs;
static uint32_t nfailed, failed_cap;
static pthread_mutex_t failed_lock = PTHREAD_MUTEX_INITIALIZER;

static void failed_set(VkCommandBuffer cb, int on)
{
    vkb_srv_table *t = vkb_srv_current_table();
    pthread_mutex_lock(&failed_lock);
    uint32_t i = 0;
    while (i < nfailed && failed_cbs[i].cb != cb) i++;
    if (on && i == nfailed) {
        if (nfailed == failed_cap) {
            uint32_t cap = failed_cap ? failed_cap * 2 : 64;
            failed_cb *n = realloc(failed_cbs, cap * sizeof(*n));
            if (n) failed_cbs = n, failed_cap = cap;
        }
        if (nfailed < failed_cap) failed_cbs[nfailed].cb = cb, failed_cbs[nfailed].table = t ? t->id : 0, nfailed++;
        else VKB_ERR("command buffer %p: no memory to note that the driver did not record it", (void *)cb);
    }
    if (!on && i < nfailed) failed_cbs[i] = failed_cbs[--nfailed];
    pthread_mutex_unlock(&failed_lock);
}

static int failed_has(VkCommandBuffer cb)
{
    if (!__atomic_load_n(&nfailed, __ATOMIC_RELAXED)) return 0;
    pthread_mutex_lock(&failed_lock);
    int hit = 0;
    for (uint32_t i = 0; i < nfailed && !hit; i++) hit = failed_cbs[i].cb == cb;
    pthread_mutex_unlock(&failed_lock);
    return hit;
}

static int test_fail(const char *var, int *n, int *seen)
{
    if (*n < 0) {
        const char *v = getenv(var);
        *n = v && *v ? atoi(v) : 0;
    }
    return *n > 0 && __atomic_add_fetch(seen, 1, __ATOMIC_RELAXED) == *n;
}

static int test_begin_fail(void)
{
    static int n = -1, seen;
    return test_fail("VKBRIDGE_TEST_BEGIN_FAIL", &n, &seen);
}

static int test_end_fail(void)
{
    static int n = -1, seen;
    return test_fail("VKBRIDGE_TEST_END_FAIL", &n, &seen);
}

/* The first few left-out command buffers are said, then every 1000th: a game that keeps
 * submitting one would otherwise fill the log every frame. */
static void left_out(const char *call, uint32_t dropped)
{
    static uint32_t times;
    uint32_t k = __atomic_add_fetch(&times, 1, __ATOMIC_RELAXED);
    if (k <= 5 || k % 1000 == 0)
        VKB_WARN("%s: %u command buffer(s) the driver did not record left out (their work is lost; the session goes on; %u time(s) so far)",
                 call, dropped, k);
}

static PFN_vkQueueSubmit next_submit[VKB_MAX_TABLES];
static PFN_vkQueueSubmit2 next_submit2[VKB_MAX_TABLES];

/* VKBRIDGE_TEST_SUBMIT_FAIL=<n>: the n-th vkQueueSubmit and the two after it return
 * VK_ERROR_DEVICE_LOST without reaching the driver (host tests: the client logs only the first). */
static int test_submit_fail(void)
{
    static int n = -1, seen;
    if (n < 0) {
        const char *v = getenv("VKBRIDGE_TEST_SUBMIT_FAIL");
        n = v && *v ? atoi(v) : 0;
    }
    if (n <= 0) return 0;
    int k = __atomic_add_fetch(&seen, 1, __ATOMIC_RELAXED);
    if (k < n || k > n + 2) return 0;
    VKB_WARN("VKBRIDGE_TEST_SUBMIT_FAIL: vkQueueSubmit fails with a lost device on purpose");
    return 1;
}

static VKAPI_ATTR VkResult VKAPI_CALL cf_QueueSubmit(VkQueue q, uint32_t n, const VkSubmitInfo *si, VkFence fence)
{
    vkb_srv_table *t = vkb_srv_current_table();
    PFN_vkQueueSubmit next = t ? next_submit[t->id] : NULL;
    if (!next) return VK_ERROR_DEVICE_LOST;
    if (test_submit_fail()) return VK_ERROR_DEVICE_LOST;
    int any = 0;
    for (uint32_t i = 0; i < n && !any; i++)
        for (uint32_t k = 0; k < si[i].commandBufferCount && !any; k++) any = failed_has(si[i].pCommandBuffers[k]);
    if (!any) return next(q, n, si, fence);
    VkSubmitInfo *c = malloc(n * sizeof(*c));
    VkCommandBuffer *cbs = NULL;
    uint32_t total = 0;
    for (uint32_t i = 0; i < n; i++) total += si[i].commandBufferCount;
    cbs = malloc((total ? total : 1) * sizeof(*cbs));
    if (!c || !cbs) {
        free(c), free(cbs);
        return VK_ERROR_OUT_OF_HOST_MEMORY;
    }
    uint32_t o = 0, dropped = 0;
    for (uint32_t i = 0; i < n; i++) {
        c[i] = si[i];
        c[i].pCommandBuffers = cbs + o;
        c[i].commandBufferCount = 0;
        for (uint32_t k = 0; k < si[i].commandBufferCount; k++) {
            if (failed_has(si[i].pCommandBuffers[k])) dropped++;
            else cbs[o++] = si[i].pCommandBuffers[k], c[i].commandBufferCount++;
        }
    }
    left_out("vkQueueSubmit", dropped);
    VkResult r = next(q, n, c, fence);
    free(c), free(cbs);
    return r;
}

static void slow_record(vkb_srv_table *t, VkQueue q, const VkSubmitInfo2 *si, VkFence fence, uint64_t t0, uint64_t t1);
static uint64_t slow_now(void);
static int slow_ms[VKB_MAX_TABLES];
static VkResult cf_QueueSubmit2_(VkQueue q, uint32_t n, const VkSubmitInfo2 *si, VkFence fence);

static VKAPI_ATTR VkResult VKAPI_CALL cf_QueueSubmit2(VkQueue q, uint32_t n, const VkSubmitInfo2 *si, VkFence fence)
{
    vkb_srv_table *t = vkb_srv_current_table();
    if (!t || !slow_ms[t->id]) return cf_QueueSubmit2_(q, n, si, fence);
    uint64_t t0 = slow_now();
    VkResult r = cf_QueueSubmit2_(q, n, si, fence);
    uint64_t t1 = slow_now();
    for (uint32_t i = 0; i < n; i++) slow_record(t, q, &si[i], i + 1 == n ? fence : VK_NULL_HANDLE, t0, t1);
    return r;
}

static VkResult cf_QueueSubmit2_(VkQueue q, uint32_t n, const VkSubmitInfo2 *si, VkFence fence)
{
    vkb_srv_table *t = vkb_srv_current_table();
    PFN_vkQueueSubmit2 next = t ? next_submit2[t->id] : NULL;
    if (!next) return VK_ERROR_DEVICE_LOST;
    int any = 0;
    for (uint32_t i = 0; i < n && !any; i++)
        for (uint32_t k = 0; k < si[i].commandBufferInfoCount && !any; k++) any = failed_has(si[i].pCommandBufferInfos[k].commandBuffer);
    if (!any) return next(q, n, si, fence);
    VkSubmitInfo2 *c = malloc(n * sizeof(*c));
    VkCommandBufferSubmitInfo *cbs = NULL;
    uint32_t total = 0;
    for (uint32_t i = 0; i < n; i++) total += si[i].commandBufferInfoCount;
    cbs = malloc((total ? total : 1) * sizeof(*cbs));
    if (!c || !cbs) {
        free(c), free(cbs);
        return VK_ERROR_OUT_OF_HOST_MEMORY;
    }
    uint32_t o = 0, dropped = 0;
    for (uint32_t i = 0; i < n; i++) {
        c[i] = si[i];
        c[i].pCommandBufferInfos = cbs + o;
        c[i].commandBufferInfoCount = 0;
        for (uint32_t k = 0; k < si[i].commandBufferInfoCount; k++) {
            if (failed_has(si[i].pCommandBufferInfos[k].commandBuffer)) dropped++;
            else cbs[o++] = si[i].pCommandBufferInfos[k], c[i].commandBufferInfoCount++;
        }
    }
    left_out("vkQueueSubmit2", dropped);
    VkResult r = next(q, n, c, fence);
    free(c), free(cbs);
    return r;
}

static PFN_vkCmdExecuteCommands next_exec[VKB_MAX_TABLES];
static PFN_vkFreeCommandBuffers next_free[VKB_MAX_TABLES];

/* A secondary the driver did not record never reaches it inside a primary. */
static VKAPI_ATTR void VKAPI_CALL cf_CmdExecuteCommands(VkCommandBuffer cb, uint32_t n, const VkCommandBuffer *secs)
{
    vkb_srv_table *t = vkb_srv_current_table();
    PFN_vkCmdExecuteCommands next = t ? next_exec[t->id] : NULL;
    if (!next) return;
    int any = 0;
    for (uint32_t i = 0; i < n && !any; i++) any = failed_has(secs[i]);
    if (!any) {
        next(cb, n, secs);
        return;
    }
    VkCommandBuffer *keep = malloc(n * sizeof(*keep));
    if (!keep) return;
    uint32_t k = 0;
    for (uint32_t i = 0; i < n; i++)
        if (!failed_has(secs[i])) keep[k++] = secs[i];
    left_out("vkCmdExecuteCommands", n - k);
    if (k) next(cb, k, keep);
    free(keep);
}

static VKAPI_ATTR void VKAPI_CALL cf_FreeCommandBuffers(VkDevice d, VkCommandPool pool, uint32_t n, const VkCommandBuffer *cbs)
{
    vkb_srv_table *t = vkb_srv_current_table();
    PFN_vkFreeCommandBuffers next = t ? next_free[t->id] : NULL;
    if (__atomic_load_n(&nfailed, __ATOMIC_RELAXED))
        for (uint32_t i = 0; i < n; i++)
            if (cbs[i]) failed_set(cbs[i], 0);
    if (next) next(d, pool, n, cbs);
}

/* VKBRIDGE_SLOW_MS=<ms> (a diagnostic): a vkWaitSemaphores or vkWaitForFences that took longer is
 * logged with the device's last submissions - when each reached the driver, what it waited on (and
 * where those timeline semaphores stand now) and what it signals - to tell work that never reached
 * the GPU from work the GPU held back. */
#define SLOW_RING 16
typedef struct {
    uint64_t ns, call_ns;
    VkQueue queue;
    VkFence fence;
    uint32_t cbs, nw, nsig;
    VkSemaphore w[4], s[4];
    uint64_t wv[4], sv[4];
} slow_submit;
static slow_submit slow_ring[VKB_MAX_TABLES][SLOW_RING];
static uint32_t slow_next[VKB_MAX_TABLES];
static pthread_mutex_t slow_lock = PTHREAD_MUTEX_INITIALIZER;
static PFN_vkWaitSemaphores next_waitsem[VKB_MAX_TABLES];
static PFN_vkWaitForFences next_waitfence[VKB_MAX_TABLES];

static uint64_t slow_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

static void slow_record(vkb_srv_table *t, VkQueue q, const VkSubmitInfo2 *si, VkFence fence, uint64_t t0, uint64_t t1)
{
    pthread_mutex_lock(&slow_lock);
    slow_submit *e = &slow_ring[t->id][slow_next[t->id]++ % SLOW_RING];
    memset(e, 0, sizeof(*e));
    e->ns = t0, e->call_ns = t1 - t0, e->queue = q, e->fence = fence, e->cbs = si->commandBufferInfoCount;
    for (uint32_t i = 0; i < si->waitSemaphoreInfoCount && e->nw < 4; i++, e->nw++)
        e->w[e->nw] = si->pWaitSemaphoreInfos[i].semaphore, e->wv[e->nw] = si->pWaitSemaphoreInfos[i].value;
    for (uint32_t i = 0; i < si->signalSemaphoreInfoCount && e->nsig < 4; i++, e->nsig++)
        e->s[e->nsig] = si->pSignalSemaphoreInfos[i].semaphore, e->sv[e->nsig] = si->pSignalSemaphoreInfos[i].value;
    pthread_mutex_unlock(&slow_lock);
}

static void slow_dump(vkb_srv_table *t, VkDevice d, const char *what, uint64_t waited_ns, uint64_t start)
{
    char line[1024];
    VKB_INFO("slow: %s %llu ms; last submissions (newest first, ms before the wait began):", what,
             (unsigned long long)(waited_ns / 1000000));
    slow_submit copy[SLOW_RING];
    uint32_t n;
    pthread_mutex_lock(&slow_lock);
    memcpy(copy, slow_ring[t->id], sizeof(copy));
    n = slow_next[t->id];
    pthread_mutex_unlock(&slow_lock);
    for (uint32_t k = 0; k < 8 && k < n; k++) {
        slow_submit *e = &copy[(n - 1 - k) % SLOW_RING];
        int o = snprintf(line, sizeof(line), "  %+.1f ms: queue %p, %u cb, driver call %.2f ms, fence %p; waits", ((double)start - (double)e->ns) / 1e6,
                         (void *)e->queue, e->cbs, e->call_ns / 1e6, (void *)e->fence);
        for (uint32_t i = 0; i < e->nw && o < (int)sizeof(line) - 80; i++) {
            uint64_t now = 0;
            VkResult r = t->real.vkGetSemaphoreCounterValue && e->wv[i] ? t->real.vkGetSemaphoreCounterValue(d, e->w[i], &now) : VK_ERROR_UNKNOWN;
            o += snprintf(line + o, sizeof(line) - o, " %p>=%llu(now %lld)", (void *)e->w[i], (unsigned long long)e->wv[i],
                          r == VK_SUCCESS ? (long long)now : -1ll);
        }
        o += snprintf(line + o, sizeof(line) - o, "; signals");
        for (uint32_t i = 0; i < e->nsig && o < (int)sizeof(line) - 60; i++)
            o += snprintf(line + o, sizeof(line) - o, " %p=%llu", (void *)e->s[i], (unsigned long long)e->sv[i]);
        VKB_INFO("%s", line);
    }
}

static VKAPI_ATTR VkResult VKAPI_CALL sl_WaitSemaphores(VkDevice d, const VkSemaphoreWaitInfo *wi, uint64_t timeout)
{
    vkb_srv_table *t = vkb_srv_current_table();
    PFN_vkWaitSemaphores next = t ? next_waitsem[t->id] : NULL;
    if (!next) return VK_ERROR_DEVICE_LOST;
    uint64_t t0 = slow_now();
    VkResult r = next(d, wi, timeout);
    uint64_t dt = slow_now() - t0;
    if (dt >= (uint64_t)slow_ms[t->id] * 1000000ull) {
        char what[160];
        snprintf(what, sizeof(what), "vkWaitSemaphores (%u: %p>=%llu, result %d)", wi->semaphoreCount,
                 wi->semaphoreCount ? (void *)wi->pSemaphores[0] : NULL, wi->semaphoreCount ? (unsigned long long)wi->pValues[0] : 0ull, r);
        slow_dump(t, d, what, dt, t0);
    }
    return r;
}

static VKAPI_ATTR VkResult VKAPI_CALL sl_WaitForFences(VkDevice d, uint32_t n, const VkFence *f, VkBool32 all, uint64_t timeout)
{
    vkb_srv_table *t = vkb_srv_current_table();
    PFN_vkWaitForFences next = t ? next_waitfence[t->id] : NULL;
    if (!next) return VK_ERROR_DEVICE_LOST;
    uint64_t t0 = slow_now();
    VkResult r = next(d, n, f, all, timeout);
    uint64_t dt = slow_now() - t0;
    if (dt >= (uint64_t)slow_ms[t->id] * 1000000ull) {
        char what[120];
        snprintf(what, sizeof(what), "vkWaitForFences (%u: %p, result %d)", n, n ? (void *)f[0] : NULL, r);
        slow_dump(t, d, what, dt, t0);
    }
    return r;
}

/* Over every layer but the report's: what reaches the layers beneath never names such a command buffer */
void vkb_cbfail_device_init(vkb_srv_table *t)
{
    if (!t || t->id >= VKB_MAX_TABLES) return;
    const char *sv = vkb_srv_env("VKBRIDGE_SLOW_MS");
    slow_ms[t->id] = sv ? atoi(sv) : 0;
    slow_next[t->id] = 0;
    if (slow_ms[t->id] > 0) {
        next_waitsem[t->id] = t->dt.vkWaitSemaphores;
        next_waitfence[t->id] = t->dt.vkWaitForFences;
        if (t->dt.vkWaitSemaphores) t->dt.vkWaitSemaphores = sl_WaitSemaphores;
        if (t->dt.vkWaitForFences) t->dt.vkWaitForFences = sl_WaitForFences;
        VKB_INFO("device %u: waits over %d ms logged with the last submissions (VKBRIDGE_SLOW_MS)", t->id, slow_ms[t->id]);
    }
    next_submit[t->id] = t->dt.vkQueueSubmit;
    next_submit2[t->id] = t->dt.vkQueueSubmit2;
    next_exec[t->id] = t->dt.vkCmdExecuteCommands;
    next_free[t->id] = t->dt.vkFreeCommandBuffers;
    if (t->dt.vkQueueSubmit) t->dt.vkQueueSubmit = cf_QueueSubmit;
    if (t->dt.vkQueueSubmit2) t->dt.vkQueueSubmit2 = cf_QueueSubmit2;
    if (t->dt.vkCmdExecuteCommands) t->dt.vkCmdExecuteCommands = cf_CmdExecuteCommands;
    if (t->dt.vkFreeCommandBuffers) t->dt.vkFreeCommandBuffers = cf_FreeCommandBuffers;
}

/* The device's command buffers are gone with it (their pools too: handles the driver may reuse). */
void vkb_cbfail_device_destroy(vkb_srv_table *t)
{
    if (!t || !__atomic_load_n(&nfailed, __ATOMIC_RELAXED)) return;
    pthread_mutex_lock(&failed_lock);
    for (uint32_t i = 0; i < nfailed;)
        if (failed_cbs[i].table == t->id) failed_cbs[i] = failed_cbs[--nfailed];
        else i++;
    pthread_mutex_unlock(&failed_lock);
}

static int is_stream_cmd(uint32_t id)
{
    const char *n = vkb_cmd_names[id];
    return !strncmp(n, "vkCmd", 5) || id == VKB_CMD_vkBeginCommandBuffer || id == VKB_CMD_vkbPushDescRaw;
}

static void test_delay(uint32_t cmd);

/* A draw needs a graphics pipeline, a dispatch a compute one, bound earlier in the same command
 * buffer (pipelines are never inherited; the bridge offers no shader objects). One the app records
 * without is invalid, and Mali's driver reads through the missing pipeline: a player log (Mali-G615 MC2
 * r44p1, No Man's Sky) - after the third contained compile crash the device's pipelines failed
 * (server_guard.c), the game skipped the binds and drew, and vkCmdDrawIndexed faulted at 0x7a0,
 * taking the one server and every program down. Such a draw or dispatch is left out (it could not
 * have drawn anything) and said; so is a vkCmdBindPipeline of VK_NULL_HANDLE, which RADV crashes on
 * (crash_contain_check), and the draws after it. Valid streams are replayed as before: one table
 * read per replayed command, and a thread-local read per draw. VKBRIDGE_UNBOUND_DRAWS=keep (host
 * tests, the A/B): every draw goes to the driver as before (the table emptied at the start). */
static uint8_t needs_pipeline[VKB_CMD_COUNT] = {
    [VKB_CMD_vkCmdDraw] = 1, [VKB_CMD_vkCmdDrawIndexed] = 1, [VKB_CMD_vkCmdDrawIndirect] = 1, [VKB_CMD_vkCmdDrawIndexedIndirect] = 1,
    [VKB_CMD_vkCmdDrawIndirectCount] = 1, [VKB_CMD_vkCmdDrawIndexedIndirectCount] = 1, [VKB_CMD_vkCmdDrawIndirectByteCountEXT] = 1,
    [VKB_CMD_vkCmdDrawMultiEXT] = 1, [VKB_CMD_vkCmdDrawMultiIndexedEXT] = 1,
    [VKB_CMD_vkCmdDispatch] = 2, [VKB_CMD_vkCmdDispatchBase] = 2, [VKB_CMD_vkCmdDispatchIndirect] = 2,
    /* the bound pipeline's last vertex stage declares Xfb (a Vulkan rule); Mali reads through a missing one
     * (a player log 0xe78, a player log 0xe60). Its vkCmdEndTransformFeedbackEXT is left out with it. */
    [VKB_CMD_vkCmdBeginTransformFeedbackEXT] = 1,
};
static uint64_t unbound_left_out;

static void unbound_say(const vkb_srv_call *c, VkCommandBuffer cb, uint32_t id, int compute)
{
    uint64_t k = __atomic_add_fetch(&unbound_left_out, 1, __ATOMIC_RELAXED);
    if (k > 4 && (k & (k - 1))) return;
    const vkb_srv_proc *p = c->table ? c->table->proc : NULL;
    VKB_WARN("%s with no %s pipeline bound in command buffer %p (%s, pid %d): left out, the driver would read through the "
             "missing pipeline (a pipeline the program asked for that failed?); %llu so far", vkb_cmd_names[id],
             compute ? "compute" : "graphics", (void *)cb, p ? p->comm : "?", p ? p->pid : 0, (unsigned long long)k);
}

/* Where the replay is, for the stall lines (conn->replay_*): two relaxed stores per command, no waits. */
static inline void replay_at(vkb_srv_conn *conn, uint32_t pos, uint32_t id)
{
    if (!conn) return;
    __atomic_store_n(&conn->replay_ring[(pos - 1) % VKB_REPLAY_RING], (uint16_t)id, __ATOMIC_RELAXED);
    __atomic_store_n(&conn->replay_pos, pos, __ATOMIC_RELAXED);
}

/* What a process's frames are made of, for the perf line (server_perf.c): render pass instances begun, buffer-to-image copies,
 * vkCreateBuffer and queue submits, counted as each request runs (the command stream's replay and the other requests). A GL game
 * through Zink that writes a texture its frame already drew with gets a copy and a render pass split for each write (Zink ends the
 * pass for it: zink_get_cmdbuf), and a staging buffer made for it (two vkCreateBuffer): Half-Life's dynamic lightmaps with the
 * flashlight on (a player log), invisible in every other counter. One relaxed add for the four,
 * nothing for the rest. */
static inline void vkb_srv_count_work(vkb_srv_proc *p, uint32_t id)
{
    if (!p) return;
    switch (id) {
    case VKB_CMD_vkCmdBeginRenderPass:
    case VKB_CMD_vkCmdBeginRenderPass2:
    case VKB_CMD_vkCmdBeginRendering: __atomic_add_fetch(&p->wk_rpass, 1, __ATOMIC_RELAXED); break;
    case VKB_CMD_vkCmdCopyBufferToImage:
    case VKB_CMD_vkCmdCopyBufferToImage2: __atomic_add_fetch(&p->wk_b2i, 1, __ATOMIC_RELAXED); break;
    case VKB_CMD_vkCreateBuffer: __atomic_add_fetch(&p->wk_bufs, 1, __ATOMIC_RELAXED); break;
    case VKB_CMD_vkQueueSubmit:
    case VKB_CMD_vkQueueSubmit2: __atomic_add_fetch(&p->wk_submits, 1, __ATOMIC_RELAXED); break;
    default: break;
    }
}

static inline void replay_end(vkb_srv_conn *conn)
{
    if (conn) __atomic_store_n(&conn->replay_pos, 0, __ATOMIC_RELAXED);
}

void vkb_sv_vkEndCommandBuffer(vkb_srv_call *c)
{
    VkCommandBuffer cb = (VkCommandBuffer)(uintptr_t)vkb_dec_u64(&c->d);
    size_t len = 0;
    const uint8_t *s = vkb_dec_blob(&c->d, &len);
    if (c->d.err) {
        vkb_srv_bad_message(c);
        return;
    }
    if (c->table && vkb_lost_is(c->table)) {
        /* A lost device records nothing more (server_lost.c): nothing of it runs again, and an image
         * whose bind fault was contained (server_guard.c) has no memory for a command to name. */
        static int told;
        if (__atomic_fetch_add(&told, 1, __ATOMIC_RELAXED) < 4)
            VKB_WARN("command buffer %p: device %u is lost; its %zu bytes of commands are not handed to the driver", (void *)cb,
                     c->table->id, len);
        failed_set(cb, 1);
        vkb_enc_u32(&c->r, (uint32_t)VK_ERROR_DEVICE_LOST);
        return;
    }
    VkResult begin_r = VK_SUCCESS;
    size_t pos = 0;
    vkb_enc scratch;
    vkb_enc_init(&scratch);
    uint32_t ncmds = 0;
    int xfb_left_out = 0; /* a vkCmdBeginTransformFeedbackEXT left out: its end is too */
    /* the loss record's summary of this command buffer (server_lostlog.c): counts, and the last pipelines bound */
    uint32_t ll_draws = 0, ll_disp = 0, ll_copies = 0, ll_np = 0;
    uint64_t ll_pl[VKB_LL_PIPES], ll_g = 0, ll_c = 0;
    if (vkb_emu_bc_batch_open) vkb_emu_bcn_batch_drop(); /* never left open by a stream; to be sure */
    vkb_srv_replay_cb = cb;
    vkb_srv_replay_n = 0;
    vkb_srv_replay_gfx = vkb_srv_replay_comp = 0; /* pipelines are bound anew in every command buffer */
    vkb_srv_replay_lw_set = 0;
    if (c->conn) {
        /* how many commands the stream holds (headers only), for "command 14 of 31" */
        uint32_t total = 0;
        for (size_t q = 0; s && q + 8 <= len; total++) {
            uint32_t qn;
            memcpy(&qn, s + q + 4, 4);
            q += 8;
            if (qn > len - q) {
                total++;
                break;
            }
            q += ((size_t)qn + 7) & ~(size_t)7;
        }
        __atomic_store_n(&c->conn->replay_total, total, __ATOMIC_RELAXED);
    }
    while (s && pos + 8 <= len) {
        uint32_t id, n;
        memcpy(&id, s + pos, 4);
        memcpy(&n, s + pos + 4, 4);
        pos += 8;
        if (id >= VKB_CMD_COUNT || !is_stream_cmd(id) || n > len - pos) {
            VKB_ERR("command stream: bad entry (id %u, %u bytes) after %u commands", id, n, ncmds);
            c->status = VKB_ST_BAD_MESSAGE;
            vkb_emu_bcn_batch_drop();
            vkb_srv_replay_cb = VK_NULL_HANDLE;
            replay_end(c->conn);
            vkb_enc_free(&scratch);
            return;
        }
        vkb_srv_call sub;
        memset(&sub, 0, sizeof(sub));
        vkb_dec_init(&sub.d, s + pos, n, c->d.arena, NULL, 0);
        sub.r = scratch;
        vkb_enc_reset(&sub.r);
        sub.dt = c->dt;
        sub.table = c->table;
        sub.conn = c->conn;
        sub.in_stream = 1;
        vkb_srv_current_cmd = vkb_cmd_names[id];
        vkb_srv_replay_ring[ncmds % VKB_REPLAY_RING] = vkb_cmd_names[id];
        vkb_srv_replay_n = ncmds + 1;
        replay_at(c->conn, ncmds + 1, id);
        vkb_srv_count_work(c->conn ? c->conn->proc : NULL, id);
        uint8_t need = needs_pipeline[id];
        if (need && !(need == 1 ? vkb_srv_replay_gfx : vkb_srv_replay_comp)) {
            unbound_say(c, cb, id, need == 2);
            if (id == VKB_CMD_vkCmdBeginTransformFeedbackEXT) xfb_left_out = 1;
            pos += (n + 7) & ~(size_t)7;
            ncmds++;
            continue;
        }
        if (id == VKB_CMD_vkCmdEndTransformFeedbackEXT && xfb_left_out) {
            xfb_left_out = 0; /* its begin was left out */
            pos += (n + 7) & ~(size_t)7;
            ncmds++;
            continue;
        }
        test_delay(id);
        ll_draws += need == 1 && id != VKB_CMD_vkCmdBeginTransformFeedbackEXT;
        ll_disp += need == 2;
        ll_copies += id == VKB_CMD_vkCmdCopyBufferToImage || id == VKB_CMD_vkCmdCopyBufferToImage2;
        /* BC uploads back to back share one barrier pair (server_emu_bcn.c): any other command first
         * gets the batch's copies */
        if (vkb_emu_bc_batch_open && id != VKB_CMD_vkCmdCopyBufferToImage && id != VKB_CMD_vkCmdCopyBufferToImage2)
            vkb_emu_bcn_batch_flush();
        vkb_srv_handlers[id](&sub);
        vkb_srv_current_cmd = vkb_cmd_names[VKB_CMD_vkEndCommandBuffer];
        if (id == VKB_CMD_vkCmdBindPipeline && (vkb_srv_replay_gfx != ll_g || vkb_srv_replay_comp != ll_c)) {
            uint64_t p = vkb_srv_replay_gfx != ll_g ? (ll_g = vkb_srv_replay_gfx) : (ll_c = vkb_srv_replay_comp);
            uint32_t k = 0;
            while (p && k < ll_np && ll_pl[k] != p) k++;
            if (!p) k = VKB_LL_PIPES + 1; /* a VK_NULL_HANDLE bind: not named */
            if (k == ll_np && ll_np < VKB_LL_PIPES) ll_np++;
            if (k == VKB_LL_PIPES) k = VKB_LL_PIPES - 1;
            if (p) {
                for (; k > 0; k--) ll_pl[k] = ll_pl[k - 1]; /* last bound first */
                ll_pl[0] = p;
            }
        }
        scratch = sub.r;
        if (sub.status != VKB_ST_OK) {
            VKB_ERR("command stream: %s failed (status %u)", vkb_cmd_names[id], sub.status);
            if (id == VKB_CMD_vkBeginCommandBuffer) {
                /* The begin never reached the driver (its encoding did not decode): recording into
                 * a command buffer that was not begun would hand the driver one in the wrong state. */
                VKB_ERR("command stream: command buffer %p not begun; its %zu bytes of commands are dropped", (void *)cb, len);
                failed_set(cb, 1);
                vkb_emu_bcn_batch_drop();
                vkb_srv_replay_cb = VK_NULL_HANDLE;
                replay_end(c->conn);
                vkb_enc_free(&scratch);
                vkb_enc_u32(&c->r, (uint32_t)VK_ERROR_OUT_OF_HOST_MEMORY);
                return;
            }
        }
        if (id == VKB_CMD_vkBeginCommandBuffer && scratch.len >= 4) memcpy(&begin_r, scratch.buf, 4);
        if (id == VKB_CMD_vkBeginCommandBuffer && begin_r == VK_SUCCESS && test_begin_fail()) {
            c->dt->vkEndCommandBuffer(cb); /* begun by the driver: the test's refusal leaves it ended */
            begin_r = VK_ERROR_OUT_OF_DEVICE_MEMORY;
            VKB_WARN("VKBRIDGE_TEST_BEGIN_FAIL: vkBeginCommandBuffer refused on purpose");
        }
        if (id == VKB_CMD_vkBeginCommandBuffer && begin_r != VK_SUCCESS) {
            /* The driver refused the begin: nothing more goes into this command buffer, no end,
             * and submits leave it out until it is recorded again. */
            VKB_ERR("command buffer %p: the driver would not begin it (%d); its %zu bytes of commands are dropped "
                    "and submits leave it out", (void *)cb, begin_r, len);
            failed_set(cb, 1);
            vkb_emu_bcn_batch_drop();
            vkb_srv_replay_cb = VK_NULL_HANDLE;
            replay_end(c->conn);
            vkb_enc_free(&scratch);
            vkb_enc_u32(&c->r, (uint32_t)begin_r);
            return;
        }
        pos += (n + 7) & ~(size_t)7;
        ncmds++;
    }
    vkb_enc_free(&scratch);
    if (vkb_emu_bc_batch_open) vkb_emu_bcn_batch_flush();
    vkb_srv_current_cmd = "vkEndCommandBuffer (the driver's, after the stream)";
    if (c->conn) {
        __atomic_store_n(&c->conn->replay_total, ncmds, __ATOMIC_RELAXED); /* a stream cut short counts what ran */
        __atomic_store_n(&c->conn->replay_pos, ncmds + 1, __ATOMIC_RELAXED);
    }
    test_delay(VKB_CMD_COUNT);
    VkResult r = c->dt->vkEndCommandBuffer(cb);
    vkb_srv_current_cmd = vkb_cmd_names[VKB_CMD_vkEndCommandBuffer];
    vkb_srv_replay_cb = VK_NULL_HANDLE;
    replay_end(c->conn);
    if (r == VK_SUCCESS && test_end_fail()) {
        r = VK_ERROR_OUT_OF_DEVICE_MEMORY;
        VKB_WARN("VKBRIDGE_TEST_END_FAIL: vkEndCommandBuffer failed on purpose");
    }
    if (begin_r != VK_SUCCESS) r = begin_r;
    if (r == VK_SUCCESS) vkb_ll_cb_recorded(cb, ncmds, len, ll_draws, ll_disp, ll_copies, ll_pl, ll_np);
    if (r != VK_SUCCESS)
        VKB_ERR("command buffer %p: the driver's vkEndCommandBuffer failed (%d); submits leave it out", (void *)cb, r);
    failed_set(cb, r != VK_SUCCESS); /* recorded this time, or not */
    if (vkb_verbose) VKB_DBG("command buffer %p: %u commands, %zu bytes -> %d", (void *)cb, ncmds, len, r);
    vkb_enc_u32(&c->r, (uint32_t)r);
}

/* ------------------------------------------------------------------ hello */

void vkb_sv_vkbHello(vkb_srv_call *c)
{
    uint64_t hash = vkb_dec_u64(&c->d);
    uint64_t token = vkb_dec_u64(&c->d);
    uint32_t pid = vkb_dec_u32(&c->d);
    const char *comm = vkb_dec_str(&c->d);
    if (c->d.err) {
        vkb_srv_bad_message(c);
        return;
    }
    vkb_enc_u64(&c->r, VKB_PROTOCOL_HASH);
    if (hash != VKB_PROTOCOL_HASH) {
        VKB_ERR("client %d (%s) speaks protocol %016llx, this server %016llx: refusing", pid,
                comm ? comm : "?", (unsigned long long)hash, (unsigned long long)VKB_PROTOCOL_HASH);
        vkb_enc_u32(&c->r, 0);
        return;
    }
    if (!c->conn->proc) {
        /* published for the other threads' scans (conn_proc): the process record is complete before it */
        __atomic_store_n(&c->conn->proc, proc_join(token, (int)pid), __ATOMIC_RELEASE);
        if (c->conn->proc->conns == 1) {
            VKB_INFO("process %u is %s", pid, comm ? comm : "?");
            if (comm) {
                /* "name@key": the key picks the persistent pipeline cache (client/conn.c pcache_key) */
                const char *at = strrchr(comm, '@');
                vkb_srv_proc *pr = c->conn->proc;
                snprintf(pr->comm, sizeof(pr->comm), "%.*s", at ? (int)(at - comm) : (int)strlen(comm), comm);
                if (at && at[1]) snprintf(pr->pkey, sizeof(pr->pkey), "%s", at + 1);
            }
            vkb_preset_load(c->conn->proc); /* the app id is known: its preset, before its first request */
            vkb_report_hello(c->conn->proc);
        }
    }
    vkb_enc_u32(&c->r, 1);
}

/* ------------------------------------------------------------------ statistics */

/* VKBRIDGE_STATS=<seconds> on the server: time spent per command, waiting for order, idle. */
static uint64_t st_ns[VKB_CMD_COUNT], st_n[VKB_CMD_COUNT], st_wait_ns, st_last;
static int st_period = -1;

void vkb_srv_stats_reload(void) { st_period = -1; }

static uint64_t mono_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

static void stats_add(uint32_t cmd, uint64_t ns, uint64_t wait_ns)
{
    if (st_period < 0) {
        /* <cache dir>/env works too: the app starts the server without the session's environment. */
        const char *v = vkb_srv_env("VKBRIDGE_STATS");
        st_period = v ? atoi(v) : 0;
    }
    if (!st_period) return;
    __atomic_add_fetch(&st_ns[cmd], ns, __ATOMIC_RELAXED);
    __atomic_add_fetch(&st_n[cmd], 1, __ATOMIC_RELAXED);
    __atomic_add_fetch(&st_wait_ns, wait_ns, __ATOMIC_RELAXED);
    uint64_t now = mono_ns(), last = __atomic_load_n(&st_last, __ATOMIC_RELAXED);
    if (!last) {
        __atomic_store_n(&st_last, now, __ATOMIC_RELAXED);
        return;
    }
    if (now - last < (uint64_t)st_period * 1000000000ull || !__atomic_compare_exchange_n(&st_last, &last, now, 0, __ATOMIC_RELAXED, __ATOMIC_RELAXED))
        return;
    uint64_t total = 0;
    for (uint32_t i = 0; i < VKB_CMD_COUNT; i++) total += st_ns[i];
    VKB_INFO("stats over %ds: %.1f ms in handlers, %.1f ms waiting for order", st_period, total / 1e6, st_wait_ns / 1e6);
    for (int k = 0; k < 8; k++) {
        uint64_t best = 0;
        uint32_t bi = 0;
        for (uint32_t i = 0; i < VKB_CMD_COUNT; i++)
            if (st_ns[i] > best) {
                best = st_ns[i];
                bi = i;
            }
        if (!best) break;
        VKB_INFO("  %-40s %8llu calls %9.2f ms (%.2f us each)", vkb_cmd_names[bi], (unsigned long long)st_n[bi], best / 1e6,
                 best / 1e3 / (double)st_n[bi]);
        st_ns[bi] = 0;
    }
    memset(st_ns, 0, sizeof(st_ns));
    memset(st_n, 0, sizeof(st_n));
    st_wait_ns = 0;
}

/* ------------------------------------------------------------------ connection loop */

/* Reads the next request. Buffered: a burst of small asynchronous requests costs one recvmsg, not
 * two reads each. Descriptors arrive with the first bytes of their message, so they queue up in
 * order and each header takes its nfds from the front. The payload points into the buffer and
 * stays valid until the next call. */
static int srv_recv(vkb_srv_conn *conn, vkb_msg_hdr *h, uint8_t **payload, int *fds, int *nfds)
{
    *nfds = 0;
    if (conn->rpos == conn->rlen && conn->rcap > (16u << 20)) {
        free(conn->rb);
        conn->rb = NULL;
        conn->rcap = conn->rpos = conn->rlen = 0;
    }
    for (;;) {
        size_t avail = conn->rlen - conn->rpos;
        size_t need = sizeof(*h);
        if (avail >= sizeof(*h)) {
            memcpy(h, conn->rb + conn->rpos, sizeof(*h));
            if (h->magic != VKB_MAGIC) {
                VKB_ERR("transport: bad message magic 0x%08x", h->magic);
                return -1;
            }
            if (h->size > (1u << 30) || h->nfds > VKB_MAX_FDS) {
                VKB_ERR("transport: bad message (%u bytes, %u descriptors)", h->size, h->nfds);
                return -1;
            }
            need += h->size;
            if (avail >= need) {
                if ((int)h->nfds > conn->fdn) {
                    VKB_ERR("transport: message arrived without its %u descriptors", h->nfds);
                    return -1;
                }
                *nfds = (int)h->nfds;
                memcpy(fds, conn->fdq, sizeof(int) * h->nfds);
                conn->fdn -= (int)h->nfds;
                memmove(conn->fdq, conn->fdq + h->nfds, sizeof(int) * conn->fdn);
                *payload = conn->rb + conn->rpos + sizeof(*h);
                conn->rpos += need;
                return 0;
            }
        }
        if (conn->rpos) {
            memmove(conn->rb, conn->rb + conn->rpos, avail);
            conn->rpos = 0;
            conn->rlen = avail;
        }
        if (need < (256u << 10)) need = 256u << 10;
        if (need > conn->rcap) {
            size_t nc = conn->rcap ? conn->rcap : (256u << 10);
            while (nc < need) nc *= 2;
            uint8_t *nb = realloc(conn->rb, nc);
            if (!nb) return -1;
            conn->rb = nb;
            conn->rcap = nc;
        }
        /* idle only with nothing of a message in hand (order_wait's gap check) */
        __atomic_store_n(&conn->phase, conn->rlen ? VKB_CONN_BUSY : VKB_CONN_IDLE, __ATOMIC_RELEASE);
        union {
            char buf[CMSG_SPACE(sizeof(int) * VKB_MAX_FDS)];
            struct cmsghdr align;
        } cm;
        struct iovec iov = {conn->rb + conn->rlen, conn->rcap - conn->rlen};
        struct msghdr msg;
        memset(&msg, 0, sizeof(msg));
        msg.msg_iov = &iov;
        msg.msg_iovlen = 1;
        msg.msg_control = cm.buf;
        msg.msg_controllen = sizeof(cm.buf);
        ssize_t r;
        do {
            r = recvmsg(conn->sock, &msg, MSG_CMSG_CLOEXEC);
        } while (r < 0 && errno == EINTR);
        if (r <= 0) return -1;
        __atomic_store_n(&conn->phase, VKB_CONN_BUSY, __ATOMIC_RELEASE);
        for (struct cmsghdr *cmh = CMSG_FIRSTHDR(&msg); cmh; cmh = CMSG_NXTHDR(&msg, cmh)) {
            if (cmh->cmsg_level != SOL_SOCKET || cmh->cmsg_type != SCM_RIGHTS) continue;
            int n = (int)((cmh->cmsg_len - CMSG_LEN(0)) / sizeof(int));
            for (int i = 0; i < n; i++) {
                int fd;
                memcpy(&fd, CMSG_DATA(cmh) + i * sizeof(int), sizeof(int));
                if (conn->fdn < (int)(sizeof(conn->fdq) / sizeof(conn->fdq[0]))) conn->fdq[conn->fdn++] = fd;
                else close(fd);
            }
        }
        if (msg.msg_flags & MSG_CTRUNC) VKB_WARN("transport: descriptors truncated");
        conn->rlen += (size_t)r;
    }
}

/* Runs one request whose payload is in c->d: dispatch table lookup, then the handler. */
/* VKBRIDGE_TEST_DELAY_CMD=<command> VKBRIDGE_TEST_DELAY_MS=<ms> (host tests): the first such request
 * of the server waits that long before it runs, as a call blocked in the driver would. A recorded
 * command of a replayed stream (vkCmdSetViewport) is held the same way just before it is replayed,
 * and "driver-end" holds the driver's own End after the stream: the stall lines' replay position. */
static int test_want = -2; /* the command id held next, VKB_CMD_COUNT for the driver's End, -1 none */
static uint32_t test_ms;
static int test_repeat;

static void test_delay(uint32_t cmd)
{
    if (__atomic_load_n(&test_want, __ATOMIC_RELAXED) == -1) return;
    if (__atomic_load_n(&test_want, __ATOMIC_ACQUIRE) == -2) {
        const char *n = getenv("VKBRIDGE_TEST_DELAY_CMD"), *v = getenv("VKBRIDGE_TEST_DELAY_MS");
        int w = -1;
        if (n && v && !strcmp(n, "driver-end")) w = (int)VKB_CMD_COUNT;
        for (uint32_t i = 0; n && v && i < VKB_CMD_COUNT; i++)
            if (vkb_cmd_names[i] && !strcmp(vkb_cmd_names[i], n)) w = (int)i;
        test_ms = v ? (uint32_t)atoi(v) : 0;
        /* VKBRIDGE_TEST_DELAY_REPEAT=1: every such request, not only the first (a server that is slow on every
         * frame: host/present_path_test.sh) */
        const char *rp = getenv("VKBRIDGE_TEST_DELAY_REPEAT");
        test_repeat = rp && !strcmp(rp, "1");
        __atomic_store_n(&test_want, w, __ATOMIC_RELEASE);
    }
    int want = __atomic_load_n(&test_want, __ATOMIC_ACQUIRE);
    if (want < 0 || cmd != (uint32_t)want) return;
    static int said;
    int repeat = test_repeat;
    int expected = (int)cmd;
    if (!repeat && !__atomic_compare_exchange_n(&test_want, &expected, -1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) return;
    if (repeat && __atomic_exchange_n(&said, 1, __ATOMIC_RELAXED)) {
        /* said once */
    } else if (cmd == VKB_CMD_COUNT) VKB_INFO("test: the driver's End held %u ms (VKBRIDGE_TEST_DELAY_CMD)%s", test_ms, repeat ? ", every time" : "");
    else VKB_INFO("test: %s held %u ms (VKBRIDGE_TEST_DELAY_CMD)%s", vkb_cmd_names[cmd], test_ms, repeat ? ", every time" : "");
    struct timespec ts = {test_ms / 1000, (long)(test_ms % 1000) * 1000000L};
    while (nanosleep(&ts, &ts) < 0 && errno == EINTR) {}
}

static void run_request(vkb_srv_conn *conn, vkb_srv_call *c, uint32_t cmd, uint32_t table, uint64_t wait_ns)
{
    vkb_enc_reset(&c->r);
    c->conn = conn;
    c->status = VKB_ST_OK;
    c->nclose = 0;
    c->in_stream = 0;
    c->table = NULL;
    c->dt = &vkb_global_dt;
    if (cmd >= VKB_CMD_COUNT) {
        VKB_ERR("unknown command id %u", cmd);
        c->status = VKB_ST_BAD_MESSAGE;
        return;
    }
    if (!conn->proc && cmd != VKB_CMD_vkbHello) {
        VKB_ERR("%s before hello", vkb_cmd_names[cmd]);
        c->status = VKB_ST_BAD_MESSAGE;
        return;
    }
    if (table) {
        c->table = vkb_table_get(table);
        if (!c->table || c->table->proc != conn->proc) {
            VKB_ERR("%s: unknown dispatch table %u", vkb_cmd_names[cmd], table);
            c->status = VKB_ST_BAD_TABLE;
            return;
        }
        c->dt = &c->table->dt;
        if (vkb_lost_refuse(c->table)) {
            /* its driver thread was stopped after a loss (server_lost.c): nothing reaches the driver */
            static int told;
            if (__atomic_fetch_add(&told, 1, __ATOMIC_RELAXED) < 8)
                VKB_WARN("%s on device %u refused: the device was stopped after its loss", vkb_cmd_names[cmd], table);
            c->status = VKB_ST_BAD_TABLE;
            return;
        }
    }
    uint64_t t1 = st_period ? mono_ns() : 0;
    vkb_srv_set_current_table(c->table);
    if (vkb_verbose) VKB_DBG("-> %s", vkb_cmd_names[cmd]);
    vkb_srv_current_cmd = vkb_cmd_names[cmd];
    vkb_srv_crash_detail[0] = 0;
    vkb_srv_args_now.kind = VKB_ARGS_NONE;
    __atomic_store_n(&conn->running_ns, mono_now_ns(), __ATOMIC_RELAXED);
    __atomic_store_n(&conn->running, cmd + 1, __ATOMIC_RELEASE);
    test_delay(cmd);
    vkb_srv_count_work(conn->proc, cmd);
    uint8_t hk = vkb_hk_cmd[cmd]; /* server_heapkind.c: a create/destroy is counted, a rare kind's growth measured */
    long hk0 = hk ? vkb_hk_begin(hk) : 0;
    vkb_srv_handlers[cmd](c);
    if (hk) vkb_hk_end(hk, conn->proc, hk0);
    __atomic_store_n(&conn->running, 0, __ATOMIC_RELEASE);
    vkb_srv_current_cmd = NULL;
    vkb_srv_set_current_table(NULL);
    if (st_period) stats_add(cmd, mono_ns() - t1, wait_ns);
}

/* An asynchronous request's outcome: nobody waits for it, so a failure can only be logged. */
static void async_report(const vkb_srv_call *c, uint32_t cmd)
{
    if (c->status != VKB_ST_OK) {
        /* a stopped lost device's refusals (run_request) are counted with its lost answers (server_lost.c) */
        if (c->status == VKB_ST_BAD_TABLE && cmd < VKB_CMD_COUNT && c->table && c->conn && c->table->proc == c->conn->proc &&
            vkb_lost_async(c->table, vkb_cmd_names[cmd]))
            return;
        VKB_ERR("asynchronous %s failed (status %u)", cmd < VKB_CMD_COUNT ? vkb_cmd_names[cmd] : "?", c->status);
    } else if (cmd < VKB_CMD_COUNT && vkb_cmd_result[cmd] && c->r.len >= sizeof(int32_t)) {
        /* The client already told the app VK_SUCCESS. */
        int32_t vr;
        memcpy(&vr, c->r.buf, sizeof(vr));
        /* only VK_SUCCESS or an error is legal for these; a positive code is the driver's bug. A lost device's
         * lost answers are counted, not one line each (a player log: 42867 lines). */
        if (vr != VK_SUCCESS && !(vr == VK_ERROR_DEVICE_LOST && vkb_lost_async(c->table, vkb_cmd_names[cmd])))
            VKB_ERR("asynchronous %s returned %d", vkb_cmd_names[cmd], vr);
    }
}

/*
 * vkbBatch: the client's queue of asynchronous requests as one message (client/conn.c) - per
 * request a u32 (command | table << 16), a u32 size and the payload padded to 8 bytes; no
 * descriptors. One sequence number for all of them, run here in order. DXVK sends ~100k small
 * requests a second (a set allocation and an update per draw; Subnautica, 2026-10-12), and each
 * one alone costs a header, an ordering wait and wake-up, and a pass through srv_recv.
 */
static void run_batch(vkb_srv_conn *conn, vkb_srv_call *c, const uint8_t *p, size_t len, uint64_t wait_ns)
{
    size_t pos = 0;
    while (pos < len) {
        uint32_t ct, n;
        if (len - pos < 8) goto bad;
        memcpy(&ct, p + pos, 4);
        memcpy(&n, p + pos + 4, 4);
        pos += 8;
        if (n > len - pos) goto bad;
        uint32_t cmd = ct & 0xffff;
        if (cmd == VKB_CMD_vkbHello || cmd == VKB_CMD_vkbBatch) goto bad;
        vkb_dec_init(&c->d, p + pos, n, &conn->arena, NULL, 0);
        run_request(conn, c, cmd, ct >> 16, wait_ns);
        wait_ns = 0;
        vkb_dec_close_untaken(&c->d);
        async_report(c, cmd);
        for (int i = 0; i < c->nclose; i++) close(c->close_after[i]);
        vkb_arena_reset(&conn->arena);
        pos += ((size_t)n + 7) & ~(size_t)7;
    }
    return;
bad:
    VKB_ERR("transport: bad batch entry at %zu of %zu bytes; the rest of the batch dropped", pos, len);
}

/* Only ever handled by conn_main: a batch inside a batch or with a reply is malformed. */
void vkb_sv_vkbBatch(vkb_srv_call *c)
{
    vkb_srv_bad_message(c);
}

/* A connection thread's loop state, kept outside the loop's frame: after a fault the request guard
 * contained (vkb_guard_serve) the recovery reads what was running and the loop goes on from here. */
typedef struct conn_state {
    vkb_srv_conn *conn;
    vkb_srv_call c;
    int fds[VKB_MAX_FDS];
    vkb_msg_hdr h;     /* the request running (busy) */
    volatile int busy; /* 0 between requests; 1 a request; 2 a batch of asynchronous ones */
    int ended;         /* the connection is gone: the loop returned for good */
} conn_state;

/* VKBRIDGE_TEST_PRESENT_QUEUE_MS=<ms> (host tests, the server's environment): the swapchain's fence waits held that
 * long in their queue phase, for the present wait split's PRESENT verdict (host/perfdiag_test.sh). */
static int test_present_queue_ms(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("VKBRIDGE_TEST_PRESENT_QUEUE_MS");
        v = e && atoi(e) > 0 && atoi(e) < 1000 ? atoi(e) : 0;
    }
    return v;
}

/* VKBRIDGE_TEST_PRESENT_DRIVER_MS=<ms>: the same in the handler phase (the driver's wait, driver_ms): with the GPU's busy
 * file unreadable, the GPU-or-latency verdict (host/perfdiag_test.sh step 12). */
static int test_present_driver_ms(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("VKBRIDGE_TEST_PRESENT_DRIVER_MS");
        v = e && atoi(e) > 0 && atoi(e) < 1000 ? atoi(e) : 0;
    }
    return v;
}

static void conn_loop(void *arg)
{
    conn_state *st = arg;
    vkb_srv_conn *conn = st->conn;
    for (;;) {
        int nfds = 0;
        uint8_t *payload;
        st->busy = 0;
        if (srv_recv(conn, &st->h, &payload, st->fds, &nfds) < 0) break;
        vkb_msg_hdr h = st->h;
        tls_proc = conn->proc; /* set by its hello */
        uint64_t wait_ns = 0;
        /* an image or buffer create (VKBRIDGE_FAST_CREATE): timed in both arms; with VKB_F_FAST_CREATE from a process told the
         * switch is on, its order wait is left to its handler (vkb_srv_fast_create_pre) */
        int fc_cmd = h.cmd == VKB_CMD_vkCreateImage || h.cmd == VKB_CMD_vkCreateBuffer;
        int fc_take = fc_cmd && (h.flags & VKB_F_FAST_CREATE) && h.barrier && conn->proc &&
                      __atomic_load_n(&conn->proc->fast_create, __ATOMIC_ACQUIRE) == 2;
        fc_tail = h.cmd == VKB_CMD_vkCreateImage && (h.flags & VKB_F_CREATE_REQS);
        fc_owed = 0, fc_ahead = 0, fc_wait_ns = 0;
        uint64_t fc_t0 = fc_cmd ? mono_ns() : 0, fc_t1 = 0;
        /* the swapchain's own wait for a frame (VKB_F_PRESENT_WAIT): its queue wait and its handler timed for the
         * present wait split (server_perf.c); three clock reads, on the bridge's present thread's connection only */
        int pw = (h.flags & VKB_F_PRESENT_WAIT) && conn->proc && h.cmd < VKB_CMD_COUNT;
        uint64_t pw_t0 = pw ? mono_ns() : 0, pw_t1 = 0;
        if (conn->proc && h.cmd < VKB_CMD_COUNT && h.cmd != VKB_CMD_vkbHello) {
            uint64_t t0 = st_period ? mono_ns() : 0;
            int oms = vkb_syncfd_order_ms(h.table, h.cmd); /* server_syncfd.c: a sync-fd export's deadline */
            __atomic_store_n(&conn->phase, VKB_CONN_ORDER, __ATOMIC_RELEASE);
            if (fc_take) {
                /* owed, for its handler to take or leave before the driver's create */
                order_owed.p = conn->proc;
                order_owed.barrier = h.barrier;
                order_owed.cmd = h.cmd;
                fc_owed = 1;
            } else if (!order_wait(conn->proc, h.barrier, h.cmd, oms)) {
                order_owed.p = conn->proc;
                order_owed.barrier = h.barrier;
                order_owed.cmd = h.cmd;
            }
            __atomic_store_n(&conn->phase, VKB_CONN_BUSY, __ATOMIC_RELEASE);
            if (st_period) wait_ns = mono_ns() - t0;
        }
        if (h.cmd == VKB_CMD_vkbBatch && (h.flags & VKB_F_NOREPLY) && !nfds && conn->proc) {
            st->busy = 2;
            run_batch(conn, &st->c, payload, h.size, wait_ns);
            order_done(conn->proc, h.seq);
            continue;
        }
        st->busy = 1;
        if (pw) {
            int qms = test_present_queue_ms();
            if (qms) usleep((useconds_t)qms * 1000);
            pw_t1 = mono_ns();
            int dms = test_present_driver_ms();
            if (dms) usleep((useconds_t)dms * 1000);
        }
        vkb_dec_init(&st->c.d, payload, h.size, &conn->arena, st->fds, nfds);
        if (fc_cmd) fc_t1 = mono_ns();
        run_request(conn, &st->c, h.cmd, h.table, wait_ns);
        if (fc_cmd) {
            fc_owed = 0, fc_tail = 0;
            uint64_t t2 = mono_ns();
            fc_note(h.cmd, fc_t1 - fc_t0 + fc_wait_ns, t2 - fc_t1 - fc_wait_ns, conn->proc && __atomic_load_n(&conn->proc->fast_create, __ATOMIC_RELAXED) == 2);
        }
        if (pw) {
            uint64_t pw_t2 = mono_ns();
            __atomic_add_fetch(&conn->proc->pw_order_ns, pw_t1 - pw_t0, __ATOMIC_RELAXED);
            __atomic_add_fetch(&conn->proc->pw_srv_ns, pw_t2 - pw_t1, __ATOMIC_RELAXED);
            __atomic_add_fetch(&conn->proc->pw_n, 1, __ATOMIC_RELAXED);
        }
        vkb_srv_order_finish(); /* not taken by the handler (an error before the driver's call): owed still */
        vkb_dec_close_untaken(&st->c.d);
        order_done(conn->proc, h.seq);
        if (!(h.flags & VKB_F_NOREPLY)) {
            vkb_msg_hdr rh = {VKB_MAGIC, st->c.status == VKB_ST_OK ? (uint32_t)st->c.r.len : 0, st->c.status, 0,
                              st->c.status == VKB_ST_OK ? (uint32_t)st->c.r.nfds : 0, 0, 0, 0};
            if (st->c.r.oom) {
                rh.cmd = VKB_ST_BAD_MESSAGE;
                rh.size = 0;
                rh.nfds = 0;
            }
            if (vkb_send_msg(conn->sock, &rh, st->c.r.buf, st->c.r.fds, (int)rh.nfds) < 0) {
                for (int i = 0; i < st->c.nclose; i++) close(st->c.close_after[i]);
                break;
            }
        } else {
            async_report(&st->c, h.cmd);
        }
        for (int i = 0; i < st->c.nclose; i++) close(st->c.close_after[i]);
        vkb_arena_reset(&conn->arena);
    }
    st->busy = 0;
    st->ended = 1;
}

/*
 * After the request guard (server_guard.c vkb_guard_serve) caught a driver fault in one of this
 * connection's requests: said and the device stopped (vkb_guard_request_contained), then the thread's
 * own state put back - the replay's, the request's running mark, its order (the program's other
 * connections wait on its sequence number), and its answer: VKB_ST_BAD_TABLE, the refusal of a
 * stopped device's calls, which the client answers with VK_ERROR_DEVICE_LOST (an asynchronous request
 * has no answer; a batch's later requests are dropped). Returns 0 when the connection cannot go on.
 */
static int conn_recover(conn_state *st, const vkb_guard_caught *f)
{
    vkb_srv_conn *conn = st->conn;
    vkb_srv_table *t = vkb_srv_current_table();
    const char *call = vkb_srv_current_cmd;
    char where[160];
    where[0] = 0;
    if (vkb_srv_replay_cb) {
        uint32_t pos = __atomic_load_n(&conn->replay_pos, __ATOMIC_RELAXED), total = __atomic_load_n(&conn->replay_total, __ATOMIC_RELAXED);
        if (pos && pos <= total)
            snprintf(where, sizeof(where), "command %u of %u of command buffer %p's replay", pos, total, (void *)vkb_srv_replay_cb);
        else
            snprintf(where, sizeof(where), "after the %u command(s) of command buffer %p's replay", total, (void *)vkb_srv_replay_cb);
    } else if (st->busy == 2) {
        snprintf(where, sizeof(where), "a request of an asynchronous batch; the rest of the batch is dropped");
    }
    if (!call) call = st->h.cmd < VKB_CMD_COUNT ? vkb_cmd_names[st->h.cmd] : "?";
    vkb_guard_request_contained(t, call, where[0] ? where : NULL, f);
    /* the thread's state as between two requests */
    if (vkb_emu_bc_batch_open) vkb_emu_bcn_batch_drop();
    vkb_srv_replay_cb = VK_NULL_HANDLE;
    vkb_srv_replay_n = 0;
    replay_end(conn);
    __atomic_store_n(&conn->running, 0, __ATOMIC_RELEASE);
    vkb_srv_current_cmd = NULL;
    vkb_srv_set_current_table(NULL);
    vkb_srv_order_done(); /* nothing more is waited for on its behalf */
    int go_on = 1;
    if (st->busy) {
        vkb_dec_close_untaken(&st->c.d);
        order_done(conn->proc, st->h.seq);
        if (st->busy == 1 && !(st->h.flags & VKB_F_NOREPLY)) {
            vkb_msg_hdr rh = {VKB_MAGIC, 0, t ? VKB_ST_BAD_TABLE : VKB_ST_BAD_MESSAGE, 0, 0, 0, 0, 0};
            if (vkb_send_msg(conn->sock, &rh, NULL, NULL, 0) < 0) go_on = 0;
        }
        for (int i = 0; i < st->c.nclose && i < (int)(sizeof(st->c.close_after) / sizeof(st->c.close_after[0])); i++)
            close(st->c.close_after[i]);
        st->c.nclose = 0;
    }
    vkb_enc_reset(&st->c.r);
    vkb_arena_reset(&conn->arena);
    st->busy = 0;
    return go_on;
}

static void *conn_main(void *arg)
{
    vkb_srv_conn *conn = arg;
    __atomic_store_n(&conn->tid, (int)syscall(SYS_gettid), __ATOMIC_RELAXED);
    vkb_cores_conn_thread(); /* the fast cores: a game waits on this thread (server_cores.c) */
    conns_track(conn, 1);
    tls_conn = conn;
    conn_state *st = calloc(1, sizeof(*st));
    if (st) {
        st->conn = conn;
        vkb_enc_init(&st->c.r);
        vkb_guard_caught f;
        while (!st->ended && vkb_guard_serve(conn_loop, st, &f))
            if (!conn_recover(st, &f)) break;
    }
    conns_track(conn, 0);
    close(conn->sock);
    if (st) {
        vkb_enc_free(&st->c.r);
        free(st);
    }
    free(conn->rb);
    for (int i = 0; i < conn->fdn; i++) close(conn->fdq[i]);
    vkb_arena_free(&conn->arena);
    if (conn->proc) proc_leave(conn->proc);
    free(conn);
    return NULL;
}

void vkb_srv_serve(int lfd)
{
    stats_add(0, 0, 0);
    const char *ub = vkb_srv_env_global("VKBRIDGE_UNBOUND_DRAWS");
    if (ub && !strcmp(ub, "keep")) {
        memset(needs_pipeline, 0, sizeof(needs_pipeline));
        VKB_WARN("VKBRIDGE_UNBOUND_DRAWS=keep: draws and dispatches with no pipeline bound reach the driver");
    }
    for (;;) {
        int s = accept4(lfd, NULL, NULL, SOCK_CLOEXEC);
        if (s < 0) {
            if (errno == EINTR || errno == ECONNABORTED) continue;
            VKB_ERR("accept: %s", strerror(errno));
            continue;
        }
        vkb_srv_conn *conn = calloc(1, sizeof(*conn));
        conn->sock = s;
        pthread_attr_t attr;
        pthread_attr_init(&attr);
        pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
        /* Driver calls (pipeline compiles) can use a lot of stack. */
        pthread_attr_setstacksize(&attr, 4u << 20);
        if (pthread_create(&conn->thread, &attr, conn_main, conn) != 0) {
            VKB_ERR("cannot start a connection thread");
            close(s);
            free(conn);
        }
        pthread_attr_destroy(&attr);
    }
}
