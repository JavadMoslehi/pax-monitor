#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/config/terminal_options.h"

terminal_options_t *terminal_options_init(
    terminal_options_t *self, terminal_display_options_t display,
    terminal_receipts_options_t receipts, terminal_sales_options_t sales)
{
    if (!self) return NULL;
    self->display = display;
    self->receipts = receipts;
    self->sales = sales;
    return self;
}

terminal_options_t (terminal_options_value)(
    terminal_display_options_t display_, terminal_receipts_options_t receipts_,
    terminal_sales_options_t sales_)
{
    terminal_options_t result;
    (void)terminal_options_init(&result, display_, receipts_, sales_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef terminal_options_make
terminal_options_t (terminal_options_make)(
    terminal_display_options_t display_, terminal_receipts_options_t receipts_,
    terminal_sales_options_t sales_)
{
    return terminal_options_value(display_, receipts_, sales_);
}

void terminal_options_set_display(terminal_options_t *const self, terminal_display_options_t value)
{
    if (self) self->display = value;
}

terminal_display_options_t terminal_options_get_display(const terminal_options_t *const self)
{
    static const terminal_display_options_t empty = { 0 };
    return self ? self->display : empty;
}

void terminal_options_set_receipts(terminal_options_t *const self, terminal_receipts_options_t value)
{
    if (self) self->receipts = value;
}

terminal_receipts_options_t terminal_options_get_receipts(const terminal_options_t *const self)
{
    static const terminal_receipts_options_t empty = { 0 };
    return self ? self->receipts : empty;
}

void terminal_options_set_sales(terminal_options_t *const self, terminal_sales_options_t value)
{
    if (self) self->sales = value;
}

terminal_sales_options_t terminal_options_get_sales(const terminal_options_t *const self)
{
    static const terminal_sales_options_t empty = { 0 };
    return self ? self->sales : empty;
}

terminal_options_t *(terminal_options_default)(terminal_options_t *self)
{
    static const terminal_options_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

terminal_options_t *(terminal_options_copy)(terminal_options_t *self, const terminal_options_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

terminal_options_t *(terminal_options_move)(terminal_options_t *self, terminal_options_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)terminal_options_default(other);
    }
    return self;
}

void (terminal_options_clear)(terminal_options_t *self)
{
    (void)terminal_options_default(self);
}

void (terminal_options_swap)(terminal_options_t *a, terminal_options_t *b)
{
    terminal_options_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (terminal_options_is_valid)(const terminal_options_t *self)
{
    return self != NULL;
}

bool (terminal_options_equals)(const terminal_options_t *a, const terminal_options_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return terminal_display_options_equals(&a->display, &b->display) &&
           terminal_receipts_options_equals(&a->receipts, &b->receipts) &&
           terminal_sales_options_equals(&a->sales, &b->sales);
}

bool (terminal_options_is_default)(const terminal_options_t *self)
{
    static const terminal_options_t empty = { 0 };
    return terminal_options_equals(self, &empty);
}

uint8_t *(terminal_options_to_string)(const terminal_options_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "terminal_options");
    hps_object_text_unsigned(&out, "display.compact_mode=", (uint64_t)self->display.compact_mode);
    hps_object_text_unsigned(&out, ", display.language=", (uint64_t)self->display.language);
    hps_object_text_unsigned(&out, ", receipts.customer_mode=", (uint64_t)self->receipts.customer_mode);
    hps_object_text_unsigned(&out, ", receipts.merchant_mode=", (uint64_t)self->receipts.merchant_mode);
    hps_object_text_unsigned(&out, ", receipts.bill_mode=", (uint64_t)self->receipts.bill_mode);
    hps_object_text_unsigned(&out, ", sales.purchase_mode=", (uint64_t)self->sales.purchase_mode);
    hps_object_text_unsigned(&out, ", sales.purchase_id_is_national_id=", (uint64_t)self->sales.purchase_id_is_national_id);
    return hps_object_text_finish(&out);
}
