#include "pal/win32/pal_win32_sync.h"

#if defined(_WIN32) && !defined(_S80_POS)

static hps_status win32_lock(void *ctx) {
    SRWLOCK *s = (SRWLOCK *)ctx;
    if (!s) return HPS_ERR_NULL_ARG;
    AcquireSRWLockExclusive(s);
    return HPS_OK;
}

static hps_status win32_try_lock(void *ctx) {
    SRWLOCK *s = (SRWLOCK *)ctx;
    if (!s) return HPS_ERR_NULL_ARG;
    return TryAcquireSRWLockExclusive(s) ? HPS_OK : HPS_ERR_BUSY;
}

static hps_status win32_unlock(void *ctx) {
    SRWLOCK *s = (SRWLOCK *)ctx;
    if (!s) return HPS_ERR_NULL_ARG;
    ReleaseSRWLockExclusive(s);
    return HPS_OK;
}

#else

static hps_status win32_lock(void *ctx) {
    SRWLOCK *s = (SRWLOCK *)ctx;
    if (!s) return HPS_ERR_NULL_ARG;
    if (s->locked) return HPS_ERR_BUSY;
    s->locked = 1;
    return HPS_OK;
}

static hps_status win32_try_lock(void *ctx) {
    SRWLOCK *s = (SRWLOCK *)ctx;
    if (!s) return HPS_ERR_NULL_ARG;
    if (s->locked) return HPS_ERR_BUSY;
    s->locked = 1;
    return HPS_OK;
}

static hps_status win32_unlock(void *ctx) {
    SRWLOCK *s = (SRWLOCK *)ctx;
    if (!s) return HPS_ERR_NULL_ARG;
    s->locked = 0;
    return HPS_OK;
}

#endif

static const hps_lock_ops_t s_win32_lock_ops = {
    win32_lock,
    win32_try_lock,
    win32_unlock
};

hps_status pal_win32_lock_bind(hps_lock_t *out, SRWLOCK *srw) {
    if (!out || !srw) {
        return HPS_ERR_NULL_ARG;
    }
    return hps_lock_init(out, &s_win32_lock_ops, srw);
}
