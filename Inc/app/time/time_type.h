#ifndef APP_TIME_TYPE_H
#define APP_TIME_TYPE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SYSTEM_TIME,
    Report_TIME
} time_format_t;

#define TIME_TYPE_ITEMS(item_) \
    item_(SYSTEM_TIME, "SYSTEM_TIME") \
    item_(Report_TIME, "Report_TIME")

HPS_ENUM_DECLARE(time_format_t, time_type, TIME_TYPE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_TIME_TYPE_H */
