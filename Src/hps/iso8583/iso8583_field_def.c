#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/iso8583/iso8583_field_def.h"

iso8583_field_def_t *iso8583_field_def_init(
    iso8583_field_def_t *self, uint16_t number, uint16_t min_len, uint16_t max_len,
    iso8583_length_t length, iso8583_field_codec_t codec, bool allow_empty, bool required)
{
    if (!self) return NULL;
    self->number = number;
    self->min_len = min_len;
    self->max_len = max_len;
    self->length = length;
    self->codec = codec;
    self->allow_empty = allow_empty;
    self->required = required;
    return self;
}

iso8583_field_def_t (iso8583_field_def_value)(
    uint16_t number_, uint16_t min_len_, uint16_t max_len_, iso8583_length_t length_,
    iso8583_field_codec_t codec_, bool allow_empty_, bool required_)
{
    iso8583_field_def_t result;
    (void)iso8583_field_def_init(&result, number_, min_len_, max_len_, length_, codec_,
        allow_empty_, required_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef iso8583_field_def_make
iso8583_field_def_t (iso8583_field_def_make)(
    uint16_t number_, uint16_t min_len_, uint16_t max_len_, iso8583_length_t length_,
    iso8583_field_codec_t codec_, bool allow_empty_, bool required_)
{
    return iso8583_field_def_value(number_, min_len_, max_len_, length_, codec_, allow_empty_,
        required_);
}

void iso8583_field_def_set_number(iso8583_field_def_t *const self, uint16_t value)
{
    if (self) self->number = value;
}

uint16_t iso8583_field_def_get_number(const iso8583_field_def_t *const self)
{
    return self ? self->number : (uint16_t)0;
}

void iso8583_field_def_set_min_len(iso8583_field_def_t *const self, uint16_t value)
{
    if (self) self->min_len = value;
}

uint16_t iso8583_field_def_get_min_len(const iso8583_field_def_t *const self)
{
    return self ? self->min_len : (uint16_t)0;
}

void iso8583_field_def_set_max_len(iso8583_field_def_t *const self, uint16_t value)
{
    if (self) self->max_len = value;
}

uint16_t iso8583_field_def_get_max_len(const iso8583_field_def_t *const self)
{
    return self ? self->max_len : (uint16_t)0;
}

void iso8583_field_def_set_length(iso8583_field_def_t *const self, iso8583_length_t value)
{
    if (self) self->length = value;
}

iso8583_length_t iso8583_field_def_get_length(const iso8583_field_def_t *const self)
{
    static const iso8583_length_t empty = { 0 };
    return self ? self->length : empty;
}

void iso8583_field_def_set_codec(iso8583_field_def_t *const self, iso8583_field_codec_t value)
{
    if (self) self->codec = value;
}

iso8583_field_codec_t iso8583_field_def_get_codec(const iso8583_field_def_t *const self)
{
    static const iso8583_field_codec_t empty = { 0 };
    return self ? self->codec : empty;
}

void iso8583_field_def_set_allow_empty(iso8583_field_def_t *const self, bool value)
{
    if (self) self->allow_empty = value;
}

bool iso8583_field_def_get_allow_empty(const iso8583_field_def_t *const self)
{
    return self ? self->allow_empty : (bool)0;
}

void iso8583_field_def_set_required(iso8583_field_def_t *const self, bool value)
{
    if (self) self->required = value;
}

bool iso8583_field_def_get_required(const iso8583_field_def_t *const self)
{
    return self ? self->required : (bool)0;
}

iso8583_field_def_t *(iso8583_field_def_default)(iso8583_field_def_t *self)
{
    static const iso8583_field_def_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

iso8583_field_def_t *(iso8583_field_def_copy)(
    iso8583_field_def_t *self,
    const iso8583_field_def_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

iso8583_field_def_t *(iso8583_field_def_move)(iso8583_field_def_t *self, iso8583_field_def_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)iso8583_field_def_default(other);
    }
    return self;
}

void (iso8583_field_def_clear)(iso8583_field_def_t *self)
{
    (void)iso8583_field_def_default(self);
}

void (iso8583_field_def_swap)(iso8583_field_def_t *a, iso8583_field_def_t *b)
{
    iso8583_field_def_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (iso8583_field_def_equals)(const iso8583_field_def_t *a, const iso8583_field_def_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->number == b->number &&
           a->min_len == b->min_len &&
           a->max_len == b->max_len &&
           iso8583_length_equals(&a->length, &b->length) &&
           iso8583_field_codec_equals(&a->codec, &b->codec) &&
           a->allow_empty == b->allow_empty &&
           a->required == b->required;
}

bool (iso8583_field_def_is_default)(const iso8583_field_def_t *self)
{
    static const iso8583_field_def_t empty = { 0 };
    return iso8583_field_def_equals(self, &empty);
}

uint8_t *(iso8583_field_def_to_string)(const iso8583_field_def_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "iso8583_field_def");
    hps_object_text_unsigned(&out, "number=", (uint64_t)self->number);
    hps_object_text_unsigned(&out, ", min_len=", (uint64_t)self->min_len);
    hps_object_text_unsigned(&out, ", max_len=", (uint64_t)self->max_len);
    hps_object_text_unsigned(&out, ", length.has_prefix=", (uint64_t)self->length.has_prefix);
    hps_object_text_unsigned(&out, ", length.fixed_width=", (uint64_t)self->length.fixed_width);
    hps_object_text_unsigned(&out, ", length.type=", (uint64_t)self->length.type);
    hps_object_text_unsigned(&out, ", length.encoding=", (uint64_t)self->length.encoding);
    hps_object_text_unsigned(&out, ", codec.encoding=", (uint64_t)self->codec.encoding);
    hps_object_text_unsigned(&out, ", codec.content=", (uint64_t)self->codec.content);
    hps_object_text_unsigned(&out, ", codec.padding=", (uint64_t)self->codec.padding);
    hps_object_text_unsigned(&out, ", allow_empty=", (uint64_t)self->allow_empty);
    hps_object_text_unsigned(&out, ", required=", (uint64_t)self->required);
    return hps_object_text_finish(&out);
}
