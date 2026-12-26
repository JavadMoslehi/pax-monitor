#include "hps/base/hps_object_text.h"
#include "hps/time/hps_timeout.h"

hps_timeout_t hps_timeout_start_at(uint64_t now_ms, uint64_t duration_ms) {
    return hps_timeout_make(now_ms, duration_ms);
}

hps_status hps_timeout_remaining_at(hps_timeout_t timeout, uint64_t now_ms, uint64_t *out_ms) {
    uint64_t elapsed;
    if (!out_ms) {
        return HPS_ERR_NULL_ARG;
    }
    if (now_ms < timeout.started_ms) {
        return HPS_ERR_CORRUPT_STATE;
    }
    elapsed = now_ms - timeout.started_ms;
    if (elapsed >= timeout.duration_ms) {
        *out_ms = 0u;
    } else {
        *out_ms = timeout.duration_ms - elapsed;
    }
    return HPS_OK;
}

hps_status hps_timeout_expired_at(hps_timeout_t timeout, uint64_t now_ms, bool *out_expired) {
    uint64_t rem = 0u;
    hps_status st;
    if (!out_expired) {
        return HPS_ERR_NULL_ARG;
    }
    st = hps_timeout_remaining_at(timeout, now_ms, &rem);
    if (st != HPS_OK) {
        return st;
    }
    *out_expired = (rem == 0u);
    return HPS_OK;
}

hps_timeout_t *hps_timeout_init(hps_timeout_t *self, uint64_t started_ms, uint64_t duration_ms)
{
    if (!self) return NULL;
    self->started_ms = started_ms;
    self->duration_ms = duration_ms;
    return self;
}

hps_timeout_t (hps_timeout_value)(uint64_t started_ms_, uint64_t duration_ms_)
{
    hps_timeout_t result;
    (void)hps_timeout_init(&result, started_ms_, duration_ms_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_timeout_make
hps_timeout_t (hps_timeout_make)(uint64_t started_ms_, uint64_t duration_ms_)
{
    return hps_timeout_value(started_ms_, duration_ms_);
}

void hps_timeout_set_started_ms(hps_timeout_t *const self, uint64_t value)
{
    if (self) self->started_ms = value;
}

uint64_t hps_timeout_get_started_ms(const hps_timeout_t *const self)
{
    return self ? self->started_ms : (uint64_t)0;
}

void hps_timeout_set_duration_ms(hps_timeout_t *const self, uint64_t value)
{
    if (self) self->duration_ms = value;
}

uint64_t hps_timeout_get_duration_ms(const hps_timeout_t *const self)
{
    return self ? self->duration_ms : (uint64_t)0;
}

hps_timeout_t *(hps_timeout_default)(hps_timeout_t *self)
{
    static const hps_timeout_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_timeout_t *(hps_timeout_copy)(hps_timeout_t *self, const hps_timeout_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_timeout_t *(hps_timeout_move)(hps_timeout_t *self, hps_timeout_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_timeout_default(other);
    }
    return self;
}

void (hps_timeout_clear)(hps_timeout_t *self)
{
    (void)hps_timeout_default(self);
}

void (hps_timeout_swap)(hps_timeout_t *a, hps_timeout_t *b)
{
    hps_timeout_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_timeout_is_valid)(const hps_timeout_t *self)
{
    return self != NULL;
}

bool (hps_timeout_equals)(const hps_timeout_t *a, const hps_timeout_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->started_ms == b->started_ms &&
           a->duration_ms == b->duration_ms;
}

bool (hps_timeout_is_default)(const hps_timeout_t *self)
{
    static const hps_timeout_t empty = { 0 };
    return hps_timeout_equals(self, &empty);
}

uint8_t *(hps_timeout_to_string)(const hps_timeout_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "timeout");
    hps_object_text_unsigned(&out, "started_ms=", (uint64_t)self->started_ms);
    hps_object_text_unsigned(&out, ", duration_ms=", (uint64_t)self->duration_ms);
    return hps_object_text_finish(&out);
}
