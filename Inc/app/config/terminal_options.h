#ifndef APP_CONFIG_TERMINAL_OPTIONS_H
#define APP_CONFIG_TERMINAL_OPTIONS_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "app/config/terminal_display_options.h"
#include "app/config/terminal_receipts_options.h"
#include "app/config/terminal_sales_options.h"
#include "hps/base/hps_stdint.h"

typedef struct {
    terminal_display_options_t display;
    terminal_receipts_options_t receipts;
    terminal_sales_options_t sales;
} terminal_options_t;

#ifdef __cplusplus
extern "C" {
#endif

#define TERMINAL_OPTIONS_INIT(display_, receipts_, sales_) \
    { display_, receipts_, sales_ }

/* Initialize caller storage and return self, or NULL for a null destination. */
terminal_options_t *terminal_options_init(
    terminal_options_t *self, terminal_display_options_t display,
    terminal_receipts_options_t receipts, terminal_sales_options_t sales);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
terminal_options_t *(terminal_options_default)(terminal_options_t *self);
terminal_options_t *(terminal_options_copy)(terminal_options_t *self, const terminal_options_t *other);
terminal_options_t *(terminal_options_move)(terminal_options_t *self, terminal_options_t *other);
void (terminal_options_clear)(terminal_options_t *self);
void (terminal_options_swap)(terminal_options_t *a, terminal_options_t *b);
bool (terminal_options_is_valid)(const terminal_options_t *self);
bool (terminal_options_equals)(const terminal_options_t *a, const terminal_options_t *b);
bool (terminal_options_is_default)(const terminal_options_t *self);
uint8_t *(terminal_options_to_string)(const terminal_options_t *self, uint8_t *buffer, size_t capacity);

terminal_options_t (terminal_options_value)(
    terminal_display_options_t display_, terminal_receipts_options_t receipts_,
    terminal_sales_options_t sales_);
terminal_options_t (terminal_options_make)(
    terminal_display_options_t display_, terminal_receipts_options_t receipts_,
    terminal_sales_options_t sales_);

#if HPS_C_IS_C99
#define terminal_options_make(display_, receipts_, sales_) \
    HPS_LVALUE(terminal_options_t, \
    .display = (display_), .receipts = (receipts_), .sales = (sales_))
#else
#define terminal_options_make terminal_options_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void terminal_options_set_display(terminal_options_t *const self, terminal_display_options_t value);
terminal_display_options_t terminal_options_get_display(const terminal_options_t *const self);
void terminal_options_set_receipts(terminal_options_t *const self, terminal_receipts_options_t value);
terminal_receipts_options_t terminal_options_get_receipts(const terminal_options_t *const self);
void terminal_options_set_sales(terminal_options_t *const self, terminal_sales_options_t value);
terminal_sales_options_t terminal_options_get_sales(const terminal_options_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_TERMINAL_OPTIONS_H */
