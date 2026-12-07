#ifndef PAL_MONOTONIC_H
#define PAL_MONOTONIC_H

/*
 * pal_monotonic.h -- 32-bit hardware counter to 64-bit HPS Monotonic Clock adapter.
 *
 * Fundamental constraint:
 *   `now_ms` must be polled at least once per 2^32 ms (~49.7 days) to detect
 *   32-bit wraparound accurately. Epoch starts at 0 at `pal_monotonic_init()`.
 */

#include "hps/base/hps_common.h"
#include "hps/sync/hps_sync.h"
#include "hps/time/hps_monotonic.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct pal_monotonic_s {
    hps_lock_t lock;
    uint32_t   previous_ms;
    uint64_t   accumulated_ms;
    bool       initialized;
    bool       faulted;
} pal_monotonic_t;

hps_status      pal_monotonic_init(pal_monotonic_t *clock, hps_lock_t lock);
hps_monotonic_t pal_monotonic_view(pal_monotonic_t *clock);

#ifdef __cplusplus
}
#endif

#endif /* PAL_MONOTONIC_H */
