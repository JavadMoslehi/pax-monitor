#ifndef HPS_SYNC_H
#define HPS_SYNC_H

/*
 * hps_sync.h -- OS-independent, zero-heap Borrowed Lock Contract for HPS.
 *
 * Design rules:
 *   - HPS Core NEVER includes POSIX, Win32, C11 threads, RTOS, or POS SDK headers.
 *   - Synchronization primitives are owned by the caller / composition root and
 *     injected into HPS objects as a borrowed view (`hps_lock_t`).
 *   - Single-owner usage must be opted into explicitly via `hps_lock_single_owner()`;
 *     invalid or uninitialized locks NEVER silently succeed.
 *   - Non-recursive lock semantics are assumed; ISR safety is NOT claimed.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "hps/sync/hps_lock_ops.h"

#include "hps/sync/hps_lock_mode.h"

#include "hps/sync/hps_lock.h"

hps_lock_t hps_lock_single_owner(void);
hps_status hps_lock_init(hps_lock_t *out, const hps_lock_ops_t *ops, void *ctx);
hps_status hps_lock_validate(const hps_lock_t *lock);
hps_status hps_lock_acquire(const hps_lock_t *lock);
hps_status hps_lock_try_acquire(const hps_lock_t *lock);
hps_status hps_lock_release(const hps_lock_t *lock);

#ifdef __cplusplus
}
#endif

#endif /* HPS_SYNC_H */
