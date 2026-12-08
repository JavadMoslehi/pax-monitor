#ifndef PAL_WIN32_SYNC_H
#define PAL_WIN32_SYNC_H

#include "hps/sync/hps_sync.h"

#if defined(_WIN32) && !defined(_S80_POS)
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  include <windows.h>
#else
#  ifndef PAL_WIN32_SRWLOCK_FALLBACK_DEFINED
#  define PAL_WIN32_SRWLOCK_FALLBACK_DEFINED 1
typedef struct {
    volatile int locked;
} SRWLOCK;
#  endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

hps_status pal_win32_lock_bind(hps_lock_t *out, SRWLOCK *srw);

#ifdef __cplusplus
}
#endif

#endif /* PAL_WIN32_SYNC_H */
