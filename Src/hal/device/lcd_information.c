#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hal/device/lcd_information.h"

lcd_information *lcd_information_init(
    lcd_information *self, unsigned int width, unsigned int height)
{
    if (!self) return NULL;
    self->width = width;
    self->height = height;
    return self;
}

lcd_information (lcd_information_value)(unsigned int width_, unsigned int height_)
{
    lcd_information result;
    (void)lcd_information_init(&result, width_, height_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef lcd_information_make
lcd_information (lcd_information_make)(unsigned int width_, unsigned int height_)
{
    return lcd_information_value(width_, height_);
}

void lcd_information_set_width(lcd_information *const self, unsigned int value)
{
    if (self) self->width = value;
}

unsigned int lcd_information_get_width(const lcd_information *const self)
{
    return self ? self->width : (unsigned int)0;
}

void lcd_information_set_height(lcd_information *const self, unsigned int value)
{
    if (self) self->height = value;
}

unsigned int lcd_information_get_height(const lcd_information *const self)
{
    return self ? self->height : (unsigned int)0;
}

lcd_information *(lcd_information_default)(lcd_information *self)
{
    static const lcd_information empty = { 0 };
    if (self) *self = empty;
    return self;
}

lcd_information *(lcd_information_copy)(lcd_information *self, const lcd_information *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

lcd_information *(lcd_information_move)(lcd_information *self, lcd_information *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)lcd_information_default(other);
    }
    return self;
}

void (lcd_information_clear)(lcd_information *self)
{
    (void)lcd_information_default(self);
}

void (lcd_information_swap)(lcd_information *a, lcd_information *b)
{
    lcd_information temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (lcd_information_is_valid)(const lcd_information *self)
{
    return self != NULL;
}

bool (lcd_information_equals)(const lcd_information *a, const lcd_information *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->width == b->width &&
           a->height == b->height;
}

bool (lcd_information_is_default)(const lcd_information *self)
{
    static const lcd_information empty = { 0 };
    return lcd_information_equals(self, &empty);
}

uint8_t *(lcd_information_to_string)(const lcd_information *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "lcd_information");
    hps_object_text_unsigned(&out, "width=", (uint64_t)self->width);
    hps_object_text_unsigned(&out, ", height=", (uint64_t)self->height);
    return hps_object_text_finish(&out);
}
