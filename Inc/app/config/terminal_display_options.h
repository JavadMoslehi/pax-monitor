#ifndef APP_CONFIG_TERMINAL_DISPLAY_OPTIONS_H
#define APP_CONFIG_TERMINAL_DISPLAY_OPTIONS_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/base/hps_stdint.h"

typedef struct terminal_display_options_s {
        uint8_t compact_mode;
        uint8_t language;
} terminal_display_options_t;

#ifdef __cplusplus
extern "C" {
#endif

#define TERMINAL_DISPLAY_OPTIONS_INIT(compact_mode_, language_) \
    { (compact_mode_), (language_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
terminal_display_options_t *terminal_display_options_init(
    terminal_display_options_t *self, uint8_t compact_mode, uint8_t language);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
terminal_display_options_t *(terminal_display_options_default)(terminal_display_options_t *self);
terminal_display_options_t *(terminal_display_options_copy)(
    terminal_display_options_t *self,
    const terminal_display_options_t *other);
terminal_display_options_t *(terminal_display_options_move)(
    terminal_display_options_t *self,
    terminal_display_options_t *other);
void (terminal_display_options_clear)(terminal_display_options_t *self);
void (terminal_display_options_swap)(terminal_display_options_t *a, terminal_display_options_t *b);
bool (terminal_display_options_is_valid)(const terminal_display_options_t *self);
bool (terminal_display_options_equals)(
    const terminal_display_options_t *a,
    const terminal_display_options_t *b);
bool (terminal_display_options_is_default)(const terminal_display_options_t *self);
uint8_t *(terminal_display_options_to_string)(
    const terminal_display_options_t *self,
    uint8_t *buffer,
    size_t capacity);

terminal_display_options_t (terminal_display_options_value)(uint8_t compact_mode_, uint8_t language_);
terminal_display_options_t (terminal_display_options_make)(uint8_t compact_mode_, uint8_t language_);

#if HPS_C_IS_C99
#define terminal_display_options_make(compact_mode_, language_) \
    HPS_LVALUE(terminal_display_options_t, \
    .compact_mode = (compact_mode_), .language = (language_))
#else
#define terminal_display_options_make terminal_display_options_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void terminal_display_options_set_compact_mode(terminal_display_options_t *const self, uint8_t value);
uint8_t terminal_display_options_get_compact_mode(const terminal_display_options_t *const self);
void terminal_display_options_set_language(terminal_display_options_t *const self, uint8_t value);
uint8_t terminal_display_options_get_language(const terminal_display_options_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_TERMINAL_DISPLAY_OPTIONS_H */
