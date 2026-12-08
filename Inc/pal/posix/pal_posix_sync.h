#ifndef PAL_POSIX_SYNC_H
#define PAL_POSIX_SYNC_H

#include "hps/sync/hps_sync.h"

#if defined(__unix__) || defined(__APPLE__) || (defined(__linux__) && !defined(_S80_POS))
#  include <pthread.h>
#else
#  ifndef PAL_POSIX_MUTEX_FALLBACK_DEFINED
#  define PAL_POSIX_MUTEX_FALLBACK_DEFINED 1
typedef struct {
    volatile int locked;
} pthread_mutex_t;
#  endif
#endif

hps_status pal_posix_lock_bind(hps_lock_t *out, pthread_mutex_t *mutex);

#endif
