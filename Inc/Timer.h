#ifndef _TIMER_H
#define _TIMER_H
//=============================================================================================================
#include <stdbool.h>
//=============================================================================================================
#define MILISECONDS		/ 100
#define SECONDS			* 1000 MILISECONDS
#define MINUTES			* 60 SECONDS
#define HOURS			* 60 MINUTES
//=============================================================================================================

typedef struct {
	unsigned short timeout;
	unsigned char timerNumber;
} Timer;
//=============================================================================================================
Timer pcPosSendingDataTimer;
Timer backlightTimer;
Timer transactionReverseTimer;
Timer sleepTimer;
Timer sslDisconnectTimer;
Timer menuTimer;
Timer emvPollinCardTimer;
//=============================================================================================================
Timer* timer_reset(Timer* thisTimer);
void timer_setTimerNumber(Timer* thisTimer, unsigned char timerNumber);
unsigned char timer_getTimerNumber(Timer* thisTimer);
void timer_setTimeOut(Timer* thisTimer, unsigned short timeout);
Timer* timer_timer(Timer* thisTimer, unsigned char timerNumber, unsigned short timeout);
unsigned short timer_getTimeOut(Timer* thisTimer);
void timer_start(Timer* thisTimer);
bool timer_isTimedOut(Timer* thisTimer);
void timer_createDelay(unsigned short howlongOnMilliSeconds);
unsigned int timer_getThisTime();
//=============================================================================================================
void timer_initializeTimers();
//=============================================================================================================
#endif




