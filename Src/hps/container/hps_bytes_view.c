#include "hps/base/hps_object_text.h"
#include "hps/container/hps_bytes_view.h"

hps_bytes_view *hps_bytes_view_init(hps_bytes_view *self, const uint8_t *data, size_t length)
{
    if (!self) return NULL;
    self->data = data;
    self->length = data ? length : 0u;
    return self;
}

hps_bytes_view (hps_bytes_view_value)(const uint8_t *data, size_t length)
{
    hps_bytes_view result;
    (void)hps_bytes_view_init(&result, data, length);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_bytes_view_make
hps_bytes_view (hps_bytes_view_make)(const uint8_t *data, size_t length)
{
    return hps_bytes_view_value(data, length);
}

void hps_bytes_view_set(hps_bytes_view *const self, const uint8_t *data, size_t length)
{
    (void)hps_bytes_view_init(self, data, length);
}

const uint8_t *hps_bytes_view_get_data(const hps_bytes_view *const self)
{
    return self ? self->data : NULL;
}

size_t hps_bytes_view_get_length(const hps_bytes_view *const self)
{
    return self ? self->length : 0u;
}

hps_bytes_view *(hps_bytes_view_default)(hps_bytes_view *self)
{
    static const hps_bytes_view empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_bytes_view *(hps_bytes_view_copy)(hps_bytes_view *self, const hps_bytes_view *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_bytes_view *(hps_bytes_view_move)(hps_bytes_view *self, hps_bytes_view *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_bytes_view_default(other);
    }
    return self;
}

void (hps_bytes_view_clear)(hps_bytes_view *self)
{
    (void)hps_bytes_view_default(self);
}

void (hps_bytes_view_swap)(hps_bytes_view *a, hps_bytes_view *b)
{
    hps_bytes_view temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_bytes_view_is_valid)(const hps_bytes_view *self)
{
    return self != NULL && (self->length == 0u || self->data != NULL);
}

bool (hps_bytes_view_equals)(const hps_bytes_view *a, const hps_bytes_view *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->length == b->length &&
           hps_object_bytes_equal(a->data, b->data, a->length);
}

bool (hps_bytes_view_is_default)(const hps_bytes_view *self)
{
    return self && self->length == 0u;
}

uint8_t *(hps_bytes_view_to_string)(const hps_bytes_view *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "bytes_view");
    hps_object_text_unsigned(&out, "length=", (uint64_t)self->length);
    return hps_object_text_finish(&out);
}
