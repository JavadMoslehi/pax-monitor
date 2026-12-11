#ifndef APP_TOPUP_TYPE_H
#define APP_TOPUP_TYPE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    TOPUP_TYPE_NORMAL,
    TOPUP_TYPE_WONDERFUL,
    TOPUP_TYPE_SENSATIONAL
} topup_type;

#define TOPUP_TYPE_ITEMS(item_) \
    item_(TOPUP_TYPE_NORMAL, "TOPUP_TYPE_NORMAL") \
    item_(TOPUP_TYPE_WONDERFUL, "TOPUP_TYPE_WONDERFUL") \
    item_(TOPUP_TYPE_SENSATIONAL, "TOPUP_TYPE_SENSATIONAL")

HPS_ENUM_DECLARE(topup_type, topup_type, TOPUP_TYPE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_TOPUP_TYPE_H */
