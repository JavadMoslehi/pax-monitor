#ifndef HAL_EXCHANGE_LOCK_H
#define HAL_EXCHANGE_LOCK_H
#include "hps/sync/hps_sync.h"

/* Stable for the life of the program. A threaded target must bind a mutex. */
const hps_lock_t *hal_exchange_lock(void);
#endif
