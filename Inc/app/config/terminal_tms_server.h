#ifndef APP_CONFIG_TERMINAL_TMS_SERVER_H
#define APP_CONFIG_TERMINAL_TMS_SERVER_H

#include "hps/base/hps_expression.h"

#include "hps/time/hps_datetime_type.h"
#include "hps/base/hps_common.h"

typedef struct terminal_tms_server_s {
		hps_datetime_t lastConnectingDateTime;
		uint8_t today_try_count;
} terminal_tms_server_t;

#ifdef __cplusplus
extern "C" {
#endif

#define TERMINAL_TMS_SERVER_INIT(last_connecting_date_time_, today_try_count_) \
    { last_connecting_date_time_, (today_try_count_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
terminal_tms_server_t *terminal_tms_server_init(
    terminal_tms_server_t *self, hps_datetime_t last_connecting_date_time,
    uint8_t today_try_count);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
terminal_tms_server_t *(terminal_tms_server_default)(terminal_tms_server_t *self);
terminal_tms_server_t *(terminal_tms_server_copy)(
    terminal_tms_server_t *self,
    const terminal_tms_server_t *other);
terminal_tms_server_t *(terminal_tms_server_move)(
    terminal_tms_server_t *self,
    terminal_tms_server_t *other);
void (terminal_tms_server_clear)(terminal_tms_server_t *self);
void (terminal_tms_server_swap)(terminal_tms_server_t *a, terminal_tms_server_t *b);
bool (terminal_tms_server_is_valid)(const terminal_tms_server_t *self);
bool (terminal_tms_server_equals)(const terminal_tms_server_t *a, const terminal_tms_server_t *b);
bool (terminal_tms_server_is_default)(const terminal_tms_server_t *self);
uint8_t *(terminal_tms_server_to_string)(
    const terminal_tms_server_t *self,
    uint8_t *buffer,
    size_t capacity);

terminal_tms_server_t (terminal_tms_server_value)(
    hps_datetime_t last_connecting_date_time_, uint8_t today_try_count_);
terminal_tms_server_t (terminal_tms_server_make)(
    hps_datetime_t last_connecting_date_time_, uint8_t today_try_count_);

#if HPS_C_IS_C99
#define terminal_tms_server_make(last_connecting_date_time_, today_try_count_) \
    HPS_LVALUE(terminal_tms_server_t, \
    .lastConnectingDateTime = (last_connecting_date_time_), \
    .today_try_count = (today_try_count_))
#else
#define terminal_tms_server_make terminal_tms_server_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void terminal_tms_server_set_last_connecting_date_time(
    terminal_tms_server_t *const self, hps_datetime_t value);
hps_datetime_t terminal_tms_server_get_last_connecting_date_time(
    const terminal_tms_server_t *const self);
void terminal_tms_server_set_today_try_count(terminal_tms_server_t *const self, uint8_t value);
uint8_t terminal_tms_server_get_today_try_count(const terminal_tms_server_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_TERMINAL_TMS_SERVER_H */
