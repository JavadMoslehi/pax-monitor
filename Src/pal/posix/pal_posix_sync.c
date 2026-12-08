#include "pal/posix/pal_posix_sync.h"

#if defined(__unix__) || defined(__APPLE__) || (defined(__linux__) && !defined(_S80_POS))
#  include <errno.h>

static hps_status posix_lock(void *ctx) {
    pthread_mutex_t *m = (pthread_mutex_t *)ctx;
    if (!m) return HPS_ERR_NULL_ARG;
    return (pthread_mutex_lock(m) == 0) ? HPS_OK : HPS_ERR_CORRUPT_STATE;
}

static hps_status posix_try_lock(void *ctx) {
    pthread_mutex_t *m = (pthread_mutex_t *)ctx;
    int rc;
    if (!m) return HPS_ERR_NULL_ARG;
    rc = pthread_mutex_trylock(m);
    if (rc == 0) return HPS_OK;
    if (rc == EBUSY) return HPS_ERR_BUSY;
    return HPS_ERR_CORRUPT_STATE;
}

static hps_status posix_unlock(void *ctx) {
    pthread_mutex_t *m = (pthread_mutex_t *)ctx;
    if (!m) return HPS_ERR_NULL_ARG;
    return (pthread_mutex_unlock(m) == 0) ? HPS_OK : HPS_ERR_CORRUPT_STATE;
}

#else

static hps_status posix_lock(void *ctx) {
    pthread_mutex_t *m = (pthread_mutex_t *)ctx;
    if (!m) return HPS_ERR_NULL_ARG;
    if (m->locked) return HPS_ERR_BUSY;
    m->locked = 1;
    return HPS_OK;
}

static hps_status posix_try_lock(void *ctx) {
    pthread_mutex_t *m = (pthread_mutex_t *)ctx;
    if (!m) return HPS_ERR_NULL_ARG;
    if (m->locked) return HPS_ERR_BUSY;
    m->locked = 1;
    return HPS_OK;
}

static hps_status posix_unlock(void *ctx) {
    pthread_mutex_t *m = (pthread_mutex_t *)ctx;
    if (!m) return HPS_ERR_NULL_ARG;
    m->locked = 0;
    return HPS_OK;
}

#endif

static const hps_lock_ops_t s_posix_lock_ops = {
    posix_lock,
    posix_try_lock,
    posix_unlock
};

hps_status pal_posix_lock_bind(hps_lock_t *out, pthread_mutex_t *mutex) {
    if (!out || !mutex) {
        return HPS_ERR_NULL_ARG;
    }
    return hps_lock_init(out, &s_posix_lock_ops, mutex);
}
