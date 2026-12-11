#ifndef HPS_NET_HPS_NET_ENDPOINT_H
#define HPS_NET_HPS_NET_ENDPOINT_H

#include "hps/net/hps_net_proto.h"
#include "hps/net/hps_net_media.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_net_endpoint_s {
    const char      *host;
    uint16_t         port;
    hps_net_proto_t  proto;
    hps_net_media_t  media;
    uint32_t         connect_timeout_ms;
    uint32_t         io_timeout_ms;
    uint32_t         flags;
} hps_net_endpoint_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_ENDPOINT_H */
