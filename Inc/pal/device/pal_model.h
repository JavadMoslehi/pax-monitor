#ifndef PAL_MODEL_H
#define PAL_MODEL_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"
#include "hps/base/hps_bool_type.h"

/* Stable IDs retained for the existing settings and reporting code. */
#define DEVICE_MODEL_D210_COLOR     1
#define DEVICE_MODEL_S910_COLOR     2
#define DEVICE_MODEL_S910_MONO      3
#define DEVICE_MODEL_S80_COLOR      4
#define DEVICE_MODEL_S80_MONO       5
#define DEVICE_MODEL_S90_MONO       6
#define DEVICE_MODEL_S90_COLOR      7
#define DEVICE_MODEL_S58_MONO       8
#define DEVICE_MODEL_S58_COLOR      9
#define DEVICE_MODEL_UNKNOWN        10
#define DEVICE_MODEL_S80_COLOR_GPRS 11
#define DEVICE_MODEL_S80_MONO_GPRS  12

typedef struct pal_model_features_s {
    bool color;
    bool fixed_link;
    bool reconnect_before_followup;
    bool reconnect_on_low_power;
} pal_model_features_t;

#ifdef __cplusplus
extern "C" {
#endif


pal_model_features_t *pal_model_features_init(pal_model_features_t *self, int model);
pal_model_features_t (pal_model_features_value)(int model);
pal_model_features_t (pal_model_features_make)(int model);
#define pal_model_features_make pal_model_features_value

#define PAL_MODEL_FEATURES_INIT(color_, fixed_link_, reconnect_before_followup_, \
    reconnect_on_low_power_) \
    { (color_), (fixed_link_), (reconnect_before_followup_), (reconnect_on_low_power_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
pal_model_features_t *pal_model_features_init_from_flags(
    pal_model_features_t *self, bool color, bool fixed_link, bool reconnect_before_followup,
    bool reconnect_on_low_power);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
pal_model_features_t *(pal_model_features_default)(pal_model_features_t *self);
pal_model_features_t *(pal_model_features_copy)(
    pal_model_features_t *self,
    const pal_model_features_t *other);
pal_model_features_t *(pal_model_features_move)(pal_model_features_t *self, pal_model_features_t *other);
void (pal_model_features_clear)(pal_model_features_t *self);
void (pal_model_features_swap)(pal_model_features_t *a, pal_model_features_t *b);
bool (pal_model_features_is_valid)(const pal_model_features_t *self);
bool (pal_model_features_equals)(const pal_model_features_t *a, const pal_model_features_t *b);
bool (pal_model_features_is_default)(const pal_model_features_t *self);
uint8_t *(pal_model_features_to_string)(
    const pal_model_features_t *self,
    uint8_t *buffer,
    size_t capacity);

pal_model_features_t (pal_model_features_value_from_flags)(
    bool color_, bool fixed_link_, bool reconnect_before_followup_,
    bool reconnect_on_low_power_);
pal_model_features_t (pal_model_features_make_from_flags)(
    bool color_, bool fixed_link_, bool reconnect_before_followup_,
    bool reconnect_on_low_power_);

#if HPS_C_IS_C99
#define pal_model_features_make_from_flags(color_, fixed_link_, reconnect_before_followup_, \
    reconnect_on_low_power_) \
    HPS_LVALUE(pal_model_features_t, \
    .color = (color_), .fixed_link = (fixed_link_), \
    .reconnect_before_followup = (reconnect_before_followup_), \
    .reconnect_on_low_power = (reconnect_on_low_power_))
#else
#define pal_model_features_make_from_flags pal_model_features_value_from_flags
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void pal_model_features_set_color(pal_model_features_t *const self, bool value);
bool pal_model_features_get_color(const pal_model_features_t *const self);
void pal_model_features_set_fixed_link(pal_model_features_t *const self, bool value);
bool pal_model_features_get_fixed_link(const pal_model_features_t *const self);
void pal_model_features_set_reconnect_before_followup(pal_model_features_t *const self, bool value);
bool pal_model_features_get_reconnect_before_followup(const pal_model_features_t *const self);
void pal_model_features_set_reconnect_on_low_power(pal_model_features_t *const self, bool value);
bool pal_model_features_get_reconnect_on_low_power(const pal_model_features_t *const self);

#ifdef __cplusplus
}
#endif

#endif
