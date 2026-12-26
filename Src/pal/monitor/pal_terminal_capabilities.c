#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "pal/device/pal_terminal_capabilities.h"

pal_terminal_capabilities_t *pal_terminal_capabilities_init(
    pal_terminal_capabilities_t *self, bool has_modem, bool has_ethernet, bool has_cellular,
    bool has_wifi, bool has_contactless, bool has_contact)
{
    if (!self) return NULL;
    self->has_modem = has_modem;
    self->has_ethernet = has_ethernet;
    self->has_cellular = has_cellular;
    self->has_wifi = has_wifi;
    self->has_contactless = has_contactless;
    self->has_contact = has_contact;
    return self;
}

pal_terminal_capabilities_t (pal_terminal_capabilities_value)(
    bool has_modem_, bool has_ethernet_, bool has_cellular_, bool has_wifi_,
    bool has_contactless_, bool has_contact_)
{
    pal_terminal_capabilities_t result;
    (void)pal_terminal_capabilities_init(&result, has_modem_, has_ethernet_, has_cellular_,
        has_wifi_, has_contactless_, has_contact_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef pal_terminal_capabilities_make
pal_terminal_capabilities_t (pal_terminal_capabilities_make)(
    bool has_modem_, bool has_ethernet_, bool has_cellular_, bool has_wifi_,
    bool has_contactless_, bool has_contact_)
{
    return pal_terminal_capabilities_value(has_modem_, has_ethernet_, has_cellular_, has_wifi_,
        has_contactless_, has_contact_);
}

void pal_terminal_capabilities_set_has_modem(pal_terminal_capabilities_t *const self, bool value)
{
    if (self) self->has_modem = value;
}

bool pal_terminal_capabilities_get_has_modem(const pal_terminal_capabilities_t *const self)
{
    return self ? self->has_modem : (bool)0;
}

void pal_terminal_capabilities_set_has_ethernet(pal_terminal_capabilities_t *const self, bool value)
{
    if (self) self->has_ethernet = value;
}

bool pal_terminal_capabilities_get_has_ethernet(const pal_terminal_capabilities_t *const self)
{
    return self ? self->has_ethernet : (bool)0;
}

void pal_terminal_capabilities_set_has_cellular(pal_terminal_capabilities_t *const self, bool value)
{
    if (self) self->has_cellular = value;
}

bool pal_terminal_capabilities_get_has_cellular(const pal_terminal_capabilities_t *const self)
{
    return self ? self->has_cellular : (bool)0;
}

void pal_terminal_capabilities_set_has_wifi(pal_terminal_capabilities_t *const self, bool value)
{
    if (self) self->has_wifi = value;
}

bool pal_terminal_capabilities_get_has_wifi(const pal_terminal_capabilities_t *const self)
{
    return self ? self->has_wifi : (bool)0;
}

void pal_terminal_capabilities_set_has_contactless(pal_terminal_capabilities_t *const self, bool value)
{
    if (self) self->has_contactless = value;
}

bool pal_terminal_capabilities_get_has_contactless(const pal_terminal_capabilities_t *const self)
{
    return self ? self->has_contactless : (bool)0;
}

void pal_terminal_capabilities_set_has_contact(pal_terminal_capabilities_t *const self, bool value)
{
    if (self) self->has_contact = value;
}

bool pal_terminal_capabilities_get_has_contact(const pal_terminal_capabilities_t *const self)
{
    return self ? self->has_contact : (bool)0;
}

pal_terminal_capabilities_t *(pal_terminal_capabilities_default)(pal_terminal_capabilities_t *self)
{
    static const pal_terminal_capabilities_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

pal_terminal_capabilities_t *(pal_terminal_capabilities_copy)(
    pal_terminal_capabilities_t *self,
    const pal_terminal_capabilities_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

pal_terminal_capabilities_t *(pal_terminal_capabilities_move)(
    pal_terminal_capabilities_t *self,
    pal_terminal_capabilities_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)pal_terminal_capabilities_default(other);
    }
    return self;
}

void (pal_terminal_capabilities_clear)(pal_terminal_capabilities_t *self)
{
    (void)pal_terminal_capabilities_default(self);
}

void (pal_terminal_capabilities_swap)(pal_terminal_capabilities_t *a, pal_terminal_capabilities_t *b)
{
    pal_terminal_capabilities_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (pal_terminal_capabilities_is_valid)(const pal_terminal_capabilities_t *self)
{
    return self != NULL;
}

bool (pal_terminal_capabilities_equals)(
    const pal_terminal_capabilities_t *a,
    const pal_terminal_capabilities_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->has_modem == b->has_modem &&
           a->has_ethernet == b->has_ethernet &&
           a->has_cellular == b->has_cellular &&
           a->has_wifi == b->has_wifi &&
           a->has_contactless == b->has_contactless &&
           a->has_contact == b->has_contact;
}

bool (pal_terminal_capabilities_is_default)(const pal_terminal_capabilities_t *self)
{
    static const pal_terminal_capabilities_t empty = { 0 };
    return pal_terminal_capabilities_equals(self, &empty);
}

uint8_t *(pal_terminal_capabilities_to_string)(
    const pal_terminal_capabilities_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "pal_terminal_capabilities");
    hps_object_text_unsigned(&out, "has_modem=", (uint64_t)self->has_modem);
    hps_object_text_unsigned(&out, ", has_ethernet=", (uint64_t)self->has_ethernet);
    hps_object_text_unsigned(&out, ", has_cellular=", (uint64_t)self->has_cellular);
    hps_object_text_unsigned(&out, ", has_wifi=", (uint64_t)self->has_wifi);
    hps_object_text_unsigned(&out, ", has_contactless=", (uint64_t)self->has_contactless);
    hps_object_text_unsigned(&out, ", has_contact=", (uint64_t)self->has_contact);
    return hps_object_text_finish(&out);
}
