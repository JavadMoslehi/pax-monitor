#include "hps/hps_sync.h"
#include <string.h>

#if (HPS_THREAD_MODEL == HPS_THREAD_MODEL_PTHREAD)
#  include <pthread.h>
   HPS_STATIC_ASSERT(hps_pthread_mutex_fits, sizeof(pthread_mutex_t) <= HPS_MUTEX_STORAGE_BYTES);
#elif (HPS_THREAD_MODEL == HPS_THREAD_MODEL_WIN32)
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  include <windows.h>
   HPS_STATIC_ASSERT(hps_win32_cs_fits, sizeof(CRITICAL_SECTION) <= HPS_MUTEX_STORAGE_BYTES);
#elif (HPS_THREAD_MODEL == HPS_THREAD_MODEL_C11)
#  include <threads.h>
   HPS_STATIC_ASSERT(hps_c11_mtx_fits, sizeof(mtx_t) <= HPS_MUTEX_STORAGE_BYTES);
#endif

#if (HPS_THREAD_MODEL == HPS_THREAD_MODEL_PTHREAD)
static hps_status hps_mtx_pt_init(void *buf, size_t sz, void *ctx) {
    (void)ctx;
    if (sz < sizeof(pthread_mutex_t)) return HPS_ERR_OVERFLOW;
    return (pthread_mutex_init((pthread_mutex_t *)buf, (const pthread_mutexattr_t *)0) == 0)
        ? HPS_OK : HPS_ERR_CORRUPT_STATE;
}
static void hps_mtx_pt_destroy(void *buf, void *ctx) {
    (void)ctx;
    (void)pthread_mutex_destroy((pthread_mutex_t *)buf);
}
static void hps_mtx_pt_lock(void *buf, void *ctx) {
    (void)ctx;
    (void)pthread_mutex_lock((pthread_mutex_t *)buf);
}
static bool hps_mtx_pt_trylock(void *buf, void *ctx) {
    (void)ctx;
    return (pthread_mutex_trylock((pthread_mutex_t *)buf) == 0);
}
static void hps_mtx_pt_unlock(void *buf, void *ctx) {
    (void)ctx;
    (void)pthread_mutex_unlock((pthread_mutex_t *)buf);
}
static const hps_mutex_ops_t s_native_mutex_ops = {
    hps_mtx_pt_init, hps_mtx_pt_destroy, hps_mtx_pt_lock, hps_mtx_pt_trylock, hps_mtx_pt_unlock
};

#elif (HPS_THREAD_MODEL == HPS_THREAD_MODEL_WIN32)
static hps_status hps_mtx_w32_init(void *buf, size_t sz, void *ctx) {
    (void)ctx;
    if (sz < sizeof(CRITICAL_SECTION)) return HPS_ERR_OVERFLOW;
    InitializeCriticalSection((CRITICAL_SECTION *)buf);
    return HPS_OK;
}
static void hps_mtx_w32_destroy(void *buf, void *ctx) {
    (void)ctx;
    DeleteCriticalSection((CRITICAL_SECTION *)buf);
}
static void hps_mtx_w32_lock(void *buf, void *ctx) {
    (void)ctx;
    EnterCriticalSection((CRITICAL_SECTION *)buf);
}
static bool hps_mtx_w32_trylock(void *buf, void *ctx) {
    (void)ctx;
    return (TryEnterCriticalSection((CRITICAL_SECTION *)buf) != 0);
}
static void hps_mtx_w32_unlock(void *buf, void *ctx) {
    (void)ctx;
    LeaveCriticalSection((CRITICAL_SECTION *)buf);
}
static const hps_mutex_ops_t s_native_mutex_ops = {
    hps_mtx_w32_init, hps_mtx_w32_destroy, hps_mtx_w32_lock, hps_mtx_w32_trylock, hps_mtx_w32_unlock
};

#elif (HPS_THREAD_MODEL == HPS_THREAD_MODEL_C11)
static hps_status hps_mtx_c11_init(void *buf, size_t sz, void *ctx) {
    (void)ctx;
    if (sz < sizeof(mtx_t)) return HPS_ERR_OVERFLOW;
    return (mtx_init((mtx_t *)buf, mtx_plain) == thrd_success) ? HPS_OK : HPS_ERR_CORRUPT_STATE;
}
static void hps_mtx_c11_destroy(void *buf, void *ctx) {
    (void)ctx;
    mtx_destroy((mtx_t *)buf);
}
static void hps_mtx_c11_lock(void *buf, void *ctx) {
    (void)ctx;
    (void)mtx_lock((mtx_t *)buf);
}
static bool hps_mtx_c11_trylock(void *buf, void *ctx) {
    (void)ctx;
    return (mtx_trylock((mtx_t *)buf) == thrd_success);
}
static void hps_mtx_c11_unlock(void *buf, void *ctx) {
    (void)ctx;
    (void)mtx_unlock((mtx_t *)buf);
}
static const hps_mutex_ops_t s_native_mutex_ops = {
    hps_mtx_c11_init, hps_mtx_c11_destroy, hps_mtx_c11_lock, hps_mtx_c11_trylock, hps_mtx_c11_unlock
};

#else
static hps_status hps_mtx_noop_init(void *buf, size_t sz, void *ctx) {
    (void)buf; (void)sz; (void)ctx;
    return HPS_OK;
}
static void hps_mtx_noop_destroy(void *buf, void *ctx) { (void)buf; (void)ctx; }
static void hps_mtx_noop_lock(void *buf, void *ctx)    { (void)buf; (void)ctx; }
static bool hps_mtx_noop_trylock(void *buf, void *ctx) { (void)buf; (void)ctx; return true; }
static void hps_mtx_noop_unlock(void *buf, void *ctx)  { (void)buf; (void)ctx; }
static const hps_mutex_ops_t s_native_mutex_ops = {
    hps_mtx_noop_init, hps_mtx_noop_destroy, hps_mtx_noop_lock, hps_mtx_noop_trylock, hps_mtx_noop_unlock
};
#endif

static const hps_mutex_ops_t *s_default_ops = &s_native_mutex_ops;
static void                  *s_default_ctx = (void *)0;
static bool                   s_custom_registered = false;

bool hps_sync_is_multithreaded(void) {
    if (s_custom_registered) {
        return true;
    }
    return (HPS_MULTITHREADED != 0);
}

hps_thread_model_t hps_sync_thread_model(void) {
    if (s_custom_registered) {
        return HPS_TM_CUSTOM;
    }
    return (hps_thread_model_t)HPS_THREAD_MODEL;
}

const char *hps_sync_thread_model_name(void) {
    switch (hps_sync_thread_model()) {
    case HPS_TM_PTHREAD: return "pthread";
    case HPS_TM_WIN32:   return "win32";
    case HPS_TM_C11:     return "c11";
    case HPS_TM_CUSTOM:  return "custom-rtos";
    case HPS_TM_NONE:
    default:             return "single-threaded";
    }
}

const hps_mutex_ops_t *hps_mutex_default_ops_get(void) {
    return s_default_ops ? s_default_ops : &s_native_mutex_ops;
}

void hps_sync_set_default_mutex_ops(const hps_mutex_ops_t *ops, void *ctx) {
    if (ops) {
        s_default_ops       = ops;
        s_default_ctx       = ctx;
        s_custom_registered = true;
    } else {
        s_default_ops       = &s_native_mutex_ops;
        s_default_ctx       = (void *)0;
        s_custom_registered = false;
    }
}

hps_status hps_mutex_init_custom(hps_mutex_t *mtx, const hps_mutex_ops_t *ops, void *ctx) {
    hps_status st;
    if (!mtx || !ops) return HPS_ERR_NULL_ARG;
    memset(mtx, 0, sizeof(*mtx));
    mtx->ops     = ops;
    mtx->ops_ctx = ctx;
    st = ops->init ? ops->init(mtx->storage.raw, sizeof(mtx->storage.raw), ctx) : HPS_OK;
    if (st == HPS_OK) {
        mtx->initialized = true;
    }
    return st;
}

hps_status hps_mutex_init(hps_mutex_t *mtx) {
    return hps_mutex_init_custom(mtx, hps_mutex_default_ops_get(), s_default_ctx);
}

void hps_mutex_destroy(hps_mutex_t *mtx) {
    if (!mtx || !mtx->initialized) return;
    if (mtx->ops && mtx->ops->destroy) {
        mtx->ops->destroy(mtx->storage.raw, mtx->ops_ctx);
    }
    mtx->initialized = false;
}

void hps_mutex_lock(hps_mutex_t *mtx) {
    if (!mtx || !mtx->initialized || !mtx->ops || !mtx->ops->lock) return;
    mtx->ops->lock(mtx->storage.raw, mtx->ops_ctx);
}

bool hps_mutex_trylock(hps_mutex_t *mtx) {
    if (!mtx || !mtx->initialized || !mtx->ops || !mtx->ops->trylock) return false;
    return mtx->ops->trylock(mtx->storage.raw, mtx->ops_ctx);
}

void hps_mutex_unlock(hps_mutex_t *mtx) {
    if (!mtx || !mtx->initialized || !mtx->ops || !mtx->ops->unlock) return;
    mtx->ops->unlock(mtx->storage.raw, mtx->ops_ctx);
}

void hps_mutex_lock_adapter(bool lock, void *mtx_ctx) {
    hps_mutex_t *mtx = (hps_mutex_t *)mtx_ctx;
    if (lock) {
        hps_mutex_lock(mtx);
    } else {
        hps_mutex_unlock(mtx);
    }
}
