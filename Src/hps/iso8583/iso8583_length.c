#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/iso8583/iso8583_length.h"

iso8583_length_t *iso8583_length_init(
    iso8583_length_t *self, bool has_prefix, bool fixed_width, iso8583_len_type_t type,
    iso8583_length_encoding_t encoding)
{
    if (!self) return NULL;
    self->has_prefix = has_prefix;
    self->fixed_width = fixed_width;
    self->type = type;
    self->encoding = encoding;
    return self;
}

iso8583_length_t (iso8583_length_value)(
    bool has_prefix_, bool fixed_width_, iso8583_len_type_t type_,
    iso8583_length_encoding_t encoding_)
{
    iso8583_length_t result;
    (void)iso8583_length_init(&result, has_prefix_, fixed_width_, type_, encoding_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef iso8583_length_make
iso8583_length_t (iso8583_length_make)(
    bool has_prefix_, bool fixed_width_, iso8583_len_type_t type_,
    iso8583_length_encoding_t encoding_)
{
    return iso8583_length_value(has_prefix_, fixed_width_, type_, encoding_);
}

void iso8583_length_set_has_prefix(iso8583_length_t *const self, bool value)
{
    if (self) self->has_prefix = value;
}

bool iso8583_length_get_has_prefix(const iso8583_length_t *const self)
{
    return self ? self->has_prefix : (bool)0;
}

void iso8583_length_set_fixed_width(iso8583_length_t *const self, bool value)
{
    if (self) self->fixed_width = value;
}

bool iso8583_length_get_fixed_width(const iso8583_length_t *const self)
{
    return self ? self->fixed_width : (bool)0;
}

void iso8583_length_set_type(iso8583_length_t *const self, iso8583_len_type_t value)
{
    if (self) self->type = value;
}

iso8583_len_type_t iso8583_length_get_type(const iso8583_length_t *const self)
{
    return self ? self->type : (iso8583_len_type_t)0;
}

void iso8583_length_set_encoding(iso8583_length_t *const self, iso8583_length_encoding_t value)
{
    if (self) self->encoding = value;
}

iso8583_length_encoding_t iso8583_length_get_encoding(const iso8583_length_t *const self)
{
    return self ? self->encoding : (iso8583_length_encoding_t)0;
}

iso8583_length_t *(iso8583_length_default)(iso8583_length_t *self)
{
    static const iso8583_length_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

iso8583_length_t *(iso8583_length_copy)(iso8583_length_t *self, const iso8583_length_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

iso8583_length_t *(iso8583_length_move)(iso8583_length_t *self, iso8583_length_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)iso8583_length_default(other);
    }
    return self;
}

void (iso8583_length_clear)(iso8583_length_t *self)
{
    (void)iso8583_length_default(self);
}

void (iso8583_length_swap)(iso8583_length_t *a, iso8583_length_t *b)
{
    iso8583_length_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (iso8583_length_is_valid)(const iso8583_length_t *self)
{
    if (!self) return false;
    if (!self->has_prefix) return self->fixed_width && self->type == ISO_LEN_FIXED;
    return self->type >= ISO_LEN_LVAR && self->type <= ISO_LEN_LLLVAR &&
           (unsigned long)self->encoding <= ISO_LENGTH_UINT16_BE;
}

bool (iso8583_length_equals)(const iso8583_length_t *a, const iso8583_length_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->has_prefix == b->has_prefix &&
           a->fixed_width == b->fixed_width &&
           a->type == b->type &&
           a->encoding == b->encoding;
}

bool (iso8583_length_is_default)(const iso8583_length_t *self)
{
    static const iso8583_length_t empty = { 0 };
    return iso8583_length_equals(self, &empty);
}

uint8_t *(iso8583_length_to_string)(const iso8583_length_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "iso8583_length");
    hps_object_text_unsigned(&out, "has_prefix=", (uint64_t)self->has_prefix);
    hps_object_text_unsigned(&out, ", fixed_width=", (uint64_t)self->fixed_width);
    hps_object_text_unsigned(&out, ", type=", (uint64_t)self->type);
    hps_object_text_unsigned(&out, ", encoding=", (uint64_t)self->encoding);
    return hps_object_text_finish(&out);
}
