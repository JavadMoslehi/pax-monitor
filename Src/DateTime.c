#include "../Inc/DateTime.h"
#include "../Inc/hps/hps_datetime.h"
#include "../Inc/Language.h"
#include "../Inc/Debug.h"
#include <string.h>

static void dt_to_hps(const DateTime *src, hps_datetime_t *dst) {
    dst->year    = (uint16_t)((src->year >= 0) ? src->year : 0);
    dst->month   = (uint8_t)src->month;
    dst->day     = (uint8_t)src->day;
    dst->hour    = (uint8_t)src->hour;
    dst->minute  = (uint8_t)src->minutes;
    dst->second  = (uint8_t)src->seconds;
    dst->weekday = (uint8_t)src->weekDay;
}

static void hps_to_dt(const hps_datetime_t *src, DateTime *dst) {
    dst->year    = (short int)src->year;
    dst->month   = (char)src->month;
    dst->day     = (char)src->day;
    dst->hour    = (char)src->hour;
    dst->minutes = (char)src->minute;
    dst->seconds = (char)src->second;
    dst->weekDay = (char)src->weekday;
}

unsigned char dateTime_isValidYear(int year) {
    return hps_dt_is_valid_year((int32_t)year) ? 1u : 0u;
}

unsigned char dateTime_isValidMonth(int month) {
    return hps_dt_is_valid_month((int32_t)month) ? 1u : 0u;
}

unsigned char dateTime_isValidDay(int day) {
    return hps_dt_is_valid_day((int32_t)day) ? 1u : 0u;
}

unsigned char dateTime_isValidHour(int hour) {
    return hps_dt_is_valid_hour((int32_t)hour) ? 1u : 0u;
}

unsigned char dateTime_isValidMinute(int minute) {
    return hps_dt_is_valid_minute((int32_t)minute) ? 1u : 0u;
}

unsigned char dateTime_isValidSecond(int second) {
    return hps_dt_is_valid_second((int32_t)second) ? 1u : 0u;
}

unsigned char dateTime_isValidWeekDay(int dayOfWeek) {
    return hps_dt_is_valid_weekday((int32_t)dayOfWeek) ? 1u : 0u;
}

unsigned char dateTime_isValidDateTime(const DateTime *const thisTime) {
    if (!thisTime) return 0u;
    return (unsigned char)(
        dateTime_isValidYear(dateTime_getYear(thisTime)) &&
        dateTime_isValidMonth(dateTime_getMonth(thisTime)) &&
        dateTime_isValidDay(dateTime_getDay(thisTime)) &&
        dateTime_isValidHour(dateTime_getHours(thisTime)) &&
        dateTime_isValidMinute(dateTime_getMinutes(thisTime)) &&
        dateTime_isValidSecond(dateTime_getSecond(thisTime)) &&
        dateTime_isValidWeekDay(dateTime_getWeekDay(thisTime))
    );
}

uint64_t dateTime_toEpoc(const DateTime *const thisDateTime) {
    hps_datetime_t hdt;
    if (!thisDateTime) return 0u;
    dt_to_hps(thisDateTime, &hdt);
    return hps_dt_to_epoch(&hdt);
}

void dateTime_setYear(DateTime *thisDateTime, short int year) {
    if (!thisDateTime) return;
    if (dateTime_isValidYear(year)) {
        thisDateTime->year = year;
    }
}

short int dateTime_getYear(const DateTime *const thisDateTime) {
    if (!thisDateTime) return -1;
    return thisDateTime->year;
}

void dateTime_setMonth(DateTime *thisDateTime, char month) {
    if (!thisDateTime) return;
    if (dateTime_isValidMonth(month)) {
        thisDateTime->month = month;
    }
}

char dateTime_getMonth(const DateTime *const thisDateTime) {
    if (!thisDateTime) return -1;
    return thisDateTime->month;
}

void dateTime_setDay(DateTime *thisDateTime, char day) {
    if (!thisDateTime) return;
    if (dateTime_isValidDay(day)) {
        thisDateTime->day = day;
    }
}

char dateTime_getDay(const DateTime *const thisDateTime) {
    if (!thisDateTime) return -1;
    return thisDateTime->day;
}

void dateTime_setHours(DateTime *thisDateTime, char hours) {
    if (!thisDateTime) return;
    if (dateTime_isValidHour(hours)) {
        thisDateTime->hour = hours;
    }
}

char dateTime_getHours(const DateTime *const thisDateTime) {
    if (!thisDateTime) return -1;
    return thisDateTime->hour;
}

void dateTime_setMinutes(DateTime *thisDateTime, char minutes) {
    if (!thisDateTime) return;
    if (dateTime_isValidMinute(minutes)) {
        thisDateTime->minutes = minutes;
    }
}

char dateTime_getMinutes(const DateTime *const thisDateTime) {
    if (!thisDateTime) return -1;
    return thisDateTime->minutes;
}

void dateTime_setSecond(DateTime *thisDateTime, char second) {
    if (!thisDateTime) return;
    if (dateTime_isValidSecond(second)) {
        thisDateTime->seconds = second;
    }
}

char dateTime_getSecond(const DateTime *const thisDateTime) {
    if (!thisDateTime) return -1;
    return thisDateTime->seconds;
}

void dateTime_setWeekDay(DateTime *thisDateTime, char weekDay) {
    if (!thisDateTime) return;
    if (dateTime_isValidDay(weekDay)) {
        thisDateTime->weekDay = weekDay;
    }
}

char dateTime_getWeekDay(const DateTime *const thisDateTime) {
    if (!thisDateTime) return -1;
    return thisDateTime->weekDay;
}

char *dateTime_getStringOfWeekDay(DateTime *thisDateTime) {
    bool is_fa = lang_is_persian();
    if (!thisDateTime) return (char *)"";
    switch (thisDateTime->weekDay) {
    case WEEK_DAY_MONDAY:    return (char *)(is_fa ? "دوشنبه"   : "Monday");
    case WEEK_DAY_TUESDAY:   return (char *)(is_fa ? "سه‌شنبه"  : "Tuesday");
    case WEEK_DAY_WEDNESDAY: return (char *)(is_fa ? "چهارشنبه" : "Wednesday");
    case WEEK_DAY_THURSDAY:  return (char *)(is_fa ? "پنج‌شنبه" : "Thursday");
    case WEEK_DAY_FRIDAY:    return (char *)(is_fa ? "جمعه"     : "Friday");
    case WEEK_DAY_SATURDAY:  return (char *)(is_fa ? "شنبه"     : "Saturday");
    case WEEK_DAY_SUNDAY:    return (char *)(is_fa ? "یکشنبه"   : "Sunday");
    default:                 return (char *)"";
    }
}

char *dateTime_toStringInFormatYyyyMmDdHhMmSs(const DateTime *const thisDateTime, char *outputString, int outputStringTotalCapacity) {
    hps_datetime_t hdt;
    if (!thisDateTime || !outputString || outputStringTotalCapacity < 15) {
        return outputString ? outputString : NULL;
    }
    memset(outputString, 0, (size_t)outputStringTotalCapacity);
    dt_to_hps(thisDateTime, &hdt);
    hps_dt_format_compact(&hdt, outputString, (size_t)outputStringTotalCapacity);
    return outputString;
}

char *dateTime_toString(DateTime *thisDateTime, char charArray[], int lengthOfCharArray) {
    char temporary[15] = { 0 };
    hps_datetime_t hdt;
    if (!thisDateTime || !charArray || lengthOfCharArray <= 0) {
        return charArray;
    }
    dt_to_hps(thisDateTime, &hdt);
    hps_dt_format_compact(&hdt, temporary, sizeof(temporary));
    if (strlen(charArray) != 0) {
        memset(charArray, 0, (size_t)lengthOfCharArray);
    }
    strncpy(charArray, temporary, (size_t)(lengthOfCharArray - 1));
    charArray[lengthOfCharArray - 1] = '\0';
    return charArray;
}

void dateTime_convertTimeToString(DateTime *thisDateTime, char *outputHhMmFormatString) {
    hps_datetime_t hdt;
    if (!thisDateTime || !outputHhMmFormatString) return;
    dt_to_hps(thisDateTime, &hdt);
    hps_dt_format_time_hm_compact(&hdt, outputHhMmFormatString, 5u);
}

void dateTime_convertTimeToStringFormatHHMM(DateTime *thisDateTime, char *outputHhMmFormatString) {
    hps_datetime_t hdt;
    if (!thisDateTime || !outputHhMmFormatString) return;
    dt_to_hps(thisDateTime, &hdt);
    hps_dt_format_time_hm_colon(&hdt, outputHhMmFormatString, 6u);
}

void dateTime_convertTimeToStringFormatHHMMSS(DateTime *thisDateTime, char *outputHhMmFormatString) {
    hps_datetime_t hdt;
    if (!thisDateTime || !outputHhMmFormatString) return;
    dt_to_hps(thisDateTime, &hdt);
    hps_dt_format_time_colon(&hdt, outputHhMmFormatString, 9u);
}

void dateTime_convertDateToString(DateTime *thisDateTime, char *outputDateString) {
    hps_datetime_t hdt;
    if (!thisDateTime || !outputDateString) return;
    dt_to_hps(thisDateTime, &hdt);
    hps_dt_format_date_compact(&hdt, outputDateString, 9u);
}

void dateTime_convertDateToStringFormatYYMMDD(DateTime *thisDateTime, char *outputYyMmDdFormatString) {
    hps_datetime_t hdt;
    if (!thisDateTime || !outputYyMmDdFormatString) return;
    dt_to_hps(thisDateTime, &hdt);
    hps_dt_format_date_dot(&hdt, outputYyMmDdFormatString, 11u);
}

void dateTime_convertHHMMStringTimeToDateTime(DateTime *outputDateTime, char inputHhMmFormatString[]) {
    hps_datetime_t hdt;
    if (!outputDateTime || !inputHhMmFormatString) return;
    memset(&hdt, 0, sizeof(hdt));
    if (hps_dt_parse_hhmm(inputHhMmFormatString, &hdt) == HPS_OK) {
        outputDateTime->hour    = (char)hdt.hour;
        outputDateTime->minutes = (char)hdt.minute;
    }
}

DateTime *dateTime_convertStringToDateTime(DateTime *outputDateTime, char *inputYyMmDdHhMmSsString) {
    hps_datetime_t hdt;
    if (!outputDateTime || !inputYyMmDdHhMmSsString) return outputDateTime;
    memset(&hdt, 0, sizeof(hdt));
    if (hps_dt_parse_compact(inputYyMmDdHhMmSsString, &hdt) == HPS_OK) {
        hps_to_dt(&hdt, outputDateTime);
    }
    return outputDateTime;
}

void dateTime_convertStringShamsiToMiladi(char date[], DateTime *dtPersian) {
    hps_datetime_t hdt;
    if (!date || !dtPersian) return;
    memset(&hdt, 0, sizeof(hdt));
    if (hps_dt_parse_jalali_date(date, &hdt) == HPS_OK) {
        dtPersian->year  = (short int)hdt.year;
        dtPersian->month = (char)hdt.month;
        dtPersian->day   = (char)hdt.day;
    }
}

bool dateTime_isSolarYearLeapOrNot(int inputSolarYear) {
    if (inputSolarYear < 0 || inputSolarYear > 65535) return false;
    return hps_dt_is_leap_jalali((uint16_t)inputSolarYear);
}

int dateTime_getLeftDaysToEndOfSolarYear(DateTime *solarDateTime) {
    hps_datetime_t hdt;
    if (!solarDateTime) return -1;
    dt_to_hps(solarDateTime, &hdt);
    return (int)hps_dt_solar_days_left(&hdt);
}

int dateTime_getSpentDaysFromStartOfSolarYear(DateTime *solarDateTime) {
    if (!solarDateTime) return -1;
    return (int)hps_dt_solar_day_of_year((uint8_t)solarDateTime->month, (uint8_t)solarDateTime->day);
}

void dateTime_copyTimeFromGregorianToPersian(const DateTime *gregorianDateTime, DateTime *persianDateTime) {
    if (!gregorianDateTime || !persianDateTime) return;
    persianDateTime->hour    = gregorianDateTime->hour;
    persianDateTime->minutes = gregorianDateTime->minutes;
    persianDateTime->seconds = gregorianDateTime->seconds;
}

void dateTime_convertDateFromGregorianToPersian(DateTime *outputPersianDateTime, const DateTime *inputGregorianDateTime) {
    hps_datetime_t greg, jalali;
    if (!outputPersianDateTime || !inputGregorianDateTime) return;
    dt_to_hps(inputGregorianDateTime, &greg);
    if (hps_dt_gregorian_to_jalali(&greg, &jalali) == HPS_OK) {
        hps_to_dt(&jalali, outputPersianDateTime);
    }
}

void dateTime_convertDateFromPersianToGregorian(DateTime *outputGregorianDateTime, const DateTime *inputPersianDateTime) {
    hps_datetime_t jalali, greg;
    if (!outputGregorianDateTime || !inputPersianDateTime) return;
    dt_to_hps(inputPersianDateTime, &jalali);
    if (hps_dt_jalali_to_gregorian(&jalali, &greg) == HPS_OK) {
        outputGregorianDateTime->year  = (short int)greg.year;
        outputGregorianDateTime->month = (char)greg.month;
        outputGregorianDateTime->day   = (char)greg.day;
    }
}

int dateTime_compare(DateTime *dateTime1Address, DateTime *dateTime2Address) {
    hps_datetime_t a, b;
    if (!dateTime1Address || !dateTime2Address) return 0;
    dt_to_hps(dateTime1Address, &a);
    dt_to_hps(dateTime2Address, &b);
    return (int)hps_dt_compare(&a, &b);
}

int dateTime_getDayofYear(int Month, int day) {
    if (Month < 1 || Month > 12 || day < 1 || day > 31) return 0;
    return (int)hps_dt_solar_day_of_year((uint8_t)Month, (uint8_t)day);
}

void dateTime_debug(bool debugLevel, const char *file, const char *function, long line, const char *title, const DateTime *thisDateTime) {
    char dateTimeString[15] = { 0 };
    dateTime_toStringInFormatYyyyMmDdHhMmSs(thisDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToPort(debugLevel, file, function, line, title, "%s", dateTimeString);
}

unsigned int dateTime_generateRandomNumberFromThisTime(const DateTime *dateTime) {
    hps_datetime_t hdt;
    if (!dateTime) return 0u;
    dt_to_hps(dateTime, &hdt);
    return (unsigned int)hps_dt_random_seed(&hdt);
}

unsigned char time_isEqual(const DateTime *const thisTime, const DateTime *const inputTime) {
    hps_datetime_t a, b;
    if (!thisTime && !inputTime) return 1u;
    if (!thisTime || !inputTime) return 0u;
    if (thisTime == inputTime) return 1u;
    dt_to_hps(thisTime, &a);
    dt_to_hps(inputTime, &b);
    return hps_dt_equals(&a, &b) ? 1u : 0u;
}

void dateTime_copyTime(DateTime *thisTime, const DateTime *const inputTime) {
    if (!thisTime || !inputTime) return;
    if (dateTime_isValidDateTime(inputTime)) {
        memset(thisTime, 0, sizeof(DateTime));
        *thisTime = *inputTime;
    }
}
