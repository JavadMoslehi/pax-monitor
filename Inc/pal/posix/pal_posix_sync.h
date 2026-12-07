#ifndef PAL_POSIX_SYNC_H
#define PAL_POSIX_SYNC_H
#include "hps/sync/hps_sync.h"
#include <pthread.h>
hps_status pal_posix_lock_bind(hps_lock_t *out, pthread_mutex_t *mutex);
#endif
