#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/config/terminal_receipts_options.h"

terminal_receipts_options_t *terminal_receipts_options_init(
    terminal_receipts_options_t *self, uint8_t customer_mode, uint8_t merchant_mode,
    uint8_t bill_mode)
{
    if (!self) return NULL;
    self->customer_mode = customer_mode;
    self->merchant_mode = merchant_mode;
    self->bill_mode = bill_mode;
    return self;
}

terminal_receipts_options_t (terminal_receipts_options_value)(
    uint8_t customer_mode_, uint8_t merchant_mode_, uint8_t bill_mode_)
{
    terminal_receipts_options_t result;
    (void)terminal_receipts_options_init(&result, customer_mode_, merchant_mode_, bill_mode_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef terminal_receipts_options_make
terminal_receipts_options_t (terminal_receipts_options_make)(
    uint8_t customer_mode_, uint8_t merchant_mode_, uint8_t bill_mode_)
{
    return terminal_receipts_options_value(customer_mode_, merchant_mode_, bill_mode_);
}

void terminal_receipts_options_set_customer_mode(terminal_receipts_options_t *const self, uint8_t value)
{
    if (self) self->customer_mode = value;
}

uint8_t terminal_receipts_options_get_customer_mode(const terminal_receipts_options_t *const self)
{
    return self ? self->customer_mode : (uint8_t)0;
}

void terminal_receipts_options_set_merchant_mode(terminal_receipts_options_t *const self, uint8_t value)
{
    if (self) self->merchant_mode = value;
}

uint8_t terminal_receipts_options_get_merchant_mode(const terminal_receipts_options_t *const self)
{
    return self ? self->merchant_mode : (uint8_t)0;
}

void terminal_receipts_options_set_bill_mode(terminal_receipts_options_t *const self, uint8_t value)
{
    if (self) self->bill_mode = value;
}

uint8_t terminal_receipts_options_get_bill_mode(const terminal_receipts_options_t *const self)
{
    return self ? self->bill_mode : (uint8_t)0;
}

terminal_receipts_options_t *(terminal_receipts_options_default)(terminal_receipts_options_t *self)
{
    static const terminal_receipts_options_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

terminal_receipts_options_t *(terminal_receipts_options_copy)(
    terminal_receipts_options_t *self,
    const terminal_receipts_options_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

terminal_receipts_options_t *(terminal_receipts_options_move)(
    terminal_receipts_options_t *self,
    terminal_receipts_options_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)terminal_receipts_options_default(other);
    }
    return self;
}

void (terminal_receipts_options_clear)(terminal_receipts_options_t *self)
{
    (void)terminal_receipts_options_default(self);
}

void (terminal_receipts_options_swap)(terminal_receipts_options_t *a, terminal_receipts_options_t *b)
{
    terminal_receipts_options_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (terminal_receipts_options_is_valid)(const terminal_receipts_options_t *self)
{
    return self != NULL;
}

bool (terminal_receipts_options_equals)(
    const terminal_receipts_options_t *a,
    const terminal_receipts_options_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->customer_mode == b->customer_mode &&
           a->merchant_mode == b->merchant_mode &&
           a->bill_mode == b->bill_mode;
}

bool (terminal_receipts_options_is_default)(const terminal_receipts_options_t *self)
{
    static const terminal_receipts_options_t empty = { 0 };
    return terminal_receipts_options_equals(self, &empty);
}

uint8_t *(terminal_receipts_options_to_string)(
    const terminal_receipts_options_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "terminal_receipts_options");
    hps_object_text_unsigned(&out, "customer_mode=", (uint64_t)self->customer_mode);
    hps_object_text_unsigned(&out, ", merchant_mode=", (uint64_t)self->merchant_mode);
    hps_object_text_unsigned(&out, ", bill_mode=", (uint64_t)self->bill_mode);
    return hps_object_text_finish(&out);
}
