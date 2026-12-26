#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/config/business_setting.h"

business_setting *business_setting_init(
    business_setting *self, turning_ratings_setting turning_ratings_setting)
{
    if (!self) return NULL;
    self->turningRatingsSetting = turning_ratings_setting;
    return self;
}

business_setting (business_setting_value)(turning_ratings_setting turning_ratings_setting_)
{
    business_setting result;
    (void)business_setting_init(&result, turning_ratings_setting_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef business_setting_make
business_setting (business_setting_make)(turning_ratings_setting turning_ratings_setting_)
{
    return business_setting_value(turning_ratings_setting_);
}

void business_setting_set_turning_ratings_setting(
    business_setting *const self, turning_ratings_setting value)
{
    if (self) self->turningRatingsSetting = value;
}

turning_ratings_setting business_setting_get_turning_ratings_setting(const business_setting *const self)
{
    static const turning_ratings_setting empty = { 0 };
    return self ? self->turningRatingsSetting : empty;
}

business_setting *(business_setting_default)(business_setting *self)
{
    static const business_setting empty = { 0 };
    if (self) *self = empty;
    return self;
}

business_setting *(business_setting_copy)(business_setting *self, const business_setting *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

business_setting *(business_setting_move)(business_setting *self, business_setting *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)business_setting_default(other);
    }
    return self;
}

void (business_setting_clear)(business_setting *self)
{
    (void)business_setting_default(self);
}

void (business_setting_swap)(business_setting *a, business_setting *b)
{
    business_setting temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (business_setting_is_valid)(const business_setting *self)
{
    return self != NULL;
}

bool (business_setting_equals)(const business_setting *a, const business_setting *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return turning_ratings_setting_equals(&a->turningRatingsSetting, &b->turningRatingsSetting);
}

bool (business_setting_is_default)(const business_setting *self)
{
    static const business_setting empty = { 0 };
    return business_setting_equals(self, &empty);
}

uint8_t *(business_setting_to_string)(const business_setting *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "business_setting");
    hps_object_text_signed(&out, "turningRatingsSetting.status=", (int64_t)self->turningRatingsSetting.status);
    hps_object_text_signed(&out, ", turningRatingsSetting.current_turn=", (int64_t)self->turningRatingsSetting.current_turn);
    hps_object_text_signed(&out, ", turningRatingsSetting.printing_turn_status=", (int64_t)self->turningRatingsSetting.printing_turn_status);
    return hps_object_text_finish(&out);
}
