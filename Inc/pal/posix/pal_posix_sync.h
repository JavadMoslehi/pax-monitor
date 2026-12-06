#ifndef PAL_POSIX_SYNC_H
#define PAL_POSIX_SYNC_H

#include "pal/pax/sdk/pthread.h"
#include "hps/hps_sync.h"

#ifdef __cplusplus
extern "C" {
#endif

hps_status pal_posix_lock_bind(hps_lock_t *out, pthread_mutex_t *mutex);

#ifdef __cplusplus
}
#endif

#endif /* PAL_POSIX_SYNC_H */
