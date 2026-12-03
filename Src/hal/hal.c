#include "hal/hal.h"
#include <string.h>

static hal_platform_ops_t s_hal_platform;
static bool               s_hal_registered = false;
static hps_mutex_t        s_hal_lock;
static bool               s_hal_lock_ready = false;

static void hal_ensure_lock(void) {
    if (!s_hal_lock_ready) {
        if (hps_mutex_init(&s_hal_lock) == HPS_OK) {
            s_hal_lock_ready = true;
        }
    }
}

hps_status hal_register_platform(const hal_platform_ops_t *ops) {
    if (!ops) return HPS_ERR_NULL_ARG;
    hal_ensure_lock();
    hps_mutex_lock(&s_hal_lock);
    s_hal_platform   = *ops;
    s_hal_registered = true;
    hps_mutex_unlock(&s_hal_lock);
    return HPS_OK;
}

const hal_platform_ops_t *hal_platform_ops_get(void) {
    return s_hal_registered ? &s_hal_platform : (const hal_platform_ops_t *)0;
}

const char *hal_platform_name(void) {
    return (s_hal_registered && s_hal_platform.platform_name)
        ? s_hal_platform.platform_name
        : "unregistered";
}

const display_ops_t   *hal_display_ops_get(void)   { return s_hal_registered ? s_hal_platform.display   : display_ops_get(); }
const font_ops_t      *hal_font_ops_get(void)      { return s_hal_registered ? s_hal_platform.font      : font_ops_get(); }
const storage_ops_t   *hal_storage_ops_get(void)   { return s_hal_registered ? s_hal_platform.storage   : storage_ops_get(); }
const printer_ops_t   *hal_printer_ops_get(void)   { return s_hal_registered ? s_hal_platform.printer   : printer_ops_get(); }
const network_ops_t   *hal_network_ops_get(void)   { return s_hal_registered ? s_hal_platform.network   : network_ops_get(); }
const hps_net_ops_t   *hal_hps_net_ops_get(void)   { return s_hal_registered ? s_hal_platform.hps_net   : pal_pax_net_ops_get(); }
const hps_ui_ops_t    *hal_hps_ui_ops_get(void)    { return s_hal_registered ? s_hal_platform.hps_ui    : (const hps_ui_ops_t *)0; }
const hps_clock_ops_t *hal_hps_clock_ops_get(void) { return s_hal_registered ? s_hal_platform.hps_clock : (const hps_clock_ops_t *)0; }
