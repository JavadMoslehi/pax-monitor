#include "../Inc/IntervalDateTime.h"
//===============================================================================================================================================
void intervalDateTime_setStartYear(IntervalDateTime* thisIntervalDateTime, short year) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setYear(&thisIntervalDateTime->start, year);
}
void intervalDateTime_setStartMonth(IntervalDateTime* thisIntervalDateTime, char month) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setMonth(&thisIntervalDateTime->start, month);
}
void intervalDateTime_setStartDay(IntervalDateTime* thisIntervalDateTime, char day) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setDay(&thisIntervalDateTime->start, day);
}
void intervalDateTime_setStartHours(IntervalDateTime* thisIntervalDateTime, char hours) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setHours(&thisIntervalDateTime->start, hours);
}
void intervalDateTime_setStartMinutes(IntervalDateTime* thisIntervalDateTime, char minutes) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setMinutes(&thisIntervalDateTime->start, minutes);
}
void intervalDateTime_setStartSecond(IntervalDateTime* thisIntervalDateTime, char second) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setSecond(&thisIntervalDateTime->start, second);
}
void intervalDateTime_setStartWeekDay(IntervalDateTime* thisIntervalDateTime, char weekDay) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setWeekDay(&thisIntervalDateTime->start, weekDay);
}
void intervalDateTime_setStart(IntervalDateTime* thisIntervalDateTime, short year, char month, char day, char hours, char minutes, char second, char weekDay) {
	if (!thisIntervalDateTime)
		return;
	intervalDateTime_setStartYear(thisIntervalDateTime, year);
	intervalDateTime_setStartMonth(thisIntervalDateTime, month);
	intervalDateTime_setStartDay(thisIntervalDateTime, day);
	intervalDateTime_setStartHours(thisIntervalDateTime, hours);
	intervalDateTime_setStartMinutes(thisIntervalDateTime, minutes);
	intervalDateTime_setStartSecond(thisIntervalDateTime, second);
	intervalDateTime_setStartWeekDay(thisIntervalDateTime, weekDay);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
short intervalDateTime_getStartYear(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getYear(&thisIntervalDateTime->start);
}
char intervalDateTime_getStartMonth(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getMonth(&thisIntervalDateTime->start);
}
char intervalDateTime_getStartDay(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getDay(&thisIntervalDateTime->start);
}
char intervalDateTime_getStartHours(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getHours(&thisIntervalDateTime->start);
}
char intervalDateTime_getStartMinutes(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getMinutes(&thisIntervalDateTime->start);
}
char intervalDateTime_getStartSecond(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getSecond(&thisIntervalDateTime->start);
}
char intervalDateTime_getStartWeekDay(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getWeekDay(&thisIntervalDateTime->start);
}
//===============================================================================================================================================
void intervalDateTime_setEndYear(IntervalDateTime* thisIntervalDateTime, short year) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setYear(&thisIntervalDateTime->start, year);
}
void intervalDateTime_setEndMonth(IntervalDateTime* thisIntervalDateTime, char month) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setMonth(&thisIntervalDateTime->start, month);
}
void intervalDateTime_setEndDay(IntervalDateTime* thisIntervalDateTime, char day) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setDay(&thisIntervalDateTime->start, day);
}
void intervalDateTime_setEndHours(IntervalDateTime* thisIntervalDateTime, char hours) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setHours(&thisIntervalDateTime->start, hours);
}
void intervalDateTime_setEndMinutes(IntervalDateTime* thisIntervalDateTime, char minutes) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setMinutes(&thisIntervalDateTime->start, minutes);
}
void intervalDateTime_setEndSecond(IntervalDateTime* thisIntervalDateTime, char second) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setSecond(&thisIntervalDateTime->start, second);
}
void intervalDateTime_setEndWeekDay(IntervalDateTime* thisIntervalDateTime, char weekDay) {
	if (!thisIntervalDateTime)
		return;
	dateTime_setWeekDay(&thisIntervalDateTime->start, weekDay);
}
void intervalDateTime_setEnd(IntervalDateTime* thisIntervalDateTime, short year, char month, char day, char hours, char minutes, char second, char weekDay) {
	if (!thisIntervalDateTime)
		return;
	intervalDateTime_setEndYear(thisIntervalDateTime, year);
	intervalDateTime_setEndMonth(thisIntervalDateTime, month);
	intervalDateTime_setEndDay(thisIntervalDateTime, day);
	intervalDateTime_setEndHours(thisIntervalDateTime, hours);
	intervalDateTime_setEndMinutes(thisIntervalDateTime, minutes);
	intervalDateTime_setEndSecond(thisIntervalDateTime, second);
	intervalDateTime_setEndWeekDay(thisIntervalDateTime, weekDay);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
short intervalDateTime_getEndYear(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getYear(&thisIntervalDateTime->start);
}
char intervalDateTime_getEndMonth(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getMonth(&thisIntervalDateTime->start);
}
char intervalDateTime_getEndDay(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getDay(&thisIntervalDateTime->start);
}
char intervalDateTime_getEndHours(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getHours(&thisIntervalDateTime->start);
}
char intervalDateTime_getEndMinutes(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getMinutes(&thisIntervalDateTime->start);
}
char intervalDateTime_getEndSecond(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getSecond(&thisIntervalDateTime->start);
}
char intervalDateTime_getEndWeekDay(IntervalDateTime* thisIntervalDateTime) {
	if (!thisIntervalDateTime)
		return 0;
	return dateTime_getWeekDay(&thisIntervalDateTime->start);
}
//===============================================================================================================================================
char* intervalDateTime_toString(IntervalDateTime* thisIntervalDateTime, char* outputString, int outputStringTotalLength) {
	dateTime_toString(&thisIntervalDateTime->start, outputString, ((outputStringTotalLength / 2)));
	dateTime_toString(&thisIntervalDateTime->end, outputString + strlen(outputString), ((outputStringTotalLength / 2)));
	return outputString;
}
