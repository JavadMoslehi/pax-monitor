#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/time/hps_interval_datetime.h"
#include "hps/time/hps_datetime.h"

bool hps_dt_interval_is_valid(const hps_interval_datetime_t *iv) {
    if (!iv) return false;
    return hps_dt_compare(&iv->start, &iv->end) <= 0;
}

bool hps_dt_interval_contains(const hps_interval_datetime_t *iv, const hps_datetime_t *dt) {
    if (!iv || !dt) return false;
    return (hps_dt_compare(&iv->start, dt) <= 0) && (hps_dt_compare(dt, &iv->end) <= 0);
}

hps_interval_datetime_t *hps_interval_datetime_init(
    hps_interval_datetime_t *self, hps_datetime_t start, hps_datetime_t end)
{
    if (!self) return NULL;
    self->start = start;
    self->end = end;
    return self;
}

hps_interval_datetime_t (hps_interval_datetime_value)(hps_datetime_t start_, hps_datetime_t end_)
{
    hps_interval_datetime_t result;
    (void)hps_interval_datetime_init(&result, start_, end_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_interval_datetime_make
hps_interval_datetime_t (hps_interval_datetime_make)(hps_datetime_t start_, hps_datetime_t end_)
{
    return hps_interval_datetime_value(start_, end_);
}

void hps_interval_datetime_set_start(hps_interval_datetime_t *const self, hps_datetime_t value)
{
    if (self) self->start = value;
}

hps_datetime_t hps_interval_datetime_get_start(const hps_interval_datetime_t *const self)
{
    static const hps_datetime_t empty = { 0 };
    return self ? self->start : empty;
}

void hps_interval_datetime_set_end(hps_interval_datetime_t *const self, hps_datetime_t value)
{
    if (self) self->end = value;
}

hps_datetime_t hps_interval_datetime_get_end(const hps_interval_datetime_t *const self)
{
    static const hps_datetime_t empty = { 0 };
    return self ? self->end : empty;
}

hps_interval_datetime_t *(hps_interval_datetime_default)(hps_interval_datetime_t *self)
{
    static const hps_interval_datetime_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_interval_datetime_t *(hps_interval_datetime_copy)(
    hps_interval_datetime_t *self,
    const hps_interval_datetime_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_interval_datetime_t *(hps_interval_datetime_move)(
    hps_interval_datetime_t *self,
    hps_interval_datetime_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_interval_datetime_default(other);
    }
    return self;
}

void (hps_interval_datetime_clear)(hps_interval_datetime_t *self)
{
    (void)hps_interval_datetime_default(self);
}

void (hps_interval_datetime_swap)(hps_interval_datetime_t *a, hps_interval_datetime_t *b)
{
    hps_interval_datetime_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_interval_datetime_is_valid)(const hps_interval_datetime_t *self)
{
    return self != NULL && hps_datetime_is_valid(&self->start) &&
            hps_datetime_is_valid(&self->end) && hps_dt_interval_is_valid(self);
}

bool (hps_interval_datetime_equals)(const hps_interval_datetime_t *a, const hps_interval_datetime_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return hps_datetime_equals(&a->start, &b->start) &&
           hps_datetime_equals(&a->end, &b->end);
}

bool (hps_interval_datetime_is_default)(const hps_interval_datetime_t *self)
{
    static const hps_interval_datetime_t empty = { 0 };
    return hps_interval_datetime_equals(self, &empty);
}

uint8_t *(hps_interval_datetime_to_string)(
    const hps_interval_datetime_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "interval_datetime");
    hps_object_text_unsigned(&out, "start.year=", (uint64_t)self->start.year);
    hps_object_text_unsigned(&out, ", start.month=", (uint64_t)self->start.month);
    hps_object_text_unsigned(&out, ", start.day=", (uint64_t)self->start.day);
    hps_object_text_unsigned(&out, ", start.hour=", (uint64_t)self->start.hour);
    hps_object_text_unsigned(&out, ", start.minute=", (uint64_t)self->start.minute);
    hps_object_text_unsigned(&out, ", start.second=", (uint64_t)self->start.second);
    hps_object_text_unsigned(&out, ", start.weekday=", (uint64_t)self->start.weekday);
    hps_object_text_unsigned(&out, ", end.year=", (uint64_t)self->end.year);
    hps_object_text_unsigned(&out, ", end.month=", (uint64_t)self->end.month);
    hps_object_text_unsigned(&out, ", end.day=", (uint64_t)self->end.day);
    hps_object_text_unsigned(&out, ", end.hour=", (uint64_t)self->end.hour);
    hps_object_text_unsigned(&out, ", end.minute=", (uint64_t)self->end.minute);
    hps_object_text_unsigned(&out, ", end.second=", (uint64_t)self->end.second);
    hps_object_text_unsigned(&out, ", end.weekday=", (uint64_t)self->end.weekday);
    return hps_object_text_finish(&out);
}
