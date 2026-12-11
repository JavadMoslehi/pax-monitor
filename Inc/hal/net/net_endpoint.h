#ifndef HAL_NET_ENDPOINT_H
#define HAL_NET_ENDPOINT_H

#include "hal/net/net_transport_proto.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct net_endpoint_s {
    const char       *ip;
    uint16_t          port;
    net_transport_proto proto;
    bool              bind_lan_if;
    bool              init_ssl;
} net_endpoint_t;

#ifdef __cplusplus
}
#endif

#endif /* HAL_NET_ENDPOINT_H */
