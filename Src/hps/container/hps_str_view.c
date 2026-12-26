#include "hps/base/hps_object_text.h"
#include "hps/container/hps_str_view.h"

hps_str_view *hps_str_view_init(hps_str_view *self, const char *data, size_t length)
{
    if (!self) return NULL;
    self->data = data ? data : "";
    self->length = data ? length : 0u;
    return self;
}

hps_str_view (hps_str_view_value)(const char *data, size_t length)
{
    hps_str_view result;
    (void)hps_str_view_init(&result, data, length);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_str_view_make
hps_str_view (hps_str_view_make)(const char *data, size_t length)
{
    return hps_str_view_value(data, length);
}

void hps_str_view_set(hps_str_view *const self, const char *data, size_t length)
{
    (void)hps_str_view_init(self, data, length);
}

const char *hps_str_view_get_data(const hps_str_view *const self)
{
    return self ? self->data : NULL;
}

size_t hps_str_view_get_length(const hps_str_view *const self)
{
    return self ? self->length : 0u;
}

hps_str_view *(hps_str_view_default)(hps_str_view *self)
{
    return hps_str_view_init(self, NULL, 0u);
}

hps_str_view *(hps_str_view_copy)(hps_str_view *self, const hps_str_view *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_str_view *(hps_str_view_move)(hps_str_view *self, hps_str_view *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_str_view_default(other);
    }
    return self;
}

void (hps_str_view_clear)(hps_str_view *self)
{
    (void)hps_str_view_default(self);
}

void (hps_str_view_swap)(hps_str_view *a, hps_str_view *b)
{
    hps_str_view temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_str_view_is_valid)(const hps_str_view *self)
{
    return self != NULL && (self->length == 0u || self->data != NULL);
}

bool (hps_str_view_equals)(const hps_str_view *a, const hps_str_view *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->length == b->length &&
           hps_object_bytes_equal(a->data, b->data, a->length);
}

bool (hps_str_view_is_default)(const hps_str_view *self)
{
    return self && self->length == 0u;
}

uint8_t *(hps_str_view_to_string)(const hps_str_view *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "str_view");
    hps_object_text_unsigned(&out, "length=", (uint64_t)self->length);
    return hps_object_text_finish(&out);
}
