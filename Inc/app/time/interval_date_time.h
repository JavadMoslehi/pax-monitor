#ifndef APP_INTERVAL_DATE_TIME_H
#define APP_INTERVAL_DATE_TIME_H

#include "app/time/date_time_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    DateTime start;
    DateTime end;
} interval_date_time;

#ifdef __cplusplus
}
#endif

#endif /* APP_INTERVAL_DATE_TIME_H */
