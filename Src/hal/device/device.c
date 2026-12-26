#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hal/device/device.h"

device *device_init(
    device *self, unsigned char model, unsigned char has_contactless_reader,
    unsigned char has_contact_reader)
{
    if (!self) return NULL;
    self->model = model;
    self->has_contactless_reader = has_contactless_reader;
    self->has_contact_reader = has_contact_reader;
    return self;
}

device (device_value)(
    unsigned char model_, unsigned char has_contactless_reader_,
    unsigned char has_contact_reader_)
{
    device result;
    (void)device_init(&result, model_, has_contactless_reader_, has_contact_reader_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef device_make
device (device_make)(
    unsigned char model_, unsigned char has_contactless_reader_,
    unsigned char has_contact_reader_)
{
    return device_value(model_, has_contactless_reader_, has_contact_reader_);
}

void device_set_model(device *const self, unsigned char value)
{
    if (self) self->model = value;
}

unsigned char device_get_model(const device *const self)
{
    return self ? self->model : (unsigned char)0;
}

void device_set_has_contactless_reader(device *const self, unsigned char value)
{
    if (self) self->has_contactless_reader = value;
}

unsigned char device_get_has_contactless_reader(const device *const self)
{
    return self ? self->has_contactless_reader : (unsigned char)0;
}

void device_set_has_contact_reader(device *const self, unsigned char value)
{
    if (self) self->has_contact_reader = value;
}

unsigned char device_get_has_contact_reader(const device *const self)
{
    return self ? self->has_contact_reader : (unsigned char)0;
}

device *(device_default)(device *self)
{
    static const device empty = { 0 };
    if (self) *self = empty;
    return self;
}

device *(device_copy)(device *self, const device *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

device *(device_move)(device *self, device *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)device_default(other);
    }
    return self;
}

void (device_clear)(device *self)
{
    (void)device_default(self);
}

void (device_swap)(device *a, device *b)
{
    device temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (device_is_valid)(const device *self)
{
    return self != NULL;
}

bool (device_equals)(const device *a, const device *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->model == b->model &&
           a->has_contactless_reader == b->has_contactless_reader &&
           a->has_contact_reader == b->has_contact_reader;
}

bool (device_is_default)(const device *self)
{
    static const device empty = { 0 };
    return device_equals(self, &empty);
}

uint8_t *(device_to_string)(const device *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "device");
    hps_object_text_unsigned(&out, "model=", (uint64_t)self->model);
    hps_object_text_unsigned(&out, ", has_contactless_reader=", (uint64_t)self->has_contactless_reader);
    hps_object_text_unsigned(&out, ", has_contact_reader=", (uint64_t)self->has_contact_reader);
    return hps_object_text_finish(&out);
}
