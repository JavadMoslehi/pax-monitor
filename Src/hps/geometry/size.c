#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/geometry/size.h"

hps_size_t *(hps_size_init)(hps_size_t *self, size_t width, size_t height)
{
    if (!self) return NULL;
    self->width = width;
    self->height = height;
    return self;
}

hps_size_t (hps_size_value)(size_t width_, size_t height_)
{
    hps_size_t result;
    (void)hps_size_init(&result, width_, height_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_size_make
hps_size_t (hps_size_make)(size_t width_, size_t height_)
{
    return hps_size_value(width_, height_);
}

void (hps_size_set_width)(hps_size_t *const self, size_t value)
{
    if (self) self->width = value;
}

size_t (hps_size_get_width)(const hps_size_t *const self)
{
    return self ? self->width : (size_t)0;
}

void (hps_size_set_height)(hps_size_t *const self, size_t value)
{
    if (self) self->height = value;
}

size_t (hps_size_get_height)(const hps_size_t *const self)
{
    return self ? self->height : (size_t)0;
}

hps_size_t *(hps_size_default)(hps_size_t *self)
{
    return hps_size_init(self, 0u, 0u);
}

hps_size_t *(hps_size_copy)(hps_size_t *self, const hps_size_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_size_t *(hps_size_move)(hps_size_t *self, hps_size_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_size_default(other);
    }
    return self;
}

void (hps_size_clear)(hps_size_t *self)
{
    (void)hps_size_default(self);
}

void (hps_size_swap)(hps_size_t *a, hps_size_t *b)
{
    hps_size_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_size_is_valid)(const hps_size_t *self)
{
    return self != NULL;
}

bool (hps_size_equals)(const hps_size_t *a, const hps_size_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->width == b->width &&
           a->height == b->height;
}

bool (hps_size_is_default)(const hps_size_t *self)
{
    return self && self->width == 0u && self->height == 0u;
}

hps_size_t *(hps_size_reset)(hps_size_t *self)
{
    return hps_size_default(self);
}

bool (hps_size_is_empty)(const hps_size_t *self)
{
    return hps_size_is_default(self);
}

bool (hps_size_try_set)(hps_size_t *self, size_t width, size_t height)
{
    return hps_size_init(self, width, height) != NULL;
}

bool (hps_size_try_get)(const hps_size_t *self, size_t *width, size_t *height)
{
    hps_size_t snapshot;
    if (!self || !width || !height || width == height) return false;
    snapshot = *self;
    *width = snapshot.width;
    *height = snapshot.height;
    return true;
}

bool (hps_size_try_set_width)(hps_size_t *self, size_t value)
{
    if (!self) return false;
    hps_size_set_width(self, (size_t)value);
    return true;
}

bool (hps_size_try_get_width)(const hps_size_t *self, size_t *out)
{
    if (!self || !out) return false;
    *out = self->width;
    return true;
}

bool (hps_size_try_set_height)(hps_size_t *self, size_t value)
{
    if (!self) return false;
    hps_size_set_height(self, (size_t)value);
    return true;
}

bool (hps_size_try_get_height)(const hps_size_t *self, size_t *out)
{
    if (!self || !out) return false;
    *out = self->height;
    return true;
}

int32_t (hps_size_compare)(const hps_size_t *a, const hps_size_t *b)
{
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    if (a->width != b->width) return a->width < b->width ? -1 : 1;
    if (a->height != b->height) return a->height < b->height ? -1 : 1;
    return 0;
}

uint32_t (hps_size_hash)(const hps_size_t *self)
{
    uint32_t hash = (uint32_t)2166136261UL;
    size_t index;
    size_t first, second;
    if (!self) return 0u;
    first = self->width;
    second = self->height;
    for (index = 0u; index < sizeof(first); ++index) {
        hash = (hash ^ (uint32_t)(first & 255u)) * (uint32_t)16777619UL;
        first >>= 8;
    }
    for (index = 0u; index < sizeof(second); ++index) {
        hash = (hash ^ (uint32_t)(second & 255u)) * (uint32_t)16777619UL;
        second >>= 8;
    }
    return hash;
}

uint8_t *(hps_size_to_string)(const hps_size_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "size");
    hps_object_text_unsigned(&out, "width=", (uint64_t)self->width);
    hps_object_text_unsigned(&out, ", height=", (uint64_t)self->height);
    return hps_object_text_finish(&out);
}

char *(hps_size_to_cstr)(const hps_size_t *self, char *buffer, size_t capacity)
{
    return (char *)hps_size_to_string(self, (uint8_t *)buffer, capacity);
}
