#ifndef APP_INTERVAL_DATE_TIME_H
#define APP_INTERVAL_DATE_TIME_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/time/hps_datetime_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    hps_datetime_t start;
    hps_datetime_t end;
} interval_date_time;

/* Legacy setters accept individual date and time components. */
void interval_date_time_set_start(interval_date_time *iv, short y, char m, char d, char h, char min, char s, char wd);
void interval_date_time_set_end(interval_date_time *iv, short y, char m, char d, char h, char min, char s, char wd);

#define INTERVAL_DATE_TIME_INIT(start_, end_) \
    { start_, end_ }

/* Initialize caller storage and return self, or NULL for a null destination. */
interval_date_time *interval_date_time_init(
    interval_date_time *self, hps_datetime_t start, hps_datetime_t end);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
interval_date_time *(interval_date_time_default)(interval_date_time *self);
interval_date_time *(interval_date_time_copy)(interval_date_time *self, const interval_date_time *other);
interval_date_time *(interval_date_time_move)(interval_date_time *self, interval_date_time *other);
void (interval_date_time_clear)(interval_date_time *self);
void (interval_date_time_swap)(interval_date_time *a, interval_date_time *b);
bool (interval_date_time_is_valid)(const interval_date_time *self);
bool (interval_date_time_equals)(const interval_date_time *a, const interval_date_time *b);
bool (interval_date_time_is_default)(const interval_date_time *self);
uint8_t *(interval_date_time_to_string)(const interval_date_time *self, uint8_t *buffer, size_t capacity);

interval_date_time (interval_date_time_value)(hps_datetime_t start_, hps_datetime_t end_);
interval_date_time (interval_date_time_make)(hps_datetime_t start_, hps_datetime_t end_);

#if HPS_C_IS_C99
#define interval_date_time_make(start_, end_) \
    HPS_LVALUE(interval_date_time, \
    .start = (start_), .end = (end_))
#else
#define interval_date_time_make interval_date_time_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void interval_date_time_set_start_value(interval_date_time *const self, hps_datetime_t value);
hps_datetime_t interval_date_time_get_start_value(const interval_date_time *const self);
void interval_date_time_set_end_value(interval_date_time *const self, hps_datetime_t value);
hps_datetime_t interval_date_time_get_end_value(const interval_date_time *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_INTERVAL_DATE_TIME_H */
