#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/config/terminal_sales_options.h"

terminal_sales_options_t *terminal_sales_options_init(
    terminal_sales_options_t *self, uint8_t purchase_mode,
    uint8_t purchase_id_is_national_id)
{
    if (!self) return NULL;
    self->purchase_mode = purchase_mode;
    self->purchase_id_is_national_id = purchase_id_is_national_id;
    return self;
}

terminal_sales_options_t (terminal_sales_options_value)(
    uint8_t purchase_mode_, uint8_t purchase_id_is_national_id_)
{
    terminal_sales_options_t result;
    (void)terminal_sales_options_init(&result, purchase_mode_, purchase_id_is_national_id_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef terminal_sales_options_make
terminal_sales_options_t (terminal_sales_options_make)(
    uint8_t purchase_mode_, uint8_t purchase_id_is_national_id_)
{
    return terminal_sales_options_value(purchase_mode_, purchase_id_is_national_id_);
}

void terminal_sales_options_set_purchase_mode(terminal_sales_options_t *const self, uint8_t value)
{
    if (self) self->purchase_mode = value;
}

uint8_t terminal_sales_options_get_purchase_mode(const terminal_sales_options_t *const self)
{
    return self ? self->purchase_mode : (uint8_t)0;
}

void terminal_sales_options_set_purchase_id_is_national_id(
    terminal_sales_options_t *const self, uint8_t value)
{
    if (self) self->purchase_id_is_national_id = value;
}

uint8_t terminal_sales_options_get_purchase_id_is_national_id(
    const terminal_sales_options_t *const self)
{
    return self ? self->purchase_id_is_national_id : (uint8_t)0;
}

terminal_sales_options_t *(terminal_sales_options_default)(terminal_sales_options_t *self)
{
    static const terminal_sales_options_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

terminal_sales_options_t *(terminal_sales_options_copy)(
    terminal_sales_options_t *self,
    const terminal_sales_options_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

terminal_sales_options_t *(terminal_sales_options_move)(
    terminal_sales_options_t *self,
    terminal_sales_options_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)terminal_sales_options_default(other);
    }
    return self;
}

void (terminal_sales_options_clear)(terminal_sales_options_t *self)
{
    (void)terminal_sales_options_default(self);
}

void (terminal_sales_options_swap)(terminal_sales_options_t *a, terminal_sales_options_t *b)
{
    terminal_sales_options_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (terminal_sales_options_is_valid)(const terminal_sales_options_t *self)
{
    return self != NULL;
}

bool (terminal_sales_options_equals)(
    const terminal_sales_options_t *a,
    const terminal_sales_options_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->purchase_mode == b->purchase_mode &&
           a->purchase_id_is_national_id == b->purchase_id_is_national_id;
}

bool (terminal_sales_options_is_default)(const terminal_sales_options_t *self)
{
    static const terminal_sales_options_t empty = { 0 };
    return terminal_sales_options_equals(self, &empty);
}

uint8_t *(terminal_sales_options_to_string)(
    const terminal_sales_options_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "terminal_sales_options");
    hps_object_text_unsigned(&out, "purchase_mode=", (uint64_t)self->purchase_mode);
    hps_object_text_unsigned(&out, ", purchase_id_is_national_id=", (uint64_t)self->purchase_id_is_national_id);
    return hps_object_text_finish(&out);
}
