#ifndef HPS_NET_HPS_NET_MEDIA_H
#define HPS_NET_HPS_NET_MEDIA_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_net_media_e {
    HPS_NET_MEDIA_ANY      = 0,
    HPS_NET_MEDIA_ETH      = 1,
    HPS_NET_MEDIA_WIFI     = 2,
    HPS_NET_MEDIA_CELLULAR = 3,
    HPS_NET_MEDIA_MODEM    = 4
} hps_net_media_t;

#define HPS_NET_MEDIA_ITEMS(item_) \
    item_(HPS_NET_MEDIA_ANY, "HPS_NET_MEDIA_ANY") \
    item_(HPS_NET_MEDIA_ETH, "HPS_NET_MEDIA_ETH") \
    item_(HPS_NET_MEDIA_WIFI, "HPS_NET_MEDIA_WIFI") \
    item_(HPS_NET_MEDIA_CELLULAR, "HPS_NET_MEDIA_CELLULAR") \
    item_(HPS_NET_MEDIA_MODEM, "HPS_NET_MEDIA_MODEM")

HPS_ENUM_DECLARE(hps_net_media_t, hps_net_media, HPS_NET_MEDIA_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_MEDIA_H */
