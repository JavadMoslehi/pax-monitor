#ifndef HPS_TIME_HPS_INTERVAL_DATETIME_H
#define HPS_TIME_HPS_INTERVAL_DATETIME_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/time/hps_datetime_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_interval_datetime_s {
    hps_datetime_t start;
    hps_datetime_t end;
} hps_interval_datetime_t;

/* Interval helpers */
bool hps_dt_interval_is_valid(const hps_interval_datetime_t *iv);
bool hps_dt_interval_contains(const hps_interval_datetime_t *iv, const hps_datetime_t *dt);

#define HPS_INTERVAL_DATETIME_INIT(start_, end_) \
    { start_, end_ }

/* Initialize caller storage and return self, or NULL for a null destination. */
hps_interval_datetime_t *hps_interval_datetime_init(
    hps_interval_datetime_t *self, hps_datetime_t start, hps_datetime_t end);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_interval_datetime_t *(hps_interval_datetime_default)(hps_interval_datetime_t *self);
hps_interval_datetime_t *(hps_interval_datetime_copy)(
    hps_interval_datetime_t *self,
    const hps_interval_datetime_t *other);
hps_interval_datetime_t *(hps_interval_datetime_move)(
    hps_interval_datetime_t *self,
    hps_interval_datetime_t *other);
void (hps_interval_datetime_clear)(hps_interval_datetime_t *self);
void (hps_interval_datetime_swap)(hps_interval_datetime_t *a, hps_interval_datetime_t *b);
bool (hps_interval_datetime_is_valid)(const hps_interval_datetime_t *self);
bool (hps_interval_datetime_equals)(const hps_interval_datetime_t *a, const hps_interval_datetime_t *b);
bool (hps_interval_datetime_is_default)(const hps_interval_datetime_t *self);
uint8_t *(hps_interval_datetime_to_string)(
    const hps_interval_datetime_t *self,
    uint8_t *buffer,
    size_t capacity);

hps_interval_datetime_t (hps_interval_datetime_value)(hps_datetime_t start_, hps_datetime_t end_);
hps_interval_datetime_t (hps_interval_datetime_make)(hps_datetime_t start_, hps_datetime_t end_);

#if HPS_C_IS_C99
#define hps_interval_datetime_make(start_, end_) \
    HPS_LVALUE(hps_interval_datetime_t, \
    .start = (start_), .end = (end_))
#else
#define hps_interval_datetime_make hps_interval_datetime_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void hps_interval_datetime_set_start(hps_interval_datetime_t *const self, hps_datetime_t value);
hps_datetime_t hps_interval_datetime_get_start(const hps_interval_datetime_t *const self);
void hps_interval_datetime_set_end(hps_interval_datetime_t *const self, hps_datetime_t value);
hps_datetime_t hps_interval_datetime_get_end(const hps_interval_datetime_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_INTERVAL_DATETIME_H */
