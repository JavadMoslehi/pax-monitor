#ifndef PAL_PRINT_TYPE_H
#define PAL_PRINT_TYPE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PRINT_TYPE_HEADER  = 1,
    PRINT_TYPE_REMNENT = 2,
    PRINT_TYPE_FULL    = 3
} print_type;

#define PRINT_TYPE_ITEMS(item_) \
    item_(PRINT_TYPE_HEADER, "PRINT_TYPE_HEADER") \
    item_(PRINT_TYPE_REMNENT, "PRINT_TYPE_REMNENT") \
    item_(PRINT_TYPE_FULL, "PRINT_TYPE_FULL")

HPS_ENUM_DECLARE(print_type, print_type, PRINT_TYPE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* PAL_PRINT_TYPE_H */
