#include "../Inc/DateTime.h"
#include <stdio.h>
#include <string.h>
#include "../Inc/StringResource.h"

#include "../Inc/Common.h"
//===============================================================================================================================================

unsigned char dateTime_isValidYear(int year) {
	//return (1970 <= year && year <= 2037);//It must be written for Persian Date time too
	return true;
}
unsigned char dateTime_isValidMonth(int month) {
	return (1 <= month && month <= 12);
}
unsigned char dateTime_isValidDay(int day) {
	return (1 <= day && day <= 31);
}
unsigned char dateTime_isValidHour(int hour) {
	return (0 <= hour && hour <= 23);
}
unsigned char dateTime_isValidMinute(int minute) {
	return (0 <= minute && minute <= 59);
}
unsigned char dateTime_isValidSecond(int second) {
	return (0 <= second && second <= 59);
}
unsigned char dateTime_isValidWeekDay(int dayOfWeek) {
	switch (dayOfWeek) {
	case WEEK_DAY_MONDAY:
	case WEEK_DAY_TUESDAY:
	case WEEK_DAY_WEDNESDAY:
	case WEEK_DAY_THURSDAY:
	case WEEK_DAY_FRIDAY:
	case WEEK_DAY_SATURDAY:
	case WEEK_DAY_SUNDAY:
		return 1;
	default:
		break;
	}
	return 0;
}
unsigned char dateTime_isValidDateTime(const DateTime* const thisTime) {
	if (!thisTime)
		return 0;
	return dateTime_isValidYear(dateTime_getYear(thisTime)) &&
		dateTime_isValidMonth(dateTime_getMonth(thisTime)) &&
		dateTime_isValidDay(dateTime_getDay(thisTime)) &&
		dateTime_isValidHour(dateTime_getHours(thisTime)) &&
		dateTime_isValidMinute(dateTime_getMinutes(thisTime)) &&
		dateTime_isValidSecond(dateTime_getSecond(thisTime)) &&
		dateTime_isValidWeekDay(dateTime_getWeekDay(thisTime));
}

//===============================================================================================================================================
uint64_t dateTime_toEpoc(const DateTime* const thisDateTime) {
	return
		(!thisDateTime)
		?
		(0)
		:
		(
			(uint64_t)
			(
				((uint64_t)thisDateTime->year * DATE_TIME_EPOC_YEAR)
				*
				((uint64_t)thisDateTime->month * DATE_TIME_EPOC_MONTH)
				*
				((uint64_t)thisDateTime->day * DATE_TIME_EPOC_DAY)
				*
				((uint64_t)thisDateTime->hour * DATE_TIME_EPOC_HOUR)
				*
				((uint64_t)thisDateTime->minutes * DATE_TIME_EPOC_MINUTE)
				*
				((uint64_t)thisDateTime->seconds)
				)
			);
}


void dateTime_setYear(DateTime* thisDateTime, short int year) {
	if (!thisDateTime)
		return;
	if (dateTime_isValidYear(year)) {
		thisDateTime->year = year;
	}
}
short int dateTime_getYear(const DateTime* const thisDateTime) {
	if (!thisDateTime)
		return -1;
	return thisDateTime->year;
}
void dateTime_setMonth(DateTime* thisDateTime, char month) {
	if (!thisDateTime)
		return ;
	if (dateTime_isValidMonth(month)) {
		thisDateTime->month = month;
	}
}
char dateTime_getMonth(const DateTime* const thisDateTime) {
	if (!thisDateTime)
		return -1;
	return thisDateTime->month;
}
void dateTime_setDay(DateTime* thisDateTime, char day) {
	if (!thisDateTime)
		return;
	if (dateTime_isValidDay(day)) {
		thisDateTime->day = day;
	}
}
char dateTime_getDay(const DateTime* const thisDateTime) {
	if (!thisDateTime)
		return -1;
	return thisDateTime->day;
}

void dateTime_setHours(DateTime* thisDateTime, char hours) {
	if (!thisDateTime)
		return;
	if (dateTime_isValidHour(hours)) {
		thisDateTime->hour = hours;
	}
}
char dateTime_getHours(const DateTime* const thisDateTime) {
	if (!thisDateTime)
		return -1;
	return thisDateTime->hour;
}
void dateTime_setMinutes(DateTime* thisDateTime, char minutes) {
	if (!thisDateTime)
		return;
	if (dateTime_isValidMinute(minutes)) {
		thisDateTime->minutes = minutes;
	}
}
char dateTime_getMinutes(const DateTime* const thisDateTime) {
	if (!thisDateTime)
		return -1;
	return thisDateTime->minutes;
}
void dateTime_setSecond(DateTime* thisDateTime, char second) {
	if (!thisDateTime)
		return;
	if (dateTime_isValidSecond(second)) {
		thisDateTime->seconds = second;
	}
}
char dateTime_getSecond(const DateTime* const thisDateTime) {
	if (!thisDateTime)
		return -1;
	return thisDateTime->seconds;
}
void dateTime_setWeekDay(DateTime* thisDateTime, char weekDay) {
	if (!thisDateTime)
		return;
	if (dateTime_isValidDay(weekDay)) {
		thisDateTime->weekDay = weekDay;
	}
}
char dateTime_getWeekDay(const DateTime* const thisDateTime) {
	if (!thisDateTime)
		return -1;
	return thisDateTime->weekDay;
}
char* dateTime_getStringOfWeekDay(DateTime *thisDateTime) {
	switch (thisDateTime->weekDay) {
	case WEEK_DAY_MONDAY:
		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_MONDAY);
	case WEEK_DAY_TUESDAY:
		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_TUESDAY);
	case WEEK_DAY_WEDNESDAY:
		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_WEDNESDAY);
	case WEEK_DAY_THURSDAY:
		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_THURSDAY);
	case WEEK_DAY_FRIDAY:
		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_FRIDAY);
	case WEEK_DAY_SATURDAY:
		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_SATURDAY);
	case WEEK_DAY_SUNDAY:
		return (char *)stringsResource_getStringContent(ISD_WEEK_DAY_SUNDAY);
	default:
		return (char *)stringsResource_getStringContent(IDS_NULL);
	}
}
char* dateTime_toStringInFormatYyyyMmDdHhMmSs(const DateTime*const thisDateTime, char *outputString, int outputStringTotalCapacity) {
	if ((!thisDateTime) ||
		(!outputString) ||
		((outputStringTotalCapacity <= 0) || (outputStringTotalCapacity < 14 + 1))) {
		return outputString ? outputString : NULL;
	}
	memset(outputString, 0, outputStringTotalCapacity);
	sprintf(
		outputString,
		"%04d%02d%02d%02d%02d%02d",
		dateTime_getYear(thisDateTime),
		dateTime_getMonth(thisDateTime),
		dateTime_getDay(thisDateTime),
		dateTime_getHours(thisDateTime),
		dateTime_getMinutes(thisDateTime),
		dateTime_getSecond(thisDateTime));
	return outputString;
}
char* dateTime_toString(DateTime* thisDateTime, char charArray[], int lengthOfCharArray) {
	char temporary[14 + 1] = { 0 };
	sprintf(
		temporary,
		"%04d%02d%02d%02d%02d%02d",
		dateTime_getYear(thisDateTime),
		dateTime_getMonth(thisDateTime),
		dateTime_getDay(thisDateTime),
		dateTime_getHours(thisDateTime),
		dateTime_getMinutes(thisDateTime),
		dateTime_getSecond(thisDateTime));
	if (strlen(charArray) != 0) {
		memset(charArray, (int)0, lengthOfCharArray);
	}
	strncpy(charArray, temporary, lengthOfCharArray - 1);
	return  charArray;
}
void dateTime_convertTimeToString(DateTime* thisDateTime, char* outputHhMmFormatString) {
	sprintf(outputHhMmFormatString, "%2.2d%2.2d", thisDateTime->hour, thisDateTime->minutes);
}
void dateTime_convertTimeToStringFormatHHMM(DateTime* thisDateTime, char* outputHhMmFormatString) {
	sprintf(outputHhMmFormatString, "%2.2d:%2.2d", thisDateTime->hour, thisDateTime->minutes);
}
void dateTime_convertDateToString(DateTime* thisDateTime, char* outputDateString) {
	sprintf(outputDateString, "%4.4d%2.2d%2.2d", thisDateTime->year, thisDateTime->month, thisDateTime->day);
}
void dateTime_convertDateToStringFormatYYMMDD(DateTime* thisDateTime, char* outputYyMmDdFormatString) {
	sprintf(outputYyMmDdFormatString, "%4.4d.%2.2d.%2.2d", thisDateTime->year, thisDateTime->month, thisDateTime->day);
}
void dateTime_convertHHMMStringTimeToDateTime(DateTime* outputDateTime, char inputHhMmFormatString[] ) {
	char hour[2 + 1] = { 0 };
	char minute[2 + 1] = { 0 };

	memcpy(hour, inputHhMmFormatString + 0, 2);
	memcpy(minute, inputHhMmFormatString + 2 + 1, 2);

	outputDateTime->hour = (char)atol(hour);
	outputDateTime->minutes = (char)atol(minute);
}
DateTime* dateTime_convertStringToDateTime(DateTime* outputDateTime, char* inputYyMmDdHhMmSsString) {
	char year[4 + 1] = { 0 };
	char month[2 + 1] = { 0 };
	char day[2 + 1] = { 0 };
	char hour[2 + 1] = { 0 };
	char minute[2 + 1] = { 0 };
	char second[2 + 1] = { 0 };
	//---------------------------------------------------------------------------------------------------------	
	strcpy(year, (char *)common_SubString(year, inputYyMmDdHhMmSsString, 0, 4));
	strcpy(month, (char *)common_SubString(month, inputYyMmDdHhMmSsString, 4, 2));
	strcpy(day, (char *)common_SubString(day, inputYyMmDdHhMmSsString, 6, 2));
	strcpy(hour, (char *)common_SubString(hour, inputYyMmDdHhMmSsString, 8, 2));
	strcpy(minute, (char *)common_SubString(minute, inputYyMmDdHhMmSsString, 10, 2));
	strcpy(second, (char *)common_SubString(second, inputYyMmDdHhMmSsString, 12, 2));
	//---------------------------------------------------------------------------------------------------------
	outputDateTime->year = (short int)atoi(year);
	outputDateTime->month = (char)atoi(month);
	outputDateTime->day = (char)atoi(day);
	outputDateTime->hour = (char)atoi(hour);
	outputDateTime->minutes = (char)atoi(minute);
	outputDateTime->seconds = (char)atoi(second);
	outputDateTime->weekDay = 0;
	//---------------------------------------------------------------------------------------------------------
	return outputDateTime;
}
void dateTime_convertStringShamsiToMiladi(char date[], DateTime* dtPersian) {
	char year[4 + 1] = { 0 };
	char month[2 + 1] = { 0 };
	char day[2 + 1] = { 0 };
	memcpy(year, date + 0, 4);
	memcpy(month, date + 5, 2);
	memcpy(day, date + 8, 2);
	dtPersian->year = (short)atol(year);
	dtPersian->month = (char)atol(month);
	dtPersian->day = (char)atol(day);
}






bool dateTime_isSolarYearLeapOrNot(int inputSolarYear) {
	bool isThisYearLeapOrNot = 0;// false;
	int persianLeapYears[11] = { 1399, 1403, 1408, 1412, 1416, 1420, 1424, 1428, 1432, 1436, 1441 };
	int i;
	for (i = 0; i < 12; i++) {
		if (inputSolarYear == persianLeapYears[i]) {
			isThisYearLeapOrNot = 1;// true;
			break;
		}
		else {
			continue;
		}
	}
	return isThisYearLeapOrNot;
}
int dateTime_getLeftDaysToEndOfSolarYear(DateTime *solarDateTime) {
#define NUMBER_OF_FARVARDIN_DAYS	31
#define	NUMBER_OF_ORDIBEHESHT_DAYS	31
#define	NUMBER_OF_KHORDAD_DAYS		31
#define	NUMBER_OF_TIR_DAYS			31
#define	NUMBER_OF_MORDAD_DAYS		31
#define	NUMBER_OF_SHAHRIVAR_DAYS	31
#define	NUMBER_OF_MEHR_DAYS			30
#define	NUMBER_OF_ABAN_DAYS			30
#define	NUMBER_OF_AZAR_DAYS			30
#define	NUMBER_OF_DEY_DAYS			30
#define	NUMBER_OF_BAHMAN_DAYS		30
#define	NUMBER_OF_ESFAND_DAYS		29
	typedef enum {
		FARVARDIN = 1,
		ORDIBEHESHT = 2,
		KHORDAD = 3,
		TIR = 4,
		MORDAD = 5,
		SHAHRIVAR = 6,
		MEHR = 7,
		ABAN = 8,
		AZAR = 9,
		DEY = 10,
		BAHMAN = 11,
		ESFAND = 12
	} PersianMonths;
	int remainDaysToEndOfYear = 0;
	char isThisYearLeapOrNot = dateTime_isSolarYearLeapOrNot((*(solarDateTime)).year);
	//============================================================================================================	

	switch ((*(solarDateTime)).month) {
	case FARVARDIN:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_FARVARDIN_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_ORDIBEHESHT_DAYS)+
				(NUMBER_OF_KHORDAD_DAYS)+
				(NUMBER_OF_TIR_DAYS)+
				(NUMBER_OF_MORDAD_DAYS)+
				(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case ORDIBEHESHT:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_ORDIBEHESHT_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_KHORDAD_DAYS)+
				(NUMBER_OF_TIR_DAYS)+
				(NUMBER_OF_MORDAD_DAYS)+
				(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case KHORDAD:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_KHORDAD_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_TIR_DAYS)+
				(NUMBER_OF_MORDAD_DAYS)+
				(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case TIR:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_TIR_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_MORDAD_DAYS)+
				(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case MORDAD:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_MORDAD_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_SHAHRIVAR_DAYS)+
				(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case SHAHRIVAR:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_SHAHRIVAR_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_MEHR_DAYS)+
				(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case MEHR:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_MEHR_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_ABAN_DAYS)+
				(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case ABAN:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_ABAN_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_AZAR_DAYS)+
				(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);

	}
	break;
	case AZAR:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_AZAR_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_DEY_DAYS)+
				(NUMBER_OF_BAHMAN_DAYS)+
				(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);
	}
	break;
	case DEY:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_DEY_DAYS - (*(solarDateTime)).day)
			+
			(
			(NUMBER_OF_BAHMAN_DAYS)
				+
				((isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS))
				);
	}
	break;
	case BAHMAN:
	{
		remainDaysToEndOfYear =
			(NUMBER_OF_BAHMAN_DAYS - (*(solarDateTime)).day)
			+
			(
			(isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS)
				);
	}
	break;
	case ESFAND:
	{
		remainDaysToEndOfYear = ((isThisYearLeapOrNot ? 30 : NUMBER_OF_ESFAND_DAYS) - (*(solarDateTime)).day);
	}
	break;
	default:
		return -1;
	}
	return remainDaysToEndOfYear;
}
int dateTime_getSpentDaysFromStartOfSolarYear(DateTime *solarDateTime) {
#define NUMBER_OF_FARVARDIN_DAYS	31
#define	NUMBER_OF_ORDIBEHESHT_DAYS	31
#define	NUMBER_OF_KHORDAD_DAYS		31
#define	NUMBER_OF_TIR_DAYS			31
#define	NUMBER_OF_MORDAD_DAYS		31
#define	NUMBER_OF_SHAHRIVAR_DAYS	31
#define	NUMBER_OF_MEHR_DAYS			30
#define	NUMBER_OF_ABAN_DAYS			30
#define	NUMBER_OF_AZAR_DAYS			30
#define	NUMBER_OF_DEY_DAYS			30
#define	NUMBER_OF_BAHMAN_DAYS		30
#define	NUMBER_OF_ESFAND_DAYS		29
	typedef enum {
		FARVARDIN = 1,
		ORDIBEHESHT = 2,
		KHORDAD = 3,
		TIR = 4,
		MORDAD = 5,
		SHAHRIVAR = 6,
		MEHR = 7,
		ABAN = 8,
		AZAR = 9,
		DEY = 10,
		BAHMAN = 11,
		ESFAND = 12
	} PersianMonths;
	int leftDaysToEndOfYear = 0;
	char isThisYearLeapOrNot = dateTime_isSolarYearLeapOrNot((*(solarDateTime)).year);
	//============================================================================================================	

	switch ((*(solarDateTime)).month) {
	case FARVARDIN:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day;
	}
	break;
	case ORDIBEHESHT:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case KHORDAD:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case TIR:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case MORDAD:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case SHAHRIVAR:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case MEHR:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case ABAN:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case AZAR:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case DEY:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case BAHMAN:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_DEY_DAYS + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	case ESFAND:
	{
		leftDaysToEndOfYear = (*(solarDateTime)).day + NUMBER_OF_BAHMAN_DAYS + NUMBER_OF_DEY_DAYS + NUMBER_OF_AZAR_DAYS + NUMBER_OF_ABAN_DAYS + NUMBER_OF_MEHR_DAYS + NUMBER_OF_SHAHRIVAR_DAYS + NUMBER_OF_MORDAD_DAYS + NUMBER_OF_TIR_DAYS + NUMBER_OF_KHORDAD_DAYS + NUMBER_OF_ORDIBEHESHT_DAYS + NUMBER_OF_FARVARDIN_DAYS;
	}
	break;
	default:
		return -1;
	}
	return leftDaysToEndOfYear;
}
void dateTime_copyTimeFromGregorianToPersian(const DateTime *gregorianDateTime, DateTime *persianDateTime) {
	(*(persianDateTime)).hour = (*(gregorianDateTime)).hour;
	(*(persianDateTime)).minutes = (*(gregorianDateTime)).minutes;
	(*(persianDateTime)).seconds = (*(gregorianDateTime)).seconds;
}






int pv_km(int greg) {
	return ((greg / 400) + (greg / 4) - (greg / 100) + 2);
}

int pv_ki(int persian) {
	int y, y1, y2, y3, y4;
	y = (persian - 508);
	y1 = y / 128;
	y2 = y % 128;
	y3 = y2 / 33;
	y4 = y2 % 33;
	return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
}
int pv_rsm(int persian) {
	return pv_ki(persian - 1) - pv_km(persian + 620) + 355;
}
void dateTime_convertDateFromGregorianToPersian(DateTime *outputPersianDateTime, const DateTime *inputGregorianDateTime) {
	int mt[][12] = { { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 },{ 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 } };
	int it[12] = { 0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336 };
	int r;
	int r2;
	int r3;
	int i;
	DateTime dtGreg;
	memcpy(&dtGreg, inputGregorianDateTime, sizeof(dtGreg));

	outputPersianDateTime->year = dtGreg.year - 621;
	r = pv_rsm(outputPersianDateTime->year);
	r3 = dtGreg.day + mt[pv_km(dtGreg.year) - pv_km(dtGreg.year - 1)][dtGreg.month - 1];
	if (r3 > r) {
		r2 = r3 - r;
	}
	else {
		outputPersianDateTime->year = outputPersianDateTime->year - 1;
		r2 = r3 + 365 + pv_ki(outputPersianDateTime->year) - pv_ki(outputPersianDateTime->year - 1) - r;
	}
	for (i = 1; i <= 12 && !(r2 <= it[i - 1]); i++) {
		;
	}
	i--;

	outputPersianDateTime->day = r2 - it[i - 1];
	outputPersianDateTime->month = i;
	outputPersianDateTime->hour = dtGreg.hour;
	outputPersianDateTime->minutes = dtGreg.minutes;
	outputPersianDateTime->seconds = dtGreg.seconds;
	outputPersianDateTime->weekDay = dtGreg.weekDay;




}
int dateTime_compare(DateTime* dateTime1Address, DateTime* dateTime2Address) {
	char stringOfDateTime1[14 + 1];
	char stringOfDateTime2[14 + 1];
	strcpy(stringOfDateTime1, dateTime_toString(dateTime1Address, stringOfDateTime1, sizeof(stringOfDateTime1)));//convertDateTimeToString(dateTime1Address, stringOfDateTime1);
	strcpy(stringOfDateTime2, dateTime_toString(dateTime2Address, stringOfDateTime2, sizeof(stringOfDateTime2)));//convertDateTimeToString(dateTime2Address, stringOfDateTime2);
	return strcmp(stringOfDateTime1, stringOfDateTime2);
}
int dateTime_getDayofYear(int Month, int day) {
	int days = 0;
	if (Month == 12) {
		days += (6 * 31) + (5 * 30);
	}
	else if (Month > 6) {
		days += 186;
		days += (Month - 7) * 30;
	}
	else {
		days += (Month - 1) * 31;
	}
	days += day;

	return days;
}

void dateTime_debug(bool debugLevel, const char* file, const char* function, long line, const char* title, const DateTime* thisDateTime) {
	char dateTimeString[14 + 1] = { 0 };
	//dateTime_toString(thisDateTime, dateTimeString, ARRAY_LENGTH(dateTimeString));
	dateTime_toStringInFormatYyyyMmDdHhMmSs((DateTime*)thisDateTime, dateTimeString, sizeof dateTimeString);
	debug_sendToPort(debugLevel, file, function, line, title, "%s", dateTimeString);
}

unsigned int dateTime_generateRandomNumberFromThisTime(const DateTime* dateTime) {
	return(unsigned int)
		(dateTime->year + dateTime->month + dateTime->day + dateTime->hour + dateTime->minutes + dateTime->seconds + dateTime->weekDay);
}




























int it[12] = { 0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336 };
int mt[][12] = { { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 },{ 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335 } };






int dateTime_convertToGregorianDate_ki(int shamsi) {
	int y;
	int y1;
	int y2;
	int y3;
	int y4;
	y = (shamsi - 508);
	y1 = y / 128;
	y2 = y % 128;
	y3 = y2 / 33;
	y4 = y2 % 33;
	return (y1 * 31 + y3 * 8 + (y4 / 4) - (y2 / 127) - (y4 / 32));
}

int dateTime_convertToGregorianDate_km(int milady) {
	return ((milady / 400) + (milady / 4) - (milady / 100) + 2);
}
int dateTime_convertToMiladiDate_rsm(int shamsi) {
	return dateTime_convertToGregorianDate_ki(shamsi - 1) - dateTime_convertToGregorianDate_km(shamsi + 620) + 355;
}
void dateTime_convertDateFromPersianToGregorian(DateTime* outputGregorianDateTime,const DateTime* inputPersianDateTime) {
	int r, r1, r2, i, mk;
	outputGregorianDateTime->year = inputPersianDateTime->year + 621;
	r = dateTime_convertToMiladiDate_rsm(inputPersianDateTime->year);
	r1 = inputPersianDateTime->day + it[inputPersianDateTime->month - 1];
	r2 = r + r1;
	mk = dateTime_convertToGregorianDate_km(outputGregorianDateTime->year) - dateTime_convertToGregorianDate_km(outputGregorianDateTime->year - 1);
	if (r2 > (365 + mk)) {
		outputGregorianDateTime->year = outputGregorianDateTime->year + 1;
		r2 = r2 - 365 + mk;
		mk = dateTime_convertToGregorianDate_km(outputGregorianDateTime->year) - dateTime_convertToGregorianDate_km(outputGregorianDateTime->year - 1);
	}
	for (i = 1; i <= 12 && r2 > mt[mk][i - 1]; i++);
	i--;
	outputGregorianDateTime->day = r2 - mt[mk][i - 1];
	outputGregorianDateTime->month = i;
}

unsigned char time_isEqual(const DateTime* const thisTime, const DateTime* const inputTime) {
	if (!thisTime && !inputTime)
		return 1;
	if ((!thisTime && inputTime) || (thisTime && !inputTime))
		return 0;
	if ((DateTime*)thisTime == (DateTime*)inputTime) {
		return 1;
	}
	return (
		(dateTime_getYear(thisTime) == dateTime_getYear(inputTime))
		&&
		(dateTime_getMonth(thisTime) == dateTime_getMonth(inputTime))
		&&
		(dateTime_getDay(thisTime) == dateTime_getDay(inputTime))
		&&
		(dateTime_getHours(thisTime) == dateTime_getHours(inputTime))
		&&
		(dateTime_getMinutes(thisTime) == dateTime_getMinutes(inputTime))
		&&
		(dateTime_getSecond(thisTime) == dateTime_getSecond(inputTime))
		&&
		(dateTime_getWeekDay(thisTime) == dateTime_getWeekDay(inputTime))
		);
}

void dateTime_copyTime(DateTime* thisTime, const DateTime* const inputTime) {
	if (!thisTime)
		return;
	if (!inputTime)
		return;
	if (dateTime_isValidDateTime(inputTime)) {
		memset(thisTime, 0, sizeof(DateTime));
		*thisTime = *inputTime;
	}
}



void dateTime_convertTimeToStringFormatHHMMSS(DateTime* thisDateTime, char* outputHhMmFormatString) {
	sprintf(outputHhMmFormatString, "%2.2d:%2.2d:%2.2d", thisDateTime->hour, thisDateTime->minutes, thisDateTime->seconds);
}















