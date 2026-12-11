#ifndef HAL_NET_TRANSPORT_PROTO_H
#define HAL_NET_TRANSPORT_PROTO_H

#include "hps/net/hps_net.h"
#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    NET_PROTO_TCP = HPS_NET_PROTO_TCP,
    NET_PROTO_SSL = HPS_NET_PROTO_TLS
} net_transport_proto;

#define NET_TRANSPORT_PROTO_ITEMS(item_) \
    item_(NET_PROTO_TCP, "NET_PROTO_TCP") \
    item_(NET_PROTO_SSL, "NET_PROTO_SSL")

HPS_ENUM_DECLARE(net_transport_proto, net_transport_proto, NET_TRANSPORT_PROTO_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HAL_NET_TRANSPORT_PROTO_H */
