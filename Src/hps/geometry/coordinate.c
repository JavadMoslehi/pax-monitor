#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/geometry/coordinate.h"

hps_coordinate_t *(hps_coordinate_init)(hps_coordinate_t *self, size_t x, size_t y)
{
    if (!self || (size_t)(uint32_t)x != x || (size_t)(uint32_t)y != y)
        return NULL;
    self->x = (uint32_t)x;
    self->y = (uint32_t)y;
    return self;
}

hps_coordinate_t (hps_coordinate_value)(uint32_t x_, uint32_t y_)
{
    hps_coordinate_t result;
    result.x = x_;
    result.y = y_;
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_coordinate_make
hps_coordinate_t (hps_coordinate_make)(uint32_t x_, uint32_t y_)
{
    return hps_coordinate_value(x_, y_);
}

void (hps_coordinate_set_x)(hps_coordinate_t *const self, uint32_t value)
{
    if (self) self->x = value;
}

uint32_t (hps_coordinate_get_x)(const hps_coordinate_t *const self)
{
    return self ? self->x : (uint32_t)0;
}

void (hps_coordinate_set_y)(hps_coordinate_t *const self, uint32_t value)
{
    if (self) self->y = value;
}

uint32_t (hps_coordinate_get_y)(const hps_coordinate_t *const self)
{
    return self ? self->y : (uint32_t)0;
}

hps_coordinate_t *(hps_coordinate_default)(hps_coordinate_t *self)
{
    return hps_coordinate_init(self, 0u, 0u);
}

hps_coordinate_t *(hps_coordinate_copy)(hps_coordinate_t *self, const hps_coordinate_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_coordinate_t *(hps_coordinate_move)(hps_coordinate_t *self, hps_coordinate_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_coordinate_default(other);
    }
    return self;
}

void (hps_coordinate_clear)(hps_coordinate_t *self)
{
    (void)hps_coordinate_default(self);
}

void (hps_coordinate_swap)(hps_coordinate_t *a, hps_coordinate_t *b)
{
    hps_coordinate_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_coordinate_is_valid)(const hps_coordinate_t *self)
{
    return self != NULL;
}

bool (hps_coordinate_equals)(const hps_coordinate_t *a, const hps_coordinate_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->x == b->x &&
           a->y == b->y;
}

bool (hps_coordinate_is_default)(const hps_coordinate_t *self)
{
    return self && self->x == 0u && self->y == 0u;
}

hps_coordinate_t *(hps_coordinate_reset)(hps_coordinate_t *self)
{
    return hps_coordinate_default(self);
}

bool (hps_coordinate_is_empty)(const hps_coordinate_t *self)
{
    return hps_coordinate_is_default(self);
}

bool (hps_coordinate_try_set)(hps_coordinate_t *self, size_t x, size_t y)
{
    return hps_coordinate_init(self, x, y) != NULL;
}

bool (hps_coordinate_try_get)(const hps_coordinate_t *self, uint32_t *x, uint32_t *y)
{
    hps_coordinate_t snapshot;
    if (!self || !x || !y || x == y) return false;
    snapshot = *self;
    *x = snapshot.x;
    *y = snapshot.y;
    return true;
}

bool (hps_coordinate_try_set_x)(hps_coordinate_t *self, size_t value)
{
    if (!self || (size_t)(uint32_t)value != value) return false;
    hps_coordinate_set_x(self, (uint32_t)value);
    return true;
}

bool (hps_coordinate_try_get_x)(const hps_coordinate_t *self, uint32_t *out)
{
    if (!self || !out) return false;
    *out = self->x;
    return true;
}

bool (hps_coordinate_try_set_y)(hps_coordinate_t *self, size_t value)
{
    if (!self || (size_t)(uint32_t)value != value) return false;
    hps_coordinate_set_y(self, (uint32_t)value);
    return true;
}

bool (hps_coordinate_try_get_y)(const hps_coordinate_t *self, uint32_t *out)
{
    if (!self || !out) return false;
    *out = self->y;
    return true;
}

int32_t (hps_coordinate_compare)(const hps_coordinate_t *a, const hps_coordinate_t *b)
{
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    if (a->x != b->x) return a->x < b->x ? -1 : 1;
    if (a->y != b->y) return a->y < b->y ? -1 : 1;
    return 0;
}

uint32_t (hps_coordinate_hash)(const hps_coordinate_t *self)
{
    uint32_t hash = (uint32_t)2166136261UL;
    size_t index;
    uint32_t first, second;
    if (!self) return 0u;
    first = self->x;
    second = self->y;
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

uint8_t *(hps_coordinate_to_string)(const hps_coordinate_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "coordinate");
    hps_object_text_unsigned(&out, "x=", (uint64_t)self->x);
    hps_object_text_unsigned(&out, ", y=", (uint64_t)self->y);
    return hps_object_text_finish(&out);
}

char *(hps_coordinate_to_cstr)(const hps_coordinate_t *self, char *buffer, size_t capacity)
{
    return (char *)hps_coordinate_to_string(self, (uint8_t *)buffer, capacity);
}
