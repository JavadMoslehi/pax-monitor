#ifndef HPS_TIME_HPS_DATETIME_TYPE_H
#define HPS_TIME_HPS_DATETIME_TYPE_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_datetime_s {
    uint16_t year;    /* e.g. 2026 (Gregorian) or 1405 (Jalali) */
    uint8_t  month;   /* 1..12 */
    uint8_t  day;     /* 1..31 */
    uint8_t  hour;    /* 0..23 */
    uint8_t  minute;  /* 0..59 */
    uint8_t  second;  /* 0..59 */
    uint8_t  weekday; /* 1..7 (hps_weekday_t) or 0 if unset */
} hps_datetime_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_DATETIME_TYPE_H */
