#ifndef HPS_NET_HPS_NET_OPS_H
#define HPS_NET_HPS_NET_OPS_H

#include "hps/net/hps_net_handle.h"
#include "hps/net/hps_net_status.h"
#include "hps/net/hps_net_endpoint.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_net_ops_s {
    hps_net_status_t (*init)(void *ctx);
    hps_net_status_t (*preconnect)(bool allow_fallback, void *ctx);
    hps_net_status_t (*open)(const hps_net_endpoint_t *ep, hps_net_handle_t *out_handle, void *ctx);
    void             (*close)(hps_net_handle_t handle, void *ctx);
    int32_t          (*send_some)(hps_net_handle_t handle, const uint8_t *data, size_t len, void *ctx);
    int32_t          (*recv_some)(hps_net_handle_t handle, uint8_t *buf, size_t cap, void *ctx);
    void             (*cleanup)(void *ctx);
} hps_net_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_OPS_H */
