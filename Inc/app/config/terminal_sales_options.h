#ifndef APP_CONFIG_TERMINAL_SALES_OPTIONS_H
#define APP_CONFIG_TERMINAL_SALES_OPTIONS_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/base/hps_stdint.h"

typedef struct terminal_sales_options_s {
        uint8_t purchase_mode; /* terminal_purchase_mode_t */
        uint8_t purchase_id_is_national_id;
} terminal_sales_options_t;

#ifdef __cplusplus
extern "C" {
#endif

#define TERMINAL_SALES_OPTIONS_INIT(purchase_mode_, purchase_id_is_national_id_) \
    { (purchase_mode_), (purchase_id_is_national_id_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
terminal_sales_options_t *terminal_sales_options_init(
    terminal_sales_options_t *self, uint8_t purchase_mode,
    uint8_t purchase_id_is_national_id);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
terminal_sales_options_t *(terminal_sales_options_default)(terminal_sales_options_t *self);
terminal_sales_options_t *(terminal_sales_options_copy)(
    terminal_sales_options_t *self,
    const terminal_sales_options_t *other);
terminal_sales_options_t *(terminal_sales_options_move)(
    terminal_sales_options_t *self,
    terminal_sales_options_t *other);
void (terminal_sales_options_clear)(terminal_sales_options_t *self);
void (terminal_sales_options_swap)(terminal_sales_options_t *a, terminal_sales_options_t *b);
bool (terminal_sales_options_is_valid)(const terminal_sales_options_t *self);
bool (terminal_sales_options_equals)(
    const terminal_sales_options_t *a,
    const terminal_sales_options_t *b);
bool (terminal_sales_options_is_default)(const terminal_sales_options_t *self);
uint8_t *(terminal_sales_options_to_string)(
    const terminal_sales_options_t *self,
    uint8_t *buffer,
    size_t capacity);

terminal_sales_options_t (terminal_sales_options_value)(
    uint8_t purchase_mode_, uint8_t purchase_id_is_national_id_);
terminal_sales_options_t (terminal_sales_options_make)(
    uint8_t purchase_mode_, uint8_t purchase_id_is_national_id_);

#if HPS_C_IS_C99
#define terminal_sales_options_make(purchase_mode_, purchase_id_is_national_id_) \
    HPS_LVALUE(terminal_sales_options_t, \
    .purchase_mode = (purchase_mode_), \
    .purchase_id_is_national_id = (purchase_id_is_national_id_))
#else
#define terminal_sales_options_make terminal_sales_options_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void terminal_sales_options_set_purchase_mode(terminal_sales_options_t *const self, uint8_t value);
uint8_t terminal_sales_options_get_purchase_mode(const terminal_sales_options_t *const self);
void terminal_sales_options_set_purchase_id_is_national_id(
    terminal_sales_options_t *const self, uint8_t value);
uint8_t terminal_sales_options_get_purchase_id_is_national_id(
    const terminal_sales_options_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_TERMINAL_SALES_OPTIONS_H */
