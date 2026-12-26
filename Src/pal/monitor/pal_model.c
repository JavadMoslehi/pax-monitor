#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "pal/device/pal_model.h"

pal_model_features_t *pal_model_features_init(pal_model_features_t *self, int model)
{
    if (!self) return NULL;
    *self = pal_model_features_make(model);
    return self;
}

pal_model_features_t (pal_model_features_value)(int model)
{
    pal_model_features_t features = { false, false, false, false };
    switch (model) {
    case DEVICE_MODEL_D210_COLOR:
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S90_COLOR:
    case DEVICE_MODEL_S80_COLOR:
    case DEVICE_MODEL_S58_COLOR:
    case DEVICE_MODEL_S80_COLOR_GPRS:
        features.color = true;
        break;
    default:
        break;
    }
    features.fixed_link = model == DEVICE_MODEL_D210_COLOR ||
        model == DEVICE_MODEL_S910_MONO || model == DEVICE_MODEL_S910_COLOR;
    features.reconnect_before_followup = model == DEVICE_MODEL_S910_COLOR;
    features.reconnect_on_low_power = model == DEVICE_MODEL_D210_COLOR ||
        model == DEVICE_MODEL_S910_MONO || model == DEVICE_MODEL_S90_COLOR ||
        model == DEVICE_MODEL_S90_MONO || model == DEVICE_MODEL_S58_COLOR ||
        model == DEVICE_MODEL_S58_MONO;
    return features;
}

/* Keep the existing link symbol and addressable function. */
#undef pal_model_features_make
pal_model_features_t (pal_model_features_make)(int model)
{
    return pal_model_features_value(model);
}

pal_model_features_t *pal_model_features_init_from_flags(
    pal_model_features_t *self, bool color, bool fixed_link, bool reconnect_before_followup,
    bool reconnect_on_low_power)
{
    if (!self) return NULL;
    self->color = color;
    self->fixed_link = fixed_link;
    self->reconnect_before_followup = reconnect_before_followup;
    self->reconnect_on_low_power = reconnect_on_low_power;
    return self;
}

pal_model_features_t (pal_model_features_value_from_flags)(
    bool color_, bool fixed_link_, bool reconnect_before_followup_,
    bool reconnect_on_low_power_)
{
    pal_model_features_t result;
    (void)pal_model_features_init_from_flags(&result, color_, fixed_link_,
        reconnect_before_followup_, reconnect_on_low_power_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef pal_model_features_make_from_flags
pal_model_features_t (pal_model_features_make_from_flags)(
    bool color_, bool fixed_link_, bool reconnect_before_followup_,
    bool reconnect_on_low_power_)
{
    return pal_model_features_value_from_flags(color_, fixed_link_, reconnect_before_followup_,
        reconnect_on_low_power_);
}

void pal_model_features_set_color(pal_model_features_t *const self, bool value)
{
    if (self) self->color = value;
}

bool pal_model_features_get_color(const pal_model_features_t *const self)
{
    return self ? self->color : (bool)0;
}

void pal_model_features_set_fixed_link(pal_model_features_t *const self, bool value)
{
    if (self) self->fixed_link = value;
}

bool pal_model_features_get_fixed_link(const pal_model_features_t *const self)
{
    return self ? self->fixed_link : (bool)0;
}

void pal_model_features_set_reconnect_before_followup(pal_model_features_t *const self, bool value)
{
    if (self) self->reconnect_before_followup = value;
}

bool pal_model_features_get_reconnect_before_followup(const pal_model_features_t *const self)
{
    return self ? self->reconnect_before_followup : (bool)0;
}

void pal_model_features_set_reconnect_on_low_power(pal_model_features_t *const self, bool value)
{
    if (self) self->reconnect_on_low_power = value;
}

bool pal_model_features_get_reconnect_on_low_power(const pal_model_features_t *const self)
{
    return self ? self->reconnect_on_low_power : (bool)0;
}

pal_model_features_t *(pal_model_features_default)(pal_model_features_t *self)
{
    static const pal_model_features_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

pal_model_features_t *(pal_model_features_copy)(
    pal_model_features_t *self,
    const pal_model_features_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

pal_model_features_t *(pal_model_features_move)(pal_model_features_t *self, pal_model_features_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)pal_model_features_default(other);
    }
    return self;
}

void (pal_model_features_clear)(pal_model_features_t *self)
{
    (void)pal_model_features_default(self);
}

void (pal_model_features_swap)(pal_model_features_t *a, pal_model_features_t *b)
{
    pal_model_features_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (pal_model_features_is_valid)(const pal_model_features_t *self)
{
    return self != NULL;
}

bool (pal_model_features_equals)(const pal_model_features_t *a, const pal_model_features_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->color == b->color &&
           a->fixed_link == b->fixed_link &&
           a->reconnect_before_followup == b->reconnect_before_followup &&
           a->reconnect_on_low_power == b->reconnect_on_low_power;
}

bool (pal_model_features_is_default)(const pal_model_features_t *self)
{
    static const pal_model_features_t empty = { 0 };
    return pal_model_features_equals(self, &empty);
}

uint8_t *(pal_model_features_to_string)(
    const pal_model_features_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "pal_model_features");
    hps_object_text_unsigned(&out, "color=", (uint64_t)self->color);
    hps_object_text_unsigned(&out, ", fixed_link=", (uint64_t)self->fixed_link);
    hps_object_text_unsigned(&out, ", reconnect_before_followup=", (uint64_t)self->reconnect_before_followup);
    hps_object_text_unsigned(&out, ", reconnect_on_low_power=", (uint64_t)self->reconnect_on_low_power);
    return hps_object_text_finish(&out);
}
