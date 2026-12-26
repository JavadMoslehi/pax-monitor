#include "hps/time/hps_datetime.h"
#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/time/date_time.h"
#include "app/time/interval_date_time.h"

interval_date_time *interval_date_time_init(
    interval_date_time *self, hps_datetime_t start, hps_datetime_t end)
{
    if (!self) return NULL;
    self->start = start;
    self->end = end;
    return self;
}

interval_date_time (interval_date_time_value)(hps_datetime_t start_, hps_datetime_t end_)
{
    interval_date_time result;
    (void)interval_date_time_init(&result, start_, end_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef interval_date_time_make
interval_date_time (interval_date_time_make)(hps_datetime_t start_, hps_datetime_t end_)
{
    return interval_date_time_value(start_, end_);
}

void interval_date_time_set_start_value(interval_date_time *const self, hps_datetime_t value)
{
    if (self) self->start = value;
}

hps_datetime_t interval_date_time_get_start_value(const interval_date_time *const self)
{
    static const hps_datetime_t empty = { 0 };
    return self ? self->start : empty;
}

void interval_date_time_set_end_value(interval_date_time *const self, hps_datetime_t value)
{
    if (self) self->end = value;
}

hps_datetime_t interval_date_time_get_end_value(const interval_date_time *const self)
{
    static const hps_datetime_t empty = { 0 };
    return self ? self->end : empty;
}

void interval_date_time_set_start(interval_date_time *iv, short y, char m, char d, char h, char min, char s, char wd)
{
    if (!iv) return;
    date_time_set_year(&iv->start, y); date_time_set_month(&iv->start, m); date_time_set_day(&iv->start, d);
    date_time_set_hours(&iv->start, h); date_time_set_minutes(&iv->start, min); date_time_set_second(&iv->start, s); date_time_set_week_day(&iv->start, wd);
}

void interval_date_time_set_end(interval_date_time *iv, short y, char m, char d, char h, char min, char s, char wd)
{
    if (!iv) return;
    date_time_set_year(&iv->end, y); date_time_set_month(&iv->end, m); date_time_set_day(&iv->end, d);
    date_time_set_hours(&iv->end, h); date_time_set_minutes(&iv->end, min); date_time_set_second(&iv->end, s); date_time_set_week_day(&iv->end, wd);
}

interval_date_time *(interval_date_time_default)(interval_date_time *self)
{
    static const interval_date_time empty = { 0 };
    if (self) *self = empty;
    return self;
}

interval_date_time *(interval_date_time_copy)(interval_date_time *self, const interval_date_time *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

interval_date_time *(interval_date_time_move)(interval_date_time *self, interval_date_time *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)interval_date_time_default(other);
    }
    return self;
}

void (interval_date_time_clear)(interval_date_time *self)
{
    (void)interval_date_time_default(self);
}

void (interval_date_time_swap)(interval_date_time *a, interval_date_time *b)
{
    interval_date_time temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (interval_date_time_is_valid)(const interval_date_time *self)
{
    return self != NULL && hps_datetime_is_valid(&self->start) &&
            hps_datetime_is_valid(&self->end) && hps_dt_compare(&self->start, &self->end) <= 0;
}

bool (interval_date_time_equals)(const interval_date_time *a, const interval_date_time *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return hps_datetime_equals(&a->start, &b->start) &&
           hps_datetime_equals(&a->end, &b->end);
}

bool (interval_date_time_is_default)(const interval_date_time *self)
{
    static const interval_date_time empty = { 0 };
    return interval_date_time_equals(self, &empty);
}

uint8_t *(interval_date_time_to_string)(const interval_date_time *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "interval_date_time");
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
