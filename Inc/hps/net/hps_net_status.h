#ifndef HPS_NET_HPS_NET_STATUS_H
#define HPS_NET_HPS_NET_STATUS_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_net_status_e {
    HPS_NET_OK              = 0,
    HPS_NET_ERR_INVALID_ARG = -1,
    HPS_NET_ERR_OVERFLOW    = -2,
    HPS_NET_ERR_NOT_READY   = -3,
    HPS_NET_ERR_CONNECT     = -4,
    HPS_NET_ERR_TIMEOUT     = -5,
    HPS_NET_ERR_CLOSED      = -6,
    HPS_NET_ERR_IO          = -7,
    HPS_NET_ERR_PROTO       = -8,
    HPS_NET_ERR_UNSUPPORTED = -9
} hps_net_status_t;

#define HPS_NET_STATUS_ITEMS(item_) \
    item_(HPS_NET_OK, "HPS_NET_OK") \
    item_(HPS_NET_ERR_INVALID_ARG, "HPS_NET_ERR_INVALID_ARG") \
    item_(HPS_NET_ERR_OVERFLOW, "HPS_NET_ERR_OVERFLOW") \
    item_(HPS_NET_ERR_NOT_READY, "HPS_NET_ERR_NOT_READY") \
    item_(HPS_NET_ERR_CONNECT, "HPS_NET_ERR_CONNECT") \
    item_(HPS_NET_ERR_TIMEOUT, "HPS_NET_ERR_TIMEOUT") \
    item_(HPS_NET_ERR_CLOSED, "HPS_NET_ERR_CLOSED") \
    item_(HPS_NET_ERR_IO, "HPS_NET_ERR_IO") \
    item_(HPS_NET_ERR_PROTO, "HPS_NET_ERR_PROTO") \
    item_(HPS_NET_ERR_UNSUPPORTED, "HPS_NET_ERR_UNSUPPORTED")

HPS_ENUM_DECLARE(hps_net_status_t, hps_net_status, HPS_NET_STATUS_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_STATUS_H */
