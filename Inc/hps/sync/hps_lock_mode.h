#ifndef HPS_SYNC_HPS_LOCK_MODE_H
#define HPS_SYNC_HPS_LOCK_MODE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_lock_mode_e {
    HPS_LOCK_INVALID = 0,
    HPS_LOCK_SINGLE_OWNER,
    HPS_LOCK_SYNCHRONIZED
} hps_lock_mode_t;

#define HPS_LOCK_MODE_ITEMS(item_) \
    item_(HPS_LOCK_INVALID, "HPS_LOCK_INVALID") \
    item_(HPS_LOCK_SINGLE_OWNER, "HPS_LOCK_SINGLE_OWNER") \
    item_(HPS_LOCK_SYNCHRONIZED, "HPS_LOCK_SYNCHRONIZED")

HPS_ENUM_DECLARE(hps_lock_mode_t, hps_lock_mode, HPS_LOCK_MODE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_SYNC_HPS_LOCK_MODE_H */
