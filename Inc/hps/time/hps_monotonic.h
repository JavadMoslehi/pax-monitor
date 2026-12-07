#ifndef HPS_MONOTONIC_H
#define HPS_MONOTONIC_H

/*
 * hps_monotonic.h -- Portable 64-bit Monotonic Clock View for HPS.
 *
 * Distinct from calendar RTC (`hps_clock_ops_t` / `pal_clock.h`).
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_monotonic_ops_s {
    hps_status (*now_ms)(void *ctx, uint64_t *out_ms);
} hps_monotonic_ops_t;

typedef struct hps_monotonic_s {
    const hps_monotonic_ops_t *ops;
    void                      *ctx;
} hps_monotonic_t;

hps_status hps_monotonic_init(hps_monotonic_t *out, const hps_monotonic_ops_t *ops, void *ctx);
hps_status hps_monotonic_validate(const hps_monotonic_t *clock);
hps_status hps_monotonic_now(const hps_monotonic_t *clock, uint64_t *out_ms);

#ifdef __cplusplus
}
#endif

#endif /* HPS_MONOTONIC_H */
