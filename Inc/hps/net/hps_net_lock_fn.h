#ifndef HPS_NET_HPS_NET_LOCK_FN_H
#define HPS_NET_HPS_NET_LOCK_FN_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*hps_net_lock_fn)(bool lock, void *lock_ctx);

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_LOCK_FN_H */
