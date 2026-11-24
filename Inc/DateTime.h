#ifndef _DATE_TIME_H
#define _DATE_TIME_H
//=============================================================================================================
#include <stdbool.h>

//#include "../Inc/Common.h"

//=============================================================================================================
//===================================================================================================================================================================
#define DATE_TIME_CLOCKS_PER_SEC  ((uint64_t)1000)
//===================================================================================================================================================================
#define DATE_TIME_EPOC_MINUTE						60
#define DATE_TIME_EPOC_HOUR							3600
#define DATE_TIME_EPOC_DAY							86400
#define DATE_TIME_EPOC_WEEK							604800
#define DATE_TIME_EPOC_MONTH						2629743
#define DATE_TIME_EPOC_YEAR							31556926
//===================================================================================================================================================================
#define DATE_TIME_MINUTES_TO_SECONDS(minutes)		((uint64_t)(minutes			* 		DATE_TIME_EPOC_MINUTE))
#define DATE_TIME_HOURS_TO_SECONDS(hours)			((uint64_t)(hours			* 		DATE_TIME_EPOC_HOUR))
#define DATE_TIME_DAYS_TO_SECONDS(days)				((uint64_t)(days			* 		DATE_TIME_EPOC_DAY))
#define DATE_TIME_WEEKS_TO_SECONDS(weeks)			((uint64_t)(weeks			* 		DATE_TIME_EPOC_WEEK))
#define DATE_TIME_MONTHS_TO_SECONDS(months)			((uint64_t)(months			* 		DATE_TIME_EPOC_MONTH))
#define DATE_TIME_YEARS_TO_SECONDS(years)			((uint64_t)(years			*		DATE_TIME_EPOC_YEAR))
//===================================================================================================================================================================
#define DATE_TIME_CLOCKS_TO_SECONDS(clocks)			(((double)clocks)			/		DATE_TIME_CLOCKS_PER_SEC)
#define DATE_TIME_SECONDS_TO_MINUTES(seconds)		(((double)seconds)			/ 		DATE_TIME_EPOC_MINUTE)
#define DATE_TIME_SECONDS_TO_HOURS(seconds)			(((double)seconds)			/ 		DATE_TIME_EPOC_HOUR)
#define DATE_TIME_SECONDS_TO_DAYS(seconds)			(((double)seconds)			/ 		DATE_TIME_EPOC_DAY)
#define DATE_TIME_SECONDS_TO_WEEKS(seconds)			(((double)seconds)			/ 		DATE_TIME_EPOC_WEEK)
#define DATE_TIME_SECONDS_TO_MONTHS(seconds)		(((double)seconds)			/ 		DATE_TIME_EPOC_MONTH)
#define DATE_TIME_SECONDS_TO_YEARS(seconds)			(((double)seconds)			/ 		DATE_TIME_EPOC_YEAR)
//===================================================================================================================================================================
#define DATE_TIME_ZONE_GMT_TO_LOCAL_TIME(hours, minutes, seconds)				((uint64_t)((hours * DATE_TIME_EPOC_HOUR) + (minutes * DATE_TIME_EPOC_MINUTE) + (seconds)))
//=============================================================================================================
typedef enum {
	SYSTEM_TIME,
	Report_TIME
}Time_type;
typedef enum {
	WEEK_DAY_MONDAY = 1,
	WEEK_DAY_TUESDAY = 2,
	WEEK_DAY_WEDNESDAY = 3,
	WEEK_DAY_THURSDAY = 4,
	WEEK_DAY_FRIDAY = 5,
	WEEK_DAY_SATURDAY = 6,
	WEEK_DAY_SUNDAY = 7,
} WeekDay;
typedef struct {
	short int year;
	char month;
	char day;
	char hour;
	char minutes;
	char seconds;
	char weekDay;
} DateTime;

//===============================================================================================================================================
unsigned char dateTime_isValidYear(int year);
unsigned char dateTime_isValidMonth(int month);
unsigned char dateTime_isValidDay(int day);
unsigned char dateTime_isValidHour(int hour);
unsigned char dateTime_isValidMinute(int minute);
unsigned char dateTime_isValidSecond(int second);
unsigned char dateTime_isValidWeekDay(int dayOfWeek);
unsigned char dateTime_isValidDateTime(const DateTime* const thisTime);
//=============================================================================================================
void dateTime_setYear(DateTime* thisDateTime, short int year);
short int dateTime_getYear(const DateTime* const thisDateTime);
void dateTime_setMonth(DateTime* thisDateTime, char month);
char dateTime_getMonth(const DateTime* const thisDateTime);
void dateTime_setDay(DateTime* thisDateTime, char day);
char dateTime_getDay(const DateTime* const thisDateTime);
void dateTime_setHours(DateTime* thisDateTime, char hours);
char dateTime_getHours(const DateTime* const thisDateTime);
void dateTime_setMinutes(DateTime* thisDateTime, char minutes);
char dateTime_getMinutes(const DateTime* const thisDateTime);
void dateTime_setSecond(DateTime* thisDateTime, char second);
char dateTime_getSecond(const DateTime* const thisDateTime);
void dateTime_setWeekDay(DateTime* thisDateTime, char weekDay);
char dateTime_getWeekDay(const DateTime* const thisDateTime);
char* dateTime_getStringOfWeekDay(DateTime *thisDateTime);
char* dateTime_toStringInFormatYyyyMmDdHhMmSs(const DateTime* const thisDateTime, char* outputString, int outputStringTotalCapacity);
char* dateTime_toString(DateTime* thisDateTime, char charArray[], int lengthOfCharArray);

unsigned int dateTime_generateRandomNumberFromThisTime(const DateTime* dateTime);

void dateTime_convertTimeToString(DateTime* thisDateTime, char* outputHhMmFormatString);
void dateTime_convertTimeToStringFormatHHMM(DateTime* thisDateTime, char* outputHhMmFormatString);
void dateTime_convertDateToString(DateTime* thisDateTime, char* outputDateString);
void dateTime_convertDateToStringFormatYYMMDD(DateTime* thisDateTime, char* outputYyMmDdFormatString);

void dateTime_convertHHMMStringTimeToDateTime(DateTime* outputDateTime, char inputHhMmFormatString[]);
DateTime* dateTime_convertStringToDateTime(DateTime* outputDateTime, char* inputYyMmDdHhMmSsString);
void dateTime_convertStringShamsiToMiladi(char date[], DateTime* dtPersian);


bool dateTime_isSolarYearLeapOrNot(int inputSolarYear);
int dateTime_getLeftDaysToEndOfSolarYear(DateTime *solarDateTime);
int dateTime_getSpentDaysFromStartOfSolarYear(DateTime *solarDateTime);
void dateTime_copyTimeFromGregorianToPersian(const DateTime *gregorianDateTime, DateTime *persianDateTime);
void dateTime_debug(bool debugLevel, const char* file, const char* function, long line, const char* title, const DateTime* thisDateTime);
void dateTime_convertDateFromGregorianToPersian(DateTime *outputPersianDateTime, const DateTime *inputGregorianDateTime);
void dateTime_convertDateFromPersianToGregorian(DateTime* outputGregorianDateTime,const DateTime* inputPersianDateTime);
int dateTime_compare(DateTime* dateTime1Address, DateTime* dateTime2Address);
int dateTime_getDayofYear(int Month, int day);
unsigned char time_isEqual(const DateTime* const thisTime, const DateTime* const inputTime);
void dateTime_convertTimeToStringFormatHHMMSS(DateTime* thisDateTime, char* outputHhMmFormatString);
//=============================================================================================================
#endif

