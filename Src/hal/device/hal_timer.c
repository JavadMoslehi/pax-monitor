#include "hps/base/hps_object_text.h"
#include "hal/device/hal_timer.h"
#include "hps/memory/hps_memory.h"
//=============================================================================================================
#include "pal/device/pal_timer.h"
//=============================================================================================================
Timer g_backlight_timer;
Timer transactionReverseTimer;
Timer g_sleep_timer;
Timer g_ssl_disconnect_timer;
Timer g_menu_timer;
Timer emvPollinCardTimer;

Timer* timer_reset(Timer* thisTimer) {
	if (!thisTimer)
		return NULL;
	hps_memset(thisTimer, 0, sizeof(Timer));
	return thisTimer;
}
void timer_set_timer_number(Timer* thisTimer, unsigned char timer_number) {
	if (thisTimer) thisTimer->timer_number = timer_number;
}
unsigned char timer_get_timer_number(Timer* thisTimer) {
	return thisTimer ? thisTimer->timer_number : 0u;
}
void timer_set_time_out(Timer* thisTimer, unsigned short timeout) {
	if (thisTimer) thisTimer->timeout = timeout;
}
unsigned short timer_get_time_out(Timer* thisTimer) {
	return thisTimer ? thisTimer->timeout : 0u;
}
Timer* timer_timer(Timer* thisTimer, unsigned char timer_number, unsigned short timeout) {
	return timer_init(thisTimer, timeout, timer_number);
}
void timer_start(Timer* thisTimer) {
	pal_timer_set(thisTimer->timer_number, thisTimer->timeout);
}
bool timer_is_timed_out(Timer* thisTimer) {
	return (pal_timer_remaining_ticks(thisTimer->timer_number) == 0u);
}
void timer_create_delay(unsigned short howlong_on_milli_seconds) {
	pal_timer_delay_ms(howlong_on_milli_seconds);
}
unsigned int timer_get_this_time() {
	return (unsigned int)pal_timer_get_count();
}
//=============================================================================================================
void timer_initialize_timers() {
	timer_timer(&g_sleep_timer, 1, 11 MINUTES);
	timer_timer(&transactionReverseTimer, 2, 3 MINUTES);
	timer_timer(&g_menu_timer, 3, 15 SECONDS);
	timer_timer(&g_ssl_disconnect_timer, 4, 10 MINUTES);
	timer_timer(&g_backlight_timer, 5, 20 SECONDS);
	timer_timer(&emvPollinCardTimer, 6, 20 SECONDS);
}

Timer *timer_init(Timer *self, unsigned short timeout, unsigned char timer_number)
{
    if (!self) return NULL;
    self->timeout = timeout;
    self->timer_number = timer_number;
    return self;
}

Timer (timer_value)(unsigned short timeout_, unsigned char timer_number_)
{
    Timer result;
    (void)timer_init(&result, timeout_, timer_number_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef timer_make
Timer (timer_make)(unsigned short timeout_, unsigned char timer_number_)
{
    return timer_value(timeout_, timer_number_);
}

Timer *(timer_default)(Timer *self)
{
    static const Timer empty = { 0 };
    if (self) *self = empty;
    return self;
}

Timer *(timer_copy)(Timer *self, const Timer *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

Timer *(timer_move)(Timer *self, Timer *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)timer_default(other);
    }
    return self;
}

void (timer_clear)(Timer *self)
{
    (void)timer_default(self);
}

void (timer_swap)(Timer *a, Timer *b)
{
    Timer temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (timer_is_valid)(const Timer *self)
{
    return self != NULL;
}

bool (timer_equals)(const Timer *a, const Timer *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->timeout == b->timeout &&
           a->timer_number == b->timer_number;
}

bool (timer_is_default)(const Timer *self)
{
    static const Timer empty = { 0 };
    return timer_equals(self, &empty);
}

uint8_t *(timer_to_string)(const Timer *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "timer");
    hps_object_text_unsigned(&out, "timeout=", (uint64_t)self->timeout);
    hps_object_text_unsigned(&out, ", timer_number=", (uint64_t)self->timer_number);
    return hps_object_text_finish(&out);
}
