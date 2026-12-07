#ifndef _DATE_TIME_H
#define _DATE_TIME_H

/*
 * DateTime.h -- Header-only static inline adapter over Inc/hps/time/hps_datetime.h.
 * Zero separate .c translation unit required.
 */

#include <stdbool.h>
#include <string.h>
#include "hps/time/hps_datetime.h"
#include "app/language.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DATE_TIME_CLOCKS_PER_SEC  ((uint64_t)1000)

#define DATE_TIME_EPOC_MINUTE   60
#define DATE_TIME_EPOC_HOUR     3600
#define DATE_TIME_EPOC_DAY      86400
#define DATE_TIME_EPOC_WEEK     604800
#define DATE_TIME_EPOC_MONTH    2629743
#define DATE_TIME_EPOC_YEAR     31556926

#define DATE_TIME_MINUTES_TO_SECONDS(minutes)   ((uint64_t)((minutes) * DATE_TIME_EPOC_MINUTE))
#define DATE_TIME_HOURS_TO_SECONDS(hours)       ((uint64_t)((hours)   * DATE_TIME_EPOC_HOUR))
#define DATE_TIME_DAYS_TO_SECONDS(days)         ((uint64_t)((days)    * DATE_TIME_EPOC_DAY))
#define DATE_TIME_WEEKS_TO_SECONDS(weeks)       ((uint64_t)((weeks)   * DATE_TIME_EPOC_WEEK))
#define DATE_TIME_MONTHS_TO_SECONDS(months)     ((uint64_t)((months)  * DATE_TIME_EPOC_MONTH))
#define DATE_TIME_YEARS_TO_SECONDS(years)       ((uint64_t)((years)   * DATE_TIME_EPOC_YEAR))

#define DATE_TIME_CLOCKS_TO_SECONDS(clocks)     (((double)(clocks))  / DATE_TIME_CLOCKS_PER_SEC)
#define DATE_TIME_SECONDS_TO_MINUTES(seconds)   (((double)(seconds)) / DATE_TIME_EPOC_MINUTE)
#define DATE_TIME_SECONDS_TO_HOURS(seconds)     (((double)(seconds)) / DATE_TIME_EPOC_HOUR)
#define DATE_TIME_SECONDS_TO_DAYS(seconds)      (((double)(seconds)) / DATE_TIME_EPOC_DAY)
#define DATE_TIME_SECONDS_TO_WEEKS(seconds)     (((double)(seconds)) / DATE_TIME_EPOC_WEEK)
#define DATE_TIME_SECONDS_TO_MONTHS(seconds)    (((double)(seconds)) / DATE_TIME_EPOC_MONTH)
#define DATE_TIME_SECONDS_TO_YEARS(seconds)     (((double)(seconds)) / DATE_TIME_EPOC_YEAR)

#define DATE_TIME_ZONE_GMT_TO_LOCAL_TIME(hours, minutes, seconds)     ((uint64_t)(((hours) * DATE_TIME_EPOC_HOUR) + ((minutes) * DATE_TIME_EPOC_MINUTE) + (seconds)))

typedef enum {
    SYSTEM_TIME,
    Report_TIME
} Time_type;

typedef enum {
    WEEK_DAY_MONDAY    = 1,
    WEEK_DAY_TUESDAY   = 2,
    WEEK_DAY_WEDNESDAY = 3,
    WEEK_DAY_THURSDAY  = 4,
    WEEK_DAY_FRIDAY    = 5,
    WEEK_DAY_SATURDAY  = 6,
    WEEK_DAY_SUNDAY    = 7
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

static inline void dateTime_toHps(const DateTime *src, hps_datetime_t *dst) {
    dst->year    = (uint16_t)((src->year >= 0) ? src->year : 0);
    dst->month   = (uint8_t)src->month;
    dst->day     = (uint8_t)src->day;
    dst->hour    = (uint8_t)src->hour;
    dst->minute  = (uint8_t)src->minutes;
    dst->second  = (uint8_t)src->seconds;
    dst->weekday = (uint8_t)src->weekDay;
}

static inline void dateTime_fromHps(const hps_datetime_t *src, DateTime *dst) {
    dst->year    = (short int)src->year;
    dst->month   = (char)src->month;
    dst->day     = (char)src->day;
    dst->hour    = (char)src->hour;
    dst->minutes = (char)src->minute;
    dst->seconds = (char)src->second;
    dst->weekDay = (char)src->weekday;
}

static inline unsigned char dateTime_isValidYear(int year)       { return hps_dt_is_valid_year((int32_t)year) ? 1u : 0u; }
static inline unsigned char dateTime_isValidMonth(int month)     { return hps_dt_is_valid_month((int32_t)month) ? 1u : 0u; }
static inline unsigned char dateTime_isValidDay(int day)         { return hps_dt_is_valid_day((int32_t)day) ? 1u : 0u; }
static inline unsigned char dateTime_isValidHour(int hour)       { return hps_dt_is_valid_hour((int32_t)hour) ? 1u : 0u; }
static inline unsigned char dateTime_isValidMinute(int minute)   { return hps_dt_is_valid_minute((int32_t)minute) ? 1u : 0u; }
static inline unsigned char dateTime_isValidSecond(int second)   { return hps_dt_is_valid_second((int32_t)second) ? 1u : 0u; }
static inline unsigned char dateTime_isValidWeekDay(int dayOfWeek) { return hps_dt_is_valid_weekday((int32_t)dayOfWeek) ? 1u : 0u; }

static inline short int dateTime_getYear(const DateTime *const dt)    { return dt ? dt->year : -1; }
static inline char      dateTime_getMonth(const DateTime *const dt)   { return dt ? dt->month : -1; }
static inline char      dateTime_getDay(const DateTime *const dt)     { return dt ? dt->day : -1; }
static inline char      dateTime_getHours(const DateTime *const dt)   { return dt ? dt->hour : -1; }
static inline char      dateTime_getMinutes(const DateTime *const dt) { return dt ? dt->minutes : -1; }
static inline char      dateTime_getSecond(const DateTime *const dt)  { return dt ? dt->seconds : -1; }
static inline char      dateTime_getWeekDay(const DateTime *const dt) { return dt ? dt->weekDay : -1; }

static inline void dateTime_setYear(DateTime *dt, short int year)   { if (dt && dateTime_isValidYear(year))     dt->year = year; }
static inline void dateTime_setMonth(DateTime *dt, char month)      { if (dt && dateTime_isValidMonth(month))   dt->month = month; }
static inline void dateTime_setDay(DateTime *dt, char day)          { if (dt && dateTime_isValidDay(day))       dt->day = day; }
static inline void dateTime_setHours(DateTime *dt, char hours)      { if (dt && dateTime_isValidHour(hours))    dt->hour = hours; }
static inline void dateTime_setMinutes(DateTime *dt, char minutes)  { if (dt && dateTime_isValidMinute(minutes))dt->minutes = minutes; }
static inline void dateTime_setSecond(DateTime *dt, char second)    { if (dt && dateTime_isValidSecond(second)) dt->seconds = second; }
static inline void dateTime_setWeekDay(DateTime *dt, char weekDay)  { if (dt && dateTime_isValidDay(weekDay))   dt->weekDay = weekDay; }

static inline unsigned char dateTime_isValidDateTime(const DateTime *const t) {
    if (!t) return 0u;
    return (unsigned char)(
        dateTime_isValidYear(t->year) && dateTime_isValidMonth(t->month) &&
        dateTime_isValidDay(t->day) && dateTime_isValidHour(t->hour) &&
        dateTime_isValidMinute(t->minutes) && dateTime_isValidSecond(t->seconds) &&
        dateTime_isValidWeekDay(t->weekDay));
}

static inline uint64_t dateTime_toEpoc(const DateTime *const dt) {
    hps_datetime_t hdt;
    if (!dt) return 0u;
    dateTime_toHps(dt, &hdt);
    return hps_dt_to_epoch(&hdt);
}

static inline char *dateTime_getStringOfWeekDay(DateTime *dt) {
    bool is_fa = lang_is_persian();
    if (!dt) return (char *)"";
    switch (dt->weekDay) {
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

static inline char *dateTime_toStringInFormatYyyyMmDdHhMmSs(const DateTime *const dt, char *out, int cap) {
    hps_datetime_t hdt;
    if (!dt || !out || cap < 15) return out ? out : NULL;
    memset(out, 0, (size_t)cap);
    dateTime_toHps(dt, &hdt);
    hps_dt_format_compact(&hdt, out, (size_t)cap);
    return out;
}

static inline char *dateTime_toString(DateTime *dt, char arr[], int len) {
    char tmp[15] = { 0 };
    hps_datetime_t hdt;
    if (!dt || !arr || len <= 0) return arr;
    dateTime_toHps(dt, &hdt);
    hps_dt_format_compact(&hdt, tmp, sizeof(tmp));
    memset(arr, 0, (size_t)len);
    strncpy(arr, tmp, (size_t)(len - 1));
    arr[len - 1] = '\0';
    return arr;
}

static inline unsigned int dateTime_generateRandomNumberFromThisTime(const DateTime *dt) {
    hps_datetime_t hdt;
    if (!dt) return 0u;
    dateTime_toHps(dt, &hdt);
    return (unsigned int)hps_dt_random_seed(&hdt);
}

static inline void dateTime_convertTimeToString(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    dateTime_toHps(dt, &hdt);
    hps_dt_format_time_hm_compact(&hdt, out, 5u);
}

static inline void dateTime_convertTimeToStringFormatHHMM(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    dateTime_toHps(dt, &hdt);
    hps_dt_format_time_hm_colon(&hdt, out, 6u);
}

static inline void dateTime_convertTimeToStringFormatHHMMSS(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    dateTime_toHps(dt, &hdt);
    hps_dt_format_time_colon(&hdt, out, 9u);
}

static inline void dateTime_convertDateToString(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    dateTime_toHps(dt, &hdt);
    hps_dt_format_date_compact(&hdt, out, 9u);
}

static inline void dateTime_convertDateToStringFormatYYMMDD(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    dateTime_toHps(dt, &hdt);
    hps_dt_format_date_dot(&hdt, out, 11u);
}

static inline void dateTime_convertHHMMStringTimeToDateTime(DateTime *out, char in[]) {
    hps_datetime_t hdt;
    if (!out || !in) return;
    memset(&hdt, 0, sizeof(hdt));
    if (hps_dt_parse_hhmm(in, &hdt) == HPS_OK) {
        out->hour    = (char)hdt.hour;
        out->minutes = (char)hdt.minute;
    }
}

static inline DateTime *dateTime_convertStringToDateTime(DateTime *out, char *in) {
    hps_datetime_t hdt;
    if (!out || !in) return out;
    memset(&hdt, 0, sizeof(hdt));
    if (hps_dt_parse_compact(in, &hdt) == HPS_OK) {
        dateTime_fromHps(&hdt, out);
    }
    return out;
}

static inline void dateTime_convertStringShamsiToMiladi(char date[], DateTime *dtPersian) {
    hps_datetime_t hdt;
    if (!date || !dtPersian) return;
    memset(&hdt, 0, sizeof(hdt));
    if (hps_dt_parse_jalali_date(date, &hdt) == HPS_OK) {
        dtPersian->year  = (short int)hdt.year;
        dtPersian->month = (char)hdt.month;
        dtPersian->day   = (char)hdt.day;
    }
}

static inline bool dateTime_isSolarYearLeapOrNot(int yr) {
    if (yr < 0 || yr > 65535) return false;
    return hps_dt_is_leap_jalali((uint16_t)yr);
}

static inline int dateTime_getLeftDaysToEndOfSolarYear(DateTime *dt) {
    hps_datetime_t hdt;
    if (!dt) return -1;
    dateTime_toHps(dt, &hdt);
    return (int)hps_dt_solar_days_left(&hdt);
}

static inline int dateTime_getSpentDaysFromStartOfSolarYear(DateTime *dt) {
    if (!dt) return -1;
    return (int)hps_dt_solar_day_of_year((uint8_t)dt->month, (uint8_t)dt->day);
}

static inline void dateTime_copyTimeFromGregorianToPersian(const DateTime *g, DateTime *p) {
    if (!g || !p) return;
    p->hour = g->hour; p->minutes = g->minutes; p->seconds = g->seconds;
}

static inline void dateTime_convertDateFromGregorianToPersian(DateTime *outP, const DateTime *inG) {
    hps_datetime_t g, j;
    if (!outP || !inG) return;
    dateTime_toHps(inG, &g);
    if (hps_dt_gregorian_to_jalali(&g, &j) == HPS_OK) dateTime_fromHps(&j, outP);
}

static inline void dateTime_convertDateFromPersianToGregorian(DateTime *outG, const DateTime *inP) {
    hps_datetime_t j, g;
    if (!outG || !inP) return;
    dateTime_toHps(inP, &j);
    if (hps_dt_jalali_to_gregorian(&j, &g) == HPS_OK) {
        outG->year = (short int)g.year; outG->month = (char)g.month; outG->day = (char)g.day;
    }
}

static inline int dateTime_compare(DateTime *a, DateTime *b) {
    hps_datetime_t ha, hb;
    if (!a || !b) return 0;
    dateTime_toHps(a, &ha); dateTime_toHps(b, &hb);
    return (int)hps_dt_compare(&ha, &hb);
}

static inline int dateTime_getDayofYear(int Month, int day) {
    if (Month < 1 || Month > 12 || day < 1 || day > 31) return 0;
    return (int)hps_dt_solar_day_of_year((uint8_t)Month, (uint8_t)day);
}

static inline unsigned char time_isEqual(const DateTime *const a, const DateTime *const b) {
    hps_datetime_t ha, hb;
    if (!a && !b) return 1u;
    if (!a || !b) return 0u;
    if (a == b) return 1u;
    dateTime_toHps(a, &ha); dateTime_toHps(b, &hb);
    return hps_dt_equals(&ha, &hb) ? 1u : 0u;
}

static inline void dateTime_copyTime(DateTime *dst, const DateTime *const src) {
    if (!dst || !src) return;
    if (dateTime_isValidDateTime(src)) *dst = *src;
}

#define dateTime_debug(debugLevel, file, function, line, title, thisDateTime) ((void)0)

#ifdef __cplusplus
}
#endif


typedef struct {
    DateTime start;
    DateTime end;
} IntervalDateTime;

static inline void intervalDateTime_setStart(IntervalDateTime *iv, short y, char m, char d, char h, char min, char s, char wd) {
    if (!iv) return;
    dateTime_setYear(&iv->start, y); dateTime_setMonth(&iv->start, m); dateTime_setDay(&iv->start, d);
    dateTime_setHours(&iv->start, h); dateTime_setMinutes(&iv->start, min); dateTime_setSecond(&iv->start, s); dateTime_setWeekDay(&iv->start, wd);
}
static inline void intervalDateTime_setEnd(IntervalDateTime *iv, short y, char m, char d, char h, char min, char s, char wd) {
    if (!iv) return;
    dateTime_setYear(&iv->end, y); dateTime_setMonth(&iv->end, m); dateTime_setDay(&iv->end, d);
    dateTime_setHours(&iv->end, h); dateTime_setMinutes(&iv->end, min); dateTime_setSecond(&iv->end, s); dateTime_setWeekDay(&iv->end, wd);
}

#endif /* _DATE_TIME_H */
