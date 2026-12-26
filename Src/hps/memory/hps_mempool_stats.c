#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/memory/hps_mempool_stats.h"

hps_mempool_stats *hps_mempool_stats_init(
    hps_mempool_stats *self, size_t capacity, size_t used, size_t peak_used,
    size_t free_count)
{
    if (!self) return NULL;
    self->capacity = capacity;
    self->used = used;
    self->peak_used = peak_used;
    self->free_count = free_count;
    return self;
}

hps_mempool_stats (hps_mempool_stats_value)(
    size_t capacity_, size_t used_, size_t peak_used_, size_t free_count_)
{
    hps_mempool_stats result;
    (void)hps_mempool_stats_init(&result, capacity_, used_, peak_used_, free_count_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_mempool_stats_make
hps_mempool_stats (hps_mempool_stats_make)(
    size_t capacity_, size_t used_, size_t peak_used_, size_t free_count_)
{
    return hps_mempool_stats_value(capacity_, used_, peak_used_, free_count_);
}

void hps_mempool_stats_set_capacity(hps_mempool_stats *const self, size_t value)
{
    if (self) self->capacity = value;
}

size_t hps_mempool_stats_get_capacity(const hps_mempool_stats *const self)
{
    return self ? self->capacity : (size_t)0;
}

void hps_mempool_stats_set_used(hps_mempool_stats *const self, size_t value)
{
    if (self) self->used = value;
}

size_t hps_mempool_stats_get_used(const hps_mempool_stats *const self)
{
    return self ? self->used : (size_t)0;
}

void hps_mempool_stats_set_peak_used(hps_mempool_stats *const self, size_t value)
{
    if (self) self->peak_used = value;
}

size_t hps_mempool_stats_get_peak_used(const hps_mempool_stats *const self)
{
    return self ? self->peak_used : (size_t)0;
}

void hps_mempool_stats_set_free_count(hps_mempool_stats *const self, size_t value)
{
    if (self) self->free_count = value;
}

size_t hps_mempool_stats_get_free_count(const hps_mempool_stats *const self)
{
    return self ? self->free_count : (size_t)0;
}

hps_mempool_stats *(hps_mempool_stats_default)(hps_mempool_stats *self)
{
    static const hps_mempool_stats empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_mempool_stats *(hps_mempool_stats_copy)(hps_mempool_stats *self, const hps_mempool_stats *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_mempool_stats *(hps_mempool_stats_move)(hps_mempool_stats *self, hps_mempool_stats *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_mempool_stats_default(other);
    }
    return self;
}

void (hps_mempool_stats_clear)(hps_mempool_stats *self)
{
    (void)hps_mempool_stats_default(self);
}

void (hps_mempool_stats_swap)(hps_mempool_stats *a, hps_mempool_stats *b)
{
    hps_mempool_stats temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_mempool_stats_is_valid)(const hps_mempool_stats *self)
{
    return self != NULL && self->used <= self->peak_used &&
            self->peak_used <= self->capacity && self->free_count <= self->capacity;
}

bool (hps_mempool_stats_equals)(const hps_mempool_stats *a, const hps_mempool_stats *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->capacity == b->capacity &&
           a->used == b->used &&
           a->peak_used == b->peak_used &&
           a->free_count == b->free_count;
}

bool (hps_mempool_stats_is_default)(const hps_mempool_stats *self)
{
    static const hps_mempool_stats empty = { 0 };
    return hps_mempool_stats_equals(self, &empty);
}

uint8_t *(hps_mempool_stats_to_string)(const hps_mempool_stats *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "mempool_stats");
    hps_object_text_unsigned(&out, "capacity=", (uint64_t)self->capacity);
    hps_object_text_unsigned(&out, ", used=", (uint64_t)self->used);
    hps_object_text_unsigned(&out, ", peak_used=", (uint64_t)self->peak_used);
    hps_object_text_unsigned(&out, ", free_count=", (uint64_t)self->free_count);
    return hps_object_text_finish(&out);
}
