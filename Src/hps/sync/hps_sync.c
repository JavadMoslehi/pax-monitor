#include "hps/sync/hps_sync.h"

hps_lock_t hps_lock_single_owner(void) {
    hps_lock_t lock;
    lock.ops  = (const hps_lock_ops_t *)0;
    lock.ctx  = (void *)0;
    lock.mode = HPS_LOCK_SINGLE_OWNER;
    return lock;
}

hps_status hps_lock_init(hps_lock_t *out, const hps_lock_ops_t *ops, void *ctx) {
    if (!out || !ops) {
        return HPS_ERR_NULL_ARG;
    }
    if (!ops->lock || !ops->unlock) {
        out->ops  = (const hps_lock_ops_t *)0;
        out->ctx  = (void *)0;
        out->mode = HPS_LOCK_INVALID;
        return HPS_ERR_INVALID_ARG;
    }
    out->ops  = ops;
    out->ctx  = ctx;
    out->mode = HPS_LOCK_SYNCHRONIZED;
    return HPS_OK;
}

hps_status hps_lock_validate(const hps_lock_t *lock) {
    if (!lock) {
        return HPS_ERR_NULL_ARG;
    }
    if (lock->mode == HPS_LOCK_SINGLE_OWNER) {
        return HPS_OK;
    }
    if (lock->mode == HPS_LOCK_SYNCHRONIZED) {
        if (!lock->ops || !lock->ops->lock || !lock->ops->unlock) {
            return HPS_ERR_INVALID_ARG;
        }
        return HPS_OK;
    }
    return HPS_ERR_INVALID_STATE;
}

hps_status hps_lock_acquire(const hps_lock_t *lock) {
    hps_status st = hps_lock_validate(lock);
    if (st != HPS_OK) {
        return st;
    }
    if (lock->mode == HPS_LOCK_SINGLE_OWNER) {
        return HPS_OK;
    }
    return lock->ops->lock(lock->ctx);
}

hps_status hps_lock_try_acquire(const hps_lock_t *lock) {
    hps_status st = hps_lock_validate(lock);
    if (st != HPS_OK) {
        return st;
    }
    if (lock->mode == HPS_LOCK_SINGLE_OWNER) {
        return HPS_OK;
    }
    if (!lock->ops->try_lock) {
        return HPS_ERR_UNSUPPORTED;
    }
    return lock->ops->try_lock(lock->ctx);
}

hps_status hps_lock_release(const hps_lock_t *lock) {
    hps_status st = hps_lock_validate(lock);
    if (st != HPS_OK) {
        return st;
    }
    if (lock->mode == HPS_LOCK_SINGLE_OWNER) {
        return HPS_OK;
    }
    return lock->ops->unlock(lock->ctx);
}
