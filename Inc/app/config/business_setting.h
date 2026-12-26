#ifndef APP_CONFIG_BUSINESS_SETTING_H
#define APP_CONFIG_BUSINESS_SETTING_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "app/config/turning_ratings_setting.h"

typedef struct {
	turning_ratings_setting turningRatingsSetting;
} business_setting;

#ifdef __cplusplus
extern "C" {
#endif

#define BUSINESS_SETTING_INIT(turning_ratings_setting_) \
    { turning_ratings_setting_ }

/* Initialize caller storage and return self, or NULL for a null destination. */
business_setting *business_setting_init(
    business_setting *self, turning_ratings_setting turning_ratings_setting);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
business_setting *(business_setting_default)(business_setting *self);
business_setting *(business_setting_copy)(business_setting *self, const business_setting *other);
business_setting *(business_setting_move)(business_setting *self, business_setting *other);
void (business_setting_clear)(business_setting *self);
void (business_setting_swap)(business_setting *a, business_setting *b);
bool (business_setting_is_valid)(const business_setting *self);
bool (business_setting_equals)(const business_setting *a, const business_setting *b);
bool (business_setting_is_default)(const business_setting *self);
uint8_t *(business_setting_to_string)(const business_setting *self, uint8_t *buffer, size_t capacity);

business_setting (business_setting_value)(turning_ratings_setting turning_ratings_setting_);
business_setting (business_setting_make)(turning_ratings_setting turning_ratings_setting_);

#if HPS_C_IS_C99
#define business_setting_make(turning_ratings_setting_) \
    HPS_LVALUE(business_setting, \
    .turningRatingsSetting = (turning_ratings_setting_))
#else
#define business_setting_make business_setting_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void business_setting_set_turning_ratings_setting(
    business_setting *const self, turning_ratings_setting value);
turning_ratings_setting business_setting_get_turning_ratings_setting(const business_setting *const self);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_BUSINESS_SETTING_H */
