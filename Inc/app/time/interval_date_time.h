#ifndef APP_INTERVAL_DATE_TIME_H
#define APP_INTERVAL_DATE_TIME_H

#include "hps/time/hps_datetime_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    hps_datetime_t start;
    hps_datetime_t end;
} interval_date_time;

#ifdef __cplusplus
}
#endif

#endif /* APP_INTERVAL_DATE_TIME_H */
