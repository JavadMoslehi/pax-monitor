#ifndef HPS_TIMER_H
#define HPS_TIMER_H

/*
 * hps_timer.h -- Portable 64-bit Countdown Timer with Injected Clock & Lock.
 *
 * Design notes:
 *   - No stale stored TimeLeft; `elapsed_ms` is accumulated on pause/stop and
 *     remaining time is computed consistently inside `hps_timer_snapshot()`.
 *   - Lock ordering: Timer lock is acquired BEFORE invoking `clock.ops->now_ms`.
 *     Do NOT inject the same non-recursive mutex into both `timer` and `clock`.
 *   - Fault quarantine: If `hps_lock_release()` fails after state access, the
 *     timer enters `faulted = true` and rejects future calls with HPS_ERR_FAULTED.
 */

#include "hps/base/hps_common.h"
#include "hps/time/hps_monotonic.h"
#include "hps/sync/hps_sync.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "hps/time/hps_timer_state.h"

#include "hps/time/hps_timer_type.h"

#include "hps/time/hps_timer_snapshot.h"

hps_status hps_timer_init(hps_timer_t *timer, hps_monotonic_t clock, hps_lock_t lock);
hps_status hps_timer_start(hps_timer_t *timer, uint64_t duration_ms);
hps_status hps_timer_restart(hps_timer_t *timer);
hps_status hps_timer_pause(hps_timer_t *timer);
hps_status hps_timer_resume(hps_timer_t *timer);
hps_status hps_timer_stop(hps_timer_t *timer);
hps_status hps_timer_reset(hps_timer_t *timer);
hps_status hps_timer_snapshot(hps_timer_t *timer, hps_timer_snapshot_t *out);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIMER_H */
