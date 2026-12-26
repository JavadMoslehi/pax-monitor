#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/config/terminal_tms_server.h"

terminal_tms_server_t *terminal_tms_server_init(
    terminal_tms_server_t *self, hps_datetime_t last_connecting_date_time,
    uint8_t today_try_count)
{
    if (!self) return NULL;
    self->lastConnectingDateTime = last_connecting_date_time;
    self->today_try_count = today_try_count;
    return self;
}

terminal_tms_server_t (terminal_tms_server_value)(
    hps_datetime_t last_connecting_date_time_, uint8_t today_try_count_)
{
    terminal_tms_server_t result;
    (void)terminal_tms_server_init(&result, last_connecting_date_time_, today_try_count_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef terminal_tms_server_make
terminal_tms_server_t (terminal_tms_server_make)(
    hps_datetime_t last_connecting_date_time_, uint8_t today_try_count_)
{
    return terminal_tms_server_value(last_connecting_date_time_, today_try_count_);
}

void terminal_tms_server_set_last_connecting_date_time(
    terminal_tms_server_t *const self, hps_datetime_t value)
{
    if (self) self->lastConnectingDateTime = value;
}

hps_datetime_t terminal_tms_server_get_last_connecting_date_time(
    const terminal_tms_server_t *const self)
{
    static const hps_datetime_t empty = { 0 };
    return self ? self->lastConnectingDateTime : empty;
}

void terminal_tms_server_set_today_try_count(terminal_tms_server_t *const self, uint8_t value)
{
    if (self) self->today_try_count = value;
}

uint8_t terminal_tms_server_get_today_try_count(const terminal_tms_server_t *const self)
{
    return self ? self->today_try_count : (uint8_t)0;
}

terminal_tms_server_t *(terminal_tms_server_default)(terminal_tms_server_t *self)
{
    static const terminal_tms_server_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

terminal_tms_server_t *(terminal_tms_server_copy)(
    terminal_tms_server_t *self,
    const terminal_tms_server_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

terminal_tms_server_t *(terminal_tms_server_move)(
    terminal_tms_server_t *self,
    terminal_tms_server_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)terminal_tms_server_default(other);
    }
    return self;
}

void (terminal_tms_server_clear)(terminal_tms_server_t *self)
{
    (void)terminal_tms_server_default(self);
}

void (terminal_tms_server_swap)(terminal_tms_server_t *a, terminal_tms_server_t *b)
{
    terminal_tms_server_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (terminal_tms_server_is_valid)(const terminal_tms_server_t *self)
{
    return self != NULL;
}

bool (terminal_tms_server_equals)(const terminal_tms_server_t *a, const terminal_tms_server_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return hps_datetime_equals(&a->lastConnectingDateTime, &b->lastConnectingDateTime) &&
           a->today_try_count == b->today_try_count;
}

bool (terminal_tms_server_is_default)(const terminal_tms_server_t *self)
{
    static const terminal_tms_server_t empty = { 0 };
    return terminal_tms_server_equals(self, &empty);
}

uint8_t *(terminal_tms_server_to_string)(
    const terminal_tms_server_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "terminal_tms_server");
    hps_object_text_unsigned(&out, "lastConnectingDateTime.year=", (uint64_t)self->lastConnectingDateTime.year);
    hps_object_text_unsigned(&out, ", lastConnectingDateTime.month=", (uint64_t)self->lastConnectingDateTime.month);
    hps_object_text_unsigned(&out, ", lastConnectingDateTime.day=", (uint64_t)self->lastConnectingDateTime.day);
    hps_object_text_unsigned(&out, ", lastConnectingDateTime.hour=", (uint64_t)self->lastConnectingDateTime.hour);
    hps_object_text_unsigned(&out, ", lastConnectingDateTime.minute=", (uint64_t)self->lastConnectingDateTime.minute);
    hps_object_text_unsigned(&out, ", lastConnectingDateTime.second=", (uint64_t)self->lastConnectingDateTime.second);
    hps_object_text_unsigned(&out, ", lastConnectingDateTime.weekday=", (uint64_t)self->lastConnectingDateTime.weekday);
    hps_object_text_unsigned(&out, ", today_try_count=", (uint64_t)self->today_try_count);
    return hps_object_text_finish(&out);
}
