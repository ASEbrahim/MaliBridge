/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 ASEbrahim and MaliBridge contributors
 *
 * Loader interface, instances, physical devices, devices and queues.
 */
#define _GNU_SOURCE
#include "vkb_client.h"
#include "gen/vkb_client_gen.h"
#include "wsi.h"

#include <stdio.h>
#include <strings.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/* ------------------------------------------------------------------ proc lookup */

static int proc_cmp(const void *a, const void *b)
{
    return strcmp(((const vkb_proc_desc *)a)->name, ((const vkb_proc_desc *)b)->name);
}

static vkb_proc_desc *sorted_procs;
static pthread_once_t procs_once = PTHREAD_ONCE_INIT;

static void procs_init(void)
{
    sorted_procs = malloc(vkb_client_proc_count * sizeof(vkb_proc_desc));
    memcpy(sorted_procs, vkb_client_procs, vkb_client_proc_count * sizeof(vkb_proc_desc));
    qsort(sorted_procs, vkb_client_proc_count, sizeof(vkb_proc_desc), proc_cmp);
}

static const vkb_proc_desc *find_proc(const char *name)
{
    pthread_once(&procs_once, procs_init);
    vkb_proc_desc key = {name, NULL, 0, NULL};
    return bsearch(&key, sorted_procs, vkb_client_proc_count, sizeof(vkb_proc_desc), proc_cmp);
}

int vkb_device_ext_enabled(const vkb_device *d, const char *name)
{
    for (uint32_t i = 0; i < d->enabled_ext_count; i++)
        if (!strcmp(d->enabled_exts[i], name)) return 1;
    return 0;
}

/* "A|B": any of the extensions that bring a command (the proc table's ext). */
static int any_listed(const char *list, int (*has)(const void *, const char *), const void *o)
{
    char one[VK_MAX_EXTENSION_NAME_SIZE];
    for (const char *p = list; *p;) {
        size_t n = strcspn(p, "|");
        snprintf(one, sizeof(one), "%.*s", (int)n, p);
        if (has(o, one)) return 1;
        p += n + (p[n] == '|');
    }
    return 0;
}

static int dev_has(const void *d, const char *name) { return vkb_device_ext_enabled(d, name); }

static int pd_has(const void *o, const char *name)
{
    const vkb_physdev *pd = o;
    for (uint32_t i = 0; i < pd->next; i++)
        if (!strcmp(pd->exts[i].extensionName, name)) return 1;
    return 0;
}

/* Physical-device commands of device extensions (generated entry points): vkGetInstanceProcAddr
 * gives them for every device, as the loader-ICD interface has it; on a device without one of
 * `list` (as the app sees it: hidden ones are not there) they say there is nothing instead of
 * asking the server, whose driver may not have them at all (DroidDeck#165). */
int vkb_physdev_has_ext(VkPhysicalDevice p, const char *list)
{
    vkb_physdev *pd = vkb_pd(p);
    if (!vkb_physdev_ready(pd)) return 0;
    return any_listed(list, pd_has, pd);
}

/* Core commands the server gives a device below their version. Zink (Mesa 26.2) binds vertex
 * buffers with vkCmdBindVertexBuffers2 on every device, also below Vulkan 1.3 and without
 * VK_EXT_extended_dynamic_state (strides NULL then); with no such command it calls a null pointer
 * at its first draw. Where the server emulates dynamic rendering (Mali's Vulkan 1.1 drivers, for
 * Zink) it has that one as vkCmdBindVertexBuffers when the driver lacks it (server_emu_dynrend.c). */
static int beyond_version(const vkb_device *dev, const char *name)
{
    return dev->pd && (dev->pd->info.emu & VKB_EMU_DYN_RENDER) && !strcmp(name, "vkCmdBindVertexBuffers2");
}

PFN_vkVoidFunction vkb_lookup_proc(const char *name, int level_max, vkb_device *dev, vkb_instance *inst)
{
    (void)inst;
    if (!name) return NULL;
    const vkb_proc_desc *p = find_proc(name);
    if (!p) return NULL;
    if (level_max == VKB_LEVEL_DEVICE) {
        if (p->level != VKB_LEVEL_DEVICE) return NULL;
        if (dev && p->ext && !any_listed(p->ext, dev_has, dev)) return NULL;
        /* Core commands newer than the device's Vulkan version do not exist for it. */
        if (dev && p->core && p->core > dev->api_version && !beyond_version(dev, name)) return NULL;
    }
    return p->fn;
}

/* ------------------------------------------------------------------ loader entry points */

VKB_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vk_icdNegotiateLoaderICDInterfaceVersion(uint32_t *pVersion)
{
    if (*pVersion > 5) *pVersion = 5;
    return VK_SUCCESS;
}

VKB_EXPORT VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetInstanceProcAddr(VkInstance instance, const char *pName)
{
    if (!pName) return NULL;
    if (!instance) {
        const vkb_proc_desc *p = find_proc(pName);
        if (!p) return NULL;
        if (p->level == VKB_LEVEL_GLOBAL || !strcmp(pName, "vkGetInstanceProcAddr")) return p->fn;
        return NULL;
    }
    return vkb_lookup_proc(pName, VKB_LEVEL_DEVICE + 1, NULL, vkb_inst(instance));
}

VKB_EXPORT VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetPhysicalDeviceProcAddr(VkInstance instance, const char *pName)
{
    const vkb_proc_desc *p = find_proc(pName);
    if (!p || p->level != VKB_LEVEL_PHYSDEV) return NULL;
    (void)instance;
    return p->fn;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkb_ep_vkGetInstanceProcAddr(VkInstance instance, const char *pName)
{
    return vk_icdGetInstanceProcAddr(instance, pName);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkb_ep_vkGetDeviceProcAddr(VkDevice device, const char *pName)
{
    return vkb_lookup_proc(pName, VKB_LEVEL_DEVICE, vkb_dev(device), NULL);
}

/* ------------------------------------------------------------------ wrapping server objects */

void *vkb_wrap(VkObjectType type, const void *parent, uint64_t remote)
{
    if (!remote) return NULL;
    switch (type) {
    case VK_OBJECT_TYPE_PHYSICAL_DEVICE: {
        vkb_instance *inst = (vkb_instance *)parent;
        pthread_mutex_lock(&inst->lock);
        vkb_physdev *pd = inst->pds;
        while (pd && pd->obj.remote != remote) pd = pd->list_next;
        if (!pd) {
            pd = calloc(1, sizeof(*pd));
            pd->obj.loader.loaderMagic = ICD_LOADER_MAGIC;
            pd->obj.type = type;
            pd->obj.remote = remote;
            pd->obj.table = inst->obj.table;
            pd->instance = inst;
            pthread_mutex_init(&pd->lock, NULL);
            pd->list_next = inst->pds;
            inst->pds = pd;
        }
        pthread_mutex_unlock(&inst->lock);
        return pd;
    }
    case VK_OBJECT_TYPE_QUEUE: {
        vkb_device *dev = (vkb_device *)parent;
        pthread_mutex_lock(&dev->lock);
        vkb_queue *q = dev->queues;
        while (q && q->obj.remote != remote) q = q->next;
        if (!q) {
            q = calloc(1, sizeof(*q));
            q->obj.loader.loaderMagic = ICD_LOADER_MAGIC;
            q->obj.type = type;
            q->obj.remote = remote;
            q->obj.table = dev->obj.table;
            q->device = dev;
            q->next = dev->queues;
            dev->queues = q;
        }
        pthread_mutex_unlock(&dev->lock);
        return q;
    }
    case VK_OBJECT_TYPE_COMMAND_BUFFER: {
        vkb_device *dev = (vkb_device *)parent;
        vkb_cmdbuf *cb = calloc(1, sizeof(*cb));
        cb->obj.loader.loaderMagic = ICD_LOADER_MAGIC;
        cb->obj.type = type;
        cb->obj.remote = remote;
        cb->obj.table = dev->obj.table;
        cb->device = dev;
        vkb_enc_init(&cb->stream);
        return cb;
    }
    default:
        VKB_ERR("internal: cannot wrap object type %d", type);
        return NULL;
    }
}

/* ------------------------------------------------------------------ instance */

static uint32_t server_instance_version(void)
{
    static uint32_t v;
    if (!v) {
        uint32_t sv = VK_API_VERSION_1_0;
        if (vkb_wire_vkEnumerateInstanceVersion(&sv) != VK_SUCCESS) return VK_API_VERSION_1_0;
        extern uint32_t vkb_max_api(void);
        v = sv < vkb_max_api() ? sv : vkb_max_api();
    }
    return v;
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkEnumerateInstanceVersion(uint32_t *pApiVersion)
{
    if (!vkb_connected()) {
        *pApiVersion = VK_API_VERSION_1_0;
        return VK_SUCCESS;
    }
    *pApiVersion = server_instance_version();
    return VK_SUCCESS;
}

static const char *const client_instance_exts[] = {
    "VK_KHR_surface", "VK_KHR_wayland_surface", "VK_KHR_xcb_surface", "VK_KHR_xlib_surface",
    "VK_EXT_headless_surface", "VK_KHR_get_surface_capabilities2", "VK_EXT_swapchain_colorspace",
    "VK_EXT_debug_utils",
};

static int bridged_ext(const char *name, int device)
{
    for (int i = 0; i < VKB_EXT_COUNT; i++)
        if (vkb_exts[i].device == device && !vkb_exts[i].client && !strcmp(vkb_exts[i].name, name)) return 1;
    return 0;
}

static VkResult fill_props(const VkExtensionProperties *list, uint32_t n, uint32_t *pCount, VkExtensionProperties *out)
{
    if (!out) {
        *pCount = n;
        return VK_SUCCESS;
    }
    uint32_t c = *pCount < n ? *pCount : n;
    memcpy(out, list, c * sizeof(*out));
    *pCount = c;
    return c < n ? VK_INCOMPLETE : VK_SUCCESS;
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkEnumerateInstanceExtensionProperties(const char *pLayerName, uint32_t *pPropertyCount,
                                                                              VkExtensionProperties *pProperties)
{
    if (pLayerName) return VK_ERROR_LAYER_NOT_PRESENT;
    static VkExtensionProperties *list;
    static uint32_t count;
    static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
    pthread_mutex_lock(&lock);
    if (!list) {
        if (!vkb_connected()) {
            /* No server: offer nothing, and vkCreateInstance will say the driver is incompatible. */
            pthread_mutex_unlock(&lock);
            *pPropertyCount = 0;
            return VK_SUCCESS;
        }
        uint32_t n = 0;
        vkb_wire_vkEnumerateInstanceExtensionProperties(NULL, &n, NULL);
        VkExtensionProperties *srv = calloc(n + 1, sizeof(*srv));
        vkb_wire_vkEnumerateInstanceExtensionProperties(NULL, &n, srv);
        size_t nc = sizeof(client_instance_exts) / sizeof(client_instance_exts[0]);
        list = calloc(n + nc, sizeof(*list));
        for (uint32_t i = 0; i < n; i++)
            if (bridged_ext(srv[i].extensionName, 0)) list[count++] = srv[i];
        for (size_t i = 0; i < nc; i++) {
            snprintf(list[count].extensionName, sizeof(list[count].extensionName), "%s", client_instance_exts[i]);
            list[count].specVersion = 1;
            if (!strcmp(client_instance_exts[i], "VK_KHR_surface")) list[count].specVersion = 25;
            if (!strcmp(client_instance_exts[i], "VK_KHR_wayland_surface")) list[count].specVersion = 6;
            if (!strcmp(client_instance_exts[i], "VK_KHR_xcb_surface")) list[count].specVersion = 6;
            if (!strcmp(client_instance_exts[i], "VK_KHR_xlib_surface")) list[count].specVersion = 6;
            if (!strcmp(client_instance_exts[i], "VK_EXT_swapchain_colorspace")) list[count].specVersion = 4;
            if (!strcmp(client_instance_exts[i], "VK_EXT_debug_utils")) list[count].specVersion = 2;
            count++;
        }
        free(srv);
    }
    pthread_mutex_unlock(&lock);
    return fill_props(list, count, pPropertyCount, pProperties);
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkEnumerateInstanceLayerProperties(uint32_t *pPropertyCount, VkLayerProperties *pProperties)
{
    (void)pProperties;
    *pPropertyCount = 0;
    return VK_SUCCESS;
}

static int is_client_instance_ext(const char *n)
{
    for (size_t i = 0; i < sizeof(client_instance_exts) / sizeof(client_instance_exts[0]); i++)
        if (!strcmp(client_instance_exts[i], n)) return 1;
    return 0;
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkCreateInstance(const VkInstanceCreateInfo *pCreateInfo, const VkAllocationCallbacks *pAllocator,
                                                       VkInstance *pInstance)
{
    (void)pAllocator;
    if (!vkb_connected()) return VK_ERROR_INCOMPATIBLE_DRIVER;
    vkb_instance *inst = calloc(1, sizeof(*inst));
    if (!inst) return VK_ERROR_OUT_OF_HOST_MEMORY;
    inst->obj.loader.loaderMagic = ICD_LOADER_MAGIC;
    inst->obj.type = VK_OBJECT_TYPE_INSTANCE;
    pthread_mutex_init(&inst->lock, NULL);

    VkInstanceCreateInfo ci = *pCreateInfo;
    const char **exts = calloc(ci.enabledExtensionCount + 1, sizeof(char *));
    uint32_t n = 0;
    for (uint32_t i = 0; i < ci.enabledExtensionCount; i++) {
        const char *e = ci.ppEnabledExtensionNames[i];
        VKB_DBG("instance extension requested: %s", e);
        if (is_client_instance_ext(e)) {
            if (!strcmp(e, "VK_KHR_surface")) inst->ext_surface = 1;
            else if (!strcmp(e, "VK_KHR_wayland_surface")) inst->ext_wayland = 1;
            else if (!strcmp(e, "VK_KHR_xcb_surface")) inst->ext_xcb = 1;
            else if (!strcmp(e, "VK_KHR_xlib_surface")) inst->ext_xlib = 1;
            else if (!strcmp(e, "VK_EXT_headless_surface")) inst->ext_headless = 1;
            else if (!strcmp(e, "VK_KHR_get_surface_capabilities2")) inst->ext_surface_caps2 = 1;
            else if (!strcmp(e, "VK_EXT_debug_utils")) inst->ext_debug_utils = 1;
            continue;
        }
        exts[n++] = e;
    }
    ci.enabledExtensionCount = n;
    ci.ppEnabledExtensionNames = exts;
    ci.enabledLayerCount = 0;
    ci.ppEnabledLayerNames = NULL;
    /* The app's version goes through as asked: the device's effective version is the lower of it
     * and the GPU's, which is what a driver does (and what apps compute for themselves). */
    vkb_dxvkcfg_engine(ci.pApplicationInfo); /* DXVK or not, for the config check (dxvkcfg.c) */
    inst->dxvk = ci.pApplicationInfo && ci.pApplicationInfo->pEngineName && !strncasecmp(ci.pApplicationInfo->pEngineName, "DXVK", 4);
    if (ci.pApplicationInfo) {
        inst->api_version = ci.pApplicationInfo->apiVersion ? ci.pApplicationInfo->apiVersion : VK_API_VERSION_1_0;
    } else {
        inst->api_version = VK_API_VERSION_1_0;
    }

    vkb_call c;
    vkb_call_begin(&c, VKB_CMD_vkCreateInstance, 0);
    vkb_enc_u8(&c.e, 1);
    vkb_enc_VkInstanceCreateInfo(&c.e, &ci);
    vkb_enc_u8(&c.e, 1);
    free(exts);
    if (!vkb_call_exec(&c)) {
        free(inst);
        return VK_ERROR_INITIALIZATION_FAILED;
    }
    VkResult r = (VkResult)vkb_dec_u32(&c.d);
    inst->obj.remote = vkb_dec_u64(&c.d);
    inst->obj.table = vkb_dec_u32(&c.d);
    vkb_call_end(&c);
    if (r != VK_SUCCESS) {
        free(inst);
        return r;
    }
    VKB_INFO("instance created (Vulkan %u.%u)", VK_API_VERSION_MAJOR(inst->api_version), VK_API_VERSION_MINOR(inst->api_version));
    *pInstance = (VkInstance)inst;
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL vkb_ep_vkDestroyInstance(VkInstance instance, const VkAllocationCallbacks *pAllocator)
{
    (void)pAllocator;
    if (!instance) return;
    vkb_instance *inst = vkb_inst(instance);
    vkb_call c;
    vkb_call_begin(&c, VKB_CMD_vkDestroyInstance, inst->obj.table);
    vkb_enc_u64(&c.e, inst->obj.remote);
    if (vkb_call_exec(&c)) vkb_call_end(&c);
    vkb_physdev *pd = inst->pds;
    while (pd) {
        vkb_physdev *n = pd->list_next;
        free(pd->exts);
        pthread_mutex_destroy(&pd->lock);
        free(pd);
        pd = n;
    }
    pthread_mutex_destroy(&inst->lock);
    free(inst);
}

/* ------------------------------------------------------------------ physical devices */

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkEnumeratePhysicalDevices(VkInstance instance, uint32_t *pCount, VkPhysicalDevice *pDevices)
{
    VkResult r = vkb_wire_vkEnumeratePhysicalDevices(instance, pCount, pDevices);
    if (pDevices && (r == VK_SUCCESS || r == VK_INCOMPLETE)) {
        for (uint32_t i = 0; i < *pCount; i++) vkb_physdev_ready(vkb_pd(pDevices[i]));
    }
    return r;
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkEnumeratePhysicalDeviceGroups(VkInstance instance, uint32_t *pCount,
                                                                       VkPhysicalDeviceGroupProperties *pGroups)
{
    /* One group per device: what a single-GPU driver reports. */
    uint32_t n = 0;
    VkResult r = vkb_ep_vkEnumeratePhysicalDevices(instance, &n, NULL);
    if (r != VK_SUCCESS) return r;
    if (!pGroups) {
        *pCount = n;
        return VK_SUCCESS;
    }
    VkPhysicalDevice *pds = calloc(n ? n : 1, sizeof(*pds));
    r = vkb_ep_vkEnumeratePhysicalDevices(instance, &n, pds);
    uint32_t c = *pCount < n ? *pCount : n;
    for (uint32_t i = 0; i < c; i++) {
        pGroups[i].physicalDeviceCount = 1;
        memset(pGroups[i].physicalDevices, 0, sizeof(pGroups[i].physicalDevices));
        pGroups[i].physicalDevices[0] = pds[i];
        pGroups[i].subsetAllocation = VK_FALSE;
    }
    free(pds);
    *pCount = c;
    return c < n ? VK_INCOMPLETE : r;
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkEnumerateDeviceExtensionProperties(VkPhysicalDevice physicalDevice, const char *pLayerName,
                                                                            uint32_t *pPropertyCount, VkExtensionProperties *pProperties)
{
    if (pLayerName) return VK_ERROR_LAYER_NOT_PRESENT;
    vkb_physdev *pd = vkb_pd(physicalDevice);
    if (!vkb_physdev_ready(pd)) {
        *pPropertyCount = 0;
        return VK_SUCCESS;
    }
    return fill_props(pd->exts, pd->next, pPropertyCount, pProperties);
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkEnumerateDeviceLayerProperties(VkPhysicalDevice physicalDevice, uint32_t *pPropertyCount,
                                                                        VkLayerProperties *pProperties)
{
    (void)physicalDevice;
    (void)pProperties;
    *pPropertyCount = 0;
    return VK_SUCCESS;
}

/* ------------------------------------------------------------------ device */

static const char *const client_device_exts[] = {
    "VK_KHR_swapchain", "VK_KHR_incremental_present", "VK_KHR_swapchain_mutable_format",
    /* Mapping is the client's own (memory.c); offered only with shared memory (physdev.c). */
    "VK_KHR_map_memory2", "VK_EXT_map_memory_placed",
    /* Present ids and their waits are the swapchain's (wsi.c); offered unless VKBRIDGE_PRESENT_WAIT=0 (physdev.c). */
    "VK_KHR_present_id", "VK_KHR_present_wait", "VK_KHR_present_id2", "VK_KHR_present_wait2",
};

int vkb_is_client_device_ext(const char *n)
{
    for (size_t i = 0; i < sizeof(client_device_exts) / sizeof(client_device_exts[0]); i++)
        if (!strcmp(client_device_exts[i], n)) return 1;
    return 0;
}

const char *const *vkb_client_device_exts(uint32_t *n)
{
    *n = sizeof(client_device_exts) / sizeof(client_device_exts[0]);
    return client_device_exts;
}

/* One line per device (made once, at vkCreateDevice; nothing per frame): each performance switch the client acts on, its
 * value and where it came from, so one Send-logs says what was on in a session ("did it help"): "guest env" (the game's
 * environment, which wins), the server's (vkb_server_pd_info.perf_src: "env file" = <cache dir>/env, what the app writes;
 * "server env"; "preset file" = <cache dir>/presets/<appid>.env; "built-in preset"), else "default". PRESENT_WAIT=1(pacer):
 * offered to DXVK because the pacer is on. The server's own switches (BC fast converters, the overlay's cap) have lines
 * of their own in the server's log. */
static const char *psrc_name(uint32_t s)
{
    switch (s) {
    case VKB_PSRC_CACHE_ENV: return "env file";
    case VKB_PSRC_ENV: return "server env";
    case VKB_PSRC_PRESET_FILE: return "preset file";
    case VKB_PSRC_PRESET_BUILTIN: return "built-in preset";
    default: return "default";
    }
}

static void perf_switches_line(const vkb_physdev *pd)
{
    extern int vkb_fast_create_setting(int *from);
    extern uint32_t vkb_query_late_probe_setting(int *guest);
    uint32_t ps = pd->info.perf_src;
    int pf, pfin, pacer = vkb_pacer_setting(&pf, &pfin);
    int wf, pw = vkb_wsi_present_wait_setting(pd, &wf);
    const char *pwv = pw ? "1" : "0";
    if (pw && wf == VKB_PWF_SERVER && pd->info.present_wait == VKB_PRESENT_WAIT_COMMIT) pwv = "commit";
    if (pw && wf == VKB_PWF_GUEST) {
        const char *e = getenv("VKBRIDGE_PRESENT_WAIT");
        if (e && !strcmp(e, "commit")) pwv = "commit";
    }
    int ff, fc = vkb_fast_create_setting(&ff);
    int lg;
    uint32_t lp = vkb_query_late_probe_setting(&lg);
    VKB_INFO("perf-switches: PACER=%d(%s) PRESENT_WAIT=%s(%s) FAST_CREATE=%d(%s) QUERY_LATE_PROBE_MS=%u(%s)", pacer,
             pf == 0 ? "guest env" : pf == 1 ? psrc_name(VKB_PSRC_GET(ps, VKB_PSRC_PACER_SHIFT)) : "default", pwv,
             wf == VKB_PWF_GUEST    ? "guest env"
             : wf == VKB_PWF_SERVER ? psrc_name(VKB_PSRC_GET(ps, VKB_PSRC_PRESENT_WAIT_SHIFT))
             : wf == VKB_PWF_PACER  ? "pacer"
                                    : "default",
             fc, ff == 0 ? "guest env" : ff == 1 ? psrc_name(VKB_PSRC_GET(ps, VKB_PSRC_FAST_CREATE_SHIFT)) : "default", lp,
             lg ? "guest env" : "default");
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkCreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo *pCreateInfo,
                                                     const VkAllocationCallbacks *pAllocator, VkDevice *pDevice)
{
    (void)pAllocator;
    vkb_physdev *pd = vkb_pd(physicalDevice);
    if (!vkb_physdev_ready(pd)) return VK_ERROR_INITIALIZATION_FAILED;
    vkb_device *dev = calloc(1, sizeof(*dev));
    if (!dev) return VK_ERROR_OUT_OF_HOST_MEMORY;
    dev->obj.loader.loaderMagic = ICD_LOADER_MAGIC;
    dev->obj.type = VK_OBJECT_TYPE_DEVICE;
    dev->pd = pd;
    dev->instance = pd->instance;
    pthread_mutex_init(&dev->lock, NULL);

    VkDeviceCreateInfo ci = *pCreateInfo;
    const char **server_exts = calloc(ci.enabledExtensionCount + 1, sizeof(char *));
    dev->enabled_exts = calloc(ci.enabledExtensionCount + 1, sizeof(char *));
    uint32_t n = 0;
    for (uint32_t i = 0; i < ci.enabledExtensionCount; i++) {
        const char *e = ci.ppEnabledExtensionNames[i];
        VKB_DBG("device extension requested: %s", e);
        dev->enabled_exts[dev->enabled_ext_count++] = strdup(e);
        if (!strcmp(e, "VK_KHR_swapchain")) dev->ext_swapchain = 1;
        if (!strcmp(e, "VK_KHR_present_id") || !strcmp(e, "VK_KHR_present_id2")) dev->present_ids = 1;
        if (vkb_is_client_device_ext(e)) continue;
        server_exts[n++] = e;
    }
    ci.enabledExtensionCount = n;
    ci.ppEnabledExtensionNames = server_exts;
    ci.enabledLayerCount = 0;
    ci.ppEnabledLayerNames = NULL;

    vkb_call c;
    vkb_call_begin(&c, VKB_CMD_vkCreateDevice, pd->obj.table);
    vkb_enc_u64(&c.e, pd->obj.remote);
    vkb_enc_u8(&c.e, 1);
    vkb_enc_VkDeviceCreateInfo(&c.e, &ci);
    vkb_enc_u8(&c.e, 1);
    free(server_exts);
    VkResult r;
    if (!vkb_call_exec(&c)) {
        r = VK_ERROR_INITIALIZATION_FAILED;
    } else {
        r = (VkResult)vkb_dec_u32(&c.d);
        dev->obj.remote = vkb_dec_u64(&c.d);
        dev->obj.table = vkb_dec_u32(&c.d);
        vkb_call_end(&c);
    }
    if (r == VK_SUCCESS && (!dev->obj.remote || !dev->obj.table))
        r = VK_ERROR_INITIALIZATION_FAILED;
    if (r != VK_SUCCESS) {
        for (uint32_t i = 0; i < dev->enabled_ext_count; i++) free((void *)dev->enabled_exts[i]);
        free(dev->enabled_exts);
        free(dev);
        return r;
    }
    {
        extern uint32_t vkb_max_api(void);
        uint32_t v = pd->props.apiVersion < vkb_max_api() ? pd->props.apiVersion : vkb_max_api();
        dev->api_version = v < pd->instance->api_version ? v : pd->instance->api_version;
    }
    vkb_map_init(&dev->memories);
    vkb_map_init(&dev->templates);
    vkb_map_init(&dev->pools);
    vkb_map_init(&dev->unshared);
    vkb_map_init(&dev->shared_images);
    vkb_memory_init_device(dev);
    vkb_bufview_init_device(dev);
    vkb_query_init_device(dev);
    vkb_sm_init_device(dev);
    VKB_INFO("device created on %s", pd->props.deviceName);
    perf_switches_line(pd);
    *pDevice = (VkDevice)dev;
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL vkb_ep_vkDestroyDevice(VkDevice device, const VkAllocationCallbacks *pAllocator)
{
    (void)pAllocator;
    if (!device) return;
    vkb_device *dev = vkb_dev(device);
    vkb_wsi_pool_drop_device(dev);
    vkb_bufview_destroy_device(dev);
    vkb_query_destroy_device(dev);
    vkb_sm_destroy_device(dev);
    vkb_call c;
    vkb_call_begin(&c, VKB_CMD_vkDestroyDevice, dev->obj.table);
    vkb_enc_u64(&c.e, dev->obj.remote);
    if (vkb_call_exec(&c)) vkb_call_end(&c);
    vkb_queue *q = dev->queues;
    while (q) {
        vkb_queue *n = q->next;
        free(q);
        q = n;
    }
    /* Mapped memory the app never freed. */
    for (uint32_t i = 0; i < dev->memories.cap; i++) {
        if (dev->memories.keys[i] && dev->memories.keys[i] != ~(uint64_t)0) {
            vkb_memory *m = dev->memories.vals[i];
            extern void vkb_memory_unmap_free(vkb_memory * m);
            vkb_memory_unmap_free(m);
        }
    }
    for (uint32_t i = 0; i < dev->pools.cap; i++) {
        if (dev->pools.keys[i] && dev->pools.keys[i] != ~(uint64_t)0) {
            extern void vkb_cmdpool_free(vkb_cmdpool * p);
            vkb_cmdpool_free(dev->pools.vals[i]);
        }
    }
    for (uint32_t i = 0; i < dev->templates.cap; i++)
        if (dev->templates.keys[i] && dev->templates.keys[i] != ~(uint64_t)0) free(dev->templates.vals[i]);
    vkb_memory_destroy_device(dev);
    vkb_map_destroy(&dev->memories);
    vkb_map_destroy(&dev->templates);
    vkb_map_destroy(&dev->pools);
    vkb_map_destroy(&dev->unshared);
    vkb_map_destroy(&dev->shared_images);
    for (uint32_t i = 0; i < dev->enabled_ext_count; i++) free((void *)dev->enabled_exts[i]);
    free(dev->enabled_exts);
    pthread_mutex_destroy(&dev->lock);
    free(dev);
}

static void queue_set_info(VkQueue q, uint32_t family, uint32_t index)
{
    if (!q) return;
    vkb_queue *vq = (vkb_queue *)q;
    vq->family = family;
    vq->index = index;
}

VKAPI_ATTR void VKAPI_CALL vkb_ep_vkGetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue *pQueue)
{
    vkb_wire_vkGetDeviceQueue(device, queueFamilyIndex, queueIndex, pQueue);
    queue_set_info(*pQueue, queueFamilyIndex, queueIndex);
}

VKAPI_ATTR void VKAPI_CALL vkb_ep_vkGetDeviceQueue2(VkDevice device, const VkDeviceQueueInfo2 *pQueueInfo, VkQueue *pQueue)
{
    vkb_wire_vkGetDeviceQueue2(device, pQueueInfo, pQueue);
    queue_set_info(*pQueue, pQueueInfo->queueFamilyIndex, pQueueInfo->queueIndex);
}

/* ------------------------------------------------------------------ queues and sync */

/* An error from a submit or a wait is logged the first time (vkb_first_error): it is what a game
 * stops on, often with nothing else in either log. */

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkQueueSubmit(VkQueue queue, uint32_t submitCount, const VkSubmitInfo *pSubmits, VkFence fence)
{
    vkb_dmabuf_sync_submit(); /* a sync-file export before this is not a dma-buf handover (dmabuf_sync.c) */
    if (vkb_qvis_on())
        for (uint32_t i = 0; i < submitCount; i++)
            for (uint32_t k = 0; k < pSubmits[i].commandBufferCount; k++) vkb_qvis_submit(pSubmits[i].pCommandBuffers[k]);
    return vkb_note_fail("vkQueueSubmit", vkb_sm_queue_submit(queue, submitCount, pSubmits, fence));
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkQueueSubmit2(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2 *pSubmits, VkFence fence)
{
    vkb_dmabuf_sync_submit(); /* a sync-file export before this is not a dma-buf handover (dmabuf_sync.c) */
    if (vkb_qvis_on())
        for (uint32_t i = 0; i < submitCount; i++)
            for (uint32_t k = 0; k < pSubmits[i].commandBufferInfoCount; k++) vkb_qvis_submit(pSubmits[i].pCommandBufferInfos[k].commandBuffer);
    return vkb_note_fail("vkQueueSubmit2", vkb_sm_queue_submit2(queue, submitCount, pSubmits, fence));
}

/* A wait that saw GPU work done ends the poll quiet windows (below): the app may now rely on what
 * that work set. */
VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkQueueWaitIdle(VkQueue queue)
{
    VkResult r = vkb_wire_vkQueueWaitIdle(queue);
    if (r == VK_SUCCESS) vkb_quiet_over();
    return vkb_note_fail("vkQueueWaitIdle", r);
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkDeviceWaitIdle(VkDevice device)
{
    VkResult r = vkb_wire_vkDeviceWaitIdle(device);
    if (r == VK_SUCCESS) vkb_quiet_over();
    return vkb_note_fail("vkDeviceWaitIdle", r);
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkWaitForFences(VkDevice device, uint32_t fenceCount, const VkFence *pFences, VkBool32 waitAll,
                                                      uint64_t timeout)
{
    VkResult r = vkb_sm_wait_fences(vkb_dev(device), fenceCount, pFences, waitAll, timeout);
    if (r == VK_SUCCESS) vkb_quiet_over();
    return vkb_note_wait("vkWaitForFences", "vkWaitForFences (no timeout)", r, timeout);
}

/* Status polls without the barrier (VKBRIDGE_POLL_NOBARRIER=0 turns it off): every synchronous call
 * waits in the server until all the process's queued async work has run, ~1-2 ms a poll on the
 * G720 under Dark Souls III (its render thread's vkGetEventStatus and DXVK's
 * vkGetSemaphoreCounterValue, once a frame each). A poll needs none of it: an older answer is one
 * a slower GPU would give. Except right after the host itself reset a fence or set or reset an
 * event, which goes out without waiting: until that request has run, polls of that object keep the
 * barrier. Per object the seq of the last such request; one pushed out of its slot while still
 * pending holds back every poll until it has run (hostop_spilled). */
#define HOSTOP_SLOTS 4096
typedef struct hostop_slot {
    uint64_t key, seq;
} hostop_slot;
static hostop_slot hostop[HOSTOP_SLOTS];
static uint64_t hostop_spilled;
static pthread_mutex_t hostop_lock = PTHREAD_MUTEX_INITIALIZER;

static int poll_nobarrier(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("VKBRIDGE_POLL_NOBARRIER");
        v = !e || strcmp(e, "0");
    }
    return v;
}

static hostop_slot *hostop_find(uint64_t key)
{
    uint64_t k = key * 0x9e3779b97f4a7c15ull;
    return &hostop[(k ^ (k >> 31)) & (HOSTOP_SLOTS - 1)];
}

/* After a host-side reset or set of the object (key: handle * 2 + 1 for events; syncmirror.c's
 * vkResetFences / vkSetEvent / vkResetEvent). */
void vkb_hostop_note(uint64_t key)
{
    uint64_t seq = vkb_async_seq_last();
    if (!seq || !poll_nobarrier()) return;
    pthread_mutex_lock(&hostop_lock);
    hostop_slot *h = hostop_find(key);
    if (h->key != key && h->seq > hostop_spilled && !vkb_async_ran(h->seq)) hostop_spilled = h->seq;
    h->key = key;
    h->seq = seq;
    pthread_mutex_unlock(&hostop_lock);
}

/* 1: the poll may go without the barrier (marks this thread's next call). */
static int poll_free(uint64_t key)
{
    if (!poll_nobarrier()) return 0;
    pthread_mutex_lock(&hostop_lock);
    hostop_slot *h = hostop_find(key);
    uint64_t seq = h->key == key ? h->seq : 0;
    if (hostop_spilled > seq) seq = hostop_spilled;
    pthread_mutex_unlock(&hostop_lock);
    if (seq && !vkb_async_ran(seq)) return 0;
    vkb_call_poll_next();
    return 1;
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkGetFenceStatus(VkDevice device, VkFence fence)
{
    VkResult r;
    if (!vkb_sm_fence_status(vkb_dev(device), fence, &r)) { /* syncmirror.c */
        poll_free((uint64_t)(uintptr_t)fence * 2);
        r = vkb_wire_vkGetFenceStatus(device, fence);
    }
    if (r == VK_SUCCESS) vkb_quiet_over();
    return vkb_note_error("vkGetFenceStatus", r);
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkWaitSemaphores(VkDevice device, const VkSemaphoreWaitInfo *pWaitInfo, uint64_t timeout)
{
    VkResult r = vkb_sm_wait_sems(vkb_dev(device), pWaitInfo, timeout);
    if (r == VK_SUCCESS) vkb_quiet_over();
    return vkb_note_wait("vkWaitSemaphores", "vkWaitSemaphores (no timeout)", r, timeout);
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkGetSemaphoreCounterValue(VkDevice device, VkSemaphore semaphore, uint64_t *pValue)
{
    VkResult r;
    if (vkb_sm_sem_value(vkb_dev(device), semaphore, pValue, &r)) return vkb_note_error("vkGetSemaphoreCounterValue", r);
    /* vkSignalSemaphore waits for its reply: nothing of the host's can be pending */
    if (poll_nobarrier()) vkb_call_poll_next();
    return vkb_note_error("vkGetSemaphoreCounterValue", vkb_wire_vkGetSemaphoreCounterValue(device, semaphore, pValue));
}

/* Query reads without the flush and the order barrier (VKBRIDGE_QUERY_NOBARRIER=0 turns it off), like the status polls above.
 * A query read that reaches the server (a late or unmirrored query, a pool the mirror does not cover) was a synchronous call:
 * the whole queue written first on the reading thread's socket, then the server's order wait behind every request any thread
 * had queued (QUERY-RT step 0). BL2 on the Xiaomi 15T: ~1.2 ms a frame of the RenderingThread's 1.4-1.5 ms of bridge time;
 * Tekken 7 (G615): 2.2-2.5 s of every 10 s on UE4's RenderThread, 0.79 ms a read, while an idle round trip is ~65 us.
 * A read without VK_QUERY_RESULT_WAIT_BIT may say "not available" at any moment before the query is: an answer from before the
 * server has run the app's later queued work (its submit) is one a slower GPU would give. What it may NOT do is say "available,
 * <the last use's value>" after the app's own host reset of that query returned (the  class: walls read as 0 samples):
 * so per query the seq of the last vkResetQueryPool that covered it (a range over 64 queries: one pool-wide note), and a read
 * keeps the barrier until those have run (as fences and events after a host reset). A pool ever reset on the GPU
 * (vkCmdResetQueryPool) keeps the barrier for good: there the new use's reset is GPU work in a submit, and only the barrier
 * keeps the answer behind it. WAIT reads keep the barrier (they must see the submitted work); WAIT reads of results already in
 * the mirror never reach here (query.c). The answer itself (64/32-bit, availability, partial) is the driver's, as before. */
#define QRESET_SLOTS 16384
static hostop_slot qreset[QRESET_SLOTS];
static uint64_t qreset_spilled;
static pthread_mutex_t qreset_lock = PTHREAD_MUTEX_INITIALIZER;
static vkb_map gpu_reset_pools; /* VkQueryPool -> (void *)1 */
static pthread_once_t gpu_reset_once = PTHREAD_ONCE_INIT;
static void gpu_reset_init(void) { vkb_map_init(&gpu_reset_pools); }

static int query_nobarrier(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("VKBRIDGE_QUERY_NOBARRIER");
        v = !e || strcmp(e, "0");
    }
    return v;
}

/* VKBRIDGE_TEST_QUERY_NOGATE=1 (host tests only, querypoll_test.sh): the host-reset check left out, to show the test sees it. */
static int query_test_nogate(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("VKBRIDGE_TEST_QUERY_NOGATE");
        v = e && *e && strcmp(e, "0");
        if (v) VKB_WARN("VKBRIDGE_TEST_QUERY_NOGATE=1: query reads go without the barrier even right after a host reset (test only)");
    }
    return v;
}

static uint64_t qreset_key(VkQueryPool pool, uint32_t q)
{
    return (uint64_t)(uintptr_t)pool ^ (((uint64_t)q + 1) * 0x9e3779b97f4a7c15ull);
}

static hostop_slot *qreset_find(uint64_t key)
{
    uint64_t k = key * 0xff51afd7ed558ccdull;
    return &qreset[(k ^ (k >> 29)) & (QRESET_SLOTS - 1)];
}

/* Under qreset_lock. */
static void qreset_put(uint64_t key, uint64_t seq)
{
    hostop_slot *h = qreset_find(key);
    if (h->key != key && h->seq > qreset_spilled && !vkb_async_ran(h->seq)) qreset_spilled = h->seq;
    h->key = key;
    h->seq = seq;
}

/* query.c, after a host vkResetQueryPool went out. */
void vkb_query_host_reset_note(VkQueryPool pool, uint32_t first, uint32_t count)
{
    uint64_t seq = vkb_async_seq_last();
    if (!seq || !query_nobarrier() || !count) return;
    pthread_mutex_lock(&qreset_lock);
    if (count > 64) qreset_put(qreset_key(pool, UINT32_MAX), seq);
    else
        for (uint32_t q = first; q < first + count; q++) qreset_put(qreset_key(pool, q), seq);
    pthread_mutex_unlock(&qreset_lock);
}

/* query.c, when a command buffer records vkCmdResetQueryPool. */
void vkb_query_gpu_reset_note(VkQueryPool pool)
{
    if (!pool) return;
    pthread_once(&gpu_reset_once, gpu_reset_init);
    if (!vkb_map_get(&gpu_reset_pools, (uint64_t)(uintptr_t)pool)) vkb_map_put(&gpu_reset_pools, (uint64_t)(uintptr_t)pool, (void *)1);
}

void vkb_query_pool_gone(VkQueryPool pool)
{
    if (!pool) return;
    pthread_once(&gpu_reset_once, gpu_reset_init);
    vkb_map_remove(&gpu_reset_pools, (uint64_t)(uintptr_t)pool);
}

/* 1: this read may go without the barrier (marks this thread's next call). */
static int query_poll_free(VkQueryPool pool, uint32_t first, uint32_t count, VkQueryResultFlags flags)
{
    if (!query_nobarrier() || (flags & (VK_QUERY_RESULT_WAIT_BIT | VK_QUERY_RESULT_WITH_STATUS_BIT_KHR)) || !count || count > 64) return 0;
    if (vkb_query_detect_ask(pool, first, count)) return 0; /* the mirror's lateness check keeps it (query.c) */
    pthread_once(&gpu_reset_once, gpu_reset_init);
    if (vkb_map_get(&gpu_reset_pools, (uint64_t)(uintptr_t)pool)) {
        VKB_ONCE(VKB_LOG_INFO, "query reads of pool %llx keep the barrier: it is reset on the GPU (vkCmdResetQueryPool); logged once",
                 (unsigned long long)(uintptr_t)pool);
        return 0;
    }
    if (!query_test_nogate()) {
        pthread_mutex_lock(&qreset_lock);
        uint64_t seq = qreset_spilled;
        hostop_slot *h = qreset_find(qreset_key(pool, UINT32_MAX));
        if (h->key == qreset_key(pool, UINT32_MAX) && h->seq > seq) seq = h->seq;
        for (uint32_t q = first; q < first + count; q++) {
            uint64_t k = qreset_key(pool, q);
            h = qreset_find(k);
            if (h->key == k && h->seq > seq) seq = h->seq;
        }
        pthread_mutex_unlock(&qreset_lock);
        if (seq && !vkb_async_ran(seq)) return 0;
    }
    vkb_call_poll_next();
    return 1;
}

/* DXVK polls each pending query until the GPU is done with it: ~15,000 round trips a second in
 * Deep Rock Galactic, most answered "not ready". After a not-ready answer, plain polls of the same
 * queries (no wait, no availability or partial values, which must be written) are answered here
 * for a millisecond; a result then arrives at most that much later. Per query range, per event:
 * one quiet window for all starved the ready ones while DXVK kept polling unsubmitted queries.
 * Occlusion and timestamp queries are answered from query.c's mirror first; this is the fallback.
 * A window may only make an answer late, never wrong: it ends at anything after which the app may
 * rely on the new state (a host vkSetEvent, a wait that saw GPU work done). Before,
 * an event polled reset was still answered reset for 1 ms after the app set it, or after it waited
 * for the work that set it. */
#define QUIET_SLOTS 4096
typedef struct quiet_slot {
    uint64_t key, until, gen;
} quiet_slot;
static quiet_slot query_quiet[QUIET_SLOTS], event_quiet[QUIET_SLOTS];
static pthread_mutex_t quiet_lock = PTHREAD_MUTEX_INITIALIZER;
/* Bumped by everything after which a stale "not ready" would be wrong rather than late: a host
 * vkSetEvent or vkSignalSemaphore, and a wait that saw the GPU's work done (the app may then rely
 * on what that work set). Windows started before it are over. A host vkResetEvent does not: a
 * reset cannot make a "reset" answer wrong. */
static uint64_t quiet_gen;

void vkb_quiet_over(void)
{
    __atomic_add_fetch(&quiet_gen, 1, __ATOMIC_ACQ_REL);
}

/* Taken before the server is asked: a set or a wait that ends between the question and the
 * answer also ends the window that answer starts. */
static uint64_t quiet_gen_now(void)
{
    return __atomic_load_n(&quiet_gen, __ATOMIC_ACQUIRE);
}

static uint64_t mono_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

static quiet_slot *quiet_find(quiet_slot *tab, uint64_t key)
{
    uint64_t k = key * 0x9e3779b97f4a7c15ull;
    return &tab[(k ^ (k >> 31)) & (QUIET_SLOTS - 1)];
}

/* 1 when key is inside its quiet window. */
static int quiet_now(quiet_slot *tab, uint64_t key)
{
    pthread_mutex_lock(&quiet_lock);
    quiet_slot *q = quiet_find(tab, key);
    int quiet = q->key == key && q->gen == quiet_gen_now() && mono_ns() < q->until;
    pthread_mutex_unlock(&quiet_lock);
    return quiet;
}

static void quiet_start(quiet_slot *tab, uint64_t key, uint64_t gen)
{
    pthread_mutex_lock(&quiet_lock);
    quiet_slot *q = quiet_find(tab, key);
    q->key = key;
    q->until = mono_ns() + 1000000ull;
    q->gen = gen;
    pthread_mutex_unlock(&quiet_lock);
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkGetQueryPoolResults(VkDevice device, VkQueryPool queryPool, uint32_t firstQuery, uint32_t queryCount,
                                                         size_t dataSize, void *pData, VkDeviceSize stride, VkQueryResultFlags flags)
{
    const VkQueryResultFlags writes = VK_QUERY_RESULT_WAIT_BIT | VK_QUERY_RESULT_WITH_AVAILABILITY_BIT | VK_QUERY_RESULT_PARTIAL_BIT |
                                      VK_QUERY_RESULT_WITH_STATUS_BIT_KHR;
    VkResult mr;
    if (vkb_query_results(vkb_dev(device), queryPool, firstQuery, queryCount, dataSize, pData, stride, flags, &mr)) {
        vkb_qvis_after(vkb_dev(device), queryPool, firstQuery, queryCount, dataSize, pData, stride, flags, &mr); /* qvisible.c */
        return mr;
    }
    static int told;
    if (__atomic_fetch_add(&told, 1, __ATOMIC_RELAXED) < 20)
        VKB_WARN("query results from the server: %s (pool %llx, %u+%u, flags 0x%x)", vkb_query_why_wire(),
                 (unsigned long long)(uintptr_t)queryPool, firstQuery, queryCount, flags);
    int poll = !(flags & writes);
    uint64_t key = (uint64_t)(uintptr_t)queryPool ^ ((uint64_t)firstQuery << 40) ^ ((uint64_t)queryCount << 20);
    if (poll && quiet_now(query_quiet, key)) {
        VkResult qr = VK_NOT_READY;
        vkb_qvis_after(vkb_dev(device), queryPool, firstQuery, queryCount, dataSize, pData, stride, flags, &qr);
        return qr;
    }
    uint64_t gen = quiet_gen_now();
    query_poll_free(queryPool, firstQuery, queryCount, flags);
    VkResult r = vkb_wire_vkGetQueryPoolResults(device, queryPool, firstQuery, queryCount, dataSize, pData, stride, flags);
    r = vkb_qvis_imitate(queryPool, firstQuery, queryCount, r); /* host tests only */
    vkb_query_wire_answer(vkb_dev(device), queryPool, firstQuery, queryCount, r); /* a query stuck in the mirror (query.c) */
    if (poll && r == VK_NOT_READY) quiet_start(query_quiet, key, gen);
    vkb_qvis_after(vkb_dev(device), queryPool, firstQuery, queryCount, dataSize, pData, stride, flags, &r);
    return r;
}

/* The same for events: DXVK polled vkGetEventStatus ~1,200 times a second in Deep Rock Galactic. */
VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkGetEventStatus(VkDevice device, VkEvent event)
{
    VkResult r;
    if (vkb_sm_event_status(vkb_dev(device), event, &r)) return r; /* syncmirror.c */
    uint64_t key = (uint64_t)(uintptr_t)event;
    if (quiet_now(event_quiet, key)) return VK_EVENT_RESET;
    uint64_t gen = quiet_gen_now();
    poll_free(key * 2 + 1);
    r = vkb_wire_vkGetEventStatus(device, event);
    if (r == VK_EVENT_RESET) quiet_start(event_quiet, key, gen);
    return r;
}

/* The host's own set or reset ends the event's quiet window (a set seen at once) and keeps the
 * barrier on its polls until that request has run (syncmirror.c's vkSetEvent / vkResetEvent). */
void vkb_event_hostop(VkEvent event)
{
    uint64_t key = (uint64_t)(uintptr_t)event;
    pthread_mutex_lock(&quiet_lock);
    quiet_slot *q = quiet_find(event_quiet, key);
    if (q->key == key) q->until = 0;
    pthread_mutex_unlock(&quiet_lock);
    vkb_hostop_note(key * 2 + 1);
}

/* A successful import hands the fd to the implementation, which closes it. The server holds its
 * own copy, so the app's is closed here; without that, Xwayland (Zink importing a sync file every
 * frame) piled up 32k of them and froze the session at the fd limit (2026-10-11). */
VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkImportSemaphoreFdKHR(VkDevice device, const VkImportSemaphoreFdInfoKHR *pInfo)
{
    VkResult r = vkb_wire_vkImportSemaphoreFdKHR(device, pInfo);
    if (r == VK_SUCCESS) vkb_sm_sem_unknown(vkb_dev(device), pInfo->semaphore);
    if (r == VK_SUCCESS && pInfo->fd >= 0) close(pInfo->fd);
    return r;
}

VKAPI_ATTR VkResult VKAPI_CALL vkb_ep_vkImportFenceFdKHR(VkDevice device, const VkImportFenceFdInfoKHR *pInfo)
{
    VkResult r = vkb_wire_vkImportFenceFdKHR(device, pInfo);
    if (r == VK_SUCCESS) vkb_sm_fence_unknown(vkb_dev(device), pInfo->fence);
    if (r == VK_SUCCESS && pInfo->fd >= 0) close(pInfo->fd);
    return r;
}
