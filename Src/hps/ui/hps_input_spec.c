#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/ui/hps_input_spec.h"

hps_input_spec_t *hps_input_spec_init(
    hps_input_spec_t *self, hps_input_mode_t mode, size_t min_len, size_t max_len,
    int32_t line, uint32_t timeout_ms, bool allow_leading_zero, bool group_thousands,
    bool auto_dot_3, bool uppercase, char mask_char, hps_char_policy_fn char_policy)
{
    if (!self) return NULL;
    self->mode = mode;
    self->min_len = min_len;
    self->max_len = max_len;
    self->line = line;
    self->timeout_ms = timeout_ms;
    self->allow_leading_zero = allow_leading_zero;
    self->group_thousands = group_thousands;
    self->auto_dot_3 = auto_dot_3;
    self->uppercase = uppercase;
    self->mask_char = mask_char;
    self->char_policy = char_policy;
    return self;
}

hps_input_spec_t (hps_input_spec_value)(
    hps_input_mode_t mode_, size_t min_len_, size_t max_len_, int32_t line_,
    uint32_t timeout_ms_, bool allow_leading_zero_, bool group_thousands_, bool auto_dot_3_,
    bool uppercase_, char mask_char_, hps_char_policy_fn char_policy_)
{
    hps_input_spec_t result;
    (void)hps_input_spec_init(&result, mode_, min_len_, max_len_, line_, timeout_ms_,
        allow_leading_zero_, group_thousands_, auto_dot_3_, uppercase_, mask_char_, char_policy_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_input_spec_make
hps_input_spec_t (hps_input_spec_make)(
    hps_input_mode_t mode_, size_t min_len_, size_t max_len_, int32_t line_,
    uint32_t timeout_ms_, bool allow_leading_zero_, bool group_thousands_, bool auto_dot_3_,
    bool uppercase_, char mask_char_, hps_char_policy_fn char_policy_)
{
    return hps_input_spec_value(mode_, min_len_, max_len_, line_, timeout_ms_, allow_leading_zero_,
        group_thousands_, auto_dot_3_, uppercase_, mask_char_, char_policy_);
}

void hps_input_spec_set_mode(hps_input_spec_t *const self, hps_input_mode_t value)
{
    if (self) self->mode = value;
}

hps_input_mode_t hps_input_spec_get_mode(const hps_input_spec_t *const self)
{
    return self ? self->mode : (hps_input_mode_t)0;
}

void hps_input_spec_set_min_len(hps_input_spec_t *const self, size_t value)
{
    if (self) self->min_len = value;
}

size_t hps_input_spec_get_min_len(const hps_input_spec_t *const self)
{
    return self ? self->min_len : (size_t)0;
}

void hps_input_spec_set_max_len(hps_input_spec_t *const self, size_t value)
{
    if (self) self->max_len = value;
}

size_t hps_input_spec_get_max_len(const hps_input_spec_t *const self)
{
    return self ? self->max_len : (size_t)0;
}

void hps_input_spec_set_line(hps_input_spec_t *const self, int32_t value)
{
    if (self) self->line = value;
}

int32_t hps_input_spec_get_line(const hps_input_spec_t *const self)
{
    return self ? self->line : (int32_t)0;
}

void hps_input_spec_set_timeout_ms(hps_input_spec_t *const self, uint32_t value)
{
    if (self) self->timeout_ms = value;
}

uint32_t hps_input_spec_get_timeout_ms(const hps_input_spec_t *const self)
{
    return self ? self->timeout_ms : (uint32_t)0;
}

void hps_input_spec_set_allow_leading_zero(hps_input_spec_t *const self, bool value)
{
    if (self) self->allow_leading_zero = value;
}

bool hps_input_spec_get_allow_leading_zero(const hps_input_spec_t *const self)
{
    return self ? self->allow_leading_zero : (bool)0;
}

void hps_input_spec_set_group_thousands(hps_input_spec_t *const self, bool value)
{
    if (self) self->group_thousands = value;
}

bool hps_input_spec_get_group_thousands(const hps_input_spec_t *const self)
{
    return self ? self->group_thousands : (bool)0;
}

void hps_input_spec_set_auto_dot_3(hps_input_spec_t *const self, bool value)
{
    if (self) self->auto_dot_3 = value;
}

bool hps_input_spec_get_auto_dot_3(const hps_input_spec_t *const self)
{
    return self ? self->auto_dot_3 : (bool)0;
}

void hps_input_spec_set_uppercase(hps_input_spec_t *const self, bool value)
{
    if (self) self->uppercase = value;
}

bool hps_input_spec_get_uppercase(const hps_input_spec_t *const self)
{
    return self ? self->uppercase : (bool)0;
}

void hps_input_spec_set_mask_char(hps_input_spec_t *const self, char value)
{
    if (self) self->mask_char = value;
}

char hps_input_spec_get_mask_char(const hps_input_spec_t *const self)
{
    return self ? self->mask_char : (char)0;
}

void hps_input_spec_set_char_policy(hps_input_spec_t *const self, hps_char_policy_fn value)
{
    if (self) self->char_policy = value;
}

hps_char_policy_fn hps_input_spec_get_char_policy(const hps_input_spec_t *const self)
{
    return self ? self->char_policy : (hps_char_policy_fn)0;
}

hps_input_spec_t *(hps_input_spec_default)(hps_input_spec_t *self)
{
    static const hps_input_spec_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_input_spec_t *(hps_input_spec_copy)(hps_input_spec_t *self, const hps_input_spec_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_input_spec_t *(hps_input_spec_move)(hps_input_spec_t *self, hps_input_spec_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_input_spec_default(other);
    }
    return self;
}

void (hps_input_spec_clear)(hps_input_spec_t *self)
{
    (void)hps_input_spec_default(self);
}

void (hps_input_spec_swap)(hps_input_spec_t *a, hps_input_spec_t *b)
{
    hps_input_spec_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_input_spec_is_valid)(const hps_input_spec_t *self)
{
    return self != NULL && self->min_len <= self->max_len &&
            (unsigned int)self->mode <= (unsigned int)HPS_INPUT_CUSTOM_POLICY &&
            (self->mode != HPS_INPUT_CUSTOM_POLICY || self->char_policy != NULL);
}

bool (hps_input_spec_equals)(const hps_input_spec_t *a, const hps_input_spec_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->mode == b->mode &&
           a->min_len == b->min_len &&
           a->max_len == b->max_len &&
           a->line == b->line &&
           a->timeout_ms == b->timeout_ms &&
           a->allow_leading_zero == b->allow_leading_zero &&
           a->group_thousands == b->group_thousands &&
           a->auto_dot_3 == b->auto_dot_3 &&
           a->uppercase == b->uppercase &&
           a->mask_char == b->mask_char &&
           a->char_policy == b->char_policy;
}

bool (hps_input_spec_is_default)(const hps_input_spec_t *self)
{
    static const hps_input_spec_t empty = { 0 };
    return hps_input_spec_equals(self, &empty);
}

uint8_t *(hps_input_spec_to_string)(const hps_input_spec_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "input_spec");
    hps_object_text_unsigned(&out, "mode=", (uint64_t)self->mode);
    hps_object_text_unsigned(&out, ", min_len=", (uint64_t)self->min_len);
    hps_object_text_unsigned(&out, ", max_len=", (uint64_t)self->max_len);
    hps_object_text_signed(&out, ", line=", (int64_t)self->line);
    hps_object_text_unsigned(&out, ", timeout_ms=", (uint64_t)self->timeout_ms);
    hps_object_text_unsigned(&out, ", allow_leading_zero=", (uint64_t)self->allow_leading_zero);
    hps_object_text_unsigned(&out, ", group_thousands=", (uint64_t)self->group_thousands);
    hps_object_text_unsigned(&out, ", auto_dot_3=", (uint64_t)self->auto_dot_3);
    hps_object_text_unsigned(&out, ", uppercase=", (uint64_t)self->uppercase);
    hps_object_text_signed(&out, ", mask_char=", (int64_t)self->mask_char);
    return hps_object_text_finish(&out);
}
