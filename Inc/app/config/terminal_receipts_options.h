#ifndef APP_CONFIG_TERMINAL_RECEIPTS_OPTIONS_H
#define APP_CONFIG_TERMINAL_RECEIPTS_OPTIONS_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/base/hps_stdint.h"

typedef struct terminal_receipts_options_s {
        uint8_t customer_mode;
        uint8_t merchant_mode;
        uint8_t bill_mode;
} terminal_receipts_options_t;

#ifdef __cplusplus
extern "C" {
#endif

#define TERMINAL_RECEIPTS_OPTIONS_INIT(customer_mode_, merchant_mode_, bill_mode_) \
    { (customer_mode_), (merchant_mode_), (bill_mode_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
terminal_receipts_options_t *terminal_receipts_options_init(
    terminal_receipts_options_t *self, uint8_t customer_mode, uint8_t merchant_mode,
    uint8_t bill_mode);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
terminal_receipts_options_t *(terminal_receipts_options_default)(terminal_receipts_options_t *self);
terminal_receipts_options_t *(terminal_receipts_options_copy)(
    terminal_receipts_options_t *self,
    const terminal_receipts_options_t *other);
terminal_receipts_options_t *(terminal_receipts_options_move)(
    terminal_receipts_options_t *self,
    terminal_receipts_options_t *other);
void (terminal_receipts_options_clear)(terminal_receipts_options_t *self);
void (terminal_receipts_options_swap)(terminal_receipts_options_t *a, terminal_receipts_options_t *b);
bool (terminal_receipts_options_is_valid)(const terminal_receipts_options_t *self);
bool (terminal_receipts_options_equals)(
    const terminal_receipts_options_t *a,
    const terminal_receipts_options_t *b);
bool (terminal_receipts_options_is_default)(const terminal_receipts_options_t *self);
uint8_t *(terminal_receipts_options_to_string)(
    const terminal_receipts_options_t *self,
    uint8_t *buffer,
    size_t capacity);

terminal_receipts_options_t (terminal_receipts_options_value)(
    uint8_t customer_mode_, uint8_t merchant_mode_, uint8_t bill_mode_);
terminal_receipts_options_t (terminal_receipts_options_make)(
    uint8_t customer_mode_, uint8_t merchant_mode_, uint8_t bill_mode_);

#if HPS_C_IS_C99
#define terminal_receipts_options_make(customer_mode_, merchant_mode_, bill_mode_) \
    HPS_LVALUE(terminal_receipts_options_t, \
    .customer_mode = (customer_mode_), .merchant_mode = (merchant_mode_), \
    .bill_mode = (bill_mode_))
#else
#define terminal_receipts_options_make terminal_receipts_options_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void terminal_receipts_options_set_customer_mode(terminal_receipts_options_t *const self, uint8_t value);
uint8_t terminal_receipts_options_get_customer_mode(const terminal_receipts_options_t *const self);
void terminal_receipts_options_set_merchant_mode(terminal_receipts_options_t *const self, uint8_t value);
uint8_t terminal_receipts_options_get_merchant_mode(const terminal_receipts_options_t *const self);
void terminal_receipts_options_set_bill_mode(terminal_receipts_options_t *const self, uint8_t value);
uint8_t terminal_receipts_options_get_bill_mode(const terminal_receipts_options_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_TERMINAL_RECEIPTS_OPTIONS_H */
