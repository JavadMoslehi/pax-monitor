#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "app/config/turning_ratings_setting.h"

turning_ratings_setting *turning_ratings_setting_init(
    turning_ratings_setting *self, int status, int current_turn, int printing_turn_status)
{
    if (!self) return NULL;
    self->status = status;
    self->current_turn = current_turn;
    self->printing_turn_status = printing_turn_status;
    return self;
}

turning_ratings_setting (turning_ratings_setting_value)(
    int status_, int current_turn_, int printing_turn_status_)
{
    turning_ratings_setting result;
    (void)turning_ratings_setting_init(&result, status_, current_turn_, printing_turn_status_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef turning_ratings_setting_make
turning_ratings_setting (turning_ratings_setting_make)(
    int status_, int current_turn_, int printing_turn_status_)
{
    return turning_ratings_setting_value(status_, current_turn_, printing_turn_status_);
}

void turning_ratings_setting_set_status(turning_ratings_setting *const self, int value)
{
    if (self) self->status = value;
}

int turning_ratings_setting_get_status(const turning_ratings_setting *const self)
{
    return self ? self->status : (int)0;
}

void turning_ratings_setting_set_current_turn(turning_ratings_setting *const self, int value)
{
    if (self) self->current_turn = value;
}

int turning_ratings_setting_get_current_turn(const turning_ratings_setting *const self)
{
    return self ? self->current_turn : (int)0;
}

void turning_ratings_setting_set_printing_turn_status(turning_ratings_setting *const self, int value)
{
    if (self) self->printing_turn_status = value;
}

int turning_ratings_setting_get_printing_turn_status(const turning_ratings_setting *const self)
{
    return self ? self->printing_turn_status : (int)0;
}

turning_ratings_setting *(turning_ratings_setting_default)(turning_ratings_setting *self)
{
    static const turning_ratings_setting empty = { 0 };
    if (self) *self = empty;
    return self;
}

turning_ratings_setting *(turning_ratings_setting_copy)(
    turning_ratings_setting *self,
    const turning_ratings_setting *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

turning_ratings_setting *(turning_ratings_setting_move)(
    turning_ratings_setting *self,
    turning_ratings_setting *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)turning_ratings_setting_default(other);
    }
    return self;
}

void (turning_ratings_setting_clear)(turning_ratings_setting *self)
{
    (void)turning_ratings_setting_default(self);
}

void (turning_ratings_setting_swap)(turning_ratings_setting *a, turning_ratings_setting *b)
{
    turning_ratings_setting temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (turning_ratings_setting_is_valid)(const turning_ratings_setting *self)
{
    return self != NULL;
}

bool (turning_ratings_setting_equals)(const turning_ratings_setting *a, const turning_ratings_setting *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->status == b->status &&
           a->current_turn == b->current_turn &&
           a->printing_turn_status == b->printing_turn_status;
}

bool (turning_ratings_setting_is_default)(const turning_ratings_setting *self)
{
    static const turning_ratings_setting empty = { 0 };
    return turning_ratings_setting_equals(self, &empty);
}

uint8_t *(turning_ratings_setting_to_string)(
    const turning_ratings_setting *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "turning_ratings_setting");
    hps_object_text_signed(&out, "status=", (int64_t)self->status);
    hps_object_text_signed(&out, ", current_turn=", (int64_t)self->current_turn);
    hps_object_text_signed(&out, ", printing_turn_status=", (int64_t)self->printing_turn_status);
    return hps_object_text_finish(&out);
}
