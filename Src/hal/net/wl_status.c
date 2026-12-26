#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hal/net/mobile_link.h"

wl_status_t *wl_status_init(
    wl_status_t *self, bool sim_initialized, int ppp_result, int signal_result,
    unsigned char signal_bars, bool signal_valid, bool held, unsigned char sample)
{
    if (!self) return NULL;
    self->sim_initialized = sim_initialized;
    self->ppp_result = ppp_result;
    self->signal_result = signal_result;
    self->signal_bars = signal_bars;
    self->signal_valid = signal_valid;
    self->held = held;
    self->sample = sample;
    return self;
}

wl_status_t (wl_status_value)(
    bool sim_initialized_, int ppp_result_, int signal_result_, unsigned char signal_bars_,
    bool signal_valid_, bool held_, unsigned char sample_)
{
    wl_status_t result;
    (void)wl_status_init(&result, sim_initialized_, ppp_result_, signal_result_, signal_bars_,
        signal_valid_, held_, sample_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef wl_status_make
wl_status_t (wl_status_make)(
    bool sim_initialized_, int ppp_result_, int signal_result_, unsigned char signal_bars_,
    bool signal_valid_, bool held_, unsigned char sample_)
{
    return wl_status_value(sim_initialized_, ppp_result_, signal_result_, signal_bars_,
        signal_valid_, held_, sample_);
}

void wl_status_set_sim_initialized(wl_status_t *const self, bool value)
{
    if (self) self->sim_initialized = value;
}

bool wl_status_get_sim_initialized(const wl_status_t *const self)
{
    return self ? self->sim_initialized : (bool)0;
}

void wl_status_set_ppp_result(wl_status_t *const self, int value)
{
    if (self) self->ppp_result = value;
}

int wl_status_get_ppp_result(const wl_status_t *const self)
{
    return self ? self->ppp_result : (int)0;
}

void wl_status_set_signal_result(wl_status_t *const self, int value)
{
    if (self) self->signal_result = value;
}

int wl_status_get_signal_result(const wl_status_t *const self)
{
    return self ? self->signal_result : (int)0;
}

void wl_status_set_signal_bars(wl_status_t *const self, unsigned char value)
{
    if (self) self->signal_bars = value;
}

unsigned char wl_status_get_signal_bars(const wl_status_t *const self)
{
    return self ? self->signal_bars : (unsigned char)0;
}

void wl_status_set_signal_valid(wl_status_t *const self, bool value)
{
    if (self) self->signal_valid = value;
}

bool wl_status_get_signal_valid(const wl_status_t *const self)
{
    return self ? self->signal_valid : (bool)0;
}

void wl_status_set_held(wl_status_t *const self, bool value)
{
    if (self) self->held = value;
}

bool wl_status_get_held(const wl_status_t *const self)
{
    return self ? self->held : (bool)0;
}

void wl_status_set_sample(wl_status_t *const self, unsigned char value)
{
    if (self) self->sample = value;
}

unsigned char wl_status_get_sample(const wl_status_t *const self)
{
    return self ? self->sample : (unsigned char)0;
}

wl_status_t *(wl_status_default)(wl_status_t *self)
{
    static const wl_status_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

wl_status_t *(wl_status_copy)(wl_status_t *self, const wl_status_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

wl_status_t *(wl_status_move)(wl_status_t *self, wl_status_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)wl_status_default(other);
    }
    return self;
}

void (wl_status_clear)(wl_status_t *self)
{
    (void)wl_status_default(self);
}

void (wl_status_swap)(wl_status_t *a, wl_status_t *b)
{
    wl_status_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (wl_status_is_valid)(const wl_status_t *self)
{
    return self != NULL;
}

bool (wl_status_equals)(const wl_status_t *a, const wl_status_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->sim_initialized == b->sim_initialized &&
           a->ppp_result == b->ppp_result &&
           a->signal_result == b->signal_result &&
           a->signal_bars == b->signal_bars &&
           a->signal_valid == b->signal_valid &&
           a->held == b->held &&
           a->sample == b->sample;
}

bool (wl_status_is_default)(const wl_status_t *self)
{
    static const wl_status_t empty = { 0 };
    return wl_status_equals(self, &empty);
}

uint8_t *(wl_status_to_string)(const wl_status_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "wl_status");
    hps_object_text_unsigned(&out, "sim_initialized=", (uint64_t)self->sim_initialized);
    hps_object_text_signed(&out, ", ppp_result=", (int64_t)self->ppp_result);
    hps_object_text_signed(&out, ", signal_result=", (int64_t)self->signal_result);
    hps_object_text_unsigned(&out, ", signal_bars=", (uint64_t)self->signal_bars);
    hps_object_text_unsigned(&out, ", signal_valid=", (uint64_t)self->signal_valid);
    hps_object_text_unsigned(&out, ", held=", (uint64_t)self->held);
    hps_object_text_unsigned(&out, ", sample=", (uint64_t)self->sample);
    return hps_object_text_finish(&out);
}
