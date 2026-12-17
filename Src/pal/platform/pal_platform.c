#include "hps/container/hps_fixed_vec.h"
#include "pal/platform/pal_platform.h"
#include "hal/platform/hal.h"
#include "hps/encoding/hps_bcd.h"
#include "pal/monitor/pal_clock.h"
#include "pal/monitor/pal_timer.h"

static hps_status pal_clock_get_time_impl(hps_datetime_t *out_dt, void *ctx) {
    hps_vec_storage(raw, unsigned char, 7);
    (void)ctx;
    if (!out_dt) return HPS_ERR_NULL_ARG;
    pal_clock_read_bcd(raw);
    out_dt->year    = (uint16_t)(2000u + (uint16_t)hps_bcd_to_uint8(raw[0]));
    out_dt->month   = hps_bcd_to_uint8(raw[1]);
    out_dt->day     = hps_bcd_to_uint8(raw[2]);
    out_dt->hour    = hps_bcd_to_uint8(raw[3]);
    out_dt->minute  = hps_bcd_to_uint8(raw[4]);
    out_dt->second  = hps_bcd_to_uint8(raw[5]);
    out_dt->weekday = hps_bcd_to_uint8(raw[6]);
    return HPS_OK;
}

static hps_status pal_clock_set_time_impl(const hps_datetime_t *in_dt, void *ctx) {
    hps_vec_storage(raw, unsigned char, 6);
    (void)ctx;
    if (!in_dt || in_dt->year < 2000u || in_dt->year > 2099u) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    raw[0] = hps_uint8_to_bcd((uint8_t)(in_dt->year - 2000u));
    raw[1] = hps_uint8_to_bcd(in_dt->month);
    raw[2] = hps_uint8_to_bcd(in_dt->day);
    raw[3] = hps_uint8_to_bcd(in_dt->hour);
    raw[4] = hps_uint8_to_bcd(in_dt->minute);
    raw[5] = hps_uint8_to_bcd(in_dt->second);
    return (pal_clock_write_bcd(raw) == 0u) ? HPS_OK : HPS_ERR_CORRUPT_STATE;
}

static uint32_t pal_clock_monotonic_ms_impl(void *ctx) {
    (void)ctx;
    return pal_timer_get_count();
}

static const hps_clock_ops_t s_pal_clock_ops = {
    pal_clock_get_time_impl,
    pal_clock_set_time_impl,
    pal_clock_monotonic_ms_impl
};

const hps_clock_ops_t *pal_clock_ops_get(void) {
    return &s_pal_clock_ops;
}

hps_status pal_register_hal(void) {
    hal_platform_ops_t ops;
    ops.platform_name = "PAX-Sxx-Monitor";
    ops.display       = display_ops_get();
    ops.font          = font_ops_get();
    ops.storage       = storage_ops_get();
    ops.printer       = printer_ops_get();
    ops.network       = network_ops_get();
    ops.hps_net       = pal_net_ops_get();
    ops.hps_ui        = pal_ui_ops_get();
    ops.hps_clock     = pal_clock_ops_get();
    return hal_register_platform(&ops);
}

#include "pal/net/pal_exchange_lock.h"

/* Monitor runs the payment workflow on its single event loop. */
const hps_lock_t *pal_exchange_lock(void)
{
    static const hps_lock_t owner = { NULL, NULL, HPS_LOCK_SINGLE_OWNER };
    return &owner;
}
