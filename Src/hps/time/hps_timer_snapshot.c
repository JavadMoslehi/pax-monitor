#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/time/hps_timer_snapshot.h"

hps_timer_snapshot_t *hps_timer_snapshot_init(
    hps_timer_snapshot_t *self, uint64_t duration_ms, uint64_t elapsed_ms,
    uint64_t remaining_ms, hps_timer_state_t state, bool expired)
{
    if (!self) return NULL;
    self->duration_ms = duration_ms;
    self->elapsed_ms = elapsed_ms;
    self->remaining_ms = remaining_ms;
    self->state = state;
    self->expired = expired;
    return self;
}

hps_timer_snapshot_t (hps_timer_snapshot_value)(
    uint64_t duration_ms_, uint64_t elapsed_ms_, uint64_t remaining_ms_,
    hps_timer_state_t state_, bool expired_)
{
    hps_timer_snapshot_t result;
    (void)hps_timer_snapshot_init(&result, duration_ms_, elapsed_ms_, remaining_ms_, state_, expired_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_timer_snapshot_make
hps_timer_snapshot_t (hps_timer_snapshot_make)(
    uint64_t duration_ms_, uint64_t elapsed_ms_, uint64_t remaining_ms_,
    hps_timer_state_t state_, bool expired_)
{
    return hps_timer_snapshot_value(duration_ms_, elapsed_ms_, remaining_ms_, state_, expired_);
}

void hps_timer_snapshot_set_duration_ms(hps_timer_snapshot_t *const self, uint64_t value)
{
    if (self) self->duration_ms = value;
}

uint64_t hps_timer_snapshot_get_duration_ms(const hps_timer_snapshot_t *const self)
{
    return self ? self->duration_ms : (uint64_t)0;
}

void hps_timer_snapshot_set_elapsed_ms(hps_timer_snapshot_t *const self, uint64_t value)
{
    if (self) self->elapsed_ms = value;
}

uint64_t hps_timer_snapshot_get_elapsed_ms(const hps_timer_snapshot_t *const self)
{
    return self ? self->elapsed_ms : (uint64_t)0;
}

void hps_timer_snapshot_set_remaining_ms(hps_timer_snapshot_t *const self, uint64_t value)
{
    if (self) self->remaining_ms = value;
}

uint64_t hps_timer_snapshot_get_remaining_ms(const hps_timer_snapshot_t *const self)
{
    return self ? self->remaining_ms : (uint64_t)0;
}

void hps_timer_snapshot_set_state(hps_timer_snapshot_t *const self, hps_timer_state_t value)
{
    if (self) self->state = value;
}

hps_timer_state_t hps_timer_snapshot_get_state(const hps_timer_snapshot_t *const self)
{
    return self ? self->state : (hps_timer_state_t)0;
}

void hps_timer_snapshot_set_expired(hps_timer_snapshot_t *const self, bool value)
{
    if (self) self->expired = value;
}

bool hps_timer_snapshot_get_expired(const hps_timer_snapshot_t *const self)
{
    return self ? self->expired : (bool)0;
}

hps_timer_snapshot_t *(hps_timer_snapshot_default)(hps_timer_snapshot_t *self)
{
    static const hps_timer_snapshot_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_timer_snapshot_t *(hps_timer_snapshot_copy)(
    hps_timer_snapshot_t *self,
    const hps_timer_snapshot_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_timer_snapshot_t *(hps_timer_snapshot_move)(hps_timer_snapshot_t *self, hps_timer_snapshot_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_timer_snapshot_default(other);
    }
    return self;
}

void (hps_timer_snapshot_clear)(hps_timer_snapshot_t *self)
{
    (void)hps_timer_snapshot_default(self);
}

void (hps_timer_snapshot_swap)(hps_timer_snapshot_t *a, hps_timer_snapshot_t *b)
{
    hps_timer_snapshot_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_timer_snapshot_is_valid)(const hps_timer_snapshot_t *self)
{
    return self != NULL && (unsigned int)self->state <= (unsigned int)HPS_TIMER_STOPPED &&
            self->remaining_ms <= self->duration_ms;
}

bool (hps_timer_snapshot_equals)(const hps_timer_snapshot_t *a, const hps_timer_snapshot_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->duration_ms == b->duration_ms &&
           a->elapsed_ms == b->elapsed_ms &&
           a->remaining_ms == b->remaining_ms &&
           a->state == b->state &&
           a->expired == b->expired;
}

bool (hps_timer_snapshot_is_default)(const hps_timer_snapshot_t *self)
{
    static const hps_timer_snapshot_t empty = { 0 };
    return hps_timer_snapshot_equals(self, &empty);
}

uint8_t *(hps_timer_snapshot_to_string)(
    const hps_timer_snapshot_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "timer_snapshot");
    hps_object_text_unsigned(&out, "duration_ms=", (uint64_t)self->duration_ms);
    hps_object_text_unsigned(&out, ", elapsed_ms=", (uint64_t)self->elapsed_ms);
    hps_object_text_unsigned(&out, ", remaining_ms=", (uint64_t)self->remaining_ms);
    hps_object_text_unsigned(&out, ", state=", (uint64_t)self->state);
    hps_object_text_unsigned(&out, ", expired=", (uint64_t)self->expired);
    return hps_object_text_finish(&out);
}
