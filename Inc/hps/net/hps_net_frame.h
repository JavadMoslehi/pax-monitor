#ifndef HPS_NET_HPS_NET_FRAME_H
#define HPS_NET_HPS_NET_FRAME_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_net_frame_e {
    HPS_NET_FRAME_NONE   = 0, /* raw stream */
    HPS_NET_FRAME_U16_BE = 1, /* 2-byte big-endian length prefix (ISO-8583) */
    HPS_NET_FRAME_U32_BE = 2  /* 4-byte big-endian length prefix */
} hps_net_frame_t;

#define HPS_NET_FRAME_ITEMS(item_) \
    item_(HPS_NET_FRAME_NONE, "HPS_NET_FRAME_NONE") \
    item_(HPS_NET_FRAME_U16_BE, "HPS_NET_FRAME_U16_BE") \
    item_(HPS_NET_FRAME_U32_BE, "HPS_NET_FRAME_U32_BE")

HPS_ENUM_DECLARE(hps_net_frame_t, hps_net_frame, HPS_NET_FRAME_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_FRAME_H */
