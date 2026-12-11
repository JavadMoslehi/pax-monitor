#ifndef APP_SIMCARD_OPERATOR_H
#define APP_SIMCARD_OPERATOR_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    OPERATOR_INVALID,
    OPERATOR_MTN,
    OPERATOR_MCI,
    OPERATOR_RTL,
    OPERATOR_UNKHOWN
} simcard_operator;

#define SIMCARD_OPERATOR_ITEMS(item_) \
    item_(OPERATOR_INVALID, "OPERATOR_INVALID") \
    item_(OPERATOR_MTN, "OPERATOR_MTN") \
    item_(OPERATOR_MCI, "OPERATOR_MCI") \
    item_(OPERATOR_RTL, "OPERATOR_RTL") \
    item_(OPERATOR_UNKHOWN, "OPERATOR_UNKHOWN")

HPS_ENUM_DECLARE(simcard_operator, simcard_operator, SIMCARD_OPERATOR_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_SIMCARD_OPERATOR_H */
