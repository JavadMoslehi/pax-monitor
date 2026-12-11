#ifndef APP_SERVICE_TYPE_H
#define APP_SERVICE_TYPE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SERVICE_TYPE_CHARGE,
    SERVICE_TYPE_BILL_PAYMENT
} service_type;

#define SERVICE_TYPE_ITEMS(item_) \
    item_(SERVICE_TYPE_CHARGE, "SERVICE_TYPE_CHARGE") \
    item_(SERVICE_TYPE_BILL_PAYMENT, "SERVICE_TYPE_BILL_PAYMENT")

HPS_ENUM_DECLARE(service_type, service_type, SERVICE_TYPE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_SERVICE_TYPE_H */
