#ifndef _TIMER_H
#define _TIMER_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"
#include "hps/base/hps_bool_type.h"
#define MILISECONDS		/ 100
#define SECONDS			* 1000 MILISECONDS
#define MINUTES			* 60 SECONDS
#define HOURS			* 60 MINUTES

typedef struct {
	unsigned short timeout;
	unsigned char timer_number;
} Timer;

#ifdef __cplusplus
extern "C" {
#endif

extern Timer g_backlight_timer;
extern Timer transactionReverseTimer;
extern Timer g_sleep_timer;
extern Timer g_ssl_disconnect_timer;
extern Timer g_menu_timer;
extern Timer emvPollinCardTimer;
Timer* timer_reset(Timer* thisTimer);
void timer_set_timer_number(Timer* thisTimer, unsigned char timer_number);
unsigned char timer_get_timer_number(Timer* thisTimer);
void timer_set_time_out(Timer* thisTimer, unsigned short timeout);
Timer* timer_timer(Timer* thisTimer, unsigned char timer_number, unsigned short timeout);
unsigned short timer_get_time_out(Timer* thisTimer);
void timer_start(Timer* thisTimer);
bool timer_is_timed_out(Timer* thisTimer);
void timer_create_delay(unsigned short howlong_on_milli_seconds);
unsigned int timer_get_this_time();
void timer_initialize_timers();

#define TIMER_INIT(timeout_, timer_number_) \
    { (timeout_), (timer_number_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
Timer *timer_init(Timer *self, unsigned short timeout, unsigned char timer_number);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
Timer *(timer_default)(Timer *self);
Timer *(timer_copy)(Timer *self, const Timer *other);
Timer *(timer_move)(Timer *self, Timer *other);
void (timer_clear)(Timer *self);
void (timer_swap)(Timer *a, Timer *b);
bool (timer_is_valid)(const Timer *self);
bool (timer_equals)(const Timer *a, const Timer *b);
bool (timer_is_default)(const Timer *self);
uint8_t *(timer_to_string)(const Timer *self, uint8_t *buffer, size_t capacity);

Timer (timer_value)(unsigned short timeout_, unsigned char timer_number_);
Timer (timer_make)(unsigned short timeout_, unsigned char timer_number_);

#if HPS_C_IS_C99
#define timer_make(timeout_, timer_number_) \
    HPS_LVALUE(Timer, \
    .timeout = (timeout_), .timer_number = (timer_number_))
#else
#define timer_make timer_value
#endif

#ifdef __cplusplus
}
#endif

#endif
