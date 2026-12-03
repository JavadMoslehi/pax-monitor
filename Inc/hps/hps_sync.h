#ifndef HPS_SYNC_H
#define HPS_SYNC_H

/*
 * hps_sync.h -- Portable, zero-heap Synchronization & Multithreading Detection.
 *
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, automatic thread-model detection.
 *             Reusable across single-threaded bare-metal POS (PAX Monitor Sxx),
 *             RTOS (FreeRTOS/Zephyr via custom ops), and multi-threaded
 *             Linux/Windows/telecom stacks (PAX Prolin, Tianyu Linux, Open5GS).
 */

#include "hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_THREAD_MODEL_NONE     0  /* Bare-metal / single-threaded (e.g. PAX Monitor Sxx) */
#define HPS_THREAD_MODEL_PTHREAD  1  /* POSIX pthreads (Linux / Prolin / Open5GS / macOS)   */
#define HPS_THREAD_MODEL_WIN32    2  /* Windows CRITICAL_SECTION                            */
#define HPS_THREAD_MODEL_C11      3  /* ISO C11 <threads.h>                                 */
#define HPS_THREAD_MODEL_CUSTOM   4  /* RTOS (FreeRTOS / Zephyr) via injected hps_mutex_ops */

#ifndef HPS_THREAD_MODEL
#  if defined(HPS_SINGLE_THREADED) && (HPS_SINGLE_THREADED != 0)
#    define HPS_THREAD_MODEL  HPS_THREAD_MODEL_NONE
#  elif defined(_S80_POS) || defined(__PAX_MONITOR__) || (defined(__arm__) && !defined(__linux__) && !defined(__unix__))
#    define HPS_THREAD_MODEL  HPS_THREAD_MODEL_NONE
#  elif defined(_WIN32) || defined(_WIN64)
#    if defined(_MT) || defined(__MINGW32__) || defined(__MINGW64__)
#      define HPS_THREAD_MODEL  HPS_THREAD_MODEL_WIN32
#    else
#      define HPS_THREAD_MODEL  HPS_THREAD_MODEL_NONE
#    endif
#  elif defined(__linux__) || defined(__unix__) || defined(__APPLE__) || defined(_POSIX_THREADS)
#    define HPS_THREAD_MODEL  HPS_THREAD_MODEL_PTHREAD
#  elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L) && !defined(__STDC_NO_THREADS__)
#    define HPS_THREAD_MODEL  HPS_THREAD_MODEL_C11
#  else
#    define HPS_THREAD_MODEL  HPS_THREAD_MODEL_NONE
#  endif
#endif

#if (HPS_THREAD_MODEL != HPS_THREAD_MODEL_NONE)
#  define HPS_MULTITHREADED  1
#else
#  define HPS_MULTITHREADED  0
#endif

typedef enum hps_thread_model_e {
    HPS_TM_NONE    = HPS_THREAD_MODEL_NONE,
    HPS_TM_PTHREAD = HPS_THREAD_MODEL_PTHREAD,
    HPS_TM_WIN32   = HPS_THREAD_MODEL_WIN32,
    HPS_TM_C11     = HPS_THREAD_MODEL_C11,
    HPS_TM_CUSTOM  = HPS_THREAD_MODEL_CUSTOM
} hps_thread_model_t;

bool               hps_sync_is_multithreaded(void);
hps_thread_model_t hps_sync_thread_model(void);
const char        *hps_sync_thread_model_name(void);

typedef struct hps_mutex_ops_s {
    hps_status (*init)(void *native_buf, size_t buf_size, void *ctx);
    void       (*destroy)(void *native_buf, void *ctx);
    void       (*lock)(void *native_buf, void *ctx);
    bool       (*trylock)(void *native_buf, void *ctx);
    void       (*unlock)(void *native_buf, void *ctx);
} hps_mutex_ops_t;

#ifndef HPS_MUTEX_STORAGE_BYTES
#  define HPS_MUTEX_STORAGE_BYTES  64u
#endif

typedef struct hps_mutex_s {
    union {
        uint64_t align_u64;
        void    *align_ptr;
        uint8_t  raw[HPS_MUTEX_STORAGE_BYTES];
    } storage;
    const hps_mutex_ops_t *ops;
    void                  *ops_ctx;
    bool                   initialized;
} hps_mutex_t;

const hps_mutex_ops_t *hps_mutex_default_ops_get(void);
void                   hps_sync_set_default_mutex_ops(const hps_mutex_ops_t *ops, void *ctx);

hps_status hps_mutex_init(hps_mutex_t *mtx);
hps_status hps_mutex_init_custom(hps_mutex_t *mtx, const hps_mutex_ops_t *ops, void *ctx);
void       hps_mutex_destroy(hps_mutex_t *mtx);
void       hps_mutex_lock(hps_mutex_t *mtx);
bool       hps_mutex_trylock(hps_mutex_t *mtx);
void       hps_mutex_unlock(hps_mutex_t *mtx);

void       hps_mutex_lock_adapter(bool lock, void *mtx_ctx);

#ifdef __cplusplus
}
#endif

#endif /* HPS_SYNC_H */
