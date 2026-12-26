#ifndef HPS_TIME_HPS_DATETIME_TYPE_H
#define HPS_TIME_HPS_DATETIME_TYPE_H

#include "hps/base/hps_expression.h"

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

#define HPS_DATETIME_INIT(year_, month_, day_, hour_, minute_, second_, weekday_) \
    { (year_), (month_), (day_), (hour_), (minute_), (second_), (weekday_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
hps_datetime_t *hps_datetime_init(
    hps_datetime_t *self, uint16_t year, uint8_t month, uint8_t day, uint8_t hour,
    uint8_t minute, uint8_t second, uint8_t weekday);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_datetime_t *(hps_datetime_default)(hps_datetime_t *self);
hps_datetime_t *(hps_datetime_copy)(hps_datetime_t *self, const hps_datetime_t *other);
hps_datetime_t *(hps_datetime_move)(hps_datetime_t *self, hps_datetime_t *other);
void (hps_datetime_clear)(hps_datetime_t *self);
void (hps_datetime_swap)(hps_datetime_t *a, hps_datetime_t *b);
bool (hps_datetime_is_valid)(const hps_datetime_t *self);
bool (hps_datetime_equals)(const hps_datetime_t *a, const hps_datetime_t *b);
bool (hps_datetime_is_default)(const hps_datetime_t *self);
uint8_t *(hps_datetime_to_string)(const hps_datetime_t *self, uint8_t *buffer, size_t capacity);

hps_datetime_t (hps_datetime_value)(
    uint16_t year_, uint8_t month_, uint8_t day_, uint8_t hour_, uint8_t minute_,
    uint8_t second_, uint8_t weekday_);
hps_datetime_t (hps_datetime_make)(
    uint16_t year_, uint8_t month_, uint8_t day_, uint8_t hour_, uint8_t minute_,
    uint8_t second_, uint8_t weekday_);

#if HPS_C_IS_C99
#define hps_datetime_make(year_, month_, day_, hour_, minute_, second_, weekday_) \
    HPS_LVALUE(hps_datetime_t, \
    .year = (year_), .month = (month_), .day = (day_), .hour = (hour_), .minute = (minute_), \
    .second = (second_), .weekday = (weekday_))
#else
#define hps_datetime_make hps_datetime_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void hps_datetime_set_year(hps_datetime_t *const self, uint16_t value);
uint16_t hps_datetime_get_year(const hps_datetime_t *const self);
void hps_datetime_set_month(hps_datetime_t *const self, uint8_t value);
uint8_t hps_datetime_get_month(const hps_datetime_t *const self);
void hps_datetime_set_day(hps_datetime_t *const self, uint8_t value);
uint8_t hps_datetime_get_day(const hps_datetime_t *const self);
void hps_datetime_set_hour(hps_datetime_t *const self, uint8_t value);
uint8_t hps_datetime_get_hour(const hps_datetime_t *const self);
void hps_datetime_set_minute(hps_datetime_t *const self, uint8_t value);
uint8_t hps_datetime_get_minute(const hps_datetime_t *const self);
void hps_datetime_set_second(hps_datetime_t *const self, uint8_t value);
uint8_t hps_datetime_get_second(const hps_datetime_t *const self);
void hps_datetime_set_weekday(hps_datetime_t *const self, uint8_t value);
uint8_t hps_datetime_get_weekday(const hps_datetime_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_DATETIME_TYPE_H */
