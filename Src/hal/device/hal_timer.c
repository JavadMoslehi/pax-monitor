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
	thisTimer->timer_number = timer_number;
}
unsigned char timer_get_timer_number(Timer* thisTimer) {
	return thisTimer->timer_number;
}
void timer_set_time_out(Timer* thisTimer, unsigned short timeout) {
	thisTimer->timeout = timeout;
}
unsigned short timer_get_time_out(Timer* thisTimer) {
	return thisTimer->timeout;
}
Timer* timer_timer(Timer* thisTimer, unsigned char timer_number, unsigned short timeout) {
	if (!thisTimer)
		return NULL;
	timer_set_timer_number(thisTimer, timer_number);
	timer_set_time_out(thisTimer, timeout);
	return thisTimer;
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





