#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/i18n/hps_i18n.h"

hps_i18n_language_t *hps_i18n_language_init(
    hps_i18n_language_t *self, const char *code, const char *native_name,
    hps_i18n_direction_t direction)
{
    if (!self) return NULL;
    self->code = code;
    self->native_name = native_name;
    self->direction = direction;
    return self;
}

hps_i18n_language_t (hps_i18n_language_value)(
    const char * code_, const char * native_name_, hps_i18n_direction_t direction_)
{
    hps_i18n_language_t result;
    (void)hps_i18n_language_init(&result, code_, native_name_, direction_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_i18n_language_make
hps_i18n_language_t (hps_i18n_language_make)(
    const char * code_, const char * native_name_, hps_i18n_direction_t direction_)
{
    return hps_i18n_language_value(code_, native_name_, direction_);
}

void hps_i18n_language_set_code(hps_i18n_language_t *const self, const char * value)
{
    if (self) self->code = value;
}

const char * hps_i18n_language_get_code(const hps_i18n_language_t *const self)
{
    return self ? self->code : (const char *)0;
}

void hps_i18n_language_set_native_name(hps_i18n_language_t *const self, const char * value)
{
    if (self) self->native_name = value;
}

const char * hps_i18n_language_get_native_name(const hps_i18n_language_t *const self)
{
    return self ? self->native_name : (const char *)0;
}

void hps_i18n_language_set_direction(hps_i18n_language_t *const self, hps_i18n_direction_t value)
{
    if (self) self->direction = value;
}

hps_i18n_direction_t hps_i18n_language_get_direction(const hps_i18n_language_t *const self)
{
    return self ? self->direction : (hps_i18n_direction_t)0;
}

hps_i18n_language_t *(hps_i18n_language_default)(hps_i18n_language_t *self)
{
    static const hps_i18n_language_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_i18n_language_t *(hps_i18n_language_copy)(
    hps_i18n_language_t *self,
    const hps_i18n_language_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_i18n_language_t *(hps_i18n_language_move)(hps_i18n_language_t *self, hps_i18n_language_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_i18n_language_default(other);
    }
    return self;
}

void (hps_i18n_language_clear)(hps_i18n_language_t *self)
{
    (void)hps_i18n_language_default(self);
}

void (hps_i18n_language_swap)(hps_i18n_language_t *a, hps_i18n_language_t *b)
{
    hps_i18n_language_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_i18n_language_is_valid)(const hps_i18n_language_t *self)
{
    return self != NULL && self->code && self->code[0] && self->native_name &&
            self->native_name[0] && (self->direction == HPS_I18N_DIRECTION_LTR ||
            self->direction == HPS_I18N_DIRECTION_RTL);
}

bool (hps_i18n_language_equals)(const hps_i18n_language_t *a, const hps_i18n_language_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return hps_object_text_equal(a->code, b->code) &&
           hps_object_text_equal(a->native_name, b->native_name) &&
           a->direction == b->direction;
}

bool (hps_i18n_language_is_default)(const hps_i18n_language_t *self)
{
    static const hps_i18n_language_t empty = { 0 };
    return hps_i18n_language_equals(self, &empty);
}

uint8_t *(hps_i18n_language_to_string)(const hps_i18n_language_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "i18n_language");
    hps_object_text_unsigned(&out, "direction=", (uint64_t)self->direction);
    return hps_object_text_finish(&out);
}
