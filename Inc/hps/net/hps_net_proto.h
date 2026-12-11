#ifndef HPS_NET_HPS_NET_PROTO_H
#define HPS_NET_HPS_NET_PROTO_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_net_proto_e {
    HPS_NET_PROTO_TCP  = 0,
    HPS_NET_PROTO_TLS  = 1,
    HPS_NET_PROTO_SSL  = 1, /* alias for legacy POS code */
    HPS_NET_PROTO_UDP  = 2,
    HPS_NET_PROTO_SCTP = 3  /* e.g. 3GPP / Open5GS NGAP, S1AP, Diameter */
} hps_net_proto_t;

#define HPS_NET_PROTO_ITEMS(item_) \
    item_(HPS_NET_PROTO_TCP, "HPS_NET_PROTO_TCP") \
    item_(HPS_NET_PROTO_TLS, "HPS_NET_PROTO_TLS") \
    item_(HPS_NET_PROTO_SSL, "HPS_NET_PROTO_SSL") \
    item_(HPS_NET_PROTO_UDP, "HPS_NET_PROTO_UDP") \
    item_(HPS_NET_PROTO_SCTP, "HPS_NET_PROTO_SCTP")

HPS_ENUM_DECLARE(hps_net_proto_t, hps_net_proto, HPS_NET_PROTO_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_PROTO_H */
