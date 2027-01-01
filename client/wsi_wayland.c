/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 ASEbrahim and MaliBridge contributors
 *
 * Wayland presentation.
 *
 *  - dma-buf: swapchain images are linear exportable images; each becomes a wl_buffer through
 *    zwp_linux_dmabuf_v1 once, and a present is attach + commit (no copy). This is the path for
 *    gamescope (and its WSI layer, which turns X11 games' swapchains into Wayland ones).
 *    On DroidDeck's compositor with zero-copy on (banner_ahb_v1, mode 1) the images are gralloc
 *    AHardwareBuffers allocated by the server; each also goes to the compositor once
 *    (banner_ahb_v1.attach), which then shows the frame on its own display layer instead of
 *    copying it. The dma-buf wl_buffer stays the same, so every other path still works.
 *    Under a nested gamescope (its Wayland display has no banner_ahb_v1) the same gralloc images are
 *    offered to DroidDeck's compositor itself, on a connection of the process's own to the socket the
 *    session names (VKBRIDGE_HOST_WAYLAND, banner_ahb_v1 version 3 offer/withdraw): gamescope passes a
 *    game's frames on as the same dma-bufs, and the compositor pairs each with its offered buffer.
 *  - wl_shm: for compositors without dma-buf (KWin compositing in software on the desktop): the
 *    frame is read back and copied into a shared-memory buffer.
 *
 * libwayland-client is opened at run time, so the driver loads in programs that never touch
 * Wayland. Our objects live on a private event queue, like Mesa's WSI.
 *
 * Images given back (VKBRIDGE_PRESENT_RELEASE_THREAD; on unless 0, in the guest's environment or from
 * the server: a game's preset, <cache dir>/env). The presenting thread waits for each frame's GPU work
 * before it shows it, and took the compositor's events only between frames. A wl_buffer.release that
 * came while it waited for frame N therefore made the image the game's again only once frame N was
 * rendered: a game waiting in vkAcquireNextImageKHR (3 images under gamescope's FIFO: one on screen,
 * one queued in gamescope, one just presented) waited for its newest frame's GPU work, so the CPU and
 * the GPU took turns instead of overlapping (a player log, StS2 on the G925: vkb-present waited 10.7 ms a
 * frame, the GPU at 338-494 MHz; host: 4 ms of CPU, 1 of it after the acquire, and 8 ms of GPU made
 * 109 fps at 120 Hz). The dma-buf wl_buffers now live on a second queue, which a small thread of the
 * swapchain's reads and dispatches (libwayland's prepare_read/read_events, made for several readers):
 * an image comes back the moment the compositor releases it. The presenting thread shows the same
 * frames in the same order at the same time as before; nothing waits more, and the thread sleeps in
 * poll() between events.
 */
#define _GNU_SOURCE
#include "wsi.h"
#include "gen/vkb_client_gen.h"

#include <dlfcn.h>
#include <errno.h>
#include <poll.h>
#include <stdio.h>
#include <string.h>
#include <sys/eventfd.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

/* ------------------------------------------------------------------ libwayland-client */

struct wl_proxy;
struct wl_event_queue;
struct wl_message {
    const char *name;
    const char *signature;
    const struct wl_interface **types;
};
struct wl_interface {
    const char *name;
    int version;
    int method_count;
    const struct wl_message *methods;
    int event_count;
    const struct wl_message *events;
};

static struct {
    void *lib;
    struct wl_proxy *(*proxy_marshal_constructor)(struct wl_proxy *, uint32_t, const struct wl_interface *, ...);
    struct wl_proxy *(*proxy_marshal_constructor_versioned)(struct wl_proxy *, uint32_t, const struct wl_interface *, uint32_t, ...);
    void (*proxy_marshal)(struct wl_proxy *, uint32_t, ...);
    int (*proxy_add_listener)(struct wl_proxy *, void (**)(void), void *);
    void (*proxy_destroy)(struct wl_proxy *);
    void *(*proxy_create_wrapper)(void *);
    void (*proxy_wrapper_destroy)(void *);
    void (*proxy_set_queue)(struct wl_proxy *, struct wl_event_queue *);
    uint32_t (*proxy_get_version)(struct wl_proxy *);
    struct wl_event_queue *(*display_create_queue)(struct wl_display *);
    void (*event_queue_destroy)(struct wl_event_queue *);
    int (*display_roundtrip_queue)(struct wl_display *, struct wl_event_queue *);
    int (*display_dispatch_queue_pending)(struct wl_display *, struct wl_event_queue *);
    int (*display_prepare_read_queue)(struct wl_display *, struct wl_event_queue *);
    int (*display_read_events)(struct wl_display *);
    void (*display_cancel_read)(struct wl_display *);
    int (*display_flush)(struct wl_display *);
    int (*display_get_fd)(struct wl_display *);
    int (*display_get_error)(struct wl_display *);
    /* Optional (the nested-gamescope offers only). */
    struct wl_display *(*display_connect)(const char *);
    void (*display_disconnect)(struct wl_display *);
    int (*display_roundtrip)(struct wl_display *);
    const struct wl_interface *registry_iface, *callback_iface, *buffer_iface, *shm_iface, *shm_pool_iface;
} wl;

int vkb_wl_load(void)
{
    static int state;
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_lock(&lock);
    if (!state) {
        wl.lib = dlopen("libwayland-client.so.0", RTLD_NOW | RTLD_LOCAL);
        state = -1;
        if (wl.lib) {
#define L(f, n) (*(void **)&wl.f = dlsym(wl.lib, n))
            int ok = 1;
            ok &= !!L(proxy_marshal_constructor, "wl_proxy_marshal_constructor");
            ok &= !!L(proxy_marshal_constructor_versioned, "wl_proxy_marshal_constructor_versioned");
            ok &= !!L(proxy_marshal, "wl_proxy_marshal");
            ok &= !!L(proxy_add_listener, "wl_proxy_add_listener");
            ok &= !!L(proxy_destroy, "wl_proxy_destroy");
            ok &= !!L(proxy_create_wrapper, "wl_proxy_create_wrapper");
            ok &= !!L(proxy_wrapper_destroy, "wl_proxy_wrapper_destroy");
            ok &= !!L(proxy_set_queue, "wl_proxy_set_queue");
            ok &= !!L(proxy_get_version, "wl_proxy_get_version");
            ok &= !!L(display_create_queue, "wl_display_create_queue");
            ok &= !!L(event_queue_destroy, "wl_event_queue_destroy");
            ok &= !!L(display_roundtrip_queue, "wl_display_roundtrip_queue");
            ok &= !!L(display_dispatch_queue_pending, "wl_display_dispatch_queue_pending");
            ok &= !!L(display_prepare_read_queue, "wl_display_prepare_read_queue");
            ok &= !!L(display_read_events, "wl_display_read_events");
            ok &= !!L(display_cancel_read, "wl_display_cancel_read");
            ok &= !!L(display_flush, "wl_display_flush");
            ok &= !!L(display_get_fd, "wl_display_get_fd");
            ok &= !!L(display_get_error, "wl_display_get_error");
            ok &= !!L(registry_iface, "wl_registry_interface");
            ok &= !!L(callback_iface, "wl_callback_interface");
            ok &= !!L(buffer_iface, "wl_buffer_interface");
            ok &= !!L(shm_iface, "wl_shm_interface");
            ok &= !!L(shm_pool_iface, "wl_shm_pool_interface");
            L(display_connect, "wl_display_connect");
            L(display_disconnect, "wl_display_disconnect");
            L(display_roundtrip, "wl_display_roundtrip");
#undef L
            if (ok) state = 1;
            else VKB_ERR("libwayland-client lacks functions this driver needs");
        } else {
            VKB_WARN("no libwayland-client: %s", dlerror());
        }
    }
    pthread_mutex_unlock(&lock);
    return state > 0;
}

/* zwp_linux_dmabuf_v1 / zwp_linux_buffer_params_v1, as wayland-scanner would emit them. */
static const struct wl_interface params_iface;
static const struct wl_interface *dmabuf_types[8];
static const struct wl_message dmabuf_requests[] = {
    {"destroy", "", dmabuf_types + 0},
    {"create_params", "n", dmabuf_types + 6},
};
static const struct wl_message dmabuf_events[] = {
    {"format", "u", dmabuf_types + 0},
    {"modifier", "3uuu", dmabuf_types + 0},
};
static const struct wl_interface dmabuf_iface = {"zwp_linux_dmabuf_v1", 3, 2, dmabuf_requests, 2, dmabuf_events};
static const struct wl_message params_requests[] = {
    {"destroy", "", dmabuf_types + 0},
    {"add", "huuuuu", dmabuf_types + 0},
    {"create", "iiuu", dmabuf_types + 0},
    {"create_immed", "2niiuu", dmabuf_types + 7},
};
static const struct wl_message params_events[] = {
    {"created", "n", dmabuf_types + 7},
    {"failed", "", dmabuf_types + 0},
};
static const struct wl_interface params_iface = {"zwp_linux_buffer_params_v1", 3, 4, params_requests, 2, params_events};

/* banner_ahb_v1 (DroidDeck's compositor, waylandcomp/protocols/banner-ahb-v1.xml), version 3. */
static const struct wl_interface *ahb_types[9];
static const struct wl_message ahb_requests[] = {
    {"destroy", "", ahb_types + 0},
    {"attach", "ohuuuuuu", ahb_types + 1},
    {"offer", "3huuuu", ahb_types + 2},
    {"withdraw", "3u", ahb_types + 2},
};
static const struct wl_message ahb_events[] = {
    {"mode", "2u", ahb_types + 0},
};
static const struct wl_interface ahb_iface = {"banner_ahb_v1", 3, 4, ahb_requests, 1, ahb_events};

/* wp_presentation / wp_presentation_feedback (presentation-time, stable), version 1: when each
 * frame reached the screen, for the latency log (VKBRIDGE_LATLOG, latency.c). */
static const struct wl_interface fb_iface;
static const struct wl_interface *pres_types[2] = {NULL, &fb_iface};
static const struct wl_message pres_requests[] = {
    {"destroy", "", pres_types + 0},
    {"feedback", "on", pres_types + 0},
};
static const struct wl_message pres_events[] = {
    {"clock_id", "u", pres_types + 0},
};
static const struct wl_interface pres_iface = {"wp_presentation", 1, 2, pres_requests, 1, pres_events};
static const struct wl_message fb_events[] = {
    {"sync_output", "o", pres_types + 0},
    {"presented", "uuuuuuu", pres_types + 0},
    {"discarded", "", pres_types + 0},
};
static const struct wl_interface fb_iface = {"wp_presentation_feedback", 1, 0, NULL, 3, fb_events};
#define WP_PRESENTATION_FEEDBACK 1

static void init_types(void)
{
    /* types[0..5] stay NULL (no object arguments); [6] = params, [7] = wl_buffer */
    dmabuf_types[6] = &params_iface;
    dmabuf_types[7] = wl.buffer_iface;
    ahb_types[1] = wl.buffer_iface; /* attach's buffer; the rest stay NULL */
}

/* ------------------------------------------------------------------ per-swapchain state */

#define WL_DISPLAY_GET_REGISTRY 1
#define WL_REGISTRY_BIND 0
#define WL_SURFACE_ATTACH 1
#define WL_SURFACE_DAMAGE 2
#define WL_SURFACE_FRAME 3
#define WL_SURFACE_COMMIT 6
#define WL_SURFACE_DAMAGE_BUFFER 9
#define WL_BUFFER_DESTROY 0
#define WL_SHM_CREATE_POOL 0
#define WL_SHM_POOL_CREATE_BUFFER 0
#define WL_SHM_POOL_DESTROY 1
#define DMABUF_DESTROY 0
#define DMABUF_CREATE_PARAMS 1
#define PARAMS_DESTROY 0
#define PARAMS_ADD 1
#define PARAMS_CREATE_IMMED 3
#define AHB_DESTROY 0
#define AHB_ATTACH 1
#define AHB_OFFER 2
#define AHB_WITHDRAW 3
#define WL_SHM_FORMAT_ARGB8888 0u
#define WL_SHM_FORMAT_XRGB8888 1u
#define FOURCC(a, b, c, d) ((uint32_t)(a) | ((uint32_t)(b) << 8) | ((uint32_t)(c) << 16) | ((uint32_t)(d) << 24))
#define DRM_XRGB8888 FOURCC('X', 'R', '2', '4')
#define DRM_ARGB8888 FOURCC('A', 'R', '2', '4')
#define DRM_XBGR8888 FOURCC('X', 'B', '2', '4')
#define DRM_ABGR8888 FOURCC('A', 'B', '2', '4')
#define MAX_FMTS 64

typedef struct shm_buf {
    struct wl_proxy *buffer;
    uint8_t *ptr;
    int busy;
} shm_buf;

typedef struct wl_state {
    struct wl_display *display;
    struct wl_event_queue *queue;
    void *display_wrapper;
    void *surface_wrapper;
    struct wl_proxy *registry;
    struct wl_proxy *shm;
    struct wl_proxy *dmabuf;
    uint32_t dmabuf_version;
    struct wl_proxy *ahb;          /* banner_ahb_v1 */
    uint32_t ahb_version;
    int nested;                    /* no banner_ahb_v1 here: the gralloc images are offered to the host */
    uint32_t *offers;              /* nested: the host's names for this swapchain's offered images */
    uint32_t noffers;
    int ahb_mode;                  /* the compositor's last mode event (-1 = none yet) */
    int connected;                 /* globals bound and their initial events in */
    int built;                     /* the swapchain is up: a mode change retires it */
    uint32_t shm_formats[MAX_FMTS];
    int nshm;
    struct { uint32_t format; uint64_t modifier; } dmabuf_mods[256];
    int nmods;
    uint32_t dmabuf_formats[MAX_FMTS];
    int nformats;
    struct wl_proxy **buffers;     /* dma-buf wl_buffers, one per image */
    shm_buf *shm_bufs;
    int nshm_bufs;
    struct wl_proxy *shm_pool;
    uint8_t *shm_map;
    size_t shm_size;
    uint32_t shm_stride, shm_format;
    int swizzle;                   /* RGBA frame into an ARGB/XRGB shm buffer */
    struct wl_proxy *frame;        /* pending frame callback */
    vkb_swapchain *sc;
    /* Presenting thread (dma-buf): once it runs, it alone dispatches this queue. */
    pthread_t thread;
    int thread_on, quit, dead;
    int efd;                       /* wakes the thread for a new frame or to quit */
    pthread_cond_t changed;        /* with sc->lock: an image came back, or the chain broke */
    VkFence *fences;               /* one per image: its rendering is done */
    uint32_t ring[64], head, len;  /* frames waiting for their rendering, in present order */
    uint32_t rendering;            /* frames given to the thread whose rendering it has not seen done yet (VKBRIDGE_FRAME_QUEUE) */
    uint64_t fq_calls, fq_waits, fq_ns, fq_max_ns; /* the frame queue's waits, for the line at the end */
    uint32_t ring_lat[64];         /* ... each with its latency log number (latency.c), 0 */
    uint64_t ring_id[64];          /* ... and its present id (VK_KHR_present_id, wsi.c), 0 */
    uint64_t ring_pq[64];          /* ... and when the app presented it, for the frame pacer (pacer.c), 0 */
    /* Images given back (VKBRIDGE_PRESENT_RELEASE_THREAD): the dma-buf wl_buffers on rel_queue, dispatched by rel_thread */
    struct wl_event_queue *rel_queue;
    pthread_t rel_thread;
    int rel_on;                    /* the thread runs (with sc->lock): buffer_release wakes acquires itself */
    int rel_efd, rel_quit;         /* wakes it to quit */
    int pt_waiting;                /* the presenting thread waits for a frame's GPU work (with sc->lock) */
    uint64_t rel_early;            /* releases taken while it waited: each an image back up to a frame sooner (sc->lock) */
    uint64_t pt_frames;            /* frames the presenting thread took (its own; read by others only after it ended) */
    uint64_t log_presents, log_acq_waits, log_acq_ns, log_early; /* the last "present path" line's counts */
    uint32_t lat_cur;              /* the presenting thread's frame being shown: its latency log number */
    uint64_t id_cur;               /* ... its present id */
    int fb_for_id;                 /* wl_present asked when that frame is shown, for its present id */
    struct wl_proxy *presentation; /* wp_presentation, with the latency log on or present ids enabled */
    int pres_monotonic;            /* its clock is CLOCK_MONOTONIC */
    struct wl_proxy *lat_fb[16];   /* feedback objects not answered yet (destroyed before the queue) */
    uint32_t lat_fb_n[16];         /* ... their frames' latency log numbers */
    uint64_t lat_fb_id[16];        /* ... and present ids (0: none) */
} wl_state;

/* The compositor's zero-copy switch. A live swapchain built for the other mode is retired (out of
 * date) so the program rebuilds it the way the compositor wants now; until then it presents as
 * before. Not when its gralloc swapchain could not be built: the rebuild would be the same. */
static void ahb_mode(void *data, struct wl_proxy *ahb, uint32_t enabled)
{
    (void)ahb;
    wl_state *s = data;
    s->ahb_mode = enabled ? 1 : 0;
    vkb_swapchain *sc = s->sc;
    if (!s->built || !sc || s->ahb_mode == sc->ahb || (s->ahb_mode && vkb_wsi_ahb_disabled())) return;
    VKB_INFO("Wayland: the compositor switched zero-copy %s; retiring the %ux%u swapchain to rebuild it %s", s->ahb_mode ? "on" : "off",
             sc->info.imageExtent.width, sc->info.imageExtent.height, s->ahb_mode ? "from gralloc buffers" : "from ordinary dma-bufs");
    pthread_mutex_lock(&sc->lock);
    if (sc->status >= 0) sc->status = VK_ERROR_OUT_OF_DATE_KHR;
    pthread_mutex_unlock(&sc->lock);
}

static void pres_clock(void *data, struct wl_proxy *p, uint32_t clk)
{
    (void)p;
    ((wl_state *)data)->pres_monotonic = clk == CLOCK_MONOTONIC;
}

/* A frame's feedback: shown at that time, or never (a later frame replaced it); then the feedback
 * object is done. The latency log takes the time only on the client's own clock. */
static uint32_t fb_forget(wl_state *s, struct wl_proxy *fb, uint64_t *id)
{
    uint32_t n = 0;
    if (id) *id = 0;
    for (int i = 0; i < 16; i++)
        if (s->lat_fb[i] == fb) {
            s->lat_fb[i] = NULL, n = s->lat_fb_n[i];
            if (id) *id = s->lat_fb_id[i];
        }
    wl.proxy_destroy(fb);
    return n;
}

static void fb_sync_output(void *data, struct wl_proxy *fb, struct wl_proxy *output)
{
    (void)data, (void)fb, (void)output;
}

static void fb_presented(void *data, struct wl_proxy *fb, uint32_t sec_hi, uint32_t sec_lo, uint32_t nsec, uint32_t refresh, uint32_t seq_hi,
                         uint32_t seq_lo, uint32_t flags)
{
    (void)refresh, (void)seq_hi, (void)seq_lo, (void)flags;
    wl_state *s = data;
    uint64_t pres = (((uint64_t)sec_hi << 32) | sec_lo) * 1000000000ull + nsec, id;
    uint32_t n = fb_forget(s, fb, &id);
    if (s->pres_monotonic) vkb_lat_stamp(n, VKB_LAT_SHOWN, pres ? pres : 1);
    else vkb_lat_flag(n, VKB_LAT_F_OTHER_CLOCK);
    vkb_wsi_pw_shown(s->sc, id); /* its present wait (wsi.c) */
}

/* A later frame replaced it: for a present wait, as good as shown (the spec's "at least that id"). */
static void fb_discarded(void *data, struct wl_proxy *fb)
{
    wl_state *s = data;
    uint64_t id;
    vkb_lat_flag(fb_forget(s, fb, &id), VKB_LAT_F_DISCARDED);
    vkb_wsi_pw_shown(s->sc, id);
}

static const void *fb_listener[] = {(void *)fb_sync_output, (void *)fb_presented, (void *)fb_discarded};

static void shm_format(void *data, struct wl_proxy *shm, uint32_t format)
{
    (void)shm;
    wl_state *s = data;
    if (s->nshm < MAX_FMTS) s->shm_formats[s->nshm++] = format;
}

static const void *shm_listener[] = {(void *)shm_format};

static void dmabuf_format(void *data, struct wl_proxy *d, uint32_t format)
{
    (void)d;
    wl_state *s = data;
    if (s->nformats < MAX_FMTS) s->dmabuf_formats[s->nformats++] = format;
}

static void dmabuf_modifier(void *data, struct wl_proxy *d, uint32_t format, uint32_t hi, uint32_t lo)
{
    (void)d;
    wl_state *s = data;
    if (s->nmods < 256) {
        s->dmabuf_mods[s->nmods].format = format;
        s->dmabuf_mods[s->nmods].modifier = ((uint64_t)hi << 32) | lo;
        s->nmods++;
    }
}

static const void *dmabuf_listener[] = {(void *)dmabuf_format, (void *)dmabuf_modifier};

/* Each global's listener goes on as it is bound, in this callback: its first events (wl_shm's and the dma-buf
 * formats and modifiers) can be dispatched in this same pass of the registry's roundtrip, before that returns,
 * when another thread of the program reads the connection meanwhile (the old swapchain's presenting thread
 * during a recreate); a proxy without a listener drops them (row 228: "takes no XR24 dma-buf", no swapchain). */
static void registry_global(void *data, struct wl_proxy *reg, uint32_t name, const char *iface, uint32_t version)
{
    wl_state *s = data;
    if (!strcmp(iface, "wl_shm") && !s->shm) {
        s->shm = wl.proxy_marshal_constructor_versioned(reg, WL_REGISTRY_BIND, wl.shm_iface, 1, name, wl.shm_iface->name, 1, NULL);
        if (s->shm) wl.proxy_add_listener(s->shm, (void (**)(void))shm_listener, s);
    } else if (!strcmp(iface, "zwp_linux_dmabuf_v1") && !s->dmabuf && version >= 2) {
        uint32_t v = version < 3 ? version : 3;
        s->dmabuf = wl.proxy_marshal_constructor_versioned(reg, WL_REGISTRY_BIND, &dmabuf_iface, v, name, dmabuf_iface.name, v, NULL);
        s->dmabuf_version = v;
        if (s->dmabuf) wl.proxy_add_listener(s->dmabuf, (void (**)(void))dmabuf_listener, s);
    } else if (!strcmp(iface, "wp_presentation") && !s->presentation && (vkb_lat_on() || (s->sc && s->sc->dev->present_ids && !vkb_wsi_present_wait_commit(s->sc->dev->pd)))) {
        static const void *pres_listener[] = {(void *)pres_clock};
        s->presentation = wl.proxy_marshal_constructor_versioned(reg, WL_REGISTRY_BIND, &pres_iface, 1, name, pres_iface.name, 1, NULL);
        if (s->presentation) wl.proxy_add_listener(s->presentation, (void (**)(void))pres_listener, s);
    } else if (!strcmp(iface, "banner_ahb_v1") && !s->ahb && !vkb_wsi_ahb_disabled()) {
        static const void *ahb_listener[] = {(void *)ahb_mode};
        uint32_t v = version < 2 ? version : 2; /* attach and mode: version 3 adds nothing for this path */
        s->ahb = wl.proxy_marshal_constructor_versioned(reg, WL_REGISTRY_BIND, &ahb_iface, v, name, ahb_iface.name, v, NULL);
        s->ahb_version = v;
        if (s->ahb) wl.proxy_add_listener(s->ahb, (void (**)(void))ahb_listener, s);
    }
}

static void registry_global_remove(void *data, struct wl_proxy *reg, uint32_t name)
{
    (void)data;
    (void)reg;
    (void)name;
}

static const void *registry_listener[] = {(void *)registry_global, (void *)registry_global_remove};

static void buffer_release(void *data, struct wl_proxy *buffer)
{
    (void)buffer;
    vkb_swap_image *img = data;
    vkb_swapchain *sc = img->chain;
    wl_state *s = sc->bdata;
    pthread_mutex_lock(&sc->lock);
    img->busy = 0;
    if (s && s->rel_on) {
        /* the release thread's: an acquire waiting for an image goes on now (the presenting thread may be
         * waiting for a frame, and broadcasts only after its own dispatch) */
        if (s->pt_waiting) s->rel_early++;
        pthread_cond_broadcast(&s->changed);
    }
    pthread_mutex_unlock(&sc->lock);
}

static const void *buffer_listener[] = {(void *)buffer_release};

static void shm_buffer_release(void *data, struct wl_proxy *buffer)
{
    (void)buffer;
    ((shm_buf *)data)->busy = 0;
}

static const void *shm_buffer_listener[] = {(void *)shm_buffer_release};

static void frame_done(void *data, struct wl_proxy *cb, uint32_t t)
{
    (void)t;
    wl_state *s = data;
    if (s->frame == cb) s->frame = NULL;
    wl.proxy_destroy(cb);
}

static const void *frame_listener[] = {(void *)frame_done};

/* Dispatch our queue, waiting up to timeout_ns for events when none is queued yet. -1 on a dead connection. */
static int dispatch_timeout(wl_state *s, uint64_t timeout_ns)
{
    /* Events another reader already queued for us (the release thread, the presenting thread's idle loop) are
     * what the caller waits for: dispatched, it returns at once instead of polling the socket for more. A FIFO
     * present found its frame callback queued and still waited up to 20 ms for the next event (pacer_test). */
    int n = wl.display_dispatch_queue_pending(s->display, s->queue);
    if (n < 0) return -1;
    if (n > 0) return 1;
    while (wl.display_prepare_read_queue(s->display, s->queue) != 0) {
        if (wl.display_dispatch_queue_pending(s->display, s->queue) < 0) return -1;
    }
    if (wl.display_flush(s->display) < 0 && errno != EAGAIN) {
        wl.display_cancel_read(s->display);
        return -1;
    }
    struct pollfd p = {wl.display_get_fd(s->display), POLLIN, 0};
    int ms = timeout_ns == UINT64_MAX ? -1 : (int)((timeout_ns + 999999) / 1000000);
    int r = poll(&p, 1, ms);
    if (r <= 0) {
        wl.display_cancel_read(s->display);
        return r < 0 && errno != EINTR ? -1 : 0;
    }
    if (wl.display_read_events(s->display) < 0) return -1;
    return wl.display_dispatch_queue_pending(s->display, s->queue) < 0 ? -1 : 1;
}

/* Dispatch queue q, waiting for events without a limit; also returns (0) when efd is written. */
static int dispatch_queue_or_wake(wl_state *s, struct wl_event_queue *q, int efd)
{
    if (wl.display_dispatch_queue_pending(s->display, q) < 0) return -1;
    while (wl.display_prepare_read_queue(s->display, q) != 0) {
        if (wl.display_dispatch_queue_pending(s->display, q) < 0) return -1;
    }
    if (wl.display_flush(s->display) < 0 && errno != EAGAIN) {
        wl.display_cancel_read(s->display);
        return -1;
    }
    struct pollfd p[2] = {{wl.display_get_fd(s->display), POLLIN, 0}, {efd, POLLIN, 0}};
    int r = poll(p, 2, -1);
    if (p[1].revents & POLLIN) {
        uint64_t v;
        if (read(efd, &v, sizeof(v)) < 0) { /* nothing to drain */ }
    }
    if (r <= 0 || !(p[0].revents & (POLLIN | POLLERR | POLLHUP))) {
        wl.display_cancel_read(s->display);
        return r < 0 && errno != EINTR ? -1 : 0;
    }
    if (wl.display_read_events(s->display) < 0) return -1;
    return wl.display_dispatch_queue_pending(s->display, q) < 0 ? -1 : 1;
}

/* dispatch_timeout, also returning (0) when efd is written. */
static int dispatch_or_wake(wl_state *s, int efd) { return dispatch_queue_or_wake(s, s->queue, efd); }

/* VKBRIDGE_PRESENT_RELEASE_THREAD: the guest's environment, else the server's switch, else on */
static int release_thread_wanted(void)
{
    const char *e = getenv("VKBRIDGE_PRESENT_RELEASE_THREAD");
    int known;
    int on = e && *e ? strcmp(e, "0") != 0 : vkb_client_knob(VKB_KNOB_PRESENT_RELEASE_SHIFT, &known) != 0;
    if (!on) VKB_ONCE(VKB_LOG_INFO, "Wayland: images given back only between frames (VKBRIDGE_PRESENT_RELEASE_THREAD=0)");
    return on;
}

/* Reads the compositor's events for the dma-buf wl_buffers and dispatches them (buffer_release). A
 * dead connection ends it, and the swapchain with it (an acquire waiting for an image returns). */
static void *release_thread(void *arg)
{
    vkb_swapchain *sc = arg;
    wl_state *s = sc->bdata;
    pthread_setname_np(pthread_self(), "vkb-release");
    while (!__atomic_load_n(&s->rel_quit, __ATOMIC_ACQUIRE)) {
        if (dispatch_queue_or_wake(s, s->rel_queue, s->rel_efd) >= 0) continue;
        pthread_mutex_lock(&sc->lock);
        if (sc->status >= 0) sc->status = VK_ERROR_SURFACE_LOST_KHR;
        pthread_cond_broadcast(&s->changed);
        pthread_mutex_unlock(&sc->lock);
        break;
    }
    return NULL;
}

/* Once, before the presenting thread starts (nothing dispatches the swapchain's queue yet): the
 * wl_buffers to a queue and a thread of their own. Nothing started (switched off, no thread): as before. */
static void release_start(vkb_swapchain *sc)
{
    wl_state *s = sc->bdata;
    if (!s->buffers || !release_thread_wanted()) return;
    s->rel_efd = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
    if (s->rel_efd < 0) return;
    s->rel_queue = wl.display_create_queue(s->display);
    if (!s->rel_queue) {
        close(s->rel_efd);
        return;
    }
    for (uint32_t i = 0; i < sc->count; i++)
        if (s->buffers[i]) wl.proxy_set_queue(s->buffers[i], s->rel_queue);
    pthread_mutex_lock(&sc->lock);
    s->rel_on = 1;
    pthread_mutex_unlock(&sc->lock);
    if (pthread_create(&s->rel_thread, NULL, release_thread, sc) != 0) {
        /* no thread: back on the swapchain's queue (the queue is destroyed with the swapchain) */
        for (uint32_t i = 0; i < sc->count; i++)
            if (s->buffers[i]) wl.proxy_set_queue(s->buffers[i], s->queue);
        pthread_mutex_lock(&sc->lock);
        s->rel_on = 0;
        pthread_mutex_unlock(&sc->lock);
        close(s->rel_efd);
        return;
    }
    VKB_ONCE(VKB_LOG_INFO, "Wayland: images given back as the compositor releases them, also while a frame renders "
                           "(VKBRIDGE_PRESENT_RELEASE_THREAD=0: only between frames)");
}

/* After the presenting thread ended, before the wl_buffers and the cond go. Events still on rel_queue
 * stay there until wl_teardown destroys it (after the buffers). */
static void release_stop(vkb_swapchain *sc)
{
    wl_state *s = sc->bdata;
    pthread_mutex_lock(&sc->lock);
    int on = s->rel_on;
    pthread_mutex_unlock(&sc->lock);
    if (!on) return;
    __atomic_store_n(&s->rel_quit, 1, __ATOMIC_RELEASE);
    uint64_t one = 1;
    if (write(s->rel_efd, &one, sizeof(one)) < 0) { /* the counter is already set */ }
    pthread_join(s->rel_thread, NULL);
    pthread_mutex_lock(&sc->lock);
    s->rel_on = 0;
    pthread_mutex_unlock(&sc->lock);
    close(s->rel_efd);
}

/* Every 1200 frames (~10 s at 120 fps) and at the end: how long acquires waited for an image, and how
 * many images came back while the presenting thread waited for a frame (the line a device A/B reads). */
static void present_path_line(vkb_swapchain *sc, wl_state *s, int last)
{
    uint64_t n = s->pt_frames - s->log_presents;
    if (!n || (!last && n < 1200)) return;
    uint64_t aw = __atomic_load_n(&sc->acq_waits, __ATOMIC_RELAXED), ans = __atomic_load_n(&sc->acq_wait_ns, __ATOMIC_RELAXED);
    pthread_mutex_lock(&sc->lock);
    uint64_t early = s->rel_early;
    int on = s->rel_on;
    pthread_mutex_unlock(&sc->lock);
    VKB_INFO("present path: %llu frames; acquires waited for an image %llu times, %.2f ms per frame; %llu images given back while a "
             "frame rendered%s", (unsigned long long)n, (unsigned long long)(aw - s->log_acq_waits),
             (ans - s->log_acq_ns) / 1e6 / (double)n, (unsigned long long)(early - s->log_early), on ? "" : " (release thread off)");
    s->log_presents = s->pt_frames;
    s->log_acq_waits = aw;
    s->log_acq_ns = ans;
    s->log_early = early;
}

static VkResult wl_present(vkb_swapchain *sc, uint32_t index, const VkPresentRegionKHR *region);

/* Waits for each queued frame's rendering, then shows it; between frames, takes the
 * compositor's events (buffer releases, frame callbacks) so images come back to the game. */
static void *present_thread(void *arg)
{
    vkb_swapchain *sc = arg;
    wl_state *s = sc->bdata;
    /* A name of its own: a new thread inherits its creator's, the app's presenting thread (vkd3d-proton's
     * "vkd3d_queue"), and the S10+'s RE2 stall looked like vkd3d's queue thread waiting in the present. */
    pthread_setname_np(pthread_self(), "vkb-present");
    for (;;) {
        pthread_mutex_lock(&sc->lock);
        int have = s->len > 0, quit = s->quit;
        uint32_t index = have ? s->ring[s->head] : 0;
        uint32_t lat = have ? s->ring_lat[s->head] : 0;
        uint64_t pid = have ? s->ring_id[s->head] : 0;
        uint64_t pq = have ? s->ring_pq[s->head] : 0;
        if (have) {
            s->head = (s->head + 1) % 64;
            s->len--;
        }
        pthread_mutex_unlock(&sc->lock);
        if (have) {
            /* A slow frame (a game loading) is waited for; only a real loss or a frame past the limit
             * (VKBRIDGE_PRESENT_TIMEOUT_S) ends the swapchain (wsi.c) */
            pthread_mutex_lock(&sc->lock);
            s->pt_waiting = 1;
            pthread_mutex_unlock(&sc->lock);
            uint64_t w0 = sc->pacer ? vkb_lat_now() : 0;
            VkResult r = vkb_wsi_wait_frame(sc, s->fences[index]);
            if (r >= 0) vkb_lat_stamp(lat, VKB_LAT_DONE, 0);
            if (r >= 0 && sc->pacer) {
                /* the frame pacer (pacer.c): when its GPU work was seen done, and whether this thread waited for it */
                uint64_t t = vkb_lat_now();
                vkb_wsi_pw_gpu_done(sc, pid, t);
                vkb_pacer_frame(sc->pacer, pq, t, t - w0, __atomic_load_n(&sc->acq_waits, __ATOMIC_RELAXED));
            }
            pthread_mutex_lock(&sc->lock);
            s->pt_waiting = 0;
            s->rendering--; /* a present waiting for the frame queue (wl_wait_queue) may go on */
            pthread_cond_broadcast(&s->changed);
            pthread_mutex_unlock(&sc->lock);
            s->lat_cur = lat;
            s->id_cur = pid;
            s->fb_for_id = 0;
            int shown = 0;
            if (r >= 0 && !s->dead) {
                r = wl_present(sc, index, NULL);
                shown = r >= 0;
            }
            vkb_lat_presented(lat, r >= 0 && !s->dead);
            /* its present wait: shown when the compositor says so, or now without wp_presentation (wsi.c) */
            if (shown) vkb_wsi_pw_committed(sc, pid, s->fb_for_id);
            s->lat_cur = 0;
            s->id_cur = 0;
            pthread_mutex_lock(&sc->lock);
            if (r < 0 || s->dead) {
                sc->images[index].busy = 0;
                if (r < 0 && sc->status >= 0) sc->status = r == VK_ERROR_DEVICE_LOST ? r : VK_ERROR_SURFACE_LOST_KHR;
                if (r < 0) s->dead = 1;
            }
            pthread_cond_broadcast(&s->changed);
            pthread_mutex_unlock(&sc->lock);
            s->pt_frames++;
            present_path_line(sc, s, 0);
            continue;
        }
        if (quit) break;
        int d;
        if (s->dead) {
            struct pollfd p = {s->efd, POLLIN, 0};
            uint64_t v;
            if (poll(&p, 1, -1) > 0 && read(s->efd, &v, sizeof(v)) < 0) { /* nothing to drain */ }
            d = 0;
        } else {
            d = dispatch_or_wake(s, s->efd);
        }
        pthread_mutex_lock(&sc->lock);
        if (d < 0) {
            s->dead = 1;
            if (sc->status >= 0) sc->status = VK_ERROR_SURFACE_LOST_KHR;
        }
        pthread_cond_broadcast(&s->changed);
        pthread_mutex_unlock(&sc->lock);
    }
    return NULL;
}

static VkResult wl_present_async(vkb_swapchain *sc, VkQueue queue, uint32_t index, uint32_t nwait, const VkSemaphore *wait)
{
    wl_state *s = sc->bdata;
    VkDevice device = (VkDevice)sc->dev;
    if (!s->thread_on) {
        s->fences = calloc(sc->count, sizeof(VkFence));
        s->efd = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
        if (!s->fences || s->efd < 0) return VK_ERROR_OUT_OF_HOST_MEMORY;
        VkFenceCreateInfo fci = {VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        for (uint32_t i = 0; i < sc->count; i++)
            if (vkb_ep_vkCreateFence(device, &fci, NULL, &s->fences[i]) != VK_SUCCESS) return VK_ERROR_OUT_OF_HOST_MEMORY;
        pthread_cond_init(&s->changed, NULL);
        release_start(sc); /* before the presenting thread: the buffers change queues while nothing dispatches them */
        if (pthread_create(&s->thread, NULL, present_thread, sc) != 0) return VK_ERROR_OUT_OF_HOST_MEMORY;
        s->thread_on = 1;
    }
    VkPipelineStageFlags *stages = alloca((nwait ? nwait : 1) * sizeof(VkPipelineStageFlags));
    for (uint32_t i = 0; i < nwait; i++) stages[i] = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
    VkSubmitInfo si = {VK_STRUCTURE_TYPE_SUBMIT_INFO, NULL, nwait, wait, stages, 0, NULL, 0, NULL};
    VkResult r = vkb_sm_queue_submit(queue, 1, &si, s->fences[index]);
    pthread_mutex_lock(&sc->lock);
    if (r != VK_SUCCESS || s->len == 64) {
        sc->images[index].busy = 0;
        pthread_mutex_unlock(&sc->lock);
        return r != VK_SUCCESS ? r : VK_ERROR_OUT_OF_HOST_MEMORY;
    }
    s->ring[(s->head + s->len) % 64] = index;
    s->ring_lat[(s->head + s->len) % 64] = sc->lat_n;
    s->ring_id[(s->head + s->len) % 64] = sc->pw_cur;
    s->ring_pq[(s->head + s->len) % 64] = sc->pq_cur;
    s->len++;
    s->rendering++;
    r = sc->status;
    pthread_mutex_unlock(&sc->lock);
    uint64_t one = 1;
    if (write(s->efd, &one, sizeof(one)) < 0) { /* the counter is already set */ }
    return r < 0 ? r : VK_SUCCESS;
}

static int has_u32(const uint32_t *a, int n, uint32_t v)
{
    for (int i = 0; i < n; i++)
        if (a[i] == v) return 1;
    return 0;
}

static int dmabuf_supports(wl_state *s, uint32_t fourcc, uint64_t modifier)
{
    if (s->nmods) {
        for (int i = 0; i < s->nmods; i++) {
            /* DRM_FORMAT_MOD_INVALID means "implicit": treat as linear for our linear buffers. */
            if (s->dmabuf_mods[i].format == fourcc &&
                (s->dmabuf_mods[i].modifier == modifier || s->dmabuf_mods[i].modifier == 0x00ffffffffffffffull))
                return 1;
        }
        return 0;
    }
    return has_u32(s->dmabuf_formats, s->nformats, fourcc);
}

/* ------------------------------------------------------------------ the app's compositor, under gamescope */

/*
 * A program under a nested gamescope presents to gamescope, whose Wayland display has no
 * banner_ahb_v1; gamescope then passes the program's frames on to DroidDeck's compositor as the same
 * dma-bufs. Here the process opens one connection of its own to DroidDeck's compositor
 * (VKBRIDGE_HOST_WAYLAND, the socket the session names) and offers it each gralloc image
 * (banner_ahb_v1 version 3); the compositor pairs an offer with the dma-buf wl_buffer that turns out
 * to be the same buffer, and shows that frame on its display layer without copying it. The lock
 * covers every use: swapchains come and go from any thread. A forked child starts over.
 */
static struct {
    pthread_mutex_t lock;
    pid_t pid;
    int tried;
    struct wl_display *display;
    struct wl_proxy *registry, *ahb;
    int mode;           /* the last mode event, -1 none */
    uint32_t next_id;
} host = {PTHREAD_MUTEX_INITIALIZER, 0, 0, NULL, NULL, NULL, -1, 1};

static void host_mode(void *data, struct wl_proxy *ahb, uint32_t enabled)
{
    (void)data;
    (void)ahb;
    host.mode = enabled ? 1 : 0;
}

static void host_global(void *data, struct wl_proxy *reg, uint32_t name, const char *iface, uint32_t version)
{
    (void)data;
    static const void *listener[] = {(void *)host_mode};
    if (strcmp(iface, "banner_ahb_v1") || host.ahb || version < 3) return;
    host.ahb = wl.proxy_marshal_constructor_versioned(reg, WL_REGISTRY_BIND, &ahb_iface, 3, name, ahb_iface.name, 3, NULL);
    if (host.ahb) wl.proxy_add_listener(host.ahb, (void (**)(void))listener, NULL);
}

static void host_global_remove(void *data, struct wl_proxy *reg, uint32_t name)
{
    (void)data;
    (void)reg;
    (void)name;
}

/* Lock held. */
static void host_close(void)
{
    if (host.ahb) {
        wl.proxy_marshal(host.ahb, AHB_DESTROY);
        wl.proxy_destroy(host.ahb);
    }
    if (host.registry) wl.proxy_destroy(host.registry);
    if (host.display) wl.display_disconnect(host.display);
    host.ahb = host.registry = NULL;
    host.display = NULL;
    host.mode = -1;
}

/* Lock held: the app's compositor's banner_ahb_v1 (version 3) with its mode brought up to date, NULL
 * when there is none (no VKBRIDGE_HOST_WAYLAND, no such global, the connection lost). */
static struct wl_proxy *host_ahb_locked(void)
{
    pid_t pid = getpid();
    if (host.tried && host.pid != pid) {
        /* A fork: the parent's connection is not this process's to use (or to close). */
        host.display = NULL;
        host.registry = host.ahb = NULL;
        host.mode = -1;
        host.tried = 0;
    }
    if (!host.tried) {
        static const void *reg_listener[] = {(void *)host_global, (void *)host_global_remove};
        host.tried = 1;
        host.pid = pid;
        const char *path = getenv("VKBRIDGE_HOST_WAYLAND");
        if (!path || !*path || !wl.display_connect || !wl.display_disconnect || !wl.display_roundtrip) return NULL;
        host.display = wl.display_connect(path);
        if (!host.display) {
            VKB_INFO("Wayland: no connection to the app's compositor at %s (%s); swapchains under gamescope stay ordinary dma-bufs",
                     path, strerror(errno));
            return NULL;
        }
        init_types();
        host.registry = wl.proxy_marshal_constructor((struct wl_proxy *)host.display, WL_DISPLAY_GET_REGISTRY, wl.registry_iface, NULL);
        if (host.registry) wl.proxy_add_listener(host.registry, (void (**)(void))reg_listener, NULL);
        if (!host.registry || wl.display_roundtrip(host.display) < 0 || !host.ahb || wl.display_roundtrip(host.display) < 0) {
            VKB_INFO("Wayland: the app's compositor at %s takes no offered gralloc buffers (no banner_ahb_v1 version 3); "
                     "swapchains under gamescope stay ordinary dma-bufs", path);
            host_close();
            return NULL;
        }
        VKB_INFO("Wayland: the app's compositor at %s takes offered gralloc buffers (zero-copy %s)", path, host.mode == 1 ? "on" : "off");
        return host.ahb;
    }
    if (!host.ahb) return NULL;
    if (wl.display_get_error(host.display) || wl.display_roundtrip(host.display) < 0) {
        VKB_WARN("Wayland: the connection to the app's compositor is gone; swapchains under gamescope stay ordinary dma-bufs");
        host_close();
        return NULL;
    }
    return host.ahb;
}

/* Under gamescope: gralloc images wanted when the app's compositor takes offers and has zero-copy on. */
static int host_wants_ahb(void)
{
    pthread_mutex_lock(&host.lock);
    int want = host_ahb_locked() != NULL && host.mode == 1;
    pthread_mutex_unlock(&host.lock);
    return want;
}

/* Offers the swapchain's gralloc images to the app's compositor, then waits for it to have read them
 * (a roundtrip), so they are known there before gamescope can pass the first frame on. Images not
 * offered are still ordinary dma-bufs: gamescope and the compositor's copy path take them as before. */
static void host_offer(wl_state *s, vkb_swapchain *sc)
{
    uint32_t w = sc->info.imageExtent.width, h = sc->info.imageExtent.height;
    pthread_mutex_lock(&host.lock);
    struct wl_proxy *ahb = host_ahb_locked();
    s->offers = ahb ? calloc(sc->count, sizeof(*s->offers)) : NULL;
    if (s->offers) {
        for (uint32_t i = 0; i < sc->count; i++) {
            vkb_swap_image *img = &sc->images[i];
            if (img->ahb_sock < 0) continue;
            if (!host.next_id) host.next_id = 1;
            uint32_t id = host.next_id++;
            wl.proxy_marshal(ahb, AHB_OFFER, img->ahb_sock, id, w, h, img->stride / 4u);
            close(img->ahb_sock); /* libwayland sent its own copy */
            img->ahb_sock = -1;
            s->offers[s->noffers++] = id;
        }
        if (wl.display_roundtrip(host.display) < 0 || wl.display_get_error(host.display)) {
            VKB_WARN("Wayland: the app's compositor refused the offered gralloc buffers; it copies these frames");
            host_close();
            s->noffers = 0;
        }
    }
    pthread_mutex_unlock(&host.lock);
}

/* The swapchain is going: its offers are withdrawn (the compositor drops its references). */
static void host_withdraw(wl_state *s)
{
    if (s->noffers) {
        pthread_mutex_lock(&host.lock);
        if (host.ahb && host.pid == getpid()) {
            for (uint32_t i = 0; i < s->noffers; i++) wl.proxy_marshal(host.ahb, AHB_WITHDRAW, s->offers[i]);
            wl.display_flush(host.display);
        }
        pthread_mutex_unlock(&host.lock);
    }
    free(s->offers);
    s->offers = NULL;
    s->noffers = 0;
}

/* ------------------------------------------------------------------ backend */

/* Surface queries must read the compositor's events even before the application reaches its own
 * event loop. A standard Vulkan program waits for xdg_surface.configure by dispatching the
 * default queue only (wl_display_dispatch_pending); the configure event arrives in that queue
 * only once someone has flushed the commit and read the socket. Mesa's Wayland WSI does a
 * round-trip on its own queue from the surface queries; do the same here on a throwaway queue.
 * The round-trip dispatches just its own sync callback: events for the application's default
 * queue (configure and the rest) stay queued and the application's own dispatch_pending() calls
 * their listeners. No application callback is invoked from inside a Vulkan call. */
VkResult vkb_wl_surface_pump(vkb_surface *surface)
{
    struct wl_display *display = surface ? surface->wl_display : NULL;
    if (!display || !wl.display_roundtrip_queue || !wl.display_create_queue) return VK_SUCCESS;
    struct wl_event_queue *queue = wl.display_create_queue(display);
    if (!queue) return VK_SUCCESS;
    int ret = wl.display_roundtrip_queue(display, queue);
    if (wl.event_queue_destroy) wl.event_queue_destroy(queue);
    return ret < 0 ? VK_ERROR_SURFACE_LOST_KHR : VK_SUCCESS;
}

VkResult vkb_wl_surface_extent(vkb_surface *s, VkExtent2D *e)
{
    (void)s;
    e->width = e->height = 0xFFFFFFFFu;
    return VK_SUCCESS;
}

static void wl_teardown(wl_state *s);

/* The swapchain's own queue and registry, its globals bound and their initial events taken (the
 * dma-buf formats, banner_ahb_v1's mode). Once per wl_state: vkb_wl_ahb_wanted may have done it. */
static VkResult wl_connect(vkb_swapchain *sc)
{
    if (sc->bdata) return ((wl_state *)sc->bdata)->connected ? VK_SUCCESS : VK_ERROR_SURFACE_LOST_KHR;
    vkb_surface *surface = sc->surface;
    wl_state *s = calloc(1, sizeof(*s));
    if (!s) return VK_ERROR_OUT_OF_HOST_MEMORY;
    sc->bdata = s;
    s->sc = sc;
    s->ahb_mode = -1;
    s->display = surface->wl_display;
    init_types();
    s->queue = wl.display_create_queue(s->display);
    s->display_wrapper = wl.proxy_create_wrapper(s->display);
    wl.proxy_set_queue(s->display_wrapper, s->queue);
    s->surface_wrapper = wl.proxy_create_wrapper(surface->wl_surface);
    wl.proxy_set_queue(s->surface_wrapper, s->queue);
    s->registry = wl.proxy_marshal_constructor(s->display_wrapper, WL_DISPLAY_GET_REGISTRY, wl.registry_iface, NULL);
    wl.proxy_add_listener(s->registry, (void (**)(void))registry_listener, s);
    if (wl.display_roundtrip_queue(s->display, s->queue) < 0) return VK_ERROR_SURFACE_LOST_KHR;
    /* the bound globals' first events (their listeners went on at the bind, registry_global) */
    if (wl.display_roundtrip_queue(s->display, s->queue) < 0) return VK_ERROR_SURFACE_LOST_KHR;
    s->connected = 1;
    return VK_SUCCESS;
}

int vkb_wl_ahb_wanted(vkb_swapchain *sc)
{
    if (wl_connect(sc) != VK_SUCCESS) {
        wl_teardown(sc->bdata); /* wl_init tries again and reports it */
        sc->bdata = NULL;
        return 0;
    }
    wl_state *s = sc->bdata;
    if (!s->ahb) {
        /* No banner_ahb_v1 here: a nested gamescope. The app's own compositor may take the images. */
        s->nested = s->dmabuf && !vkb_wsi_ahb_disabled() && host_wants_ahb();
        return s->nested;
    }
    if (s->ahb_version >= 2) return s->ahb_mode == 1;
    /* A version 1 compositor has no mode: the environment decides. */
    const char *e = getenv("VKBRIDGE_WSI_AHB");
    return e && !strcmp(e, "1");
}

static VkResult wl_init(vkb_swapchain *sc)
{
    VkResult cr = wl_connect(sc);
    if (cr != VK_SUCCESS) return cr;
    wl_state *s = sc->bdata;

    uint32_t w = sc->info.imageExtent.width, h = sc->info.imageExtent.height;
    int opaque = sc->info.compositeAlpha == VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    int rgba = sc->info.imageFormat == VK_FORMAT_R8G8B8A8_UNORM || sc->info.imageFormat == VK_FORMAT_R8G8B8A8_SRGB;
    if (!sc->copy_present) {
        if (!s->dmabuf) {
            VKB_INFO("Wayland: the compositor has no zwp_linux_dmabuf_v1");
            return VK_ERROR_FEATURE_NOT_PRESENT;
        }
        uint32_t fourcc = rgba ? (opaque ? DRM_XBGR8888 : DRM_ABGR8888) : (opaque ? DRM_XRGB8888 : DRM_ARGB8888);
        uint64_t mod = sc->images[0].modifier;
        if (!dmabuf_supports(s, fourcc, mod)) {
            uint32_t alt = rgba ? DRM_ABGR8888 : DRM_ARGB8888;
            if (!dmabuf_supports(s, alt, mod)) {
                VKB_INFO("Wayland: the compositor takes no %.4s dma-buf with modifier 0x%llx", (char *)&fourcc, (unsigned long long)mod);
                return VK_ERROR_FORMAT_NOT_SUPPORTED;
            }
            fourcc = alt;
        }
        /* A bad plane is a protocol error, and that ends the whole connection - the wl_shm
         * fallback with it (tablet run 10: "invalid stride 0 for plane 0", then a black screen).
         * Checked here, so such a swapchain falls back to copies instead. */
        for (uint32_t i = 0; i < sc->count; i++) {
            const vkb_swap_image *img = &sc->images[i];
            if (img->dmabuf_fd < 0 || img->stride < w * 4u) {
                VKB_WARN("Wayland: swapchain image %u has an unusable dma-buf plane (%ux%u, fd %d, offset %u, stride %u, "
                         "modifier 0x%llx); presenting through copies", i, w, h, img->dmabuf_fd, img->offset, img->stride,
                         (unsigned long long)img->modifier);
                return VK_ERROR_FORMAT_NOT_SUPPORTED;
            }
        }
        if (sc->ahb && s->nested) host_offer(s, sc);
        s->buffers = calloc(sc->count, sizeof(*s->buffers));
        for (uint32_t i = 0; i < sc->count; i++) {
            vkb_swap_image *img = &sc->images[i];
            struct wl_proxy *params = wl.proxy_marshal_constructor(s->dmabuf, DMABUF_CREATE_PARAMS, &params_iface, NULL);
            wl.proxy_marshal(params, PARAMS_ADD, img->dmabuf_fd, 0u, img->offset, img->stride, (uint32_t)(img->modifier >> 32),
                             (uint32_t)(img->modifier & 0xffffffffu));
            s->buffers[i] = wl.proxy_marshal_constructor(params, PARAMS_CREATE_IMMED, wl.buffer_iface, NULL, (int32_t)w, (int32_t)h, fourcc, 0u);
            wl.proxy_marshal(params, PARAMS_DESTROY);
            wl.proxy_destroy(params);
            wl.proxy_add_listener(s->buffers[i], (void (**)(void))buffer_listener, img);
            /* The buffer's AHardwareBuffer, once, before it is ever attached to the surface: the
             * server wrote its handle into this socket; the compositor reads it from the other end. */
            if (sc->ahb && s->ahb && img->ahb_sock >= 0) {
                wl.proxy_marshal(s->ahb, AHB_ATTACH, s->buffers[i], img->ahb_sock, w, h, img->stride / 4u, 0u, 0u, sc->count);
                close(img->ahb_sock); /* libwayland sent its own copy */
                img->ahb_sock = -1;
            }
        }
        if (wl.display_roundtrip_queue(s->display, s->queue) < 0 || wl.display_get_error(s->display)) {
            VKB_ERR("Wayland: the compositor refused the dma-bufs");
            return VK_ERROR_SURFACE_LOST_KHR;
        }
        VKB_INFO("Wayland: %u dma-buf buffers %ux%u %.4s, stride %u, modifier 0x%llx%s", sc->count, w, h, (char *)&fourcc,
                 sc->images[0].stride, (unsigned long long)sc->images[0].modifier,
                 !sc->ahb ? ""
                 : s->ahb ? ", gralloc AHardwareBuffers handed to the compositor (banner_ahb_v1)"
                 : s->noffers ? ", gralloc AHardwareBuffers offered to the app's compositor, which takes them as gamescope passes them on"
                              : ", gralloc AHardwareBuffers (the app's compositor did not take the offer)");
        s->built = 1;
        return VK_SUCCESS;
    }
    if (!s->shm) {
        VKB_ERR("Wayland: the compositor offers neither dma-buf nor wl_shm");
        return VK_ERROR_SURFACE_LOST_KHR;
    }
    uint32_t fmt;
    if (rgba && has_u32(s->shm_formats, s->nshm, opaque ? DRM_XBGR8888 : DRM_ABGR8888)) {
        fmt = opaque ? DRM_XBGR8888 : DRM_ABGR8888;
    } else {
        fmt = opaque ? WL_SHM_FORMAT_XRGB8888 : WL_SHM_FORMAT_ARGB8888;
        s->swizzle = rgba;
    }
    s->shm_format = fmt;
    s->shm_stride = w * 4;
    s->nshm_bufs = (int)sc->count + 1;
    size_t one = (size_t)s->shm_stride * h;
    s->shm_size = one * (size_t)s->nshm_bufs;
    int fd = vkb_memfd("vkbridge-wl-shm", s->shm_size);
    if (fd < 0) return VK_ERROR_OUT_OF_HOST_MEMORY;
    s->shm_map = mmap(NULL, s->shm_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (s->shm_map == MAP_FAILED) {
        s->shm_map = NULL;
        close(fd);
        return VK_ERROR_OUT_OF_HOST_MEMORY;
    }
    s->shm_pool = wl.proxy_marshal_constructor(s->shm, WL_SHM_CREATE_POOL, wl.shm_pool_iface, NULL, fd, (int32_t)s->shm_size);
    close(fd);
    s->shm_bufs = calloc((size_t)s->nshm_bufs, sizeof(shm_buf));
    for (int i = 0; i < s->nshm_bufs; i++) {
        s->shm_bufs[i].ptr = s->shm_map + one * (size_t)i;
        s->shm_bufs[i].buffer = wl.proxy_marshal_constructor(s->shm_pool, WL_SHM_POOL_CREATE_BUFFER, wl.buffer_iface, NULL,
                                                             (int32_t)(one * (size_t)i), (int32_t)w, (int32_t)h, (int32_t)s->shm_stride, fmt);
        wl.proxy_add_listener(s->shm_bufs[i].buffer, (void (**)(void))shm_buffer_listener, &s->shm_bufs[i]);
    }
    VKB_INFO("Wayland: presenting %ux%u through wl_shm (format 0x%x%s)", w, h, fmt, s->swizzle ? ", swizzled" : "");
    return VK_SUCCESS;
}

static void copy_frame(wl_state *s, const uint8_t *src, uint8_t *dst, uint32_t w, uint32_t h)
{
    size_t row = (size_t)w * 4;
    if (!s->swizzle) {
        memcpy(dst, src, row * h);
        return;
    }
    for (size_t i = 0; i < (size_t)w * h; i++) {
        dst[i * 4 + 0] = src[i * 4 + 2];
        dst[i * 4 + 1] = src[i * 4 + 1];
        dst[i * 4 + 2] = src[i * 4 + 0];
        dst[i * 4 + 3] = src[i * 4 + 3];
    }
}

static VkResult wl_present(vkb_swapchain *sc, uint32_t index, const VkPresentRegionKHR *region)
{
    wl_state *s = sc->bdata;
    uint32_t w = sc->info.imageExtent.width, h = sc->info.imageExtent.height;
    if (wl.display_get_error(s->display)) return VK_ERROR_SURFACE_LOST_KHR;
    /* FIFO: one frame per compositor frame callback (bounded, so a hidden window cannot hang
     * the game forever). */
    if (sc->info.presentMode == VK_PRESENT_MODE_FIFO_KHR || sc->info.presentMode == VK_PRESENT_MODE_FIFO_RELAXED_KHR) {
        struct timespec t0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        while (s->frame) {
            if (dispatch_timeout(s, 20000000ull) < 0) return VK_ERROR_SURFACE_LOST_KHR;
            struct timespec t1;
            clock_gettime(CLOCK_MONOTONIC, &t1);
            if ((t1.tv_sec - t0.tv_sec) * 1000 + (t1.tv_nsec - t0.tv_nsec) / 1000000 > 250) break;
        }
    }
    struct wl_proxy *buffer;
    if (!sc->copy_present) {
        buffer = s->buffers[index];
    } else {
        shm_buf *b = NULL;
        for (int tries = 0; !b && tries < 50; tries++) {
            for (int i = 0; i < s->nshm_bufs; i++)
                if (!s->shm_bufs[i].busy) {
                    b = &s->shm_bufs[i];
                    break;
                }
            if (!b && dispatch_timeout(s, 10000000ull) < 0) return VK_ERROR_SURFACE_LOST_KHR;
        }
        if (!b) return VK_SUCCESS; /* compositor holds every buffer: drop this frame */
        copy_frame(s, sc->staging_ptr, b->ptr, w, h);
        b->busy = 1;
        buffer = b->buffer;
    }
    if (sc->info.presentMode == VK_PRESENT_MODE_FIFO_KHR || sc->info.presentMode == VK_PRESENT_MODE_FIFO_RELAXED_KHR) {
        if (s->frame) wl.proxy_destroy(s->frame);
        s->frame = wl.proxy_marshal_constructor(s->surface_wrapper, WL_SURFACE_FRAME, wl.callback_iface, NULL);
        wl.proxy_add_listener(s->frame, (void (**)(void))frame_listener, s);
    }
    /* When the compositor shows this frame: for the latency log (the presenting thread's frame, or the
     * app's call's) and for a present wait (the presenting thread's only: it alone takes the events
     * as they come; a copy present counts as shown when handed over, wsi.c). */
    int on_thread = s->thread_on && pthread_equal(pthread_self(), s->thread);
    uint32_t lat = on_thread ? s->lat_cur : sc->lat_n;
    uint64_t pid = on_thread && !vkb_wsi_present_wait_commit(sc->dev->pd) ? s->id_cur : 0;
    for (int i = 0; i < 16 && (lat || pid) && s->presentation; i++)
        if (!s->lat_fb[i]) {
            struct wl_proxy *fb = wl.proxy_marshal_constructor(s->presentation, WP_PRESENTATION_FEEDBACK, &fb_iface, s->surface_wrapper, NULL);
            if (fb) {
                wl.proxy_add_listener(fb, (void (**)(void))fb_listener, s);
                s->lat_fb[i] = fb;
                s->lat_fb_n[i] = lat;
                s->lat_fb_id[i] = pid;
                s->fb_for_id = pid != 0;
                vkb_lat_flag(lat, VKB_LAT_F_FEEDBACK);
            }
            break;
        }
    wl.proxy_marshal(s->surface_wrapper, WL_SURFACE_ATTACH, buffer, 0, 0);
    int v4 = wl.proxy_get_version(s->surface_wrapper) >= 4;
    if (region && region->rectangleCount && region->pRectangles) {
        for (uint32_t i = 0; i < region->rectangleCount; i++) {
            const VkRectLayerKHR *r = &region->pRectangles[i];
            wl.proxy_marshal(s->surface_wrapper, v4 ? WL_SURFACE_DAMAGE_BUFFER : WL_SURFACE_DAMAGE, r->offset.x, r->offset.y,
                             (int32_t)r->extent.width, (int32_t)r->extent.height);
        }
    } else {
        wl.proxy_marshal(s->surface_wrapper, v4 ? WL_SURFACE_DAMAGE_BUFFER : WL_SURFACE_DAMAGE, 0, 0, (int32_t)w, (int32_t)h);
    }
    wl.proxy_marshal(s->surface_wrapper, WL_SURFACE_COMMIT);
    wl.display_flush(s->display);
    if (wl.display_dispatch_queue_pending(s->display, s->queue) < 0) return VK_ERROR_SURFACE_LOST_KHR;
    return VK_SUCCESS;
}

/* VKBRIDGE_FRAME_QUEUE (wsi.c): until at most `max` frames are rendering. At most 2 s, so a slow
 * frame (a game loading) holds the app no longer than that; the frame is still shown when it is done. */
static void wl_wait_queue(vkb_swapchain *sc, uint32_t max)
{
    wl_state *s = sc->bdata;
    struct timespec dl, t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    clock_gettime(CLOCK_REALTIME, &dl);
    dl.tv_sec += 2;
    pthread_mutex_lock(&sc->lock);
    int waited = 0;
    while (s->rendering > max && sc->status >= 0 && !s->dead) {
        waited = 1;
        if (pthread_cond_timedwait(&s->changed, &sc->lock, &dl) != 0) break;
    }
    pthread_mutex_unlock(&sc->lock);
    s->fq_calls++;
    if (!waited) return;
    clock_gettime(CLOCK_MONOTONIC, &t1);
    uint64_t ns = (uint64_t)(t1.tv_sec - t0.tv_sec) * 1000000000ull + (uint64_t)(t1.tv_nsec - t0.tv_nsec);
    s->fq_waits++;
    s->fq_ns += ns;
    if (ns > s->fq_max_ns) s->fq_max_ns = ns;
}

static VkResult wl_wait_free(vkb_swapchain *sc, uint64_t timeout_ns)
{
    wl_state *s = sc->bdata;
    if (s->thread_on) {
        /* The presenting thread takes the events; wait for it to hand an image back. */
        struct timespec dl;
        clock_gettime(CLOCK_REALTIME, &dl);
        uint64_t t = timeout_ns > 3600ull * 1000000000ull ? 3600ull * 1000000000ull : timeout_ns;
        dl.tv_sec += (time_t)(t / 1000000000ull);
        dl.tv_nsec += (long)(t % 1000000000ull);
        if (dl.tv_nsec >= 1000000000L) {
            dl.tv_sec++;
            dl.tv_nsec -= 1000000000L;
        }
        VkResult r = VK_TIMEOUT;
        pthread_mutex_lock(&sc->lock);
        for (;;) {
            if (sc->status < 0) {
                r = sc->status;
                break;
            }
            int free_one = 0;
            for (uint32_t i = 0; i < sc->count && !free_one; i++) free_one = !sc->images[i].busy && !sc->images[i].acquired;
            if (free_one) {
                r = VK_SUCCESS;
                break;
            }
            if (pthread_cond_timedwait(&s->changed, &sc->lock, &dl) != 0) break;
        }
        pthread_mutex_unlock(&sc->lock);
        return r;
    }
    int r = dispatch_timeout(s, timeout_ns);
    if (r < 0) return VK_ERROR_SURFACE_LOST_KHR;
    return r == 0 ? VK_TIMEOUT : VK_SUCCESS;
}

static void wl_teardown(wl_state *s)
{
    if (!s) return;
    vkb_swapchain *sc = s->sc;
    if (s->frame) wl.proxy_destroy(s->frame);
    for (int i = 0; i < 16; i++)
        if (s->lat_fb[i]) vkb_lat_flag(fb_forget(s, s->lat_fb[i], NULL), VKB_LAT_F_NO_ANSWER);
    if (s->presentation) {
        wl.proxy_marshal(s->presentation, 0 /* destroy */);
        wl.proxy_destroy(s->presentation);
    }
    if (s->buffers) {
        for (uint32_t i = 0; i < sc->count; i++)
            if (s->buffers[i]) {
                wl.proxy_marshal(s->buffers[i], WL_BUFFER_DESTROY);
                wl.proxy_destroy(s->buffers[i]);
            }
        free(s->buffers);
    }
    if (s->shm_bufs) {
        for (int i = 0; i < s->nshm_bufs; i++)
            if (s->shm_bufs[i].buffer) {
                wl.proxy_marshal(s->shm_bufs[i].buffer, WL_BUFFER_DESTROY);
                wl.proxy_destroy(s->shm_bufs[i].buffer);
            }
        free(s->shm_bufs);
    }
    if (s->shm_pool) {
        wl.proxy_marshal(s->shm_pool, WL_SHM_POOL_DESTROY);
        wl.proxy_destroy(s->shm_pool);
    }
    if (s->shm_map) munmap(s->shm_map, s->shm_size);
    if (s->dmabuf) {
        wl.proxy_marshal(s->dmabuf, DMABUF_DESTROY);
        wl.proxy_destroy(s->dmabuf);
    }
    if (s->ahb) {
        wl.proxy_marshal(s->ahb, AHB_DESTROY);
        wl.proxy_destroy(s->ahb);
    }
    host_withdraw(s);
    if (s->shm) wl.proxy_destroy(s->shm);
    if (s->registry) wl.proxy_destroy(s->registry);
    if (s->surface_wrapper) wl.proxy_wrapper_destroy(s->surface_wrapper);
    if (s->display_wrapper) wl.proxy_wrapper_destroy(s->display_wrapper);
    if (s->display) wl.display_flush(s->display);
    if (s->queue) wl.event_queue_destroy(s->queue);
    if (s->rel_queue) wl.event_queue_destroy(s->rel_queue);
    free(s);
}

static void wl_destroy(vkb_swapchain *sc)
{
    wl_state *s = sc->bdata;
    if (s && s->fq_calls)
        VKB_INFO("frame queue: %llu of %llu presents waited for frames to render, %.1f ms on average, longest %.1f ms",
                 (unsigned long long)s->fq_waits, (unsigned long long)s->fq_calls, s->fq_waits ? s->fq_ns / 1e6 / s->fq_waits : 0.0,
                 s->fq_max_ns / 1e6);
    if (s && s->thread_on) {
        /* Frames already presented are shown (or dropped, on a broken chain) first. */
        pthread_mutex_lock(&sc->lock);
        s->quit = 1;
        pthread_mutex_unlock(&sc->lock);
        uint64_t one = 1;
        if (write(s->efd, &one, sizeof(one)) < 0) { /* the counter is already set */ }
        pthread_join(s->thread, NULL);
        present_path_line(sc, s, 1);
        release_stop(sc); /* the drain above still had its releases; before the cond it signals and the buffers go */
        pthread_cond_destroy(&s->changed);
        s->thread_on = 0;
    }
    if (s && s->fences) {
        for (uint32_t i = 0; i < sc->count; i++)
            if (s->fences[i]) vkb_ep_vkDestroyFence((VkDevice)sc->dev, s->fences[i], NULL);
        free(s->fences);
        s->fences = NULL;
    }
    if (s && s->efd > 0) close(s->efd);
    wl_teardown(sc->bdata);
    sc->bdata = NULL;
}

const vkb_wsi_backend vkb_wsi_wayland_backend = {wl_init, wl_present, wl_wait_free, wl_destroy, wl_present_async, wl_wait_queue};
