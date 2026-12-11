#include "hps/time/hps_datetime.h"

hps_status hps_clock_now(const hps_clock_ops_t *ops, void *ctx, hps_datetime_t *out_dt) {
    if (!ops || !ops->get_time || !out_dt) return HPS_ERR_NULL_ARG;
    return ops->get_time(out_dt, ctx);
}

hps_status hps_clock_now_jalali(const hps_clock_ops_t *ops, void *ctx, hps_datetime_t *out_jalali) {
    hps_datetime_t greg;
    hps_status st;
    if (!ops || !ops->get_time || !out_jalali) return HPS_ERR_NULL_ARG;
    st = ops->get_time(&greg, ctx);
    if (st != HPS_OK) return st;
    return hps_dt_gregorian_to_jalali(&greg, out_jalali);
}
