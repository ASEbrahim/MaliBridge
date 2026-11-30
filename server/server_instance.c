/* SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Instances, devices and the startup self-test.
 */
#define _GNU_SOURCE
#include "vkb_server.h"
#include "server_emu.h"
#include "vkb_caps.h"
#include "vkb_ext_alias.h"
#include "server_cores.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

vkb_pd_knowledge vkb_pds[VKB_MAX_PDS];
int vkb_npds;

static int has_ext(const VkExtensionProperties *e, uint32_t n, const char *name)
{
    for (uint32_t i = 0; i < n; i++)
        if (!strcmp(e[i].extensionName, name)) return 1;
    return 0;
}

static int ext_faked(const char *name, void *user)
{
    (void)user;
    /* VKBRIDGE_FAKE_MISSING=eds (host tests): the EDS1/EDS2 names go, as on a driver without them */
    if (!strncmp(name, "VK_EXT_extended_dynamic_state", 29) && strcmp(name, "VK_EXT_extended_dynamic_state3") &&
        vkb_emu_faked("eds"))
        return 1;
    return vkb_emu_faked(name);
}

const vkb_pd_knowledge *vkb_pd_lookup(const vkb_dispatch *dt, VkPhysicalDevice pd)
{
    VkPhysicalDeviceIDProperties id = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES};
    VkPhysicalDeviceProperties2 p2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, &id};
    if (!dt->vkGetPhysicalDeviceProperties2) return NULL;
    dt->vkGetPhysicalDeviceProperties2(pd, &p2);
    for (int i = 0; i < vkb_npds; i++)
        if (vkb_pds[i].valid && !memcmp(vkb_pds[i].uuid, id.deviceUUID, VK_UUID_SIZE)) return &vkb_pds[i];
    return NULL;
}

/* The mode read again and its emulation masks put in force (made by the probe for both modes at
 * start, server_probe.c), so a switch applies from the next client without a re-probe. Only the
 * mask fields change; a client already running keeps what it was told. */
int vkb_pds_select_mode(void)
{
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    int mode = vkb_mode_refresh();
    pthread_mutex_lock(&lock);
    for (int i = 0; i < vkb_npds; i++) {
        vkb_pd_knowledge *k = &vkb_pds[i];
        if (!k->valid || !k->per_mode) continue;
        const vkb_server_pd_info *m = &k->info_mode[mode];
        if (k->info.emu == m->emu && k->info.emu_available == m->emu_available && k->info.missing == m->missing) continue;
        VKB_INFO("%s: %s mode: emulating 0x%x (was 0x%x)", k->name, vkb_mode_name(mode), m->emu, k->info.emu);
        k->info.emu = m->emu;
        k->info.emu_available = m->emu_available;
        k->info.missing = m->missing;
    }
    pthread_mutex_unlock(&lock);
    return mode;
}

/* What the self-test found, for a later session's log (the in-app server tests once). */
void vkb_log_summary(void)
{
    for (int i = 0; i < vkb_npds; i++) {
        const vkb_pd_knowledge *k = &vkb_pds[i];
        if (k->valid)
            VKB_INFO("%s: memory sharing = %s, missing 0x%x, emulating 0x%x (from the first session's self-test)", k->name,
                     vkb_mem_strategy_name(k->info.strategy), k->info.missing, k->info.emu);
    }
}

/* ------------------------------------------------------------------ startup self-test */

static void log_device(const vkb_dispatch *dt, VkPhysicalDevice pd, const VkPhysicalDeviceProperties *p)
{
    VKB_INFO("GPU: %s (vendor 0x%04x device 0x%04x, Vulkan %u.%u.%u, driver 0x%08x)", p->deviceName,
             p->vendorID, p->deviceID, VK_API_VERSION_MAJOR(p->apiVersion), VK_API_VERSION_MINOR(p->apiVersion),
             VK_API_VERSION_PATCH(p->apiVersion), p->driverVersion);
    VkPhysicalDeviceFeatures f;
    dt->vkGetPhysicalDeviceFeatures(pd, &f);
#define F(x) #x, f.x
    VKB_INFO("features: %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u", F(textureCompressionBC), F(shaderClipDistance),
             F(shaderCullDistance), F(geometryShader), F(tessellationShader), F(depthClamp), F(shaderFloat64), F(shaderInt64));
    VKB_INFO("features: %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u", F(multiViewport), F(independentBlend), F(logicOp),
             F(fillModeNonSolid), F(dualSrcBlend), F(sampleRateShading), F(depthBiasClamp), F(wideLines));
    VKB_INFO("features: %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u", F(drawIndirectFirstInstance), F(multiDrawIndirect),
             F(occlusionQueryPrecise), F(pipelineStatisticsQuery), F(vertexPipelineStoresAndAtomics),
             F(fragmentStoresAndAtomics), F(shaderStorageImageWriteWithoutFormat), F(imageCubeArray));
    VKB_INFO("features: %s=%u %s=%u %s=%u %s=%u %s=%u %s=%u", F(robustBufferAccess), F(fullDrawIndexUint32), F(samplerAnisotropy),
             F(depthBounds), F(largePoints), F(shaderStorageImageExtendedFormats));
#undef F
    /* *_SCALED vertex fetch: DXVK's D3D9 vertex declarations use it (UBYTE4 bone indices, SHORT2/4,
     * UDEC3). Adreno lacks it; Mali reportedly has it (MK-13 says otherwise; the G925 lists it). */
    static const VkFormat scaled[] = {
        VK_FORMAT_R8G8B8A8_USCALED, VK_FORMAT_R8G8B8A8_SSCALED, VK_FORMAT_R8G8_USCALED, VK_FORMAT_R8G8_SSCALED,
        VK_FORMAT_R16G16_USCALED, VK_FORMAT_R16G16_SSCALED, VK_FORMAT_R16G16B16A16_USCALED, VK_FORMAT_R16G16B16A16_SSCALED,
        VK_FORMAT_A2B10G10R10_USCALED_PACK32, VK_FORMAT_A2B10G10R10_SSCALED_PACK32, VK_FORMAT_R8_USCALED, VK_FORMAT_R16_SSCALED,
    };
    char missing[256] = "";
    int nm = 0, flen = 0;
    for (size_t i = 0; i < sizeof(scaled) / sizeof(scaled[0]); i++) {
        VkFormatProperties fp;
        dt->vkGetPhysicalDeviceFormatProperties(pd, scaled[i], &fp);
        if (!(fp.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT)) {
            nm++;
            if (flen < (int)sizeof(missing) - 16) flen += snprintf(missing + flen, sizeof(missing) - (size_t)flen, " %d", scaled[i]);
        }
    }
    VKB_INFO("vertex fetch: %d of %zu *_SCALED formats%s%s", (int)(sizeof(scaled) / sizeof(scaled[0])) - nm,
             sizeof(scaled) / sizeof(scaled[0]), nm ? ", without:" : "", missing);
    uint32_t n = 0;
    dt->vkEnumerateDeviceExtensionProperties(pd, NULL, &n, NULL);
    VkExtensionProperties *e = calloc(n ? n : 1, sizeof(*e));
    dt->vkEnumerateDeviceExtensionProperties(pd, NULL, &n, e);
    static const char *const watch[] = {
        "VK_EXT_depth_clip_enable", "VK_EXT_vertex_attribute_divisor", "VK_KHR_vertex_attribute_divisor",
        "VK_EXT_external_memory_dma_buf", "VK_EXT_image_drm_format_modifier", "VK_KHR_external_memory_fd",
        "VK_EXT_external_memory_host", "VK_ANDROID_external_memory_android_hardware_buffer",
        "VK_KHR_external_semaphore_fd", "VK_KHR_external_fence_fd", "VK_EXT_queue_family_foreign",
        "VK_EXT_robustness2", "VK_EXT_transform_feedback", "VK_EXT_custom_border_color",
        "VK_EXT_mutable_descriptor_type", "VK_VALVE_mutable_descriptor_type", "VK_EXT_extended_dynamic_state3",
        "VK_EXT_graphics_pipeline_library", "VK_EXT_physical_device_drm", "VK_KHR_push_descriptor",
        "VK_EXT_descriptor_indexing", "VK_KHR_timeline_semaphore", "VK_EXT_memory_budget",
        "VK_KHR_maintenance5", "VK_EXT_line_rasterization", "VK_EXT_provoking_vertex",
    };
    char line[1024];
    size_t len = 0;
    line[0] = 0;
    for (size_t i = 0; i < sizeof(watch) / sizeof(watch[0]); i++) {
        int ok = has_ext(e, n, watch[i]);
        len += (size_t)snprintf(line + len, sizeof(line) - len, "%s%s%s", len ? " " : "", ok ? "+" : "-", watch[i] + 3);
        if (len > 700 || i + 1 == sizeof(watch) / sizeof(watch[0])) {
            VKB_INFO("extensions: %s", line);
            len = 0;
            line[0] = 0;
        }
    }
    VKB_INFO("%u device extensions in total", n);
    /* D3D11 stream output (DXVK refuses CreateGeometryShaderWithStreamOutput without transformFeedback;
     * DrawAuto is vkCmdDrawIndirectByteCountEXT, transformFeedbackDraw), and graphics pipeline
     * libraries (DXVK's GPL path, the fossils Steam downloads), as the driver reports them. */
    if (dt->vkGetPhysicalDeviceFeatures2 && dt->vkGetPhysicalDeviceProperties2) {
        int xfb = has_ext(e, n, "VK_EXT_transform_feedback"), gpl = has_ext(e, n, "VK_EXT_graphics_pipeline_library");
        VkPhysicalDeviceTransformFeedbackFeaturesEXT xf = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT};
        VkPhysicalDeviceGraphicsPipelineLibraryFeaturesEXT gf = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GRAPHICS_PIPELINE_LIBRARY_FEATURES_EXT};
        VkPhysicalDeviceFeatures2 f2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
        if (xfb) xf.pNext = f2.pNext, f2.pNext = &xf;
        if (gpl) gf.pNext = f2.pNext, f2.pNext = &gf;
        VkPhysicalDeviceTransformFeedbackPropertiesEXT xp = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_PROPERTIES_EXT};
        VkPhysicalDeviceProperties2 p2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, xfb ? &xp : NULL};
        if (xfb || gpl) dt->vkGetPhysicalDeviceFeatures2(pd, &f2);
        if (xfb) dt->vkGetPhysicalDeviceProperties2(pd, &p2);
        if (xfb)
            VKB_INFO("transform feedback: transformFeedback=%u geometryStreams=%u; %u buffers, %u streams, draw=%u, queries=%u, "
                     "rasterizationStreamSelect=%u, maxDataSize %u, maxBufferDataStride %u",
                     xf.transformFeedback, xf.geometryStreams, xp.maxTransformFeedbackBuffers, xp.maxTransformFeedbackStreams,
                     xp.transformFeedbackDraw, xp.transformFeedbackQueries, xp.transformFeedbackRasterizationStreamSelect,
                     xp.maxTransformFeedbackBufferDataSize, xp.maxTransformFeedbackBufferDataStride);
        else
            VKB_INFO("transform feedback: the driver has no VK_EXT_transform_feedback (D3D11 stream output unavailable)");
        if (gpl) VKB_INFO("graphics pipeline library: graphicsPipelineLibrary=%u (the client hides it when clip distances are emulated)",
                          gf.graphicsPipelineLibrary);
    }
    /* All of them, until the device runs show which ones the server's process sees (it is not an
     * app process, and saw fewer than the capability viewer on the same tablet). */
    len = 0;
    line[0] = 0;
    for (uint32_t i = 0; i < n; i++) {
        len += (size_t)snprintf(line + len, sizeof(line) - len, "%s%s:%u", len ? " " : "", e[i].extensionName + 3, e[i].specVersion);
        if (len > 700 || i + 1 == n) {
            VKB_INFO("  all: %s", line);
            len = 0;
            line[0] = 0;
        }
    }
    free(e);
    VkPhysicalDeviceMemoryProperties mp;
    dt->vkGetPhysicalDeviceMemoryProperties(pd, &mp);
    for (uint32_t i = 0; i < mp.memoryHeapCount; i++)
        VKB_INFO("memory heap %u: %llu MB flags 0x%x", i, (unsigned long long)(mp.memoryHeaps[i].size >> 20), mp.memoryHeaps[i].flags);
    for (uint32_t i = 0; i < mp.memoryTypeCount; i++)
        VKB_INFO("memory type %u: heap %u flags 0x%x", i, mp.memoryTypes[i].heapIndex, mp.memoryTypes[i].propertyFlags);
}

int vkb_selftest_too_old; /* GPUs the self-test left unserved: their driver is older than Vulkan 1.1 */

void vkb_selftest_all(void)
{
    uint32_t api = VK_API_VERSION_1_0;
    if (vkb_global_dt.vkEnumerateInstanceVersion) vkb_global_dt.vkEnumerateInstanceVersion(&api);
    if (api > VK_API_VERSION_1_3) api = VK_API_VERSION_1_3;
    VkApplicationInfo app = {VK_STRUCTURE_TYPE_APPLICATION_INFO, NULL, "vkbridge-selftest", 1, "vkbridge", 1, api};
    VkInstanceCreateInfo ci = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, NULL, 0, &app, 0, NULL, 0, NULL};
    VkInstance inst;
    VkResult r = vkb_global_dt.vkCreateInstance(&ci, NULL, &inst);
    if (r != VK_SUCCESS) {
        VKB_ERR("self-test: vkCreateInstance failed (%d); the driver is unusable", r);
        return;
    }
    vkb_dispatch dt;
    vkb_dispatch_load_instance(&dt, vkb_gipa, inst);
    uint32_t n = 0;
    dt.vkEnumeratePhysicalDevices(inst, &n, NULL);
    if (n > VKB_MAX_PDS) n = VKB_MAX_PDS;
    VkPhysicalDevice pds[VKB_MAX_PDS];
    dt.vkEnumeratePhysicalDevices(inst, &n, pds);
    VKB_INFO("self-test: loader Vulkan %u.%u, %u physical device(s)", VK_API_VERSION_MAJOR(api), VK_API_VERSION_MINOR(api), n);
    for (uint32_t i = 0; i < n; i++) {
        /* a player log (Note 8 Mali-G71, Android 9): a Vulkan 1.0 driver under a 1.1 loader has no 1.1 core
         * physical-device entry points, and every one below needs them: said plainly, the GPU not served */
        if (!dt.vkGetPhysicalDeviceProperties2) {
            VkPhysicalDeviceProperties p1 = {0};
            if (dt.vkGetPhysicalDeviceProperties) dt.vkGetPhysicalDeviceProperties(pds[i], &p1);
            const char *miss = "vkGetPhysicalDeviceProperties2";
            VKB_ERR("self-test: this phone's GPU driver is too old: %s, Vulkan %u.%u.%u, driver 0x%08x, has no %s (MaliBridge needs "
                    "Vulkan 1.1); this GPU is not served",
                    p1.deviceName[0] ? p1.deviceName : "the GPU", VK_API_VERSION_MAJOR(p1.apiVersion), VK_API_VERSION_MINOR(p1.apiVersion),
                    VK_API_VERSION_PATCH(p1.apiVersion), p1.driverVersion, miss);
            vkb_selftest_too_old++;
            continue;
        }
        VkPhysicalDeviceIDProperties id = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ID_PROPERTIES};
        VkPhysicalDeviceProperties2 p2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, &id};
        dt.vkGetPhysicalDeviceProperties2(pds[i], &p2);
        log_device(&dt, pds[i], &p2.properties);
        vkb_driver_log(&dt, pds[i], api);
        vkb_pd_knowledge *k = &vkb_pds[vkb_npds++];
        memcpy(k->uuid, id.deviceUUID, VK_UUID_SIZE);
        snprintf(k->name, sizeof(k->name), "%s", p2.properties.deviceName);
        k->info.real_api_version = p2.properties.apiVersion;
        k->info.driver_id = vkb_driver_id(&dt, pds[i], api);
        vkb_zink_profile_probe(id.deviceUUID, p2.properties.vendorID, k->info.driver_id, api); /* pv_zink_name (PV-08) */
        vkb_promote_decide(&dt, pds[i]);
        vkb_mem_selftest(k, inst, &dt, pds[i]);
        k->info.emu_available = vkb_emu_detect(&dt, pds[i], &k->info.missing);
        k->info.emu = k->info.emu_available;
        const char *emu_env = vkb_srv_env_global("VKBRIDGE_EMULATE");
        if (emu_env && !strcmp(emu_env, "0")) k->info.emu = 0;
        /* what the driver really does (server_probe.c): may switch emulations on */
        vkb_probe_device(k, inst, &dt, pds[i]);
        k->valid = 1;
        VKB_INFO("%s: memory sharing = %s, missing 0x%x, emulating 0x%x", k->name, vkb_mem_strategy_name(k->info.strategy),
                 k->info.missing, k->info.emu);
    }
    dt.vkDestroyInstance(inst, NULL);
    vkb_promote_write_apps_file();
    vkb_probe_start_background();
}

/* ------------------------------------------------------------------ instance */

void vkb_sv_vkCreateInstance(vkb_srv_call *c)
{
    VkInstanceCreateInfo *ci = NULL;
    if (vkb_dec_u8(&c->d)) {
        ci = vkb_dec_alloc(&c->d, sizeof(*ci));
        if (ci) vkb_dec_VkInstanceCreateInfo(&c->d, ci);
    }
    uint8_t want_out = vkb_dec_u8(&c->d);
    if (c->d.err || !ci || !want_out) {
        vkb_srv_bad_message(c);
        return;
    }
    VkInstance inst = VK_NULL_HANDLE;
    /* pv_zink_name (PV-08): PowerVR's driver profiles the engine name "mesa zink"; the driver is
     * asked under a neutral one where the startup probe saw it, the app's name stays everywhere else */
    const char *app_engine = ci->pApplicationInfo ? ci->pApplicationInfo->pEngineName : NULL, *engine_why_name = NULL;
    char engine_why[320];
    if ((engine_why_name = vkb_errata_zink_engine(app_engine, engine_why, sizeof(engine_why))))
        ((VkApplicationInfo *)ci->pApplicationInfo)->pEngineName = engine_why_name;
    VkResult r = vkb_global_dt.vkCreateInstance(ci, NULL, &inst);
    if (engine_why_name) {
        ((VkApplicationInfo *)ci->pApplicationInfo)->pEngineName = app_engine;
        VKB_INFO("errata: pv_zink_name: instance made under engine name \"%s\" instead of \"%s\" (%s) - PV-08", engine_why_name, app_engine,
                 engine_why);
    }
    uint32_t id = 0;
    if (r == VK_SUCCESS) {
        vkb_srv_table *t = calloc(1, sizeof(*t));
        pthread_mutex_init(&t->lock, NULL);
        t->instance = inst;
        t->proc = c->conn->proc;
        t->api_version = ci->pApplicationInfo ? ci->pApplicationInfo->apiVersion : VK_API_VERSION_1_0;
        t->zink = ci->pApplicationInfo && ci->pApplicationInfo->pEngineName && !strncmp(ci->pApplicationInfo->pEngineName, "mesa zink", 9);
        t->vkd3d = ci->pApplicationInfo && ci->pApplicationInfo->pEngineName && !strcmp(ci->pApplicationInfo->pEngineName, "vkd3d");
        t->dxvk = ci->pApplicationInfo && ci->pApplicationInfo->pEngineName && !strcmp(ci->pApplicationInfo->pEngineName, "DXVK");
        t->promote_ui = ci->pApplicationInfo && ci->pApplicationInfo->pApplicationName &&
                        !strcmp(ci->pApplicationInfo->pApplicationName, "gamescope");
        vkb_dispatch_load_instance(&t->real, vkb_gipa, inst);
        vkb_emu_linearstorage_instance_init(t); /* host: a driver refusing LINEAR storage images, beneath every layer */
        vkb_emu_pvmutable_instance_init(t);     /* host: PowerVR refusing the mutable LINEAR dma-buf image query, beneath every layer */
        t->dt = t->real;
        vkb_opaque_instance_install(t);
        vkb_dab_instance_install(t); /* dma-bufs over AHardwareBuffers: their queries */
        vkb_mem_instance_install(t);
        vkb_emu_instance_install(t);
        vkb_sparse_instance_install(t);
        vkb_errata_pvmutable_instance_install(t); /* PV-02: the image-format query, over the emulations' */
        vkb_mem_mutable_instance_install(t);      /* PR mutable dma-buf retry, over PV-02's answer */
        vkb_promote_instance_install(t);
        vkb_vidyn_instance_install(t); /* over the promotion's feature query */
        vkb_errata_gs_instance_install(t); /* over all of them, its processes only */
        t->zink_renamed = engine_why_name != NULL;
        vkb_errata_zink_instance_install(t); /* PV-08: over everything, renamed Zink instances only */
        id = vkb_table_register(t);
        if (!id) {
            t->real.vkDestroyInstance(inst, NULL);
            free(t);
            r = VK_ERROR_OUT_OF_HOST_MEMORY;
            inst = VK_NULL_HANDLE;
        } else {
            vkb_report_instance(t, ci);
            VKB_INFO("instance %u created (app \"%s\", engine \"%s\", Vulkan %u.%u)", id,
                     ci->pApplicationInfo && ci->pApplicationInfo->pApplicationName ? ci->pApplicationInfo->pApplicationName : "",
                     ci->pApplicationInfo && ci->pApplicationInfo->pEngineName ? ci->pApplicationInfo->pEngineName : "",
                     VK_API_VERSION_MAJOR(t->api_version), VK_API_VERSION_MINOR(t->api_version));
        }
    } else {
        VKB_ERR("vkCreateInstance failed: %d", r);
    }
    vkb_enc_u32(&c->r, (uint32_t)r);
    vkb_enc_u64(&c->r, (uint64_t)(uintptr_t)inst);
    vkb_enc_u32(&c->r, id);
}

void vkb_sv_vkDestroyInstance(vkb_srv_call *c)
{
    VkInstance inst = (VkInstance)(uintptr_t)vkb_dec_u64(&c->d);
    vkb_srv_table *t = c->table;
    if (!t || t->is_device || t->instance != inst) {
        vkb_srv_bad_message(c);
        return;
    }
    /* an instance whose device a stopped driver thread may still use is left as it is (server_lost.c) */
    if (vkb_lost_stopped(t)) {
        VKB_WARN("instance %u is left as it is: a device of it was stopped after a driver thread's fault", t->id);
        return;
    }
    /* a device the program did not destroy goes first (server_conn.c); one to be left keeps the instance too */
    if (!vkb_srv_instance_orphans(t)) {
        VKB_WARN("instance %u is left as it is: a device of it is left alive (stopped, or a sync-fd export in the driver)", t->id);
        return;
    }
    vkb_table_unregister(t);
    t->real.vkDestroyInstance(inst, NULL);
    pthread_mutex_destroy(&t->lock);
    free(t);
    c->table = NULL;
}

void vkb_sv_vkbQueryServer(vkb_srv_call *c)
{
    VkPhysicalDevice pd = (VkPhysicalDevice)(uintptr_t)vkb_dec_u64(&c->d);
    if (c->d.err || !c->table) {
        vkb_srv_bad_message(c);
        return;
    }
    vkb_srv_env_refresh(); /* <cache dir>/env as it is now: the switches below come from it too */
    int mode = vkb_pds_select_mode();
    const vkb_pd_knowledge *k = vkb_pd_lookup(c->dt, pd);
    vkb_server_pd_info info;
    memset(&info, 0, sizeof(info));
    if (k) info = k->info;
    else VKB_WARN("query for a physical device the self-test did not see");
    info.client_knobs = vkb_preset_client_knobs(); /* the client's switches: the game's preset file, <cache dir>/env, ... */
    info.client_knobs |= vkb_syncfd_client_knobs(info.driver_id); /* server_syncfd.c */
    info.perf_src = vkb_preset_perf_src(); /* where those switches came from: the client's 'perf-switches:' line */
    vkb_srv_fast_create_set(c->conn->proc, VKB_KNOB_GET(info.client_knobs, VKB_KNOB_FAST_CREATE_SHIFT) == VKB_KNOB_ON ? 2 : 1);
    /* The bridge's own timeline semaphores (server_timeline.c, Mali r18p0/r19p0): the sync mirror's
     * fence slot waits on a timeline of its own in a second batch, which the bridge's timelines turn
     * into a CPU wait for the GPU inside every submit with a fence (gamescope's every frame). The
     * mirror stays off there; VKBRIDGE_SYNC_MIRROR=1 in the guest still turns it on. */
    if (vkb_timeline_missing(c->dt, pd)) {
        info.client_knobs = (info.client_knobs & ~(3u << VKB_KNOB_SYNC_MIRROR_SHIFT)) | (VKB_KNOB_OFF << VKB_KNOB_SYNC_MIRROR_SHIFT);
        VKB_ONCE(VKB_LOG_INFO, "sync mirror off: the timeline semaphores are the bridge's (fence and event status on the wire)");
    }
    vkb_preset_client_values(&info, c->conn->proc); /* the heap cap and GPU identity the app is shown, the same way */
    info.hitch_ms = vkb_hitch_ms_setting();        /* the per-hitch line (server_hitch.c), the same way */
    if (info.hitch_ms) vkb_hitch_enable(c->conn->proc, info.hitch_ms);
    info.latlog = vkb_lat_setting();               /* the latency log (server_latency.c), the same way */
    info.frame_queue = vkb_frame_queue_setting();  /* the frame queue cap (client/wsi.c), the same way */
    info.present_wait = vkb_present_wait_setting(); /* present ids and waits offered (client/wsi.c), the same way */
    vkb_mem_cached_gate(&info, mode); /* server_memory.c: cached readback per VKBRIDGE_CACHED_READBACK and the mode */
    info.api_cap = vkb_steam_api_cap(c->table, pd); /* server_apicap.c: Steam mode's own processes at Vulkan 1.1 (the black screen) */
    if ((info.emu & (VKB_EMU_BGR10_VTX | VKB_EMU_UF11_VTX)) && !vkb_emu_bgr10_for(c->table, pd))
        info.emu &= ~(VKB_EMU_BGR10_VTX | VKB_EMU_UF11_VTX);
    {
        /* outside the A1 fix (a game's DXVK, vkd3d, native Vulkan): the driver's dynamic rendering */
        uint32_t not_a1 = vkb_emu_a1_not_for(c->table);
        info.emu &= ~not_a1;
        info.missing &= ~not_a1;
    }
    /* the bridge's VK_EXT_memory_budget: DXVK and vkd3d-proton only; the instance remembers the device it answers for */
    if ((info.emu & VKB_EMU_MEM_BUDGET) && !vkb_emu_membudget_for(c->table)) info.emu &= ~VKB_EMU_MEM_BUDGET;
    if (info.emu & VKB_EMU_MEM_BUDGET) __atomic_store_n(&c->table->membudget_pd, pd, __ATOMIC_RELEASE);
    vkb_enc_raw(&c->r, &info, sizeof(info));
}

/* ------------------------------------------------------------------ device */

static int list_has(const char *const *l, uint32_t n, const char *s)
{
    for (uint32_t i = 0; i < n; i++)
        if (l[i] && !strcmp(l[i], s)) return 1;
    return 0;
}

void vkb_sv_vkCreateDevice(vkb_srv_call *c)
{
    VkPhysicalDevice pd = (VkPhysicalDevice)(uintptr_t)vkb_dec_u64(&c->d);
    VkDeviceCreateInfo *ci = NULL;
    if (vkb_dec_u8(&c->d)) {
        ci = vkb_dec_alloc(&c->d, sizeof(*ci));
        if (ci) vkb_dec_VkDeviceCreateInfo(&c->d, ci);
    }
    uint8_t want_out = vkb_dec_u8(&c->d);
    vkb_srv_table *inst = c->table;
    if (c->d.err || !ci || !want_out || !inst || inst->is_device) {
        vkb_srv_bad_message(c);
        return;
    }
    vkb_srv_env_reload(); /* <cache dir>/env: per-device test toggles without restarting the app */
    vkb_srv_stats_reload();
    vkb_pds_select_mode(); /* after the overrides: VKBRIDGE_MODE may be one */
    const vkb_pd_knowledge *k = vkb_pd_lookup(&inst->real, pd);
    uint32_t strategy = k ? k->info.strategy : VKB_MEM_NONE;
    uint32_t emu = k ? k->info.emu : 0;
    if ((emu & (VKB_EMU_BGR10_VTX | VKB_EMU_UF11_VTX)) && !vkb_emu_bgr10_for(inst, pd)) emu &= ~(VKB_EMU_BGR10_VTX | VKB_EMU_UF11_VTX);
    emu &= ~vkb_emu_a1_not_for(inst); /* the driver's dynamic rendering outside the A1 fix */
    if (!vkb_emu_membudget_for(inst)) emu &= ~VKB_EMU_MEM_BUDGET;
    {
        /* VKBRIDGE_EMU_OFF=<hex mask of VKB_EMU_* bits>: this device runs without those emulations
         * (the client still reports their features: for bisecting, not for games). */
        const char *off = vkb_srv_env("VKBRIDGE_EMU_OFF");
        uint32_t mask = off ? (uint32_t)strtoul(off, NULL, 16) : 0;
        if (mask & emu) {
            VKB_INFO("vkCreateDevice: emulation 0x%x off (VKBRIDGE_EMU_OFF), 0x%x left", mask & emu, emu & ~mask);
            emu &= ~mask;
        }
    }
    const char *no_wsi = vkb_srv_env("VKBRIDGE_NO_WSI_EXTS");
    int add_wsi = !(no_wsi && *no_wsi && strcmp(no_wsi, "0"));

    /* Extensions the server itself needs (memory sharing), when the driver has them. */
    uint32_t avail_n = 0;
    inst->real.vkEnumerateDeviceExtensionProperties(pd, NULL, &avail_n, NULL);
    VkExtensionProperties *avail = vkb_dec_alloc(&c->d, (avail_n ? avail_n : 1) * sizeof(*avail));
    inst->real.vkEnumerateDeviceExtensionProperties(pd, NULL, &avail_n, avail);
    uint32_t extra_n = 0;
    char not_passed[600] = "";
    const char *const *extra = vkb_mem_required_extensions(strategy, &extra_n);
    uint32_t max_exts = ci->enabledExtensionCount + extra_n + 24;
    const char **exts = vkb_dec_alloc(&c->d, max_exts * sizeof(char *));
    /* What the driver actually gets:
     * 1. only the extensions it has,
     * 2. the app's EXT names translated to the driver's KHR names if necessary,
     * 3. the emulated and client-side ones dropped */
    uint32_t n = vkb_caps_filter_device_extensions(emu, avail, avail_n,
                                                   ci->ppEnabledExtensionNames, ci->enabledExtensionCount,
                                                   exts, max_exts, ext_faked, NULL,
                                                   not_passed, sizeof(not_passed));
    for (uint32_t i = 0; i < extra_n; i++)
        if (has_ext(avail, avail_n, extra[i]) && !list_has(exts, n, extra[i])) exts[n++] = extra[i];
    /* What the client's presentation code uses on every device (dma-buf swapchains, sync fds). */
    static const char *const wsi_exts[] = {
        "VK_KHR_external_memory_fd", "VK_EXT_external_memory_dma_buf", "VK_KHR_image_format_list",
        "VK_EXT_image_drm_format_modifier", "VK_KHR_external_semaphore_fd", "VK_KHR_external_fence_fd",
    };
    for (size_t i = 0; add_wsi && i < sizeof(wsi_exts) / sizeof(wsi_exts[0]); i++)
        if (has_ext(avail, avail_n, wsi_exts[i]) && !list_has(exts, n, wsi_exts[i])) exts[n++] = wsi_exts[i];
    /* dma-bufs over AHardwareBuffers (server_dmabuf_ahb.c): the driver's AHardwareBuffer import */
    if (emu & VKB_EMU_DMABUF_AHB) {
        uint32_t dn;
        const char *const *de = vkb_dab_driver_exts(&dn);
        for (uint32_t i = 0; i < dn; i++)
            if (has_ext(avail, avail_n, de[i]) && !list_has(exts, n, de[i])) exts[n++] = de[i];
    }
    /* VK_KHR_load_store_op_none is the driver's EXT one under another name (same enumerants). */
    if ((emu & VKB_EMU_LOADSTORE_NONE) && has_ext(avail, avail_n, "VK_EXT_load_store_op_none") &&
        !list_has(exts, n, "VK_EXT_load_store_op_none"))
        exts[n++] = "VK_EXT_load_store_op_none";
    /* Dynamic rendering emulated with render passes (server_emu_dynrend.c): vkCreateRenderPass2,
     * and depth/stencil resolves, from the extensions on a driver below Vulkan 1.2. */
    if (emu & VKB_EMU_DYN_RENDER) {
        static const char *const dr_exts[] = {"VK_KHR_multiview", "VK_KHR_maintenance2", "VK_KHR_create_renderpass2", "VK_KHR_depth_stencil_resolve"};
        for (size_t i = 0; i < sizeof(dr_exts) / sizeof(dr_exts[0]); i++)
            if (has_ext(avail, avail_n, dr_exts[i]) && !list_has(exts, n, dr_exts[i])) exts[n++] = dr_exts[i];
    }
    /* BC6H transcoded to ASTC HDR, on a device below Vulkan 1.3 (vkb_emu_device_create_info). */
    if ((emu & VKB_EMU_BCN) && vkb_emu_bcn_astc_hdr(&inst->real, pd, inst->api_version) == 2 &&
        !list_has(exts, n, "VK_EXT_texture_compression_astc_hdr"))
        exts[n++] = "VK_EXT_texture_compression_astc_hdr";
    /* VK_EXT_device_fault: the driver's own report of what faulted, asked for once at a loss (the loss record,
     * server_lostlog.c; and the hang detector). Only where the driver lists it AND its deviceFault feature says yes;
     * a vkCreateDevice that fails with it is made again without it (below). The app never sees it (codegen). */
    int fault_state = 0, ll_test = vkb_ll_test_mode();
    VkPhysicalDeviceFaultFeaturesEXT *fault_ff = NULL;
    if ((vkb_hang_wanted() || vkb_ll_wanted()) && has_ext(avail, avail_n, "VK_EXT_device_fault") && !list_has(exts, n, "VK_EXT_device_fault")) {
        VkPhysicalDeviceFaultFeaturesEXT have = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_EXT};
        VkPhysicalDeviceFeatures2 f2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, &have};
        if (inst->real.vkGetPhysicalDeviceFeatures2) inst->real.vkGetPhysicalDeviceFeatures2(pd, &f2);
        VkPhysicalDeviceFaultFeaturesEXT *ff = have.deviceFault ? vkb_dec_alloc(&c->d, sizeof(*ff)) : NULL;
        if (!have.deviceFault) {
            fault_state = -2;
            VKB_INFO("vkCreateDevice: the driver lists VK_EXT_device_fault without its deviceFault feature: not asked for");
        } else if (ff) {
            memset(ff, 0, sizeof(*ff));
            ff->sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FAULT_FEATURES_EXT;
            ff->deviceFault = VK_TRUE;
            ff->pNext = (void *)ci->pNext;
            ci->pNext = ff;
            exts[n++] = "VK_EXT_device_fault";
            fault_state = 1;
            fault_ff = ff;
        }
    } else if (ll_test) {
        fault_state = 2; /* host tests: the driver offers it (imitated; lavapipe is not given it) */
    }
    /* robustness2 reported without the driver having it (VKB_EMU_ROBUSTNESS2): robustBufferAccess
     * is turned on for robustBufferAccess2 (server_emu.c), and image robustness, where the driver
     * has it, for robustImageAccess2: out-of-bounds texel accesses then read zero or an in-bounds
     * texel instead of whatever lies past the image. Lee Gao's compat_layer (MIT) does the same for
     * its robustness2 emulation. VKBRIDGE_NO_FORCED_ROBUSTNESS=1 leaves both to the app. */
    const char *no_robust = vkb_srv_env("VKBRIDGE_NO_FORCED_ROBUSTNESS");
    int r2_stand_in = (emu & VKB_EMU_ROBUSTNESS2) || vkb_emu_robust2_image_stand_in(inst, pd, emu, ci); /* or robustImageAccess2 asked, lacking */
    if (r2_stand_in && !(no_robust && *no_robust && strcmp(no_robust, "0")) &&
        inst->real.vkGetPhysicalDeviceFeatures2) {
        VkPhysicalDeviceImageRobustnessFeatures have = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ROBUSTNESS_FEATURES};
        VkPhysicalDeviceFeatures2 f2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, &have};
        inst->real.vkGetPhysicalDeviceFeatures2(pd, &f2);
        VkPhysicalDeviceProperties dp;
        inst->real.vkGetPhysicalDeviceProperties(pd, &dp);
        int core = dp.apiVersion >= VK_API_VERSION_1_3 && inst->api_version >= VK_API_VERSION_1_3;
        int ext = has_ext(avail, avail_n, "VK_EXT_image_robustness");
        VkBaseOutStructure *v13 = NULL, *ir = NULL;
        for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci->pNext; b; b = b->pNext) {
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES) v13 = b;
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ROBUSTNESS_FEATURES) ir = b;
        }
        int on = 0;
        if (!have.robustImageAccess) {
            /* nothing to turn on */
        } else if (v13) {
            on = ((VkPhysicalDeviceVulkan13Features *)v13)->robustImageAccess = VK_TRUE;
        } else if (ir) {
            on = ((VkPhysicalDeviceImageRobustnessFeatures *)ir)->robustImageAccess = VK_TRUE;
        } else if (core || ext) {
            VkPhysicalDeviceImageRobustnessFeatures *rf = vkb_dec_alloc(&c->d, sizeof(*rf));
            if (rf) {
                memset(rf, 0, sizeof(*rf));
                rf->sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_ROBUSTNESS_FEATURES;
                rf->robustImageAccess = VK_TRUE;
                rf->pNext = (void *)ci->pNext;
                ci->pNext = rf;
                if (!core && !list_has(exts, n, "VK_EXT_image_robustness")) exts[n++] = "VK_EXT_image_robustness";
                on = 1;
            }
        }
        if (on) VKB_INFO("vkCreateDevice: robustImageAccess on (robustness2 %s)", (emu & VKB_EMU_ROBUSTNESS2) ? "emulated" : "robustImageAccess2 reported");
    }
    int nocomp = 0;
    /* Also for the GPU profiler, which asks each attachment image whether it got AFBC. */
    if ((vkb_nocomp_wanted() || vkb_gprof_wanted()) && has_ext(avail, avail_n, "VK_EXT_image_compression_control")) {
        VkPhysicalDeviceImageCompressionControlFeaturesEXT *cf = vkb_dec_alloc(&c->d, sizeof(*cf));
        if (cf) {
            memset(cf, 0, sizeof(*cf));
            cf->sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_IMAGE_COMPRESSION_CONTROL_FEATURES_EXT;
            cf->imageCompressionControl = VK_TRUE;
            cf->pNext = (void *)ci->pNext;
            ci->pNext = cf;
            if (!list_has(exts, n, "VK_EXT_image_compression_control")) exts[n++] = "VK_EXT_image_compression_control";
            nocomp = vkb_nocomp_wanted();
        }
    }
    /* Vulkan 1.2 / 1.3 on a driver below it: the extensions' structures and names (server_promote.c). */
    exts = vkb_promote_device_create_info(inst, pd, ci, exts, &n, c->d.arena);
    /* Timeline semaphores on wherever the driver has them: the client's fence mirror
     * (client/syncmirror.c) orders its status write after a submit with one. Turning a feature on
     * that the app did not ask for changes nothing the app sees. */
    if (inst->real.vkGetPhysicalDeviceFeatures2) {
        VkPhysicalDeviceTimelineSemaphoreFeatures have = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES};
        VkPhysicalDeviceFeatures2 f2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2, &have};
        inst->real.vkGetPhysicalDeviceFeatures2(pd, &f2);
        VkPhysicalDeviceProperties dp;
        inst->real.vkGetPhysicalDeviceProperties(pd, &dp);
        int core = dp.apiVersion >= VK_API_VERSION_1_2 && inst->api_version >= VK_API_VERSION_1_2;
        int ext = has_ext(avail, avail_n, "VK_KHR_timeline_semaphore");
        VkBaseOutStructure *v12 = NULL, *tl = NULL;
        for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci->pNext; b; b = b->pNext) {
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES) v12 = b;
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES) tl = b;
        }
        if (!have.timelineSemaphore) {
            /* nothing to turn on */
        } else if (v12) {
            ((VkPhysicalDeviceVulkan12Features *)v12)->timelineSemaphore = VK_TRUE;
        } else if (tl) {
            ((VkPhysicalDeviceTimelineSemaphoreFeatures *)tl)->timelineSemaphore = VK_TRUE;
        } else if (core || ext) {
            VkPhysicalDeviceTimelineSemaphoreFeatures *tf = vkb_dec_alloc(&c->d, sizeof(*tf));
            if (tf) {
                memset(tf, 0, sizeof(*tf));
                tf->sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES;
                tf->timelineSemaphore = VK_TRUE;
                tf->pNext = (void *)ci->pNext;
                ci->pNext = tf;
                if (!core && !list_has(exts, n, "VK_KHR_timeline_semaphore")) exts[n++] = "VK_KHR_timeline_semaphore";
            }
        }
    }
    int vidyn = vkb_vidyn_device_create_info(inst, pd, emu, ci, exts, &n); /* Zink's vertex input dynamic state (server_vidyn.c) */
    ci->enabledExtensionCount = n;
    ci->ppEnabledExtensionNames = exts;
    ci->enabledLayerCount = 0;
    ci->ppEnabledLayerNames = NULL;

    /* features the client enabled that the GPU lacks (the emulated ones), for the session report */
    char dropped[400] = "";
    {
        VkPhysicalDeviceFeatures have;
        inst->real.vkGetPhysicalDeviceFeatures(pd, &have);
        const VkPhysicalDeviceFeatures *want = ci->pEnabledFeatures;
        for (const VkBaseInStructure *b = ci->pNext; b && !want; b = b->pNext)
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2) want = &((const VkPhysicalDeviceFeatures2 *)b)->features;
        if (want) vkb_report_features(want, &have, dropped, sizeof(dropped));
    }
    vkb_emu_device_create_info(inst, pd, emu, ci, c->d.arena);
    vkb_errata_fp16_device_create_info(inst, pd, ci); /* MK-20: what an app enables anyway */
    vkb_errata_gs_device_create_info(inst, pd, ci);   /* likewise */
    vkb_emu_device_clamp_features(inst, pd, ci, avail, avail_n); /* last: what the driver lacks never reaches it */

    {
        /* What reaches the driver (tablet run 6: gamescope's scalar-layout shaders were refused). */
        char chain[512];
        size_t len = 0;
        chain[0] = 0;
        for (const VkBaseInStructure *b = ci->pNext; b && len < sizeof(chain) - 48; b = b->pNext) {
            len += (size_t)snprintf(chain + len, sizeof(chain) - len, " %d", (int)b->sType);
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES)
                len += (size_t)snprintf(chain + len, sizeof(chain) - len, "(scalar %u)",
                                        ((const VkPhysicalDeviceVulkan12Features *)b)->scalarBlockLayout);
            if (b->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES)
                len += (size_t)snprintf(chain + len, sizeof(chain) - len, "(scalar %u)",
                                        ((const VkPhysicalDeviceScalarBlockLayoutFeatures *)b)->scalarBlockLayout);
        }
        VKB_INFO("vkCreateDevice: pEnabledFeatures %s, chain:%s", ci->pEnabledFeatures ? "set" : "null", chain);
    }
    VkDevice dev = VK_NULL_HANDLE;
    VkResult r = fault_state == 2 && ll_test == 4 ? VK_ERROR_EXTENSION_NOT_PRESENT /* host tests: refused once */
                                                  : inst->real.vkCreateDevice(pd, ci, NULL, &dev);
    if (r != VK_SUCCESS && (fault_state == 1 || (fault_state == 2 && ll_test == 4))) {
        /* a driver that lists VK_EXT_device_fault and refuses it: the device without it, as before it was asked for */
        VKB_WARN("vkCreateDevice refused VK_EXT_device_fault (%d): the device is made without it (no driver fault report at a loss)", r);
        for (VkBaseOutStructure *b = (VkBaseOutStructure *)ci; fault_ff && b; b = b->pNext)
            if (b->pNext == (VkBaseOutStructure *)fault_ff) {
                b->pNext = (VkBaseOutStructure *)fault_ff->pNext;
                break;
            }
        for (uint32_t i = 0; fault_state == 1 && i < n; i++)
            if (exts[i] && !strcmp(exts[i], "VK_EXT_device_fault")) {
                for (uint32_t k = i + 1; k < n; k++) exts[k - 1] = exts[k];
                n--;
                break;
            }
        ci->enabledExtensionCount = n;
        fault_state = -1;
        dev = VK_NULL_HANDLE;
        r = inst->real.vkCreateDevice(pd, ci, NULL, &dev);
    }
    uint32_t id = 0;
    if (r == VK_SUCCESS) {
        vkb_srv_table *t = calloc(1, sizeof(*t));
        pthread_mutex_init(&t->lock, NULL);
        t->is_device = 1;
        t->proc = c->conn->proc;
        t->instance = inst->instance;
        t->device = dev;
        t->physical = pd;
        t->parent = inst;
        t->pd = k;
        t->api_version = inst->api_version;
        t->device_fault = fault_state;
        t->real = inst->real;
        PFN_vkGetDeviceProcAddr gdpa = vkb_promote_gdpa((PFN_vkGetDeviceProcAddr)vkb_gipa(inst->instance, "vkGetDeviceProcAddr"));
        vkb_dispatch_load_device(&t->real, gdpa, dev);
        vkb_children_fake_init(t); /* host: a PowerVR driver whose vkDestroyDevice never returns with live render objects */
        vkb_children_device_init(t); /* the very bottom: the driver's objects as it makes them (server_children.c) */
        vkb_promote_device_init(t); /* beneath every layer: what reaches the driver is SPIR-V it takes */
        t->dt = t->real;
        id = vkb_table_register(t);
        if (!id) {
            vkb_children_device_destroy(t, 0);
            t->real.vkDestroyDevice(dev, NULL);
            free(t);
            dev = VK_NULL_HANDLE;
            r = VK_ERROR_OUT_OF_HOST_MEMORY;
        } else {
            vkb_crashctx_test_init(t); /* host tests: a client's call faults at the driver, beneath everything */
            vkb_lost_device_init(t); /* beneath every layer: a lost device runs nothing more (server_lost.c) */
            vkb_pvsusp_device_init(t); /* PowerVR: suspended/resumed renderings reach the driver as whole passes (server_pvsusp.c) */
            vkb_qlock_device_init(t); /* beneath everything: every submit, the layers' own too, takes its queue's lock */
            vkb_mem_device_install(t); /* host: another driver's image requirements, beneath every layer */
            vkb_spvfix_fake_init(t); /* host: a driver refusing compute pipelines with YCbCr samplers */
            vkb_cores_device_made(); /* this connection thread and the driver's event threads on the fast cores (server_cores.c) */
            vkb_guard_device_init(t); /* first: every layer's compiles reach the driver through it */
            vkb_nocomp_device_init(t, nocomp);
            vkb_hang_device_init(t);  /* next: sees the driver-level calls of every layer above it */
            vkb_quirks_device_init(t);
            vkb_timeline_device_init(t, emu); /* beneath the errata and emulations: the driver sees binary semaphores only */
            vkb_emu_driver_imitate_init(t); /* host: a driver without maintenance5, beneath the errata fixes */
            vkb_errata_device_init(t); /* driver-near: the emulations' own calls reach the fixes too */
            vkb_dab_device_init(t, emu); /* before the emulations' image records: they note dma-buf images in it */
            vkb_emu_device_init(t, emu);
            vkb_sparse_device_init(t); /* vkd3d-proton's reserved buffers: real memory beneath the layers above */
            vkb_pcache_device_init(t);
            vkb_pools_device_init(t);
            vkb_nulldesc_device_init(t); /* beneath the set names: it maps the driver's sets to their layouts */
            vkb_dsmap_device_init(t);
            vkb_spvfix_device_init(t);
            vkb_trace_device_init(t);
            vkb_gprof_device_init(t); /* wraps what the client's calls reach, emulations included */
            vkb_bvmap_device_init(t); /* last: client-named buffer views are driver views beneath */
            vkb_vidyn_device_init(t, vidyn); /* over every layer that makes pipelines: its variants go through them all */
            vkb_async_device_init(t); /* over every layer that sees pipelines: the client's may be stand-ins */
            vkb_cbfail_device_init(t); /* submits leave out command buffers the driver would not begin (server_conn.c) */
            vkb_syncfd_device_init(t); /* sync-fd exports answered within a deadline (server_syncfd.c) */
            vkb_syncfb_device_init(t); /* a fence the client's mirror saw done is signalled before it is reset (server_syncfb.c) */
            vkb_report_device_init(t); /* outermost: device losses and long waits as the client sees them */
            vkb_pldedup_device_init(t); /* over everything: one driver layout for pipeline layouts made the same way (PowerVR) */
            vkb_mem_export_install(t);
            vkb_errata_pvbgra_export_install(t); /* PV-07: over everything, where the fix is on: converted images' dma-bufs registered */
            VKB_INFO("device %u created on %s (pid %d, %u extensions, memory sharing %s)", id, k ? k->name : "?",
                     t->proc ? t->proc->pid : 0, n, vkb_mem_strategy_name(strategy));
            vkb_mem_log_types(t, id);
            for (uint32_t i = 0; i < n; i++) VKB_DBG("  device extension %s", exts[i]);
        }
    } else {
        VKB_ERR("vkCreateDevice failed: %d (%u extensions)", r, n);
        for (uint32_t i = 0; i < n; i++) VKB_ERR("  requested %s", exts[i]);
        char lacks[1024];
        vkb_emu_device_lacks(inst, pd, ci, avail, avail_n, lacks, sizeof(lacks));
        VKB_ERR("vkCreateDevice failed: the driver lacks: %s", lacks);
    }
    vkb_report_device(inst, ci, r, dropped, not_passed);
    vkb_enc_u32(&c->r, (uint32_t)r);
    vkb_enc_u64(&c->r, (uint64_t)(uintptr_t)dev);
    vkb_enc_u32(&c->r, id);
}

void vkb_sv_vkDestroyDevice(vkb_srv_call *c)
{
    VkDevice dev = (VkDevice)(uintptr_t)vkb_dec_u64(&c->d);
    vkb_srv_table *t = c->table;
    if (!t || !t->is_device || t->device != dev) {
        vkb_srv_bad_message(c);
        return;
    }
    /* its loss record's driver query (server_lostlog.c) ends first; one that does not leaves the device stopped */
    if (vkb_lost_settle(t)) {
        vkb_guard_device_release_charge(t);
        return;
    }
    /* A sync-fd export still blocked in the driver on this device: the device and its table are
     * left as they are (the table stays registered, so its id is not reused under that call). */
    if (vkb_syncfd_device_destroy(t)) {
        vkb_guard_device_release_charge(t);
        return;
    }
    vkb_table_unregister(t);
    vkb_pldedup_device_destroy(t);
    vkb_timeline_device_quiesce(t); /* its queues' workers stop before anything of the device goes */
    vkb_async_device_destroy(t);
    vkb_vidyn_device_destroy(t);
    vkb_emu_device_quiesce(t);
    vkb_cbfail_device_destroy(t);
    vkb_sparse_device_destroy(t);
    vkb_syncfb_device_destroy(t);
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
    vkb_timeline_device_destroy(t);
    vkb_promote_device_destroy(t);
    vkb_hang_device_destroy(t);
    vkb_guard_device_destroy(t);
    vkb_report_device_destroy(t);
    vkb_mem_free_all(t);
    vkb_dab_device_destroy(t);
    vkb_lost_device_destroy(t);
    vkb_children_device_destroy(t, 0); /* the app's own destroy: nothing more destroyed than before */
    t->real.vkDestroyDevice(dev, NULL);
    vkb_qlock_device_destroy(t); /* server_qlock.c: the device's queue locks */
    vkb_pvsusp_device_destroy(t); /* server_pvsusp.c: its totals */
    VKB_INFO("device %u destroyed", t->id);
    pthread_mutex_destroy(&t->lock);
    free(t);
    c->table = NULL;
}
