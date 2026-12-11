#ifndef HAL_CONNECTION_TYPE_H
#define HAL_CONNECTION_TYPE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LAN,
    PPP,
    GPRS
} ConnectionType;

#define CONNECTION_TYPE_ITEMS(item_) \
    item_(LAN, "LAN") \
    item_(PPP, "PPP") \
    item_(GPRS, "GPRS")

HPS_ENUM_DECLARE(ConnectionType, connection_type, CONNECTION_TYPE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HAL_CONNECTION_TYPE_H */
