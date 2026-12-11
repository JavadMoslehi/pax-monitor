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

#include "hps/time/hps_monotonic_ops.h"

#include "hps/time/hps_monotonic_type.h"

hps_status hps_monotonic_init(hps_monotonic_t *out, const hps_monotonic_ops_t *ops, void *ctx);
hps_status hps_monotonic_validate(const hps_monotonic_t *clock);
hps_status hps_monotonic_now(const hps_monotonic_t *clock, uint64_t *out_ms);

#ifdef __cplusplus
}
#endif

#endif /* HPS_MONOTONIC_H */
