#ifndef HPS_TIME_HPS_WEEKDAY_H
#define HPS_TIME_HPS_WEEKDAY_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_weekday_e {
    HPS_WEEKDAY_MONDAY    = 1,
    HPS_WEEKDAY_TUESDAY   = 2,
    HPS_WEEKDAY_WEDNESDAY = 3,
    HPS_WEEKDAY_THURSDAY  = 4,
    HPS_WEEKDAY_FRIDAY    = 5,
    HPS_WEEKDAY_SATURDAY  = 6,
    HPS_WEEKDAY_SUNDAY    = 7
} hps_weekday_t;

#define HPS_WEEKDAY_ITEMS(item_) \
    item_(HPS_WEEKDAY_MONDAY, "HPS_WEEKDAY_MONDAY") \
    item_(HPS_WEEKDAY_TUESDAY, "HPS_WEEKDAY_TUESDAY") \
    item_(HPS_WEEKDAY_WEDNESDAY, "HPS_WEEKDAY_WEDNESDAY") \
    item_(HPS_WEEKDAY_THURSDAY, "HPS_WEEKDAY_THURSDAY") \
    item_(HPS_WEEKDAY_FRIDAY, "HPS_WEEKDAY_FRIDAY") \
    item_(HPS_WEEKDAY_SATURDAY, "HPS_WEEKDAY_SATURDAY") \
    item_(HPS_WEEKDAY_SUNDAY, "HPS_WEEKDAY_SUNDAY")

HPS_ENUM_DECLARE(hps_weekday_t, hps_weekday, HPS_WEEKDAY_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_WEEKDAY_H */
