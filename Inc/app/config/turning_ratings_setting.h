#ifndef APP_CONFIG_TURNING_RATINGS_SETTING_H
#define APP_CONFIG_TURNING_RATINGS_SETTING_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"


typedef struct {
	int status;
	int current_turn;
	int printing_turn_status;
} turning_ratings_setting;

#ifdef __cplusplus
extern "C" {
#endif

#define TURNING_RATINGS_SETTING_INIT(status_, current_turn_, printing_turn_status_) \
    { (status_), (current_turn_), (printing_turn_status_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
turning_ratings_setting *turning_ratings_setting_init(
    turning_ratings_setting *self, int status, int current_turn, int printing_turn_status);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
turning_ratings_setting *(turning_ratings_setting_default)(turning_ratings_setting *self);
turning_ratings_setting *(turning_ratings_setting_copy)(
    turning_ratings_setting *self,
    const turning_ratings_setting *other);
turning_ratings_setting *(turning_ratings_setting_move)(
    turning_ratings_setting *self,
    turning_ratings_setting *other);
void (turning_ratings_setting_clear)(turning_ratings_setting *self);
void (turning_ratings_setting_swap)(turning_ratings_setting *a, turning_ratings_setting *b);
bool (turning_ratings_setting_is_valid)(const turning_ratings_setting *self);
bool (turning_ratings_setting_equals)(const turning_ratings_setting *a, const turning_ratings_setting *b);
bool (turning_ratings_setting_is_default)(const turning_ratings_setting *self);
uint8_t *(turning_ratings_setting_to_string)(
    const turning_ratings_setting *self,
    uint8_t *buffer,
    size_t capacity);

turning_ratings_setting (turning_ratings_setting_value)(
    int status_, int current_turn_, int printing_turn_status_);
turning_ratings_setting (turning_ratings_setting_make)(
    int status_, int current_turn_, int printing_turn_status_);

#if HPS_C_IS_C99
#define turning_ratings_setting_make(status_, current_turn_, printing_turn_status_) \
    HPS_LVALUE(turning_ratings_setting, \
    .status = (status_), .current_turn = (current_turn_), \
    .printing_turn_status = (printing_turn_status_))
#else
#define turning_ratings_setting_make turning_ratings_setting_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void turning_ratings_setting_set_status(turning_ratings_setting *const self, int value);
int turning_ratings_setting_get_status(const turning_ratings_setting *const self);
void turning_ratings_setting_set_current_turn(turning_ratings_setting *const self, int value);
int turning_ratings_setting_get_current_turn(const turning_ratings_setting *const self);
void turning_ratings_setting_set_printing_turn_status(turning_ratings_setting *const self, int value);
int turning_ratings_setting_get_printing_turn_status(const turning_ratings_setting *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_TURNING_RATINGS_SETTING_H */
