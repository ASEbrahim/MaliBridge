/* SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Feature emulation: entry point. What the GPU lacks and the bridge can make up for is decided
 * here per physical device; the client reports those features as present, the server strips
 * them from vkCreateDevice and installs wrappers in the device's dispatch table.
 */
#define _GNU_SOURCE
#include "vkb_server.h"
#include "server_emu.h"
#include "server_dshape.h"
#include "vkb_emu_formats.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int token(const char *list, const char *t)
{
    size_t n = strlen(t);
    for (const char *p = list; p && (p = strstr(p, t)); p += n)
        if ((p == list || p[-1] == ',') && (p[n] == ',' || p[n] == 0)) return 1;
    return 0;
}

/* VKBRIDGE_FAKE_MISSING, taken once: from the process environment (host tests) or from
 * <cache dir>/env, which the server reads before its startup self-test. The in-app server tests
 * once per app process, so on a tablet a change in the file needs the app restarted (force stop);
 * a snapshot keeps vkCreateDevice consistent with what the self-test decided. With it a newer Mali
 * can take an older one's paths, e.g. the G925 the G720's (docs: w3-stall-report). */
static const char *fake_list(void)
{
    static const char *snap;
    static int taken;
    if (!__atomic_load_n(&taken, __ATOMIC_ACQUIRE)) {
        const char *v = vkb_srv_env("VKBRIDGE_FAKE_MISSING");
        snap = v && *v ? strdup(v) : NULL;
        __atomic_store_n(&taken, 1, __ATOMIC_RELEASE);
    }
    return snap;
}

int vkb_emu_faked(const char *t)
{
    const char *fake = fake_list();
    return fake && token(fake, t);
}

static int env_off(const char *name)
{
    const char *v = vkb_srv_env(name);
    return v && !strcmp(v, "0");
}

/* Feature tokens of VKBRIDGE_FAKE_MISSING and the driver extensions they stand for. */
static const struct {
    const char *token, *ext[2];
} fake_exts[] = {
    {"divisor", {"VK_EXT_vertex_attribute_divisor", "VK_KHR_vertex_attribute_divisor"}},
    {"depthclip", {"VK_EXT_depth_clip_enable", NULL}},
    {"maint5", {"VK_KHR_maintenance5", NULL}},
    {"maint6", {"VK_KHR_maintenance6", NULL}},
    {"push", {"VK_KHR_push_descriptor", NULL}},
    {"robustness2", {"VK_EXT_robustness2", "VK_KHR_robustness2"}},
    {"loadstorenone", {"VK_KHR_load_store_op_none", NULL}},
    {"dynrend", {"VK_KHR_dynamic_rendering", NULL}},
    {"vidyn", {"VK_EXT_vertex_input_dynamic_state", NULL}},
    {"eds", {"VK_EXT_extended_dynamic_state", "VK_EXT_extended_dynamic_state2"}},
    {"timeline", {"VK_KHR_timeline_semaphore", NULL}},
    {"imageless", {"VK_KHR_imageless_framebuffer", NULL}},
    {"membudget", {"VK_EXT_memory_budget", NULL}},
    {"drmmod", {"VK_EXT_image_drm_format_modifier", NULL}},
};

/* A driver extension the clients are not shown: named in VKBRIDGE_FAKE_MISSING (as itself or
 * through a feature token above) or in VKBRIDGE_SERVER_HIDE_EXTS (same snapshot rules; the
 * client's own VKBRIDGE_HIDE_EXTS is separate). What an emulation offers in its place the client
 * adds itself. */
static const char *hide_list(void)
{
    static const char *snap;
    static int taken;
    if (!__atomic_load_n(&taken, __ATOMIC_ACQUIRE)) {
        const char *v = vkb_srv_env("VKBRIDGE_SERVER_HIDE_EXTS");
        snap = v && *v ? strdup(v) : NULL;
        __atomic_store_n(&taken, 1, __ATOMIC_RELEASE);
    }
    return snap;
}

/*
 * Steam mode's black screen on Arm job-manager Malis below r54 whose driver offers VK_EXT_extended_dynamic_state
 * (Galaxy A16, Tab S9 FE, F15, A54 on r38p1, Vulkan 1.3; the RG556 on r40p0;
 * Galaxy S10 / Note10+ phones on the r38p1 beta at Vulkan 1.1; the Immortalis-G715 (CSF) on the same r38p1
 * driver; the gate: server_apicap.c vkb_black_gate). Every draw Zink makes there (Xwayland's
 * glamor, Steam's own window) leaves its target black, while what is uploaded (a pixmap written by a
 * copy) keeps its picture; only clears land., Tab S9 FE, r38p1, 2026-10-28:
 * Vulkan 1.1 for Steam's processes alone, dynamic rendering as render passes alone, and
 * synchronization2 hidden alone each stayed black; VK_EXT_extended_dynamic_state hidden from them
 * (with dynamic rendering as render passes, as on the Galaxy S21 whose Vulkan 1.1 driver has neither)
 * showed Steam's sign-in screen, and the bridge's own check read Xwayland's buffers lit (4 of 4).
 * So on the gate (vkb_black_gate) by default: VK_EXT_extended_dynamic_state is not offered (Zink then
 * sets that state in its pipelines; at Vulkan 1.3 it is core, so games shown 1.3 are not affected) and
 * dynamic rendering is emulated with render passes (server_emu_dynrend.c, which also gives Zink
 * vkCmdBindVertexBuffers2 without the extension). Decided once, at the self-test.
 * VKBRIDGE_A1_ZINK=0 turns it off, =1 turns it on anywhere.
 * Per client (vkb_emu_a1_for): Zink and Steam mode's own processes get it; any other client (DXVK,
 * vkd3d, a native Vulkan game) keeps the driver's VK_EXT_extended_dynamic_state and, where the driver
 * has it, its own dynamic rendering, as before the fix. VKBRIDGE_A1_ZINK=1 gives it to every client.
 */
static int a1_on, a1_forced;
/* the driver has dynamic rendering of its own: the render-pass emulation is there for the A1 fix only */
static int a1_dynrend_native;
/* In-process (the Vulkan layer): the one process it serves. The gate is for Steam mode's own
 * processes there; a game's process gets the driver's dynamic rendering unless VKBRIDGE_A1_ZINK=1. */
static int a1_layer, a1_layer_steam;
static char a1_layer_comm[32];

void vkb_emu_a1_layer(const char *comm)
{
    snprintf(a1_layer_comm, sizeof(a1_layer_comm), "%s", comm ? comm : "");
    a1_layer_steam = vkb_steam_own_process(a1_layer_comm);
    __atomic_store_n(&a1_layer, 1, __ATOMIC_RELEASE);
}

static int a1_decide(const vkb_dispatch *idt, VkPhysicalDevice pd)
{
    const char *v = vkb_srv_env("VKBRIDGE_A1_ZINK");
    int on;
    const char *why = "VKBRIDGE_A1_ZINK=1";
    if (v && !strcmp(v, "0")) on = 0;
    else if (v && !strcmp(v, "1")) on = 1, __atomic_store_n(&a1_forced, 1, __ATOMIC_RELEASE);
    else if (__atomic_load_n(&a1_layer, __ATOMIC_ACQUIRE) && !a1_layer_steam) {
        on = 0;
        VKB_ONCE(VKB_LOG_INFO, "a1: off in the layer for %s, not one of Steam mode's processes (VKBRIDGE_A1_ZINK=1 turns it on)",
                 a1_layer_comm[0] ? a1_layer_comm : "this process");
    } else {
        static vkb_srv_table probe; /* the gate reads the driver through it */
        probe.real = *idt;
        probe.api_version = VK_API_VERSION_1_3;
        on = vkb_black_gate(&probe, pd, &why);
    }
    if (on)
        VKB_ONCE(VKB_LOG_INFO, "a1: VK_EXT_extended_dynamic_state not offered and dynamic rendering made as render passes for Zink "
                 "and Steam mode's processes (%s; VKBRIDGE_A1_ZINK=0 turns it off, =1 gives it to every client)", why);
    __atomic_store_n(&a1_on, on, __ATOMIC_RELEASE);
    return on;
}

/* The A1 fix for this client: Zink's instances and Steam mode's own processes, every client with
 * VKBRIDGE_A1_ZINK=1; NULL (a server-wide question, as promotion's) is answered as on. */
int vkb_emu_a1_for(const vkb_srv_table *t)
{
    if (!__atomic_load_n(&a1_on, __ATOMIC_ACQUIRE)) return 0;
    /* the layer serves one process and has decided for it (vkb_emu_a1_layer) */
    if (__atomic_load_n(&a1_forced, __ATOMIC_ACQUIRE) || __atomic_load_n(&a1_layer, __ATOMIC_ACQUIRE) || !t) return 1;
    const vkb_srv_table *inst = t->is_device && t->parent ? t->parent : t;
    if (inst->zink) return 1;
    const vkb_srv_proc *pr = inst->proc ? inst->proc : t->proc;
    return pr && vkb_steam_own_process(pr->comm);
}

/* The emulations a client outside the A1 fix goes without: the render-pass one where the driver has
 * dynamic rendering of its own. */
uint32_t vkb_emu_a1_not_for(const vkb_srv_table *t)
{
    if (!__atomic_load_n(&a1_on, __ATOMIC_ACQUIRE) || !__atomic_load_n(&a1_dynrend_native, __ATOMIC_ACQUIRE) ||
        vkb_emu_a1_for(t))
        return 0;
    return VKB_EMU_DYN_RENDER;
}

int vkb_emu_ext_hidden_for(const vkb_srv_table *t, const char *name)
{
    if (__atomic_load_n(&a1_on, __ATOMIC_ACQUIRE) && !vkb_emu_a1_for(t)) {
        if (!strcmp(name, "VK_EXT_extended_dynamic_state")) return vkb_emu_ext_hidden_by_env(name);
        if (!strcmp(name, "VK_KHR_dynamic_rendering") && __atomic_load_n(&a1_dynrend_native, __ATOMIC_ACQUIRE))
            return vkb_emu_ext_hidden_by_env(name);
    }
    return vkb_emu_ext_hidden(name);
}

int vkb_emu_ext_hidden(const char *name)
{
    /* the emulated VK_KHR_dynamic_rendering is added by the client, as for VKBRIDGE_FAKE_MISSING=dynrend */
    if (__atomic_load_n(&a1_on, __ATOMIC_ACQUIRE) &&
        (!strcmp(name, "VK_EXT_extended_dynamic_state") || !strcmp(name, "VK_KHR_dynamic_rendering")))
        return 1;
    return vkb_emu_ext_hidden_by_env(name);
}

int vkb_emu_ext_hidden_by_env(const char *name)
{
    const char *hide = hide_list(), *fake = fake_list();
    if (hide && token(hide, name)) return 1;
    if (!fake) return 0;
    if (token(fake, name)) return 1;
    for (size_t i = 0; i < sizeof(fake_exts) / sizeof(fake_exts[0]); i++)
        if (token(fake, fake_exts[i].token))
            for (int j = 0; j < 2; j++)
                if (fake_exts[i].ext[j] && !strcmp(fake_exts[i].ext[j], name)) return 1;
    return 0;
}

/*
 * VKBRIDGE_HIDE_CALIBRATED_TS: VK_EXT_calibrated_timestamps (and its KHR promotion) hidden from a
 * game. GameNative's wrapper hides the EXT name on every Arm device (GameNative/mesa wrapper-25,
 * wrapper_physical_device.c), with no reason given in its code or history, and Lee Gao's wrapper
 * does not; no failure with it is known here, so it is opt-in, per game through a preset
 * (server_presets.c): "1" hides both names, "ext" the EXT name only (as GameNative does, which
 * leaves the same entry points under the KHR name). Read on the client's connection thread at each
 * enumeration, so that game's preset applies.
 */
static int calts_hidden(const char *name)
{
    if (strcmp(name, "VK_EXT_calibrated_timestamps") && strcmp(name, "VK_KHR_calibrated_timestamps")) return 0;
    const char *v = vkb_srv_env("VKBRIDGE_HIDE_CALIBRATED_TS");
    if (!v || !*v || !strcmp(v, "0")) return 0;
    if (!strcmp(v, "ext")) return !strcmp(name, "VK_EXT_calibrated_timestamps");
    return 1;
}

int vkb_emu_hiding_exts(void)
{
    return hide_list() != NULL || fake_list() != NULL || __atomic_load_n(&a1_on, __ATOMIC_ACQUIRE);
}

/*
 * Zink on Samsung's Xclipse driver (Galaxy A56, Xclipse 540, driver 24.0.471, v0.5.4.2 rc2 on Remote
 * Test Lab, 2026-10-28): Steam's sign-in screen showed solid white bars below the first letters of
 * its text and no QR code, the same in every capture; the A54 (Mali) drew it clean, and the host
 * (RADV under the bridge, with the A56's memory sharing, safe-mode errata, missing BC/maintenance6
 * and its driverID imitated) draws the same page right. Samsung's driver is AMD's (driverUUID
 * "AMD-LINUX-DRV"), but it reports VK_DRIVER_ID_SAMSUNG_PROPRIETARY, so Zink skips what it does
 * on AMD's own driver (zink_screen.c init_driver_workarounds): no VK_KHR_push_descriptor and no
 * VK_EXT_extended_dynamic_state2 there, and without EDS2 Zink takes neither EDS3 nor
 * VK_EXT_vertex_input_dynamic_state. Zink on the A56 drove all four, a set it never uses on AMD's
 * driver. On the A56, rc4) leaving out EDS2 alone drew the screen clean and
 * leaving out push descriptors alone did not, so Zink is not shown EDS2 on Samsung's driver: those
 * states go in its pipelines, as on AMD's; push descriptors stay offered.
 * Samsung's SPAL 25.x drivers (driverVersion 25.x: 0x06401362 = 25.1.866 on the Galaxy S26 FE's
 * Xclipse 950, 0x06403003 / 0x06403015 = 25.3.3 / 25.3.21 on the S24+, S25 FE, A56 and A55 with
 * Android 17): Xwayland's first composite of Steam's window never ended. The server thread spun on a
 * CPU inside the driver's vkCmdPushDescriptorSetWithTemplate while replaying Xwayland's command
 * buffer at vkEndCommandBuffer ("inside vkbPushDescRaw, command 25 of 40", S26 FE on Remote Test
 * Lab, 2 of 2 runs); with push descriptors left out as well, Steam's sign-in drew, 2 of 2. Every
 * 24.x driver seen (0x0600021b = 24.0.539, 0x06000230 = 24.0.560) draws with them, so on 25.x
 * (and later) Zink is shown neither: it then uses ordinary descriptor sets, as on AMD's own driver.
 * Only Zink instances (Xwayland, Steam and its web helper, OpenGL games); DXVK, vkd3d-proton and
 * gamescope see the driver's list. VKBRIDGE_XCLIPSE_ZINK=0 turns it off, =1 turns on the driver's
 * set on any driver (host tests: EDS2, both on SPAL 25.x), =eds2 leaves out EDS2 only (on any
 * driver, SPAL 25.x included), =push leaves out push descriptors as well, on any driver (AMD's set).
 * Decided per enumeration (the driverID is remembered per GPU).
 */
static const char *const xclipse_zink_hidden[] = {"VK_KHR_push_descriptor", "VK_EXT_extended_dynamic_state2"};

/* Which of the two are left out: bit 0 push descriptors, bit 1 EDS2 (0: none) */
#define XCLIPSE_SPAL_MAJOR 25u /* Samsung's driverVersion major from which push descriptors are left out too */

static int xclipse_zink(const vkb_srv_table *t, const vkb_srv_table *inst, VkPhysicalDevice pd)
{
    if (!inst || !inst->zink) return 0;
    const char *v = vkb_srv_env("VKBRIDGE_XCLIPSE_ZINK");
    if (v && !strcmp(v, "0")) return 0;
    int forced = v && (!strcmp(v, "1") || !strcmp(v, "push") || !strcmp(v, "eds2"));
    int samsung = vkb_driver_id(&t->real, pd, inst->api_version ? inst->api_version : VK_API_VERSION_1_1) == VK_DRIVER_ID_SAMSUNG_PROPRIETARY;
    if (!forced && !samsung) return 0;
    uint32_t ver = 0;
    if (samsung) {
        VkPhysicalDeviceProperties p;
        t->real.vkGetPhysicalDeviceProperties(pd, &p);
        ver = p.driverVersion;
    }
    int spal = samsung && VK_VERSION_MAJOR(ver) >= XCLIPSE_SPAL_MAJOR;
    int m = v && !strcmp(v, "push") ? 3 : v && !strcmp(v, "eds2") ? 2 : spal ? 3 : 2;
    if (spal && m == 3 && (!v || !strcmp(v, "1")))
        VKB_ONCE(VKB_LOG_INFO,
                 "xclipse: VK_EXT_extended_dynamic_state2 and VK_KHR_push_descriptor not offered to Zink (Samsung's SPAL driver "
                 "%u.%u.%u, driverVersion 0x%08x: Xwayland's first command buffer never ended with push descriptors on it; "
                 "VKBRIDGE_XCLIPSE_ZINK=0 turns it off, =eds2 offers push descriptors again)",
                 VK_VERSION_MAJOR(ver), VK_VERSION_MINOR(ver), VK_VERSION_PATCH(ver), ver);
    else
        VKB_ONCE(VKB_LOG_INFO, "xclipse: %s not offered to Zink (%s; VKBRIDGE_XCLIPSE_ZINK=0 turns it off)",
                 m == 3 ? "VK_EXT_extended_dynamic_state2 and VK_KHR_push_descriptor" : "VK_EXT_extended_dynamic_state2",
                 v && strcmp(v, "1") ? "VKBRIDGE_XCLIPSE_ZINK" : v ? "VKBRIDGE_XCLIPSE_ZINK=1" : "Samsung's driver");
    return m;
}

/* The device extensions a client sees, without the hidden ones (vkb_emu_ext_hidden). */
static VKAPI_ATTR VkResult VKAPI_CALL hide_EnumerateDeviceExtensionProperties(VkPhysicalDevice pd, const char *layer, uint32_t *count,
                                                                              VkExtensionProperties *props)
{
    vkb_srv_table *t = vkb_srv_current_table();
    if (!t || layer) return t ? t->real.vkEnumerateDeviceExtensionProperties(pd, layer, count, props) : VK_ERROR_INITIALIZATION_FAILED;
    uint32_t n = 0;
    VkResult r = t->real.vkEnumerateDeviceExtensionProperties(pd, NULL, &n, NULL);
    if (r != VK_SUCCESS) return r;
    VkExtensionProperties *all = calloc(n ? n : 1, sizeof(*all));
    if (!all) return VK_ERROR_OUT_OF_HOST_MEMORY;
    r = t->real.vkEnumerateDeviceExtensionProperties(pd, NULL, &n, all);
    if (r < 0) {
        free(all);
        return r;
    }
    uint32_t kept = 0;
    const char *erratum = vkb_errata_hidden_ext(t, pd);
    const vkb_srv_table *inst = t->is_device ? t->parent : t;
    /* Zink gets VK_EXT_vertex_input_dynamic_state on every driver (server_vidyn.c): the driver's,
     * or the server's in its place; and no graphics pipeline libraries where the server makes
     * pipeline variants (a library's vertex input cannot be made static). */
    int vidyn = vkb_vidyn_mode(inst, pd), no_gpl = vidyn && vkb_vidyn_variants(inst, pd);
    /* With that off (VKBRIDGE_EMU_VIDYN=0), Zink on a driver that needs the packed vertex format
     * emulations: its vertex formats at pipeline creation, where the vertex shader can be fitted to
     * them (vkb_emu_bgr10_for). */
    const vkb_pd_knowledge *k = inst && inst->zink && !vidyn ? vkb_pd_lookup(&t->real, pd) : NULL;
    int hide_vi_dyn = k && (k->info.emu & (VKB_EMU_BGR10_VTX | VKB_EMU_UF11_VTX));
    int have_vi_dyn = 0, xz = xclipse_zink(t, inst, pd);
    /* ... and extended dynamic state 1 and 2 where the driver has no usable ones (vkb_eds_mode):
     * the server's in place of the driver's, and no EDS3 (Zink uses it only with EDS2, and the
     * server's variants make no EDS3 state static) */
    int eds = vkb_eds_mode(inst, pd);
    /* dma-buf memory over AHardwareBuffers: the driver's dma-buf and modifier extensions are not
     * shown (the client offers the emulation's own three, the modifier one with LINEAR only) */
    const vkb_pd_knowledge *dk = vkb_dab_on() ? vkb_pd_lookup(&t->real, pd) : NULL;
    int dab = (dk && (dk->info.emu & VKB_EMU_DMABUF_AHB)) || vkb_emu_faked("dmabufext"); /* host tests: the driver imitated without them */
    for (uint32_t i = 0; i < n; i++) {
        const char *e = all[i].extensionName;
        if (dab && vkb_dab_hides(e)) continue;
        int is_vi = !strcmp(e, "VK_EXT_vertex_input_dynamic_state");
        if (eds && !strncmp(e, "VK_EXT_extended_dynamic_state", 29)) continue; /* the server's below */
        if (is_vi && vidyn == VKB_VIDYN_EMULATED) continue; /* the server's below */
        if (is_vi && vidyn == VKB_VIDYN_NATIVE) {
            all[kept++] = all[i], have_vi_dyn = 1;
            continue;
        }
        if (((xz & 1) && !strcmp(e, xclipse_zink_hidden[0])) || ((xz & 2) && !strcmp(e, xclipse_zink_hidden[1]))) continue;
        if (!vkb_emu_ext_hidden_for(inst, e) && !(erratum && !strcmp(e, erratum)) && !calts_hidden(e) && !(hide_vi_dyn && is_vi) &&
            !(no_gpl && !strcmp(e, "VK_EXT_graphics_pipeline_library")))
            all[kept++] = all[i];
    }
    if (vidyn == VKB_VIDYN_EMULATED || (vidyn == VKB_VIDYN_NATIVE && !have_vi_dyn)) {
        VkExtensionProperties *grown = realloc(all, (n + 1) * sizeof(*all));
        if (grown) {
            all = grown;
            memset(&all[kept], 0, sizeof(all[kept]));
            snprintf(all[kept].extensionName, sizeof(all[kept].extensionName), "VK_EXT_vertex_input_dynamic_state");
            all[kept++].specVersion = VK_EXT_VERTEX_INPUT_DYNAMIC_STATE_SPEC_VERSION;
        }
    }
    if (eds) {
        VkExtensionProperties *grown = realloc(all, (kept + 2) * sizeof(*all));
        if (grown) {
            all = grown;
            memset(&all[kept], 0, 2 * sizeof(all[kept]));
            snprintf(all[kept].extensionName, sizeof(all[kept].extensionName), "VK_EXT_extended_dynamic_state");
            all[kept++].specVersion = VK_EXT_EXTENDED_DYNAMIC_STATE_SPEC_VERSION;
            snprintf(all[kept].extensionName, sizeof(all[kept].extensionName), "VK_EXT_extended_dynamic_state2");
            all[kept++].specVersion = VK_EXT_EXTENDED_DYNAMIC_STATE_2_SPEC_VERSION;
        }
        VKB_ONCE(VKB_LOG_INFO, "emulation: VK_EXT_extended_dynamic_state and _state2 offered to Zink: the server's, their states "
                               "made static in pipeline variants (VKBRIDGE_EMU_EDS=0 turns it off)");
    }
    if (hide_vi_dyn) VKB_ONCE(VKB_LOG_INFO, "emulation: VK_EXT_vertex_input_dynamic_state hidden from Zink (packed vertex fetch emulated)");
    if (vidyn)
        VKB_ONCE(VKB_LOG_INFO, "emulation: VK_EXT_vertex_input_dynamic_state offered to Zink: %s%s",
                 vidyn == VKB_VIDYN_EMULATED ? "the server's (not in the driver)" : "the driver's",
                 no_gpl ? "; graphics pipeline libraries hidden from it (pipeline variants)" : "");
    if (!props) {
        *count = kept;
        free(all);
        return VK_SUCCESS;
    }
    uint32_t w = *count < kept ? *count : kept;
    memcpy(props, all, w * sizeof(*props));
    *count = w;
    free(all);
    return w < kept ? VK_INCOMPLETE : VK_SUCCESS;
}

/* VKBRIDGE_FAKE_MISSING=planarext (host tests): the Mali-G925's refusal of
 * VK_IMAGE_CREATE_EXTENDED_USAGE_BIT on multi-planar (YCbCr) formats, which DXVK sets on every NV12
 * texture: the format queries answer VK_ERROR_FORMAT_NOT_SUPPORTED, image creation fails
 * (driver_create_image). The client takes the flag off where the format covers the usage
 * (client/emu.c, vkb_emu_planar_ext_usage). */
int vkb_emu_planar_ext_refused(VkFormat f, VkImageCreateFlags flags)
{
    static int fake = -1;
    if (fake < 0) fake = vkb_emu_faked("planarext");
    if (!fake || !(flags & VK_IMAGE_CREATE_EXTENDED_USAGE_BIT)) return 0;
    return vkb_is_multiplanar(f);
}

static PFN_vkGetPhysicalDeviceImageFormatProperties planar_next1;
static PFN_vkGetPhysicalDeviceImageFormatProperties2 planar_next2;

static VKAPI_ATTR VkResult VKAPI_CALL planar_GetPhysicalDeviceImageFormatProperties(VkPhysicalDevice pd, VkFormat format, VkImageType type,
                                                                                   VkImageTiling tiling, VkImageUsageFlags usage,
                                                                                   VkImageCreateFlags flags, VkImageFormatProperties *props)
{
    if (vkb_emu_planar_ext_refused(format, flags)) {
        memset(props, 0, sizeof(*props));
        return VK_ERROR_FORMAT_NOT_SUPPORTED;
    }
    return planar_next1(pd, format, type, tiling, usage, flags, props);
}

static VKAPI_ATTR VkResult VKAPI_CALL planar_GetPhysicalDeviceImageFormatProperties2(VkPhysicalDevice pd,
                                                                                    const VkPhysicalDeviceImageFormatInfo2 *info,
                                                                                    VkImageFormatProperties2 *props)
{
    if (vkb_emu_planar_ext_refused(info->format, info->flags)) {
        memset(&props->imageFormatProperties, 0, sizeof(props->imageFormatProperties));
        return VK_ERROR_FORMAT_NOT_SUPPORTED;
    }
    return planar_next2(pd, info, props);
}

/* VKBRIDGE_FAKE_MISSING=dmabufmod (host tests): the refusal Arm's r32p1 (Mali-G77, Retroid Pocket 4
 * Pro) most likely gives gamescope. Its DRM-modifier image query with DMA_BUF external
 * memory is answered VK_ERROR_FORMAT_NOT_SUPPORTED when the image is a storage image or has a mutable
 * format (gamescope's flippable images: BGRA8, MUTABLE_FORMAT with a UNORM / SRGB list), at every
 * modifier: DroidDeck's compositor advertises LINEAR only, the desktop's many more, and gamescope
 * must find none of them exportable here as it found none there. The same query for an RGBA8 sampled
 * colour attachment (the server's own export check, vkb_emu_detect) passes, as it did there.
 * Creating such an image with a modifier list or an explicit modifier (gamescope's imports) is
 * refused too (driver_create_image). */
int vkb_emu_dmabufmod_refused(VkImageTiling tiling, VkImageUsageFlags usage, VkImageCreateFlags flags, const void *chain)
{
    static int fake = -1;
    if (fake < 0) fake = vkb_emu_faked("dmabufmod");
    if (!fake || tiling != VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT) return 0;
    if (!(usage & VK_IMAGE_USAGE_STORAGE_BIT) && !(flags & VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT)) return 0;
    int dmabuf = 0, mod = 0;
    for (const VkBaseInStructure *b = chain; b; b = b->pNext) {
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_IMAGE_FORMAT_INFO)
            dmabuf |= ((const VkPhysicalDeviceExternalImageFormatInfo *)b)->handleType == VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT;
        if (b->sType == VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO)
            dmabuf |= (((const VkExternalMemoryImageCreateInfo *)b)->handleTypes & VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT) != 0;
        mod |= b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_DRM_FORMAT_MODIFIER_INFO_EXT ||
               b->sType == VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_LIST_CREATE_INFO_EXT ||
               b->sType == VK_STRUCTURE_TYPE_IMAGE_DRM_FORMAT_MODIFIER_EXPLICIT_CREATE_INFO_EXT;
    }
    return dmabuf && mod;
}

static PFN_vkGetPhysicalDeviceImageFormatProperties2 dmabufmod_next2;

static VKAPI_ATTR VkResult VKAPI_CALL dmabufmod_GetPhysicalDeviceImageFormatProperties2(VkPhysicalDevice pd,
                                                                                       const VkPhysicalDeviceImageFormatInfo2 *info,
                                                                                       VkImageFormatProperties2 *props)
{
    if (vkb_emu_dmabufmod_refused(info->tiling, info->usage, info->flags, info->pNext)) {
        memset(&props->imageFormatProperties, 0, sizeof(props->imageFormatProperties));
        return VK_ERROR_FORMAT_NOT_SUPPORTED;
    }
    return dmabufmod_next2(pd, info, props);
}

/* VKBRIDGE_FAKE_MISSING=linearstorage (host tests): Arm's r18p0 (Mali-G52, HUAWEI AQM-AL10, a player log) most
 * likely refuses a LINEAR-tiling image with storage usage: gamescope's LINEAR-modifier query (BGRA8,
 * SAMPLED | STORAGE | TRANSFER_SRC, MUTABLE_FORMAT) was answered VK_ERROR_FORMAT_NOT_SUPPORTED by the
 * driver while LINEAR images of Zink's usage (0x6, 0x97) were made. Imitated at the driver boundary
 * (the table the bridge's own calls use, beneath the dma-buf layers): the format queries and
 * vkCreateImage (driver_create_image) refuse LINEAR with the storage bit. */
int vkb_emu_linearstorage_refused(VkImageTiling tiling, VkImageUsageFlags usage)
{
    static int fake = -1;
    if (fake < 0) fake = vkb_emu_faked("linearstorage");
    return fake && tiling == VK_IMAGE_TILING_LINEAR && (usage & VK_IMAGE_USAGE_STORAGE_BIT);
}

static PFN_vkGetPhysicalDeviceImageFormatProperties linstor_next1;
static PFN_vkGetPhysicalDeviceImageFormatProperties2 linstor_next2;

static VKAPI_ATTR VkResult VKAPI_CALL linstor_GetPhysicalDeviceImageFormatProperties(VkPhysicalDevice pd, VkFormat format, VkImageType type,
                                                                                    VkImageTiling tiling, VkImageUsageFlags usage,
                                                                                    VkImageCreateFlags flags, VkImageFormatProperties *props)
{
    if (vkb_emu_linearstorage_refused(tiling, usage)) {
        memset(props, 0, sizeof(*props));
        return VK_ERROR_FORMAT_NOT_SUPPORTED;
    }
    return linstor_next1(pd, format, type, tiling, usage, flags, props);
}

static VKAPI_ATTR VkResult VKAPI_CALL linstor_GetPhysicalDeviceImageFormatProperties2(VkPhysicalDevice pd,
                                                                                     const VkPhysicalDeviceImageFormatInfo2 *info,
                                                                                     VkImageFormatProperties2 *props)
{
    if (vkb_emu_linearstorage_refused(info->tiling, info->usage)) {
        memset(&props->imageFormatProperties, 0, sizeof(props->imageFormatProperties));
        return VK_ERROR_FORMAT_NOT_SUPPORTED;
    }
    return linstor_next2(pd, info, props);
}

/* at instance creation, before the dispatch tables are copied: wraps the driver's own queries */
void vkb_emu_linearstorage_instance_init(vkb_srv_table *t)
{
    if (!vkb_emu_faked("linearstorage")) return;
    if (t->real.vkGetPhysicalDeviceImageFormatProperties && t->real.vkGetPhysicalDeviceImageFormatProperties != linstor_GetPhysicalDeviceImageFormatProperties) {
        linstor_next1 = t->real.vkGetPhysicalDeviceImageFormatProperties;
        t->real.vkGetPhysicalDeviceImageFormatProperties = linstor_GetPhysicalDeviceImageFormatProperties;
    }
    if (t->real.vkGetPhysicalDeviceImageFormatProperties2 && t->real.vkGetPhysicalDeviceImageFormatProperties2 != linstor_GetPhysicalDeviceImageFormatProperties2) {
        linstor_next2 = t->real.vkGetPhysicalDeviceImageFormatProperties2;
        t->real.vkGetPhysicalDeviceImageFormatProperties2 = linstor_GetPhysicalDeviceImageFormatProperties2;
    }
    VKB_ONCE(VKB_LOG_INFO, "imitating r18p0's refusal of LINEAR images with storage usage (VKBRIDGE_FAKE_MISSING=linearstorage)");
}

/* VKBRIDGE_FAKE_MISSING=pvmutable (host tests): PowerVR's answer on a Pixel 10 Pro XL (DXT-48-1536, driver
 * 25.1@6794074, a player log session.log): gamescope's query for its flippable image, B8G8R8A8_UNORM, 2D,
 * DRM-format-modifier tiling, usage 0x6, MUTABLE_FORMAT with a 2-format view list, DMA_BUF, came back
 * VK_ERROR_FORMAT_NOT_SUPPORTED for the LINEAR modifier and for 0x00ffffffffffffff alike, so gamescope had no
 * modifier left and aborted ("modifiers.size > 0", rendervulkan.cpp:2272). Imitated at the driver boundary
 * (beneath every layer, as linearstorage): a 2D RGBA8 / BGRA8 (UNORM or sRGB) MUTABLE_FORMAT query with DMA_BUF
 * and LINEAR tiling or any DRM format modifier is refused; the images themselves are made as the driver makes
 * them (PowerVR makes, exports and imports that image: the refusal is the query's alone). */
int vkb_emu_pvmutable_refused(const VkPhysicalDeviceImageFormatInfo2 *info)
{
    static int fake = -1;
    if (fake < 0) fake = vkb_emu_faked("pvmutable");
    if (!fake || !info || info->type != VK_IMAGE_TYPE_2D || !(info->flags & VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT)) return 0;
    switch (info->format) {
    case VK_FORMAT_R8G8B8A8_UNORM:
    case VK_FORMAT_R8G8B8A8_SRGB:
    case VK_FORMAT_B8G8R8A8_UNORM:
    case VK_FORMAT_B8G8R8A8_SRGB:
        break;
    default:
        return 0;
    }
    int dmabuf = 0, mod = 0;
    for (const VkBaseInStructure *b = info->pNext; b; b = b->pNext) {
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_IMAGE_FORMAT_INFO)
            dmabuf |= ((const VkPhysicalDeviceExternalImageFormatInfo *)b)->handleType == VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT;
        else if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_DRM_FORMAT_MODIFIER_INFO_EXT)
            mod = 1;
    }
    return dmabuf && (info->tiling == VK_IMAGE_TILING_LINEAR || (info->tiling == VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT && mod));
}

static PFN_vkGetPhysicalDeviceImageFormatProperties2 pvmut_next2;

static VKAPI_ATTR VkResult VKAPI_CALL pvmut_GetPhysicalDeviceImageFormatProperties2(VkPhysicalDevice pd, const VkPhysicalDeviceImageFormatInfo2 *info,
                                                                                   VkImageFormatProperties2 *props)
{
    if (vkb_emu_pvmutable_refused(info)) {
        memset(&props->imageFormatProperties, 0, sizeof(props->imageFormatProperties));
        return VK_ERROR_FORMAT_NOT_SUPPORTED;
    }
    return pvmut_next2(pd, info, props);
}

/* at instance creation, before the dispatch tables are copied: wraps the driver's own query */
void vkb_emu_pvmutable_instance_init(vkb_srv_table *t)
{
    if (!vkb_emu_faked("pvmutable")) return;
    if (t->real.vkGetPhysicalDeviceImageFormatProperties2 && t->real.vkGetPhysicalDeviceImageFormatProperties2 != pvmut_GetPhysicalDeviceImageFormatProperties2) {
        pvmut_next2 = t->real.vkGetPhysicalDeviceImageFormatProperties2;
        t->real.vkGetPhysicalDeviceImageFormatProperties2 = pvmut_GetPhysicalDeviceImageFormatProperties2;
    }
    VKB_ONCE(VKB_LOG_INFO, "imitating PowerVR's refusal of mutable-format LINEAR / DRM-modifier dma-buf RGBA8 / BGRA8 image queries (VKBRIDGE_FAKE_MISSING=pvmutable)");
}

/* depthClamp (VKB_EMU_DEPTH_CLAMP) is reported here as well as by the client (client/emu.c), so a
 * guest whose client library predates the flag sees it too. */
static PFN_vkGetPhysicalDeviceFeatures clamp_next1;
static PFN_vkGetPhysicalDeviceFeatures2 clamp_next2;

static int clamp_on(VkPhysicalDevice pd)
{
    vkb_srv_table *t = vkb_srv_current_table();
    const vkb_pd_knowledge *k = t ? vkb_pd_lookup(&t->real, pd) : NULL;
    return k && (k->info.emu & VKB_EMU_DEPTH_CLAMP);
}

static VKAPI_ATTR void VKAPI_CALL clamp_GetPhysicalDeviceFeatures(VkPhysicalDevice pd, VkPhysicalDeviceFeatures *f)
{
    clamp_next1(pd, f);
    if (clamp_on(pd)) f->depthClamp = VK_TRUE;
}

/* Also the end of the version promotion's own vkGetPhysicalDeviceFeatures2 (server_promote.c), which
 * asks the driver directly. */
void vkb_emu_report_features2(VkPhysicalDevice pd, VkPhysicalDeviceFeatures2 *f)
{
    if (clamp_on(pd)) f->features.depthClamp = VK_TRUE;
    for (VkBaseOutStructure *b = (VkBaseOutStructure *)f->pNext; b; b = b->pNext) {
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROTECTED_MEMORY_FEATURES)
            ((VkPhysicalDeviceProtectedMemoryFeatures *)b)->protectedMemory = VK_FALSE;
        else if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES)
            ((VkPhysicalDeviceVulkan11Features *)b)->protectedMemory = VK_FALSE;
    }
}

static VKAPI_ATTR void VKAPI_CALL clamp_GetPhysicalDeviceFeatures2(VkPhysicalDevice pd, VkPhysicalDeviceFeatures2 *f)
{
    clamp_next2(pd, f);
    vkb_emu_report_features2(pd, f);
}

void vkb_emu_instance_install(vkb_srv_table *t)
{
    if (vkb_emu_faked("dmabufmod") && t->dt.vkGetPhysicalDeviceImageFormatProperties2 &&
        t->dt.vkGetPhysicalDeviceImageFormatProperties2 != dmabufmod_GetPhysicalDeviceImageFormatProperties2) {
        dmabufmod_next2 = t->dt.vkGetPhysicalDeviceImageFormatProperties2;
        t->dt.vkGetPhysicalDeviceImageFormatProperties2 = dmabufmod_GetPhysicalDeviceImageFormatProperties2;
        VKB_ONCE(VKB_LOG_INFO, "imitating r32p1's refusal of DRM-modifier dma-buf storage / mutable images (VKBRIDGE_FAKE_MISSING=dmabufmod)");
    }
    if (vkb_emu_faked("planarext")) {
        if (t->dt.vkGetPhysicalDeviceImageFormatProperties) {
            planar_next1 = t->dt.vkGetPhysicalDeviceImageFormatProperties;
            t->dt.vkGetPhysicalDeviceImageFormatProperties = planar_GetPhysicalDeviceImageFormatProperties;
        }
        if (t->dt.vkGetPhysicalDeviceImageFormatProperties2) {
            planar_next2 = t->dt.vkGetPhysicalDeviceImageFormatProperties2;
            t->dt.vkGetPhysicalDeviceImageFormatProperties2 = planar_GetPhysicalDeviceImageFormatProperties2;
        }
        VKB_ONCE(VKB_LOG_INFO, "imitating Mali's refusal of extended usage on multi-planar formats (VKBRIDGE_FAKE_MISSING=planarext)");
    }
    /* always: fp16_hide (MK-20) decides per query whether 16-bit floats are offered */
    vkb_errata_fp16_instance_install(t);
    /* depthClamp (PR #31) over fp16_hide: fp16_hide installs only on the driver's own query (dt == real) */
    if (t->dt.vkGetPhysicalDeviceFeatures) {
        clamp_next1 = t->dt.vkGetPhysicalDeviceFeatures;
        t->dt.vkGetPhysicalDeviceFeatures = clamp_GetPhysicalDeviceFeatures;
    }
    if (t->dt.vkGetPhysicalDeviceFeatures2) {
        clamp_next2 = t->dt.vkGetPhysicalDeviceFeatures2;
        t->dt.vkGetPhysicalDeviceFeatures2 = clamp_GetPhysicalDeviceFeatures2;
    }
    if (!t->real.vkEnumerateDeviceExtensionProperties) return;
    /* always: the driver errata hide by GPU and driver version (vkb_errata_hidden_ext) */
    t->dt.vkEnumerateDeviceExtensionProperties = hide_EnumerateDeviceExtensionProperties;
    if (hide_list() || fake_list()) VKB_ONCE(VKB_LOG_INFO, "device extensions hidden from clients: VKBRIDGE_FAKE_MISSING=%s VKBRIDGE_SERVER_HIDE_EXTS=%s",
             fake_list() ? fake_list() : "", hide_list() ? hide_list() : "");
}

/* ------------------------------------------------------------------ robustness2 without its robust access */

/*
 * The Mali-G715 on r54p3 (Pixel 8 / 8 Pro / 8a, Android 17; driver 0x0d803000) has VK_EXT_robustness2
 * with nullDescriptor but neither robustBufferAccess2 nor robustImageAccess2. DXVK 3 requires
 * robustBufferAccess2 (dxvk_device_info.cpp, the robustness2 entries of the feature list) and drops
 * an adapter without it; with no adapter left its DXGI factory is never made, so every D3D9-12 game
 * fails at CreateDXGIFactory (E_FAIL): NieR's "No Graphic Memory", Dead Space's
 * "CreateDXGIFactory1(IDXGIFactory4) E_FAIL", Steam's d3ddriverquery64 exit code 1. vkd3d-proton
 * requires both (device.c, "Robustness2 features not supported").
 * The bridge reports them (VKB_EMU_ROBUST2_ACCESS) and, as for the full robustness2 emulation,
 * turns on the robustness the GPU has instead: core robustBufferAccess for robustBufferAccess2,
 * robustImageAccess (Vulkan 1.3 / VK_EXT_image_robustness) for robustImageAccess2. What differs:
 * an out-of-bounds read may give an in-bounds value rather than zero, and the bounds are the
 * descriptor's range rounded as robustBufferAccess allows. Null descriptors stay the driver's own.
 */
int vkb_emu_robust2_driver(const vkb_dispatch *dt, VkPhysicalDevice pd, VkBool32 *buf, VkBool32 *img, VkBool32 *null_desc)
{
    *buf = *img = *null_desc = VK_FALSE;
    if (!dt->vkGetPhysicalDeviceFeatures2) return 0;
    VkPhysicalDeviceRobustness2FeaturesEXT r2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_EXT};
    VkPhysicalDeviceFeatures2 f2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, &r2};
    dt->vkGetPhysicalDeviceFeatures2(pd, &f2);
    *buf = r2.robustBufferAccess2;
    *img = r2.robustImageAccess2;
    *null_desc = r2.nullDescriptor;
    return 1;
}

/* The app's robustness2 features in a device request (NULL: none) */
static VkPhysicalDeviceRobustness2FeaturesEXT *robust2_request(const VkDeviceCreateInfo *ci)
{
    for (const VkBaseInStructure *b = ci->pNext; b; b = b->pNext)
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_EXT) return (VkPhysicalDeviceRobustness2FeaturesEXT *)b;
    return NULL;
}

int vkb_emu_robust2_image_stand_in(vkb_srv_table *inst, VkPhysicalDevice pd, uint32_t emu, const VkDeviceCreateInfo *ci)
{
    if (!(emu & VKB_EMU_ROBUST2_ACCESS)) return 0;
    const VkPhysicalDeviceRobustness2FeaturesEXT *r = robust2_request(ci);
    if (!r || !r->robustImageAccess2) return 0;
    VkBool32 b, i, n;
    return vkb_emu_robust2_driver(&inst->real, pd, &b, &i, &n) && !i;
}

/*
 * VKBRIDGE_FAKE_MISSING=robust2access (host tests): that driver's robustness2 imitated. The feature
 * query answers robustBufferAccess2 and robustImageAccess2 false, and a device that asks for
 * either is refused with VK_ERROR_FEATURE_NOT_PRESENT, as a driver may.
 * VKBRIDGE_FAKE_MISSING=geomstreams (host tests): a driver with transform feedback but without
 * geometry streams (Mali-G720 r44p1, Galaxy Tab S10+). The query answers geometryStreams false,
 * and a device that asks for it is refused with VK_ERROR_FEATURE_NOT_PRESENT, as that driver does.
 * VKBRIDGE_FAKE_MISSING=drawparams (host tests): a driver without shaderDrawParameters (what 's
 * Mali-G78 r38p0 might be). The query answers it false in VkPhysicalDeviceShaderDrawParametersFeatures and
 * VkPhysicalDeviceVulkan11Features, and a device that asks for it in either is refused the same way.
 */
static struct {
    PFN_vkGetInstanceProcAddr gipa;
    PFN_vkGetPhysicalDeviceFeatures2 f2, f2khr;
    PFN_vkCreateDevice create;
    int r2, gs, dp;
} r2imit;

static void r2imit_clear(void *next)
{
    for (VkBaseOutStructure *b = next; b; b = b->pNext) {
        if (r2imit.r2 && b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_EXT) {
            VkPhysicalDeviceRobustness2FeaturesEXT *r = (VkPhysicalDeviceRobustness2FeaturesEXT *)b;
            r->robustBufferAccess2 = r->robustImageAccess2 = VK_FALSE;
        }
        if (r2imit.gs && b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT)
            ((VkPhysicalDeviceTransformFeedbackFeaturesEXT *)b)->geometryStreams = VK_FALSE;
        if (r2imit.dp && b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DRAW_PARAMETERS_FEATURES)
            ((VkPhysicalDeviceShaderDrawParametersFeatures *)b)->shaderDrawParameters = VK_FALSE;
        if (r2imit.dp && b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES)
            ((VkPhysicalDeviceVulkan11Features *)b)->shaderDrawParameters = VK_FALSE;
    }
}

static VKAPI_ATTR void VKAPI_CALL r2imit_GetPhysicalDeviceFeatures2(VkPhysicalDevice pd, VkPhysicalDeviceFeatures2 *f)
{
    r2imit.f2(pd, f);
    r2imit_clear(f->pNext);
}

static VKAPI_ATTR void VKAPI_CALL r2imit_GetPhysicalDeviceFeatures2KHR(VkPhysicalDevice pd, VkPhysicalDeviceFeatures2 *f)
{
    r2imit.f2khr(pd, f);
    r2imit_clear(f->pNext);
}

static VKAPI_ATTR VkResult VKAPI_CALL r2imit_CreateDevice(VkPhysicalDevice pd, const VkDeviceCreateInfo *ci, const VkAllocationCallbacks *a,
                                                          VkDevice *out)
{
    const VkPhysicalDeviceRobustness2FeaturesEXT *r = r2imit.r2 ? robust2_request(ci) : NULL;
    if (r && (r->robustBufferAccess2 || r->robustImageAccess2)) {
        VKB_WARN("imitated robustness2: device refused (robustBufferAccess2 %u, robustImageAccess2 %u asked; the driver has neither)",
                 r->robustBufferAccess2, r->robustImageAccess2);
        return VK_ERROR_FEATURE_NOT_PRESENT;
    }
    for (const VkBaseInStructure *b = ci->pNext; b && r2imit.gs; b = b->pNext)
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT &&
            ((const VkPhysicalDeviceTransformFeedbackFeaturesEXT *)b)->geometryStreams) {
            VKB_WARN("imitated transform feedback: device refused (geometryStreams asked; the driver lacks it)");
            return VK_ERROR_FEATURE_NOT_PRESENT;
        }
    for (const VkBaseInStructure *b = ci->pNext; b && r2imit.dp; b = b->pNext)
        if ((b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DRAW_PARAMETERS_FEATURES &&
             ((const VkPhysicalDeviceShaderDrawParametersFeatures *)b)->shaderDrawParameters) ||
            (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES &&
             ((const VkPhysicalDeviceVulkan11Features *)b)->shaderDrawParameters)) {
            VKB_WARN("imitated draw parameters: device refused (shaderDrawParameters asked; the driver lacks it)");
            return VK_ERROR_FEATURE_NOT_PRESENT;
        }
    return r2imit.create(pd, ci, a, out);
}

static VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL r2imit_GetInstanceProcAddr(VkInstance inst, const char *n)
{
    PFN_vkVoidFunction f = r2imit.gipa(inst, n);
    if (!f || !inst) return f;
    if (!strcmp(n, "vkGetPhysicalDeviceFeatures2")) {
        r2imit.f2 = (PFN_vkGetPhysicalDeviceFeatures2)f;
        return (PFN_vkVoidFunction)r2imit_GetPhysicalDeviceFeatures2;
    }
    if (!strcmp(n, "vkGetPhysicalDeviceFeatures2KHR")) {
        r2imit.f2khr = (PFN_vkGetPhysicalDeviceFeatures2)f;
        return (PFN_vkVoidFunction)r2imit_GetPhysicalDeviceFeatures2KHR;
    }
    if (!strcmp(n, "vkCreateDevice")) {
        r2imit.create = (PFN_vkCreateDevice)f;
        return (PFN_vkVoidFunction)r2imit_CreateDevice;
    }
    return f;
}

PFN_vkGetInstanceProcAddr vkb_emu_imitate_gipa(PFN_vkGetInstanceProcAddr gipa)
{
    r2imit.r2 = vkb_emu_faked("robust2access");
    r2imit.gs = vkb_emu_faked("geomstreams");
    r2imit.dp = vkb_emu_faked("drawparams");
    if (!r2imit.r2 && !r2imit.gs && !r2imit.dp) return gipa;
    r2imit.gipa = gipa;
    if (r2imit.r2) VKB_INFO("imitating the Mali-G715 r54p3's robustness2: nullDescriptor only (VKBRIDGE_FAKE_MISSING=robust2access)");
    if (r2imit.gs) VKB_INFO("imitating the Mali-G720 r44p1's transform feedback: no geometryStreams (VKBRIDGE_FAKE_MISSING=geomstreams)");
    if (r2imit.dp) VKB_INFO("imitating a driver without shaderDrawParameters (VKBRIDGE_FAKE_MISSING=drawparams)");
    return r2imit_GetInstanceProcAddr;
}

/* The driver offers VK_EXT_vertex_input_dynamic_state (VKBRIDGE_FAKE_MISSING=vidyn: as if not). */
int vkb_emu_driver_vi_dyn(const vkb_dispatch *d, VkPhysicalDevice pd)
{
    const char *fake = fake_list();
    if (fake && token(fake, "vidyn")) return 0;
    uint32_t n = 0;
    d->vkEnumerateDeviceExtensionProperties(pd, NULL, &n, NULL);
    VkExtensionProperties *e = calloc(n ? n : 1, sizeof(*e));
    if (!e) return 1;
    d->vkEnumerateDeviceExtensionProperties(pd, NULL, &n, e);
    int found = 0;
    for (uint32_t i = 0; i < n && !found; i++) found = !strcmp(e[i].extensionName, "VK_EXT_vertex_input_dynamic_state");
    free(e);
    return found;
}

/* The driver has extended dynamic state 1 and 2 that Zink may use: both extensions (or Vulkan 1.3,
 * where both are core), not imitated missing (VKBRIDGE_FAKE_MISSING=eds) and not taken away by the
 * A1 fix (a1_decide: on those drivers Zink's draws are lost when it uses the driver's EDS1). Where
 * this says no, Zink gets both from the server (server_vidyn.c, vkb_eds_mode). */
int vkb_emu_driver_eds(const vkb_dispatch *d, VkPhysicalDevice pd)
{
    if (vkb_emu_faked("eds") || __atomic_load_n(&a1_on, __ATOMIC_ACQUIRE)) return 0;
    VkPhysicalDeviceProperties p;
    d->vkGetPhysicalDeviceProperties(pd, &p);
    if (p.apiVersion >= VK_API_VERSION_1_3) return 1;
    uint32_t n = 0;
    d->vkEnumerateDeviceExtensionProperties(pd, NULL, &n, NULL);
    VkExtensionProperties *e = calloc(n ? n : 1, sizeof(*e));
    if (!e) return 1;
    d->vkEnumerateDeviceExtensionProperties(pd, NULL, &n, e);
    int one = 0, two = 0;
    for (uint32_t i = 0; i < n; i++) {
        one |= !strcmp(e[i].extensionName, "VK_EXT_extended_dynamic_state");
        two |= !strcmp(e[i].extensionName, "VK_EXT_extended_dynamic_state2");
    }
    free(e);
    return one && two;
}

/* Whether this instance's clients get VKB_EMU_BGR10_VTX (the GPU needing it is the caller's check):
 * where the driver offers VK_EXT_vertex_input_dynamic_state, only Zink, for which the vertex input
 * of vkCmdSetVertexInputEXT is made static in pipeline variants (server_vidyn.c), or from which the
 * extension is hidden (VKBRIDGE_EMU_VIDYN=0). */
int vkb_emu_bgr10_for(const vkb_srv_table *inst, VkPhysicalDevice pd)
{
    if (!inst) return 0;
    if (inst->zink) return 1;
    return !vkb_emu_driver_vi_dyn(&inst->real, pd);
}

/* Whether this instance's clients get the bridge's VK_EXT_memory_budget (VKB_EMU_MEM_BUDGET): DXVK's and
 * vkd3d-proton's, whose use of the budget is known (DXVK dxvk_adapter.cpp getMemoryHeapInfo and
 * dxvk_memory.cpp updateMemoryHeapBudgets; vkd3d-proton only logs it). Zink, gamescope and native
 * Vulkan games read heapUsage their own ways and keep the driver's list.
 * And only a process that started short of memory (vkb_srv_proc.start_short: less free than the safe-mode
 * default heap cap at its first query, server_presets.c heap_follow_free). With the extension DXVK keeps
 * 1% of the heap out of its own budget and asks for the budget every 500 ms on its submit thread (a
 * round trip); a process that started with enough memory, and every process on a device without the
 * default cap (more than 12800 MB of RAM, performance mode, an explicit VKBRIDGE_HEAP_MAX_MB), is not
 * offered it and runs exactly as before. The processes the system killed or that died short of memory
 * (player logs with 2850, 3507, 3045 and 3270 MB free at the start, under a 4096 MB cap) started so;
 * the owner's tablets: no cap on the 16 GB Ultra, 3 of 4 S10+ starts with 4096 MB free or more.
 * VKBRIDGE_EMU_MEMBUDGET=1: offered to every DXVK/vkd3d process (A/B), =0: to none. */
int vkb_emu_membudget_for(const vkb_srv_table *t)
{
    if (!t) return 0;
    const vkb_srv_table *inst = t->is_device && t->parent ? t->parent : t;
    if (!inst->dxvk && !inst->vkd3d) return 0;
    const char *v = vkb_srv_env("VKBRIDGE_EMU_MEMBUDGET");
    if (v && !strcmp(v, "1")) return 1;
    return inst->proc && __atomic_load_n(&inst->proc->start_short, __ATOMIC_RELAXED);
}

uint32_t vkb_emu_detect(const vkb_dispatch *idt, VkPhysicalDevice pd, uint32_t *missing)
{
    VkPhysicalDeviceFeatures f;
    idt->vkGetPhysicalDeviceFeatures(pd, &f);
    uint32_t n = 0;
    idt->vkEnumerateDeviceExtensionProperties(pd, NULL, &n, NULL);
    VkExtensionProperties *e = calloc(n ? n : 1, sizeof(*e));
    idt->vkEnumerateDeviceExtensionProperties(pd, NULL, &n, e);
    int divisor = 0, depth_clip = 0, maint5 = 0, robust2 = 0, maint6 = 0, lson_khr = 0, lson_ext = 0, push = 0, dynrend = 0, rp2 = 0, imageless = 0, membudget = 0,
        drmmod = 0;
    for (uint32_t i = 0; i < n; i++) {
        if (!strcmp(e[i].extensionName, "VK_EXT_image_drm_format_modifier")) drmmod = 1;
        if (!strcmp(e[i].extensionName, "VK_EXT_memory_budget")) membudget = 1;
        if (!strcmp(e[i].extensionName, "VK_EXT_vertex_attribute_divisor") ||
            !strcmp(e[i].extensionName, "VK_KHR_vertex_attribute_divisor"))
            divisor = 1;
        if (!strcmp(e[i].extensionName, "VK_EXT_depth_clip_enable")) depth_clip = 1;
        if (!strcmp(e[i].extensionName, "VK_KHR_maintenance5")) maint5 = 1;
        if (!strcmp(e[i].extensionName, "VK_EXT_robustness2") || !strcmp(e[i].extensionName, "VK_KHR_robustness2")) robust2 = 1;
        if (!strcmp(e[i].extensionName, "VK_KHR_maintenance6")) maint6 = 1;
        if (!strcmp(e[i].extensionName, "VK_KHR_push_descriptor")) push = 1;
        if (!strcmp(e[i].extensionName, "VK_KHR_load_store_op_none")) lson_khr = 1;
        if (!strcmp(e[i].extensionName, "VK_EXT_load_store_op_none")) lson_ext = 1;
        if (!strcmp(e[i].extensionName, "VK_KHR_dynamic_rendering")) dynrend = 1;
        if (!strcmp(e[i].extensionName, "VK_KHR_create_renderpass2")) rp2 = 1;
        if (!strcmp(e[i].extensionName, "VK_KHR_imageless_framebuffer")) imageless = 1;
    }
    free(e);
    /* VKBRIDGE_FAKE_MISSING=bc,divisor,clip,cull,depthclip pretends the GPU lacks them (host tests);
     * divisorzero: a divisor without vertexAttributeInstanceRateZeroDivisor (Mali-G925). */
    const char *fake = fake_list();
    if (fake) {
        if (token(fake, "bc")) f.textureCompressionBC = VK_FALSE;
        if (token(fake, "divisor")) divisor = 0;
        if (token(fake, "clip")) f.shaderClipDistance = VK_FALSE;
        if (token(fake, "cull")) f.shaderCullDistance = VK_FALSE;
        if (token(fake, "depthclip")) depth_clip = 0;
        if (token(fake, "maint5")) maint5 = 0;
        if (token(fake, "robustness2")) robust2 = 0;
        if (token(fake, "dualsrc")) f.dualSrcBlend = VK_FALSE;
        if (token(fake, "fillmode")) f.fillModeNonSolid = VK_FALSE;
        if (token(fake, "depthclamp")) f.depthClamp = VK_FALSE;
        if (token(fake, "multiviewport")) f.multiViewport = VK_FALSE;
        if (token(fake, "multidraw")) f.multiDrawIndirect = VK_FALSE;
        if (token(fake, "maint6")) maint6 = 0;
        if (token(fake, "push")) push = 0;
        if (token(fake, "loadstorenone")) lson_khr = 0;
        if (token(fake, "dynrend")) dynrend = 0;
        if (token(fake, "membudget")) membudget = 0;
    }
    uint32_t emu = 0;
    VkPhysicalDeviceProperties props;
    idt->vkGetPhysicalDeviceProperties(pd, &props);
    /* vkd3d-proton (every D3D12 game) wants vertexAttributeInstanceRateZeroDivisor too. Mali-G925 on
     * Android 16 has the KHR extension without it (and without supportsNonZeroFirstInstance): such a
     * divisor is taken as missing and emulated whole - the emulation does both, at any firstInstance. */
    if (divisor && idt->vkGetPhysicalDeviceFeatures2 && props.apiVersion >= VK_API_VERSION_1_1) {
        VkPhysicalDeviceVertexAttributeDivisorFeatures df = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_FEATURES};
        VkPhysicalDeviceFeatures2 f2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, &df};
        idt->vkGetPhysicalDeviceFeatures2(pd, &f2);
        int zero = df.vertexAttributeInstanceRateZeroDivisor && !(fake && token(fake, "divisorzero"));
        if (!df.vertexAttributeInstanceRateDivisor || !zero) {
            VKB_ONCE(VKB_LOG_INFO, "vertex attribute divisor: the driver's lacks %s; emulated instead",
                     df.vertexAttributeInstanceRateDivisor ? "vertexAttributeInstanceRateZeroDivisor" : "vertexAttributeInstanceRateDivisor");
            divisor = 0;
        }
    }
    /* Vulkan 1.4 has maintenance5 in core. */
    if (!maint5 && (props.apiVersion < VK_API_VERSION_1_4 || (fake && token(fake, "maint5"))) && !env_off("VKBRIDGE_EMU_MAINT5"))
        emu |= VKB_EMU_MAINT5;
    if (!f.textureCompressionBC && vkb_emu_bcn_supported(idt, pd) && !env_off("VKBRIDGE_EMU_BCN")) emu |= VKB_EMU_BCN;
    if (!divisor && !env_off("VKBRIDGE_EMU_DIVISOR")) emu |= VKB_EMU_DIVISOR;
    if (!f.shaderClipDistance && !env_off("VKBRIDGE_EMU_CLIP")) emu |= VKB_EMU_CLIP_DISTANCE;
    if (!f.shaderCullDistance && !env_off("VKBRIDGE_EMU_CULL")) emu |= VKB_EMU_CULL_DISTANCE;
    if (!depth_clip && f.depthClamp && !env_off("VKBRIDGE_EMU_DEPTHCLIP")) emu |= VKB_EMU_DEPTH_CLIP;
    /* DXVK will not start without robustness2. Mali r44 lacks it; GameNative's wrapper reports it
     * (robustBufferAccess2, robustImageAccess2, nullDescriptor) without enforcing it, and DXVK
     * games run - out-of-bounds reads and null descriptors are then up to the driver. */
    if (!robust2 && f.robustBufferAccess && !env_off("VKBRIDGE_EMU_ROBUSTNESS2")) emu |= VKB_EMU_ROBUSTNESS2;
    /* The driver's robustness2 without robustBufferAccess2 / robustImageAccess2 (Mali-G715 r54p3):
     * those two reported, the driver's null descriptors kept (vkb_emu_robust2_driver). */
    int r2_partial = 0;
    if (robust2 && props.apiVersion >= VK_API_VERSION_1_1) {
        VkBool32 rb, ri, rn;
        if (vkb_emu_robust2_driver(idt, pd, &rb, &ri, &rn) && (!rb || !ri)) {
            r2_partial = 1;
            int on = rn && f.robustBufferAccess && !env_off("VKBRIDGE_EMU_ROBUST2ACCESS");
            if (on) emu |= VKB_EMU_ROBUST2_ACCESS;
            VKB_ONCE(VKB_LOG_INFO, "robustness2: the driver's has robustBufferAccess2 %u, robustImageAccess2 %u, nullDescriptor %u; %s", rb, ri,
                     rn, on ? "the missing ones reported, the GPU's own robustness on in their place (DXVK 3 and vkd3d-proton require them)"
                     : !rn ? "not reported (no nullDescriptor either)"
                     : !f.robustBufferAccess ? "not reported (no robustBufferAccess to stand in)"
                     : "not reported (VKBRIDGE_EMU_ROBUST2ACCESS=0): DXVK 3 and vkd3d-proton will not use this GPU");
        }
    }
    /* dma-buf export of images (gamescope's nested backend needs it): emulated with dma-heap pages
     * where the driver imports dma-bufs into images but exports none (Mali); AHardwareBuffer pages
     * where there is no dma-heap (vkb_mem_export_backing). */
    if (!env_off("VKBRIDGE_EMU_DMABUF_EXPORT") && vkb_mem_export_backing()) {
        int can_export = 0, can_import = 0;
        if (idt->vkGetPhysicalDeviceImageFormatProperties2) {
            /* Asked as gamescope asks: a linear DRM modifier (Mali answers import questions only so). */
            VkPhysicalDeviceImageDrmFormatModifierInfoEXT mi = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_DRM_FORMAT_MODIFIER_INFO_EXT, NULL,
                                                                0 /* DRM_FORMAT_MOD_LINEAR */, VK_SHARING_MODE_EXCLUSIVE, 0, NULL};
            VkPhysicalDeviceExternalImageFormatInfo ei = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_IMAGE_FORMAT_INFO, &mi,
                                                          VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT};
            VkPhysicalDeviceImageFormatInfo2 ii = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_FORMAT_INFO_2, &ei, VK_FORMAT_R8G8B8A8_UNORM,
                                                   VK_IMAGE_TYPE_2D, VK_IMAGE_TILING_DRM_FORMAT_MODIFIER_EXT,
                                                   VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, 0};
            VkExternalImageFormatProperties ep = {VK_STRUCTURE_TYPE_EXTERNAL_IMAGE_FORMAT_PROPERTIES};
            VkImageFormatProperties2 ip = {VK_STRUCTURE_TYPE_IMAGE_FORMAT_PROPERTIES_2, &ep};
            if (idt->vkGetPhysicalDeviceImageFormatProperties2(pd, &ii, &ip) == VK_SUCCESS) {
                VkExternalMemoryFeatureFlags ef = ep.externalMemoryProperties.externalMemoryFeatures;
                can_export = (ef & VK_EXTERNAL_MEMORY_FEATURE_EXPORTABLE_BIT) != 0;
                can_import = (ef & VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT) != 0;
            }
        }
        if (fake && token(fake, "dmabufexport")) can_export = 0;
        if (!can_export && can_import) {
            emu |= VKB_EMU_DMABUF_EXPORT;
            VKB_ONCE(VKB_LOG_INFO, "dma-buf export: emulated, pages from the %s", vkb_mem_export_backing_name());
        }
    }
    /* OPAQUE_FD external memory on dma-bufs (server_opaque.c): DXVK's D3D11 shared resources. */
    if (!env_off("VKBRIDGE_EMU_OPAQUEFD") && vkb_opaque_wanted(idt, pd, emu)) emu |= VKB_EMU_OPAQUE_FD;
    /* dma-buf memory over AHardwareBuffers where the driver has none (Kirin, Maleoon, Venus: gamescope
     * stops without it; server_dmabuf_ahb.c), or where VKBRIDGE_DMABUF_VIA_AHB=1 asks: the driver's
     * dma-buf paths are then not used for clients. */
    if (vkb_dab_wanted(idt, pd)) emu = (emu | VKB_EMU_DMABUF_AHB) & ~(VKB_EMU_DMABUF_EXPORT | VKB_EMU_OPAQUE_FD);
    /* VK_EXT_image_drm_format_modifier where the driver has dma-buf memory but not the extension
     * (Mali-G720 MC8 r49p1, Xiaomi 17T: a player log) and the export is emulated. Zink
     * exports an image it did not make exportable (every window pixmap Xwayland hands to gamescope,
     * the buffers Steam's browser makes through GBM) only by making it again with the LINEAR
     * modifier (zink_resource_get_handle); without the extension it gives no fd ("Incorrect rendering
     * will happen because the Vulkan device doesn't support the 'EXT_image_drm_format_modifier'
     * feature" in both Xwayland processes and the web helper's GPU process, "Failed to get fd for
     * plane" 24 times there), and Steam's window never reached the screen. Offered with the LINEAR
     * modifier only: such an image is a plain LINEAR one (server_emu_layer.c), its memory the
     * emulation's pages, as the export emulation already makes gamescope's (linear_mod_plain). A
     * driver with the extension is not touched; VKBRIDGE_EMU_DRMMOD=0 turns it off;
     * VKBRIDGE_FAKE_MISSING=drmmod (or the extension in VKBRIDGE_SERVER_HIDE_EXTS: the host's Mali
     * profiles) imitates a driver without it on the host. */
    if (vkb_emu_ext_hidden_by_env("VK_EXT_image_drm_format_modifier")) drmmod = 0; /* imitated missing counts as lacking */
    if (!drmmod && (emu & VKB_EMU_DMABUF_EXPORT) && !(emu & VKB_EMU_DMABUF_AHB) && !env_off("VKBRIDGE_EMU_DRMMOD")) {
        emu |= VKB_EMU_DRM_MOD_LINEAR;
        vkb_dab_drmmod_note();
        VKB_ONCE(VKB_LOG_INFO, "VK_EXT_image_drm_format_modifier: the driver has none; offered with the LINEAR modifier only "
                               "(a LINEAR-modifier image is a plain LINEAR one over the emulated export; VKBRIDGE_EMU_DRMMOD=0 turns it off)");
    }
    /* What DXVK 3 requires and the GPU lacks (server_emu_compat.c). Vulkan 1.4 has maintenance6. */
    if (!f.dualSrcBlend && !env_off("VKBRIDGE_EMU_DUALSRC")) emu |= VKB_EMU_DUAL_SRC;
    if (!f.fillModeNonSolid && !env_off("VKBRIDGE_EMU_FILLMODE")) emu |= VKB_EMU_FILL_MODE;
    /* depthClamp (PR #31): by default only on a driver below Vulkan 1.3, where DroidDeck runs D3D11 on DXVK
     * 1.10.3, which asks for it at every feature level (Mali-G76 r26p0 and r38p1 lack it). A Vulkan 1.3 driver
     * without it (a Mali-G52 on 1.3.283 runs Steam mode on Zink, whose GL would change with it) keeps it
     * absent. VKBRIDGE_EMU_DEPTHCLAMP=1 has it there too, =0 off; VKBRIDGE_FAKE_API counts as the driver's. */
    if (!f.depthClamp) {
        const char *dc = vkb_srv_env("VKBRIDGE_EMU_DEPTHCLAMP");
        uint32_t fake_api = vkb_promote_fake_api(), api = fake_api && fake_api < props.apiVersion ? fake_api : props.apiVersion;
        if (dc && *dc ? strcmp(dc, "0") != 0 : api < VK_API_VERSION_1_3) emu |= VKB_EMU_DEPTH_CLAMP;
        else if (!dc || strcmp(dc, "0"))
            VKB_ONCE(VKB_LOG_INFO, "depthClamp: the driver has none; not reported on a Vulkan 1.%u driver (VKBRIDGE_EMU_DEPTHCLAMP=1 reports it)",
                     VK_API_VERSION_MINOR(api));
    }
    if (!f.multiViewport && !env_off("VKBRIDGE_EMU_MULTIVIEWPORT")) emu |= VKB_EMU_MULTI_VIEWPORT;
    /* DXVK refuses a device without multiDrawIndirect; Mali-G57 on r32p1/r38p1 has none (Lee Gao's
     * compat_layer README). Indirect draws are split into single ones (server_emu_compat.c). */
    if (!f.multiDrawIndirect && !env_off("VKBRIDGE_EMU_MULTIDRAW")) emu |= VKB_EMU_MULTI_DRAW;
    if (!maint6 && (props.apiVersion < VK_API_VERSION_1_4 || (fake && token(fake, "maint6"))) && !env_off("VKBRIDGE_EMU_MAINT6"))
        emu |= VKB_EMU_MAINT6;
    if (!lson_khr && lson_ext) emu |= VKB_EMU_LOADSTORE_NONE;
    /* Zink (Mesa 25 and later: Steam's UI, every OpenGL game) refuses a device without dynamic
     * rendering; Mali's Vulkan 1.1 drivers (r32p1) lack it. Renderings become render passes
     * (server_emu_dynrend.c), made with vkCreateRenderPass2 (core in 1.2, an extension before). */
    int a1 = a1_decide(idt, pd);
    __atomic_store_n(&a1_dynrend_native, a1 && dynrend && !env_off("VKBRIDGE_EMU_DYNREND"), __ATOMIC_RELEASE);
    if (a1) dynrend = 0;
    int dynrend_missing = !dynrend && (props.apiVersion < VK_API_VERSION_1_3 || (fake && token(fake, "dynrend")) || a1);
    if (dynrend_missing && (rp2 || props.apiVersion >= VK_API_VERSION_1_2) && !env_off("VKBRIDGE_EMU_DYNREND")) emu |= VKB_EMU_DYN_RENDER;
    /* Zink offers OpenGL 3.3 only with GL_ARB_vertex_type_2_10_10_10_rev, which wants every packed
     * 10-10-10-2 vertex format. Mali (G720 r44p1, G68, G57, G925 ...) lacks the BGRA signed one,
     * A2R10G10B10_SNORM_PACK32, and has A2B10G10R10_SNORM: Zink stopped at OpenGL 3.2, and LÖVE 12 and
     * Godot 3 games would not start ("does not support any of the supported OpenGL versions").
     * Fetched as the RGBA format, with red and blue swapped where the vertex shader reads it
     * (server_emu_shader.c). A format set at record time (VK_EXT_vertex_input_dynamic_state, r48 and
     * later; below r48 the errata hide it) cannot reach the shader: for Zink such a vertex input is
     * made static in a pipeline variant (server_vidyn.c), and every other client keeps the
     * extension and goes without the emulation (vkb_emu_bgr10_for). */
    /* (r32p1 lacks the BGRA USCALED and SSCALED ones too) */
    int bgr10_missing = 0;
    static const VkFormat bgr10[] = {VK_FORMAT_A2R10G10B10_SNORM_PACK32, VK_FORMAT_A2R10G10B10_USCALED_PACK32,
                                     VK_FORMAT_A2R10G10B10_SSCALED_PACK32};
    for (size_t i = 0; i < sizeof(bgr10) / sizeof(bgr10[0]); i++) {
        VkFormatProperties bgr, rgb;
        idt->vkGetPhysicalDeviceFormatProperties(pd, bgr10[i], &bgr);
        idt->vkGetPhysicalDeviceFormatProperties(pd, vkb_bgr10_rgba(bgr10[i]), &rgb);
        if (fake && token(fake, "bgr10vtx")) bgr.bufferFeatures &= ~(VkFormatFeatureFlags)VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT;
        bgr10_missing |= !(bgr.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT) && (rgb.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT);
    }
    if (bgr10_missing && !env_off("VKBRIDGE_EMU_BGR10VTX")) emu |= VKB_EMU_BGR10_VTX; /* per client: vkb_emu_bgr10_for */
    /* B10G11R11_UFLOAT vertex fetch: Mali before r49 (G720/G615 r44, G610/G710 r32, G57/G68 r38) lacks it,
     * and Zink offers OpenGL 4.4 only with GL_ARB_vertex_type_10f_11f_11f_rev. Fetched as R32_UINT and
     * unpacked in the vertex shader (server_emu_shader.c), with the same per-client rule as above. */
    int uf11_missing = 0;
    {
        VkFormatProperties uf, u32;
        idt->vkGetPhysicalDeviceFormatProperties(pd, VK_FORMAT_B10G11R11_UFLOAT_PACK32, &uf);
        idt->vkGetPhysicalDeviceFormatProperties(pd, VK_FORMAT_R32_UINT, &u32);
        if (fake && token(fake, "uf11vtx")) uf.bufferFeatures &= ~(VkFormatFeatureFlags)VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT;
        uf11_missing = !(uf.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT) && (u32.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT);
    }
    if (uf11_missing && !env_off("VKBRIDGE_EMU_UF11VTX")) emu |= VKB_EMU_UF11_VTX;
    /* vkd3d-proton (every D3D12 game) refuses a device without push descriptors (Vulkan 1.4 has them). */
    if (!push && (props.apiVersion < VK_API_VERSION_1_4 || (fake && token(fake, "push"))) && !env_off("VKBRIDGE_EMU_PUSH")) emu |= VKB_EMU_PUSH_DESC;
    /* vkd3d-proton 3 refuses a device whose storage texel buffers need more than texel alignment
     * (Deep Rock Galactic DX12, 2026-10-11: "Lacking support for single texel alignment"). Mali
     * r44 wants 64 bytes for storage (uniform is fine). Reported as supported; D3D12 views mostly
     * start at 0 or on large boundaries, and a misaligned one is logged (server_emu_layer.c). */
    int texel_single = 1;
    if (idt->vkGetPhysicalDeviceProperties2 && props.apiVersion >= VK_API_VERSION_1_3) {
        VkPhysicalDeviceTexelBufferAlignmentProperties ta = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXEL_BUFFER_ALIGNMENT_PROPERTIES};
        VkPhysicalDeviceProperties2 p2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, &ta};
        idt->vkGetPhysicalDeviceProperties2(pd, &p2);
        texel_single = ta.storageTexelBufferOffsetSingleTexelAlignment || ta.storageTexelBufferOffsetAlignmentBytes == 1;
    }
    if (fake && token(fake, "texelalign")) texel_single = 0;
    if (!texel_single && !env_off("VKBRIDGE_EMU_TEXELALIGN")) emu |= VKB_EMU_TEXEL_ALIGN;
    /* vkd3d-proton's bindless path without descriptor buffers wants 1,000,000 sampled images,
     * storage images and storage buffers per stage after bind (Deep Rock Galactic DX12,
     * 2026-10-11: "Insufficient descriptor indexing support"); Mali r44 allows 500,000. Reported;
     * what reaches the driver is cut to its limits (server_emu_desc.c). */
    int desc_short = 0;
    if (props.apiVersion >= VK_API_VERSION_1_2) {
        uint32_t dl[2][3];
        vkb_emu_desc_limits_get(idt, pd, dl);
        for (int i = 0; i < 3; i++) desc_short |= dl[1][i] && dl[1][i] < 1000000;
    }
    if (desc_short && !env_off("VKBRIDGE_EMU_DESCLIMITS")) emu |= VKB_EMU_DESC_LIMITS;
    /* PowerVR reports no descriptor limit at all, but its update-after-bind pools cost host memory per
     * descriptor (RE3's vkd3d heap: 6 GB of the server's heap, Pixel 10 Pro XL 2026-11-10): the same
     * wrappers measure that and cut vkd3d's sets to a budget (server_emu_desc.c). Nothing is raised for
     * the app (its limits are already the highest), so nothing is said missing either. */
    if (props.apiVersion >= VK_API_VERSION_1_2 && !env_off("VKBRIDGE_EMU_DESCLIMITS") &&
        vkb_driver_id(idt, pd, props.apiVersion) == VK_DRIVER_ID_IMAGINATION_PROPRIETARY)
        emu |= VKB_EMU_DESC_LIMITS;
    /* PointSize in geometry/tessellation stages: stripped when the feature is missing. */
    if (!f.shaderTessellationAndGeometryPointSize && (f.geometryShader || f.tessellationShader)) emu |= VKB_EMU_POINT_SIZE;
    /* gamescope (Vulkan 1.2) and Zink need timeline semaphores; Mali r18/r19 (Vulkan 1.1) have none
     * (server_timeline.c). */
    int timeline_missing = vkb_timeline_missing(idt, pd);
    if (timeline_missing) emu |= VKB_EMU_TIMELINE;
    /* Zink requires VK_KHR_imageless_framebuffer (Mesa 26.0.8, DroidDeck's Ubuntu runtime: "failed to load
     * driver: zink" and Steam's UI gone, a player log); Mali r18-r26 (Vulkan 1.1) lack it. A real framebuffer is
     * made per set of views at the render pass (server_emu_imageless.c). Hidden from the clients
     * (VKBRIDGE_FAKE_MISSING=imageless, VKBRIDGE_SERVER_HIDE_EXTS: the host's Mali profiles) counts as lacking. */
    int imageless_missing = (!imageless && props.apiVersion < VK_API_VERSION_1_2) || vkb_emu_ext_hidden_by_env("VK_KHR_imageless_framebuffer");
    if (imageless_missing && !env_off("VKBRIDGE_EMU_IMAGELESS")) emu |= VKB_EMU_IMAGELESS;
    /* VK_EXT_memory_budget: no Mali driver has it (every player's log says -EXT_memory_budget), so DXVK and
     * vkd3d-proton were never told how much memory is free. The server answers the budget itself
     * (server_memory.c memb_fill); offered to DXVK and vkd3d-proton only (vkb_emu_membudget_for). */
    if (!membudget && !env_off("VKBRIDGE_EMU_MEMBUDGET")) emu |= VKB_EMU_MEM_BUDGET;
    uint32_t miss = 0;
    if (timeline_missing) miss |= VKB_EMU_TIMELINE;
    if (!membudget) miss |= VKB_EMU_MEM_BUDGET;
    if (!f.textureCompressionBC) miss |= VKB_EMU_BCN;
    if (!divisor) miss |= VKB_EMU_DIVISOR;
    if (!f.shaderClipDistance) miss |= VKB_EMU_CLIP_DISTANCE;
    if (!f.shaderCullDistance) miss |= VKB_EMU_CULL_DISTANCE;
    if (!depth_clip) miss |= VKB_EMU_DEPTH_CLIP;
    if (emu & VKB_EMU_MAINT5) miss |= VKB_EMU_MAINT5;
    if (!robust2) miss |= VKB_EMU_ROBUSTNESS2;
    if (r2_partial) miss |= VKB_EMU_ROBUST2_ACCESS;
    if (!f.dualSrcBlend) miss |= VKB_EMU_DUAL_SRC;
    if (!f.fillModeNonSolid) miss |= VKB_EMU_FILL_MODE;
    if (!f.depthClamp) miss |= VKB_EMU_DEPTH_CLAMP;
    if (!f.multiViewport) miss |= VKB_EMU_MULTI_VIEWPORT;
    if (!f.multiDrawIndirect) miss |= VKB_EMU_MULTI_DRAW;
    if (emu & VKB_EMU_MAINT6) miss |= VKB_EMU_MAINT6;
    if (emu & VKB_EMU_PUSH_DESC) miss |= VKB_EMU_PUSH_DESC;
    if (dynrend_missing) miss |= VKB_EMU_DYN_RENDER;
    if (imageless_missing) miss |= VKB_EMU_IMAGELESS;
    if (bgr10_missing) miss |= VKB_EMU_BGR10_VTX;
    if (uf11_missing) miss |= VKB_EMU_UF11_VTX;
    if (!texel_single) miss |= VKB_EMU_TEXEL_ALIGN;
    if (desc_short) miss |= VKB_EMU_DESC_LIMITS;
    if (emu & VKB_EMU_DRM_MOD_LINEAR) miss |= VKB_EMU_DRM_MOD_LINEAR;
    *missing = miss;
    return emu & VKB_EMU_IMPLEMENTED;
}

/* Remove a structure from a pNext chain (the chain lives in the request's arena). */
static void chain_remove(VkDeviceCreateInfo *ci, VkStructureType t)
{
    VkBaseOutStructure *prev = (VkBaseOutStructure *)ci;
    while (prev->pNext) {
        if (prev->pNext->sType == t) prev->pNext = prev->pNext->pNext;
        else prev = prev->pNext;
    }
}

static VkPhysicalDeviceFeatures *find_features(VkDeviceCreateInfo *ci)
{
    if (ci->pEnabledFeatures) return (VkPhysicalDeviceFeatures *)ci->pEnabledFeatures;
    for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci->pNext; b; b = b->pNext)
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2) return &((VkPhysicalDeviceFeatures2 *)b)->features;
    return NULL;
}

void vkb_emu_device_create_info(vkb_srv_table *inst, VkPhysicalDevice pd, uint32_t emu, VkDeviceCreateInfo *ci, vkb_arena *a)
{
    VkPhysicalDeviceFeatures real;
    inst->real.vkGetPhysicalDeviceFeatures(pd, &real);
    VkPhysicalDeviceFeatures *f = find_features(ci);
    if ((emu & (VKB_EMU_BCN | VKB_EMU_DEPTH_CLIP)) && !f) {
        /* The BC decoder writes R8/RG8 storage images: it needs this feature on, so the request
         * gets a features structure if it had none. */
        f = vkb_arena_alloc(a, sizeof(*f));
        ci->pEnabledFeatures = f;
    }
    if (f) {
        /* pEnabledFeatures came from the request: it is ours to change. Anything the client asked
         * for that the GPU does not have is either emulated or would fail the call. */
        VkBool32 *want = (VkBool32 *)f;
        const VkBool32 *have = (const VkBool32 *)&real;
        for (size_t i = 0; i < sizeof(*f) / sizeof(VkBool32); i++) {
            if (want[i] && !have[i]) want[i] = VK_FALSE;
        }
        if (emu & VKB_EMU_BCN) f->shaderStorageImageExtendedFormats = VK_TRUE;
        /* BC images transcoded to these (server_emu_bcn.c) need them on. */
        if ((emu & VKB_EMU_BCN) && vkb_emu_bcn_transcode_wanted()) {
            f->textureCompressionETC2 |= real.textureCompressionETC2;
            f->textureCompressionASTC_LDR |= real.textureCompressionASTC_LDR;
        }
        if (emu & VKB_EMU_DEPTH_CLIP) f->depthClamp = VK_TRUE;
    }
    /* BC6H transcoded to ASTC HDR needs its feature on: in the app's Vulkan 1.3 features if it gave
     * them (where the feature's own structure may not also be), else in that structure. */
    if ((emu & VKB_EMU_BCN) && vkb_emu_bcn_astc_hdr(&inst->real, pd, inst->api_version)) {
        VkPhysicalDeviceTextureCompressionASTCHDRFeatures *hf = NULL;
        VkPhysicalDeviceVulkan13Features *v13 = NULL;
        for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci->pNext; b; b = b->pNext) {
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES) v13 = (VkPhysicalDeviceVulkan13Features *)b;
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXTURE_COMPRESSION_ASTC_HDR_FEATURES)
                hf = (VkPhysicalDeviceTextureCompressionASTCHDRFeatures *)b;
        }
        if (v13) v13->textureCompressionASTC_HDR = VK_TRUE;
        else if (hf) hf->textureCompressionASTC_HDR = VK_TRUE;
        else if ((hf = vkb_arena_alloc(a, sizeof(*hf)))) {
            memset(hf, 0, sizeof(*hf));
            hf->sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TEXTURE_COMPRESSION_ASTC_HDR_FEATURES;
            hf->textureCompressionASTC_HDR = VK_TRUE;
            hf->pNext = (void *)ci->pNext;
            ci->pNext = hf;
        }
    }
    if (emu & VKB_EMU_DIVISOR) {
        chain_remove(ci, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_ATTRIBUTE_DIVISOR_FEATURES_EXT);
        /* Vulkan 1.4 has the features in core: the driver sees no divisor at all. */
        for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci->pNext; b; b = b->pNext)
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES) {
                VkPhysicalDeviceVulkan14Features *v = (VkPhysicalDeviceVulkan14Features *)b;
                v->vertexAttributeInstanceRateDivisor = v->vertexAttributeInstanceRateZeroDivisor = VK_FALSE;
            }
    }
    if (emu & VKB_EMU_DEPTH_CLIP) chain_remove(ci, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_ENABLE_FEATURES_EXT);
    if (emu & VKB_EMU_MAINT5) chain_remove(ci, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_5_FEATURES);
    if (emu & VKB_EMU_MAINT6) chain_remove(ci, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_6_FEATURES);
    if (emu & VKB_EMU_DYN_RENDER) chain_remove(ci, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES);
    if (emu & VKB_EMU_TIMELINE) chain_remove(ci, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES);
    if (emu & VKB_EMU_IMAGELESS) {
        /* the driver never sees an imageless framebuffer (server_emu_imageless.c) */
        chain_remove(ci, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGELESS_FRAMEBUFFER_FEATURES);
        for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci->pNext; b; b = b->pNext)
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES)
                ((VkPhysicalDeviceVulkan12Features *)b)->imagelessFramebuffer = VK_FALSE;
    }
    if (emu & VKB_EMU_ROBUSTNESS2) {
        chain_remove(ci, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_EXT);
        /* What robustness the GPU has stays on; robustBufferAccess2 asks for at least that. */
        VkPhysicalDeviceFeatures *rf = find_features(ci);
        const char *nr = vkb_srv_env("VKBRIDGE_NO_FORCED_ROBUSTNESS");
        if (rf && !(nr && *nr && strcmp(nr, "0"))) rf->robustBufferAccess = VK_TRUE;
    }
    VkPhysicalDeviceRobustness2FeaturesEXT *r2 = (emu & VKB_EMU_ROBUST2_ACCESS) ? robust2_request(ci) : NULL;
    if (r2) {
        /* What the driver lacks is taken off; robustBufferAccess2 asks for at least core robust
         * buffer access (robustImageAccess2's stand-in: server_instance.c). */
        VkBool32 hb, hi, hn;
        vkb_emu_robust2_driver(&inst->real, pd, &hb, &hi, &hn);
        int wb = r2->robustBufferAccess2 && !hb, wi = r2->robustImageAccess2 && !hi;
        if (wb) r2->robustBufferAccess2 = VK_FALSE;
        if (wi) r2->robustImageAccess2 = VK_FALSE;
        VkPhysicalDeviceFeatures *rf = find_features(ci);
        const char *nr = vkb_srv_env("VKBRIDGE_NO_FORCED_ROBUSTNESS");
        int forced = wb && rf && !(nr && *nr && strcmp(nr, "0"));
        if (forced) rf->robustBufferAccess = VK_TRUE;
        if (wb || wi)
            VKB_INFO("vkCreateDevice: robustness2's%s%s taken off (the driver lacks them; VKB_EMU_ROBUST2_ACCESS)%s",
                     wb ? " robustBufferAccess2" : "", wi ? " robustImageAccess2" : "", forced ? "; robustBufferAccess on" : "");
    }
}

/* Every feature structure that may extend VkDeviceCreateInfo: its members' names, the extension
 * that brings it and the version that made it core (generated from vk.xml). */
typedef struct feat_struct {
    VkStructureType stype;
    uint32_t size, core;
    const char *name, *members, *ext;
} feat_struct;
#define FEAT(t, T, m, e, v) {(VkStructureType)t, (uint32_t)sizeof(T), (uint32_t)(v), #T, m, e},
static const feat_struct feat_structs[] = {
#include "feature_names.inc"
};
#undef FEAT
#define N_FEAT (sizeof(feat_structs) / sizeof(feat_structs[0]))

static const feat_struct *feat_find(VkStructureType s)
{
    for (size_t i = 0; i < N_FEAT; i++)
        if (feat_structs[i].stype == s) return &feat_structs[i];
    return NULL;
}

static int ext_listed(const VkExtensionProperties *avail, uint32_t avail_n, const char *name)
{
    for (uint32_t i = 0; name && i < avail_n; i++)
        if (!strcmp(avail[i].extensionName, name)) return 1;
    return 0;
}

/* The driver may be asked about this structure: its version or its extension. */
static int feat_queryable(const feat_struct *f, uint32_t driver_api, const VkExtensionProperties *avail, uint32_t avail_n)
{
    return (f->core && driver_api >= f->core) || ext_listed(avail, avail_n, f->ext);
}

/* The driver's answer for one feature structure, into have (zeroed first); 0: too big to ask */
typedef union {
    VkBaseOutStructure base;
    VkBool32 b[128];
} feat_answer;
static int feat_ask(vkb_srv_table *inst, VkPhysicalDevice pd, const feat_struct *f, feat_answer *have)
{
    if (f->size > sizeof(*have) || !inst->real.vkGetPhysicalDeviceFeatures2) return 0;
    memset(have, 0, sizeof(*have));
    have->base.sType = f->stype;
    VkPhysicalDeviceFeatures2 f2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, have};
    inst->real.vkGetPhysicalDeviceFeatures2(pd, &f2);
    return 1;
}

/* member i of a comma list, into out */
static uint32_t member_count(const feat_struct *f)
{
    uint32_t n = 1;
    for (const char *p = f->members; *p; p++) n += *p == ',';
    uint32_t fit = (uint32_t)((f->size - sizeof(VkBaseOutStructure)) / sizeof(VkBool32)); /* past the last: padding */
    return n < fit ? n : fit;
}

static void member_name(const char *list, uint32_t i, char *out, size_t cap)
{
    const char *p = list;
    for (uint32_t j = i; j && p; j--) p = (p = strchr(p, ',')) ? p + 1 : NULL;
    size_t n = p ? strcspn(p, ",") : 0;
    if (!p || !n || n >= cap) {
        snprintf(out, cap, "member %u", i);
        return;
    }
    memcpy(out, p, n);
    out[n] = 0;
}

static uint32_t driver_api_version(vkb_srv_table *inst, VkPhysicalDevice pd)
{
    if (!inst->real.vkGetPhysicalDeviceProperties) return VK_API_VERSION_1_0;
    VkPhysicalDeviceProperties p;
    memset(&p, 0, sizeof(p));
    inst->real.vkGetPhysicalDeviceProperties(pd, &p);
    return p.apiVersion;
}

/*
 * Extension features an app turns on that the driver lacks are taken off before the driver sees
 * them, as pEnabledFeatures is above. An app should turn on only what the query reported, but
 * DXVK 1.x (1.10.3: DroidDeck's pick for Vulkan 1.1 GPUs, and a Components choice) turns on
 * transform feedback's geometryStreams with transformFeedback for feature level 10_0 and up, and
 * its adapter check looks at transformFeedback only. Arm's drivers have transform feedback without
 * geometry streams (Mali-G720 r44p1), so every D3D10/11 device DXVK 1.x asked for was refused (-8)
 * and the game stopped: Hollow Knight "Failed to initialize graphics", and Steam's
 * d3ddriverquery64, on the Galaxy Tab S10+ (2026-10-26). A geometry shader that writes a stream
 * other than 0 then fails to compile; D3D11 games rarely have one, and D3D10 games none.
 * DXVK 1.10.3 also asks for shaderDrawParameters (VkPhysicalDeviceShaderDrawParametersFeatures, or
 * in VkPhysicalDeviceVulkan11Features) without checking it; a driver that reports it false would
 * refuse the device the same way (, Galaxy S21 Mali-G78 r38p0: not shown to lack it, the
 * log has no 1.1 features; covered in case). Only shaderDrawParameters of the 1.1 structure is
 * taken off: its other members stay the app's business.
 * Only these structures, and only where the driver lists the extension (or has the version). What
 * the bridge emulates has left the chain by now (vkb_emu_device_create_info).
 * VKBRIDGE_FEATURE_CLAMP=0 sends the request as it came.
 */
#define ALL_MEMBERS UINT64_MAX
#define MEMBER_BIT(T, m) (1ull << ((offsetof(T, m) - sizeof(VkBaseOutStructure)) / sizeof(VkBool32)))
static const struct {
    VkStructureType stype;
    uint64_t members; /* bit i: member i may be taken off */
} clamp_structs[] = {
    {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT, ALL_MEMBERS},
    {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT, ALL_MEMBERS},
    {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_4444_FORMATS_FEATURES_EXT, ALL_MEMBERS},
    {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT, ALL_MEMBERS},
    {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PRIORITY_FEATURES_EXT, ALL_MEMBERS},
    {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_NON_SEAMLESS_CUBE_MAP_FEATURES_EXT, ALL_MEMBERS},
    {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DRAW_PARAMETERS_FEATURES, ALL_MEMBERS},
    {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES, MEMBER_BIT(VkPhysicalDeviceVulkan11Features, shaderDrawParameters)},
};
#undef MEMBER_BIT

void vkb_emu_device_clamp_features(vkb_srv_table *inst, VkPhysicalDevice pd, VkDeviceCreateInfo *ci,
                                   const VkExtensionProperties *avail, uint32_t avail_n)
{
    for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci->pNext; b; b = b->pNext) {
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROTECTED_MEMORY_FEATURES) {
            VkPhysicalDeviceProtectedMemoryFeatures *pm = (VkPhysicalDeviceProtectedMemoryFeatures *)b;
            if (pm->protectedMemory) {
                pm->protectedMemory = VK_FALSE;
                VKB_INFO("vkCreateDevice: %s turned on protectedMemory; taken off", inst->proc ? inst->proc->comm : "?");
            }
        } else if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES) {
            VkPhysicalDeviceVulkan11Features *v11 = (VkPhysicalDeviceVulkan11Features *)b;
            if (v11->protectedMemory) {
                v11->protectedMemory = VK_FALSE;
                VKB_INFO("vkCreateDevice: %s turned on Vulkan11.protectedMemory; taken off", inst->proc ? inst->proc->comm : "?");
            }
        }
    }
    if (env_off("VKBRIDGE_FEATURE_CLAMP") || !inst->real.vkGetPhysicalDeviceFeatures2) return;
    const size_t hdr = sizeof(VkBaseOutStructure);
    uint32_t api = 0;
    for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci->pNext; b; b = b->pNext) {
        size_t k = 0;
        while (k < sizeof(clamp_structs) / sizeof(clamp_structs[0]) && clamp_structs[k].stype != b->sType) k++;
        if (k == sizeof(clamp_structs) / sizeof(clamp_structs[0])) continue;
        const feat_struct *f = feat_find(b->sType);
        if (!f) continue;
        if (!api) api = driver_api_version(inst, pd);
        if (!feat_queryable(f, api, avail, avail_n)) continue;
        feat_answer have;
        if (!feat_ask(inst, pd, f, &have)) continue;
        VkBool32 *want = (VkBool32 *)((char *)b + hdr);
        const VkBool32 *got = (const VkBool32 *)((const char *)&have + hdr);
        for (uint32_t i = 0; i < member_count(f) && i < 64; i++) {
            if (!want[i] || got[i] || !(clamp_structs[k].members & (1ull << i))) continue;
            want[i] = VK_FALSE;
            char m[64];
            member_name(f->members, i, m, sizeof(m));
            VKB_INFO("vkCreateDevice: %s turned on %s.%s, which the driver lacks; taken off", inst->proc ? inst->proc->comm : "?",
                     f->name, m);
        }
    }
}

/*
 * A refused vkCreateDevice: what the request (as it reached the driver) asks for that the driver
 * lacks, on one line: extensions it does not list, VkPhysicalDeviceFeatures members and members of
 * any feature structure it reports false, and structures it cannot be asked about (neither the
 * version nor the extension). Issue -8 left the player guessing between geometryStreams and
 * shaderDrawParameters; this names it. Structures that are not feature structures are not checked
 * and are listed by number.
 */
void vkb_emu_device_lacks(vkb_srv_table *inst, VkPhysicalDevice pd, const VkDeviceCreateInfo *ci,
                          const VkExtensionProperties *avail, uint32_t avail_n, char *out, size_t cap)
{
    size_t len = 0;
    out[0] = 0;
#define ADD(...)                                                                                                       \
    do {                                                                                                               \
        if (len < cap) len += (size_t)snprintf(out + len, cap - len, __VA_ARGS__);                                    \
    } while (0)
    for (uint32_t i = 0; i < ci->enabledExtensionCount; i++)
        if (ci->ppEnabledExtensionNames[i] && !ext_listed(avail, avail_n, ci->ppEnabledExtensionNames[i]))
            ADD("%s%s (extension not listed)", len ? ", " : "", ci->ppEnabledExtensionNames[i]);
    const VkPhysicalDeviceFeatures *want = ci->pEnabledFeatures;
    for (const VkBaseInStructure *b = ci->pNext; b && !want; b = b->pNext)
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2) want = &((const VkPhysicalDeviceFeatures2 *)b)->features;
    if (want && inst->real.vkGetPhysicalDeviceFeatures) {
        VkPhysicalDeviceFeatures have;
        inst->real.vkGetPhysicalDeviceFeatures(pd, &have);
        char names[400];
        vkb_report_features(want, &have, names, sizeof(names));
        for (char *s = names, *t; (t = strtok_r(s, " ", &s));) ADD("%sVkPhysicalDeviceFeatures.%s", len ? ", " : "", t);
    }
    const size_t hdr = sizeof(VkBaseOutStructure);
    uint32_t api = driver_api_version(inst, pd);
    char other[160] = "";
    size_t olen = 0;
    for (const VkBaseInStructure *b = ci->pNext; b; b = b->pNext) {
        if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2) continue;
        const feat_struct *f = feat_find(b->sType);
        if (!f) {
            if (olen < sizeof(other)) olen += (size_t)snprintf(other + olen, sizeof(other) - olen, " %d", (int)b->sType);
            continue;
        }
        if (!feat_queryable(f, api, avail, avail_n)) {
            ADD("%s%s (the driver has neither %s nor Vulkan %u.%u)", len ? ", " : "", f->name, f->ext ? f->ext : "an extension for it",
                VK_API_VERSION_MAJOR(f->core), VK_API_VERSION_MINOR(f->core));
            continue;
        }
        feat_answer have;
        if (!feat_ask(inst, pd, f, &have)) continue;
        const VkBool32 *w = (const VkBool32 *)((const char *)b + hdr), *h = (const VkBool32 *)((const char *)&have + hdr);
        for (uint32_t i = 0; i < member_count(f); i++) {
            if (!w[i] || h[i]) continue;
            char m[64];
            member_name(f->members, i, m, sizeof(m));
            ADD("%s%s.%s", len ? ", " : "", f->name, m);
        }
    }
    if (!len) ADD("nothing the bridge can check");
    if (olen) ADD("; not checked:%s", other);
#undef ADD
}

void vkb_emu_device_init(vkb_srv_table *dev, uint32_t emu)
{
    if (!emu) return;
    vkb_emu_device *e = calloc(1, sizeof(*e));
    e->flags = emu;
    e->dev = dev;
    pthread_mutex_init(&e->lock, NULL);
    dev->emu = e;
    vkb_emu_install(dev);
}

void vkb_emu_device_quiesce(vkb_srv_table *dev)
{
    if (dev->emu) vkb_emu_bcn_quiesce(dev);
}

void vkb_emu_device_destroy(vkb_srv_table *dev)
{
    if (!dev->emu) return;
    vkb_emu_uninstall(dev);
    vkb_dshape_forget_owner(dev->emu);
    vkb_emu_bcsink_free(dev->emu);
    pthread_mutex_destroy(&dev->emu->lock);
    free(dev->emu);
    dev->emu = NULL;
}
