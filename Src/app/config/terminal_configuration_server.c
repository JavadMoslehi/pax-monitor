#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/config/terminal_configuration_server.h"

terminal_configuration_server_t *terminal_configuration_server_init(
    terminal_configuration_server_t *self, hps_datetime_t last_connection_date_time,
    bool need_to_connect_today, uint8_t today_try_count)
{
    if (!self) return NULL;
    self->lastConnectionDateTime = last_connection_date_time;
    self->need_to_connect_today = need_to_connect_today;
    self->today_try_count = today_try_count;
    return self;
}

terminal_configuration_server_t (terminal_configuration_server_value)(
    hps_datetime_t last_connection_date_time_, bool need_to_connect_today_,
    uint8_t today_try_count_)
{
    terminal_configuration_server_t result;
    (void)terminal_configuration_server_init(&result, last_connection_date_time_,
        need_to_connect_today_, today_try_count_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef terminal_configuration_server_make
terminal_configuration_server_t (terminal_configuration_server_make)(
    hps_datetime_t last_connection_date_time_, bool need_to_connect_today_,
    uint8_t today_try_count_)
{
    return terminal_configuration_server_value(last_connection_date_time_, need_to_connect_today_,
        today_try_count_);
}

void terminal_configuration_server_set_last_connection_date_time(
    terminal_configuration_server_t *const self, hps_datetime_t value)
{
    if (self) self->lastConnectionDateTime = value;
}

hps_datetime_t terminal_configuration_server_get_last_connection_date_time(
    const terminal_configuration_server_t *const self)
{
    static const hps_datetime_t empty = { 0 };
    return self ? self->lastConnectionDateTime : empty;
}

void terminal_configuration_server_set_need_to_connect_today(
    terminal_configuration_server_t *const self, bool value)
{
    if (self) self->need_to_connect_today = value;
}

bool terminal_configuration_server_get_need_to_connect_today(
    const terminal_configuration_server_t *const self)
{
    return self ? self->need_to_connect_today : (bool)0;
}

void terminal_configuration_server_set_today_try_count(
    terminal_configuration_server_t *const self, uint8_t value)
{
    if (self) self->today_try_count = value;
}

uint8_t terminal_configuration_server_get_today_try_count(
    const terminal_configuration_server_t *const self)
{
    return self ? self->today_try_count : (uint8_t)0;
}

terminal_configuration_server_t *(terminal_configuration_server_default)(
    terminal_configuration_server_t *self)
{
    static const terminal_configuration_server_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

terminal_configuration_server_t *(terminal_configuration_server_copy)(
    terminal_configuration_server_t *self,
    const terminal_configuration_server_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

terminal_configuration_server_t *(terminal_configuration_server_move)(
    terminal_configuration_server_t *self,
    terminal_configuration_server_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)terminal_configuration_server_default(other);
    }
    return self;
}

void (terminal_configuration_server_clear)(terminal_configuration_server_t *self)
{
    (void)terminal_configuration_server_default(self);
}

void (terminal_configuration_server_swap)(
    terminal_configuration_server_t *a,
    terminal_configuration_server_t *b)
{
    terminal_configuration_server_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (terminal_configuration_server_is_valid)(const terminal_configuration_server_t *self)
{
    return self != NULL;
}

bool (terminal_configuration_server_equals)(
    const terminal_configuration_server_t *a,
    const terminal_configuration_server_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return hps_datetime_equals(&a->lastConnectionDateTime, &b->lastConnectionDateTime) &&
           a->need_to_connect_today == b->need_to_connect_today &&
           a->today_try_count == b->today_try_count;
}

bool (terminal_configuration_server_is_default)(const terminal_configuration_server_t *self)
{
    static const terminal_configuration_server_t empty = { 0 };
    return terminal_configuration_server_equals(self, &empty);
}

uint8_t *(terminal_configuration_server_to_string)(
    const terminal_configuration_server_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "terminal_configuration_server");
    hps_object_text_unsigned(&out, "lastConnectionDateTime.year=", (uint64_t)self->lastConnectionDateTime.year);
    hps_object_text_unsigned(&out, ", lastConnectionDateTime.month=", (uint64_t)self->lastConnectionDateTime.month);
    hps_object_text_unsigned(&out, ", lastConnectionDateTime.day=", (uint64_t)self->lastConnectionDateTime.day);
    hps_object_text_unsigned(&out, ", lastConnectionDateTime.hour=", (uint64_t)self->lastConnectionDateTime.hour);
    hps_object_text_unsigned(&out, ", lastConnectionDateTime.minute=", (uint64_t)self->lastConnectionDateTime.minute);
    hps_object_text_unsigned(&out, ", lastConnectionDateTime.second=", (uint64_t)self->lastConnectionDateTime.second);
    hps_object_text_unsigned(&out, ", lastConnectionDateTime.weekday=", (uint64_t)self->lastConnectionDateTime.weekday);
    hps_object_text_unsigned(&out, ", need_to_connect_today=", (uint64_t)self->need_to_connect_today);
    hps_object_text_unsigned(&out, ", today_try_count=", (uint64_t)self->today_try_count);
    return hps_object_text_finish(&out);
}
