#ifndef APP_CONFIG_TERMINAL_CONFIGURATION_SERVER_H
#define APP_CONFIG_TERMINAL_CONFIGURATION_SERVER_H

#include "hps/base/hps_expression.h"

#include "hps/time/hps_datetime_type.h"
#include "hps/base/hps_common.h"

typedef struct terminal_configuration_server_s {
		hps_datetime_t lastConnectionDateTime;
		bool need_to_connect_today;
		uint8_t today_try_count;
		
} terminal_configuration_server_t;

#ifdef __cplusplus
extern "C" {
#endif

#define TERMINAL_CONFIGURATION_SERVER_INIT(last_connection_date_time_, need_to_connect_today_, today_try_count_) \
    { last_connection_date_time_, (need_to_connect_today_), (today_try_count_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
terminal_configuration_server_t *terminal_configuration_server_init(
    terminal_configuration_server_t *self, hps_datetime_t last_connection_date_time,
    bool need_to_connect_today, uint8_t today_try_count);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
terminal_configuration_server_t *(terminal_configuration_server_default)(
    terminal_configuration_server_t *self);
terminal_configuration_server_t *(terminal_configuration_server_copy)(
    terminal_configuration_server_t *self,
    const terminal_configuration_server_t *other);
terminal_configuration_server_t *(terminal_configuration_server_move)(
    terminal_configuration_server_t *self,
    terminal_configuration_server_t *other);
void (terminal_configuration_server_clear)(terminal_configuration_server_t *self);
void (terminal_configuration_server_swap)(
    terminal_configuration_server_t *a,
    terminal_configuration_server_t *b);
bool (terminal_configuration_server_is_valid)(const terminal_configuration_server_t *self);
bool (terminal_configuration_server_equals)(
    const terminal_configuration_server_t *a,
    const terminal_configuration_server_t *b);
bool (terminal_configuration_server_is_default)(const terminal_configuration_server_t *self);
uint8_t *(terminal_configuration_server_to_string)(
    const terminal_configuration_server_t *self,
    uint8_t *buffer,
    size_t capacity);

terminal_configuration_server_t (terminal_configuration_server_value)(
    hps_datetime_t last_connection_date_time_, bool need_to_connect_today_,
    uint8_t today_try_count_);
terminal_configuration_server_t (terminal_configuration_server_make)(
    hps_datetime_t last_connection_date_time_, bool need_to_connect_today_,
    uint8_t today_try_count_);

#if HPS_C_IS_C99
#define terminal_configuration_server_make(last_connection_date_time_, need_to_connect_today_, today_try_count_) \
    HPS_LVALUE(terminal_configuration_server_t, \
    .lastConnectionDateTime = (last_connection_date_time_), \
    .need_to_connect_today = (need_to_connect_today_), .today_try_count = (today_try_count_))
#else
#define terminal_configuration_server_make terminal_configuration_server_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void terminal_configuration_server_set_last_connection_date_time(
    terminal_configuration_server_t *const self, hps_datetime_t value);
hps_datetime_t terminal_configuration_server_get_last_connection_date_time(
    const terminal_configuration_server_t *const self);
void terminal_configuration_server_set_need_to_connect_today(
    terminal_configuration_server_t *const self, bool value);
bool terminal_configuration_server_get_need_to_connect_today(
    const terminal_configuration_server_t *const self);
void terminal_configuration_server_set_today_try_count(
    terminal_configuration_server_t *const self, uint8_t value);
uint8_t terminal_configuration_server_get_today_try_count(
    const terminal_configuration_server_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_TERMINAL_CONFIGURATION_SERVER_H */
