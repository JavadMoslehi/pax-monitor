#ifndef APP_WEEK_DAY_H
#define APP_WEEK_DAY_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    WEEK_DAY_MONDAY    = 1,
    WEEK_DAY_TUESDAY   = 2,
    WEEK_DAY_WEDNESDAY = 3,
    WEEK_DAY_THURSDAY  = 4,
    WEEK_DAY_FRIDAY    = 5,
    WEEK_DAY_SATURDAY  = 6,
    WEEK_DAY_SUNDAY    = 7
} weekday_t;

#define WEEK_DAY_ITEMS(item_) \
    item_(WEEK_DAY_MONDAY, "WEEK_DAY_MONDAY") \
    item_(WEEK_DAY_TUESDAY, "WEEK_DAY_TUESDAY") \
    item_(WEEK_DAY_WEDNESDAY, "WEEK_DAY_WEDNESDAY") \
    item_(WEEK_DAY_THURSDAY, "WEEK_DAY_THURSDAY") \
    item_(WEEK_DAY_FRIDAY, "WEEK_DAY_FRIDAY") \
    item_(WEEK_DAY_SATURDAY, "WEEK_DAY_SATURDAY") \
    item_(WEEK_DAY_SUNDAY, "WEEK_DAY_SUNDAY")

HPS_ENUM_DECLARE(weekday_t, week_day, WEEK_DAY_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_WEEK_DAY_H */
