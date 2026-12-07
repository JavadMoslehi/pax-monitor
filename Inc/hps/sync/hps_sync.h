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

typedef struct hps_lock_ops_s {
    hps_status (*lock)(void *ctx);
    hps_status (*try_lock)(void *ctx); /* optional: may be NULL (returns HPS_ERR_UNSUPPORTED) */
    hps_status (*unlock)(void *ctx);
} hps_lock_ops_t;

typedef enum hps_lock_mode_e {
    HPS_LOCK_INVALID = 0,
    HPS_LOCK_SINGLE_OWNER,
    HPS_LOCK_SYNCHRONIZED
} hps_lock_mode_t;

typedef struct hps_lock_s {
    const hps_lock_ops_t *ops;
    void                 *ctx;
    hps_lock_mode_t       mode;
} hps_lock_t;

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
