#ifndef _TIMER_H
#define _TIMER_H
//=============================================================================================================
#include "hps/base/hps_bool_type.h"
//=============================================================================================================
#define MILISECONDS		/ 100
#define SECONDS			* 1000 MILISECONDS
#define MINUTES			* 60 SECONDS
#define HOURS			* 60 MINUTES
//=============================================================================================================

typedef struct {
	unsigned short timeout;
	unsigned char timer_number;
} Timer;
//=============================================================================================================
extern Timer g_backlight_timer;
extern Timer transactionReverseTimer;
extern Timer g_sleep_timer;
extern Timer g_ssl_disconnect_timer;
extern Timer g_menu_timer;
extern Timer emvPollinCardTimer;
//=============================================================================================================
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
//=============================================================================================================
void timer_initialize_timers();
//=============================================================================================================
#endif




