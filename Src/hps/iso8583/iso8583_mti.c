#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/iso8583/iso8583_mti.h"

iso8583_mti_t *iso8583_mti_init(
    iso8583_mti_t *self, uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4,
    iso8583_format_t format)
{
    if (!self) return NULL;
    self->digits[0] = d1;
    self->digits[1] = d2;
    self->digits[2] = d3;
    self->digits[3] = d4;
    self->format = format;
    return self;
}

iso8583_mti_t (iso8583_mti_value)(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4,
                                 iso8583_format_t format)
{
    iso8583_mti_t result;
    (void)iso8583_mti_init(&result, d1, d2, d3, d4, format);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef iso8583_mti_make
iso8583_mti_t (iso8583_mti_make)(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4,
                                 iso8583_format_t format)
{
    return iso8583_mti_value(d1, d2, d3, d4, format);
}

bool iso8583_mti_set_digit(iso8583_mti_t *self, size_t index, uint8_t digit)
{
    if (!self || index >= 4u || digit < '0' || digit > '9') return false;
    self->digits[index] = digit;
    return true;
}

uint8_t iso8583_mti_get_digit(const iso8583_mti_t *self, size_t index)
{
    return self && index < 4u ? self->digits[index] : 0u;
}

void iso8583_mti_set_format(iso8583_mti_t *self, iso8583_format_t format)
{
    if (self) self->format = format;
}

iso8583_format_t iso8583_mti_get_format(const iso8583_mti_t *self)
{
    return self ? self->format : ISO_FMT_ASCII;
}

iso8583_mti_t *(iso8583_mti_default)(iso8583_mti_t *self)
{
    static const iso8583_mti_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

iso8583_mti_t *(iso8583_mti_copy)(iso8583_mti_t *self, const iso8583_mti_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

iso8583_mti_t *(iso8583_mti_move)(iso8583_mti_t *self, iso8583_mti_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)iso8583_mti_default(other);
    }
    return self;
}

void (iso8583_mti_clear)(iso8583_mti_t *self)
{
    (void)iso8583_mti_default(self);
}

void (iso8583_mti_swap)(iso8583_mti_t *a, iso8583_mti_t *b)
{
    iso8583_mti_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (iso8583_mti_is_valid)(const iso8583_mti_t *self)
{
    return self != NULL && self->digits[0] >= '0' && self->digits[0] <= '9' &&
            self->digits[1] >= '0' && self->digits[1] <= '9' &&
            self->digits[2] >= '0' && self->digits[2] <= '9' &&
            self->digits[3] >= '0' && self->digits[3] <= '9' &&
            (unsigned int)self->format <= (unsigned int)ISO_FMT_BCD_TRACK2;
}

bool (iso8583_mti_equals)(const iso8583_mti_t *a, const iso8583_mti_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->digits[0] == b->digits[0] &&
           a->digits[1] == b->digits[1] &&
           a->digits[2] == b->digits[2] &&
           a->digits[3] == b->digits[3] &&
           a->format == b->format;
}

bool (iso8583_mti_is_default)(const iso8583_mti_t *self)
{
    static const iso8583_mti_t empty = { 0 };
    return iso8583_mti_equals(self, &empty);
}

uint8_t *(iso8583_mti_to_string)(const iso8583_mti_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "iso8583_mti");
    hps_object_text_unsigned(&out, "digits[0]=", (uint64_t)self->digits[0]);
    hps_object_text_unsigned(&out, ", digits[1]=", (uint64_t)self->digits[1]);
    hps_object_text_unsigned(&out, ", digits[2]=", (uint64_t)self->digits[2]);
    hps_object_text_unsigned(&out, ", digits[3]=", (uint64_t)self->digits[3]);
    hps_object_text_unsigned(&out, ", format=", (uint64_t)self->format);
    return hps_object_text_finish(&out);
}
