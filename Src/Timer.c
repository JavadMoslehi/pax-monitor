#include "../Inc/Timer.h"
//=============================================================================================================
#include <posapi.h>
//=============================================================================================================
Timer* timer_reset(Timer* thisTimer) {
	if (!thisTimer)
		return NULL;
	memset(thisTimer, 0, sizeof(Timer));
	return thisTimer;
}
void timer_setTimerNumber(Timer* thisTimer, unsigned char timerNumber) {
	thisTimer->timerNumber = timerNumber;
}
unsigned char timer_getTimerNumber(Timer* thisTimer) {
	return thisTimer->timerNumber;
}
void timer_setTimeOut(Timer* thisTimer, unsigned short timeout) {
	thisTimer->timeout = timeout;
}
unsigned short timer_getTimeOut(Timer* thisTimer) {
	return thisTimer->timeout;
}
Timer* timer_timer(Timer* thisTimer, unsigned char timerNumber, unsigned short timeout) {
	if (!thisTimer)
		return NULL;
	timer_setTimerNumber(thisTimer, timerNumber);
	timer_setTimeOut(thisTimer, timeout);
	return thisTimer;
}
void timer_start(Timer* thisTimer) {
	TimerSet(thisTimer->timerNumber, thisTimer->timeout);
}
bool timer_isTimedOut(Timer* thisTimer) {
	return (TimerCheck(thisTimer->timerNumber) == 0);
}
void timer_createDelay(unsigned short howlongOnMilliSeconds) {
	DelayMs(howlongOnMilliSeconds);
}
unsigned int timer_getThisTime() {
	return GetTimerCount();
}
//=============================================================================================================
void timer_initializeTimers() {
	timer_timer(&sleepTimer, 1, 11 MINUTES);
	timer_timer(&transactionReverseTimer, 2, 3 MINUTES);
	timer_timer(&menuTimer, 3, 15 SECONDS);
	timer_timer(&sslDisconnectTimer, 4, 10 MINUTES);
	timer_timer(&backlightTimer, 5, 20 SECONDS);
	timer_timer(&emvPollinCardTimer, 6, 20 SECONDS);
}





