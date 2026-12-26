#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/config/terminal_display_options.h"

terminal_display_options_t *terminal_display_options_init(
    terminal_display_options_t *self, uint8_t compact_mode, uint8_t language)
{
    if (!self) return NULL;
    self->compact_mode = compact_mode;
    self->language = language;
    return self;
}

terminal_display_options_t (terminal_display_options_value)(uint8_t compact_mode_, uint8_t language_)
{
    terminal_display_options_t result;
    (void)terminal_display_options_init(&result, compact_mode_, language_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef terminal_display_options_make
terminal_display_options_t (terminal_display_options_make)(uint8_t compact_mode_, uint8_t language_)
{
    return terminal_display_options_value(compact_mode_, language_);
}

void terminal_display_options_set_compact_mode(terminal_display_options_t *const self, uint8_t value)
{
    if (self) self->compact_mode = value;
}

uint8_t terminal_display_options_get_compact_mode(const terminal_display_options_t *const self)
{
    return self ? self->compact_mode : (uint8_t)0;
}

void terminal_display_options_set_language(terminal_display_options_t *const self, uint8_t value)
{
    if (self) self->language = value;
}

uint8_t terminal_display_options_get_language(const terminal_display_options_t *const self)
{
    return self ? self->language : (uint8_t)0;
}

terminal_display_options_t *(terminal_display_options_default)(terminal_display_options_t *self)
{
    static const terminal_display_options_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

terminal_display_options_t *(terminal_display_options_copy)(
    terminal_display_options_t *self,
    const terminal_display_options_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

terminal_display_options_t *(terminal_display_options_move)(
    terminal_display_options_t *self,
    terminal_display_options_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)terminal_display_options_default(other);
    }
    return self;
}

void (terminal_display_options_clear)(terminal_display_options_t *self)
{
    (void)terminal_display_options_default(self);
}

void (terminal_display_options_swap)(terminal_display_options_t *a, terminal_display_options_t *b)
{
    terminal_display_options_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (terminal_display_options_is_valid)(const terminal_display_options_t *self)
{
    return self != NULL;
}

bool (terminal_display_options_equals)(
    const terminal_display_options_t *a,
    const terminal_display_options_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->compact_mode == b->compact_mode &&
           a->language == b->language;
}

bool (terminal_display_options_is_default)(const terminal_display_options_t *self)
{
    static const terminal_display_options_t empty = { 0 };
    return terminal_display_options_equals(self, &empty);
}

uint8_t *(terminal_display_options_to_string)(
    const terminal_display_options_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "terminal_display_options");
    hps_object_text_unsigned(&out, "compact_mode=", (uint64_t)self->compact_mode);
    hps_object_text_unsigned(&out, ", language=", (uint64_t)self->language);
    return hps_object_text_finish(&out);
}
