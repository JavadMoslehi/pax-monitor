#ifndef HPS_TIME_HPS_CLOCK_OPS_H
#define HPS_TIME_HPS_CLOCK_OPS_H

#include "hps/time/hps_datetime_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_clock_ops_s {
    hps_status (*get_time)(hps_datetime_t *out_dt, void *ctx);
    hps_status (*set_time)(const hps_datetime_t *in_dt, void *ctx);
    uint32_t   (*monotonic_ms)(void *ctx);
} hps_clock_ops_t;

hps_status hps_clock_now(const hps_clock_ops_t *ops, void *ctx, hps_datetime_t *out_dt);
hps_status hps_clock_now_jalali(const hps_clock_ops_t *ops, void *ctx, hps_datetime_t *out_jalali);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_CLOCK_OPS_H */
