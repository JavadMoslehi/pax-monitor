#ifndef PAL_WIN32_SYNC_H
#define PAL_WIN32_SYNC_H

#ifndef WIN32_LEAN_AND_MEAN
#  define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include "hps/hps_sync.h"

#ifdef __cplusplus
extern "C" {
#endif

hps_status pal_win32_lock_bind(hps_lock_t *out, SRWLOCK *srw);

#ifdef __cplusplus
}
#endif

#endif /* PAL_WIN32_SYNC_H */
