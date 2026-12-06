#ifndef _INTERVALDATETIME_H
#define _INTERVALDATETIME_H
//===============================================================================================================================================
#include "../Inc/DateTime.h"
#include <string.h>
//===============================================================================================================================================
typedef struct {
	DateTime start;
	DateTime end;
} IntervalDateTime;
//===============================================================================================================================================
void intervalDateTime_setStartYear(IntervalDateTime* thisIntervalDateTime, short year);
void intervalDateTime_setStartMonth(IntervalDateTime* thisIntervalDateTime, char month);
void intervalDateTime_setStartDay(IntervalDateTime* thisIntervalDateTime, char day);
void intervalDateTime_setStartHours(IntervalDateTime* thisIntervalDateTime, char hours);
void intervalDateTime_setStartMinutes(IntervalDateTime* thisIntervalDateTime, char minutes);
void intervalDateTime_setStartSecond(IntervalDateTime* thisIntervalDateTime, char second);
void intervalDateTime_setStartWeekDay(IntervalDateTime* thisIntervalDateTime, char weekDay);
void intervalDateTime_setStart(IntervalDateTime* thisIntervalDateTime, short year, char month, char day, char hours, char minutes, char second, char weekDay);
//-----------------------------------------------------------------------------------------------------------------------------------------------
short intervalDateTime_getStartYear(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getStartMonth(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getStartDay(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getStartHours(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getStartMinutes(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getStartSecond(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getStartWeekDay(IntervalDateTime* thisIntervalDateTime);
//===============================================================================================================================================
void intervalDateTime_setEndYear(IntervalDateTime* thisIntervalDateTime, short year);
void intervalDateTime_setEndMonth(IntervalDateTime* thisIntervalDateTime, char month);
void intervalDateTime_setEndDay(IntervalDateTime* thisIntervalDateTime, char day);
void intervalDateTime_setEndHours(IntervalDateTime* thisIntervalDateTime, char hours);
void intervalDateTime_setEndMinutes(IntervalDateTime* thisIntervalDateTime, char minutes);
void intervalDateTime_setEndSecond(IntervalDateTime* thisIntervalDateTime, char second);
void intervalDateTime_setEndWeekDay(IntervalDateTime* thisIntervalDateTime, char weekDay);
void intervalDateTime_setEnd(IntervalDateTime* thisIntervalDateTime, short year, char month, char day, char hours, char minutes, char second, char weekDay);
//-----------------------------------------------------------------------------------------------------------------------------------------------
short intervalDateTime_getEndYear(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getEndMonth(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getEndDay(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getEndHours(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getEndMinutes(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getEndSecond(IntervalDateTime* thisIntervalDateTime);
char intervalDateTime_getEndWeekDay(IntervalDateTime* thisIntervalDateTime);
//===============================================================================================================================================
char* intervalDateTime_toString(IntervalDateTime* thisIntervalDateTime, char* outputString, int outputStringTotalLength);
//===============================================================================================================================================


#endif
