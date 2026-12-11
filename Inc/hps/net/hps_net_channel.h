#ifndef HPS_NET_HPS_NET_CHANNEL_H
#define HPS_NET_HPS_NET_CHANNEL_H

#include "hps/net/hps_net_handle.h"
#include "hps/net/hps_net_endpoint.h"
#include "hps/net/hps_net_lock_fn.h"
#include "hps/net/hps_net_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_net_channel_s {
    const hps_net_ops_t *ops;
    void                *ops_ctx;
    hps_net_lock_fn      lock;
    void                *lock_ctx;
    hps_net_handle_t     handle;
    hps_net_endpoint_t   endpoint;
} hps_net_channel_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_CHANNEL_H */
