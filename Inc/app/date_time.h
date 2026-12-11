#ifndef _DATE_TIME_H
#define _DATE_TIME_H

/*
 * DateTime.h -- Header-only static inline adapter over Inc/hps/time/hps_datetime.h.
 * Zero separate .c translation unit required.
 */

#include <stdbool.h>
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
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

static inline void date_time_to_hps(const DateTime *src, hps_datetime_t *dst) {
    dst->year    = (uint16_t)((src->year >= 0) ? src->year : 0);
    dst->month   = (uint8_t)src->month;
    dst->day     = (uint8_t)src->day;
    dst->hour    = (uint8_t)src->hour;
    dst->minute  = (uint8_t)src->minutes;
    dst->second  = (uint8_t)src->seconds;
    dst->weekday = (uint8_t)src->weekDay;
}

static inline void date_time_from_hps(const hps_datetime_t *src, DateTime *dst) {
    dst->year    = (short int)src->year;
    dst->month   = (char)src->month;
    dst->day     = (char)src->day;
    dst->hour    = (char)src->hour;
    dst->minutes = (char)src->minute;
    dst->seconds = (char)src->second;
    dst->weekDay = (char)src->weekday;
}

static inline unsigned char date_time_is_valid_year(int year)       { return hps_dt_is_valid_year((int32_t)year) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_month(int month)     { return hps_dt_is_valid_month((int32_t)month) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_day(int day)         { return hps_dt_is_valid_day((int32_t)day) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_hour(int hour)       { return hps_dt_is_valid_hour((int32_t)hour) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_minute(int minute)   { return hps_dt_is_valid_minute((int32_t)minute) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_second(int second)   { return hps_dt_is_valid_second((int32_t)second) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_week_day(int day_of_week) { return hps_dt_is_valid_weekday((int32_t)day_of_week) ? 1u : 0u; }

static inline short int date_time_get_year(const DateTime *const dt)    { return dt ? dt->year : -1; }
static inline char      date_time_get_month(const DateTime *const dt)   { return dt ? dt->month : -1; }
static inline char      date_time_get_day(const DateTime *const dt)     { return dt ? dt->day : -1; }
static inline char      date_time_get_hours(const DateTime *const dt)   { return dt ? dt->hour : -1; }
static inline char      date_time_get_minutes(const DateTime *const dt) { return dt ? dt->minutes : -1; }
static inline char      date_time_get_second(const DateTime *const dt)  { return dt ? dt->seconds : -1; }
static inline char      date_time_get_week_day(const DateTime *const dt) { return dt ? dt->weekDay : -1; }

static inline void date_time_set_year(DateTime *dt, short int year)   { if (dt && date_time_is_valid_year(year))     dt->year = year; }
static inline void date_time_set_month(DateTime *dt, char month)      { if (dt && date_time_is_valid_month(month))   dt->month = month; }
static inline void date_time_set_day(DateTime *dt, char day)          { if (dt && date_time_is_valid_day(day))       dt->day = day; }
static inline void date_time_set_hours(DateTime *dt, char hours)      { if (dt && date_time_is_valid_hour(hours))    dt->hour = hours; }
static inline void date_time_set_minutes(DateTime *dt, char minutes)  { if (dt && date_time_is_valid_minute(minutes))dt->minutes = minutes; }
static inline void date_time_set_second(DateTime *dt, char second)    { if (dt && date_time_is_valid_second(second)) dt->seconds = second; }
static inline void date_time_set_week_day(DateTime *dt, char weekDay)  { if (dt && date_time_is_valid_day(weekDay))   dt->weekDay = weekDay; }

static inline unsigned char date_time_is_valid_date_time(const DateTime *const t) {
    if (!t) return 0u;
    return (unsigned char)(
        date_time_is_valid_year(t->year) && date_time_is_valid_month(t->month) &&
        date_time_is_valid_day(t->day) && date_time_is_valid_hour(t->hour) &&
        date_time_is_valid_minute(t->minutes) && date_time_is_valid_second(t->seconds) &&
        date_time_is_valid_week_day(t->weekDay));
}

static inline uint64_t date_time_to_epoc(const DateTime *const dt) {
    hps_datetime_t hdt;
    if (!dt) return 0u;
    date_time_to_hps(dt, &hdt);
    return hps_dt_to_epoch(&hdt);
}

static inline char *date_time_get_string_of_week_day(DateTime *dt) {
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

static inline char *date_time_to_string_in_format_yyyy_mm_dd_hh_mm_ss(const DateTime *const dt, char *out, int cap) {
    hps_datetime_t hdt;
    if (!dt || !out || cap < 15) return out ? out : NULL;
    hps_memset(out, 0, (size_t)cap);
    date_time_to_hps(dt, &hdt);
    hps_dt_format_compact(&hdt, out, (size_t)cap);
    return out;
}

static inline char *date_time_to_string(DateTime *dt, char arr[], int len) {
    char tmp[15] = { 0 };
    hps_datetime_t hdt;
    if (!dt || !arr || len <= 0) return arr;
    date_time_to_hps(dt, &hdt);
    hps_dt_format_compact(&hdt, tmp, sizeof(tmp));
    hps_memset(arr, 0, (size_t)len);
    hps_cstr_copy_padded(arr, tmp, (size_t)(len - 1));
    arr[len - 1] = '\0';
    return arr;
}

static inline unsigned int date_time_generate_random_number_from_this_time(const DateTime *dt) {
    hps_datetime_t hdt;
    if (!dt) return 0u;
    date_time_to_hps(dt, &hdt);
    return (unsigned int)hps_dt_random_seed(&hdt);
}

static inline void date_time_convert_time_to_string(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    date_time_to_hps(dt, &hdt);
    hps_dt_format_time_hm_compact(&hdt, out, 5u);
}

static inline void date_time_convert_time_to_string_format_hhmm(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    date_time_to_hps(dt, &hdt);
    hps_dt_format_time_hm_colon(&hdt, out, 6u);
}

static inline void date_time_convert_time_to_string_format_hhmmss(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    date_time_to_hps(dt, &hdt);
    hps_dt_format_time_colon(&hdt, out, 9u);
}

static inline void date_time_convert_date_to_string(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    date_time_to_hps(dt, &hdt);
    hps_dt_format_date_compact(&hdt, out, 9u);
}

static inline void date_time_convert_date_to_string_format_yymmdd(DateTime *dt, char *out) {
    hps_datetime_t hdt;
    if (!dt || !out) return;
    date_time_to_hps(dt, &hdt);
    hps_dt_format_date_dot(&hdt, out, 11u);
}

static inline void date_time_convert_hhmm_string_time_to_date_time(DateTime *out, char in[]) {
    hps_datetime_t hdt;
    if (!out || !in) return;
    hps_zero_obj(hdt);
    if (hps_dt_parse_hhmm(in, &hdt) == HPS_OK) {
        out->hour    = (char)hdt.hour;
        out->minutes = (char)hdt.minute;
    }
}

static inline DateTime *dateTime_convertStringToDateTime(DateTime *out, char *in) {
    hps_datetime_t hdt;
    if (!out || !in) return out;
    hps_zero_obj(hdt);
    if (hps_dt_parse_compact(in, &hdt) == HPS_OK) {
        date_time_from_hps(&hdt, out);
    }
    return out;
}

static inline void date_time_convert_string_shamsi_to_miladi(char date[], DateTime *dtPersian) {
    hps_datetime_t hdt;
    if (!date || !dtPersian) return;
    hps_zero_obj(hdt);
    if (hps_dt_parse_jalali_date(date, &hdt) == HPS_OK) {
        dtPersian->year  = (short int)hdt.year;
        dtPersian->month = (char)hdt.month;
        dtPersian->day   = (char)hdt.day;
    }
}

static inline bool date_time_is_solar_year_leap_or_not(int yr) {
    if (yr < 0 || yr > 65535) return false;
    return hps_dt_is_leap_jalali((uint16_t)yr);
}

static inline int date_time_get_left_days_to_end_of_solar_year(DateTime *dt) {
    hps_datetime_t hdt;
    if (!dt) return -1;
    date_time_to_hps(dt, &hdt);
    return (int)hps_dt_solar_days_left(&hdt);
}

static inline int date_time_get_spent_days_from_start_of_solar_year(DateTime *dt) {
    if (!dt) return -1;
    return (int)hps_dt_solar_day_of_year((uint8_t)dt->month, (uint8_t)dt->day);
}

static inline void date_time_copy_time_from_gregorian_to_persian(const DateTime *g, DateTime *p) {
    if (!g || !p) return;
    p->hour = g->hour; p->minutes = g->minutes; p->seconds = g->seconds;
}

static inline void date_time_convert_date_from_gregorian_to_persian(DateTime *outP, const DateTime *inG) {
    hps_datetime_t g, j;
    if (!outP || !inG) return;
    date_time_to_hps(inG, &g);
    if (hps_dt_gregorian_to_jalali(&g, &j) == HPS_OK) date_time_from_hps(&j, outP);
}

static inline void date_time_convert_date_from_persian_to_gregorian(DateTime *outG, const DateTime *inP) {
    hps_datetime_t j, g;
    if (!outG || !inP) return;
    date_time_to_hps(inP, &j);
    if (hps_dt_jalali_to_gregorian(&j, &g) == HPS_OK) {
        outG->year = (short int)g.year; outG->month = (char)g.month; outG->day = (char)g.day;
    }
}

static inline int date_time_compare(DateTime *a, DateTime *b) {
    hps_datetime_t ha, hb;
    if (!a || !b) return 0;
    date_time_to_hps(a, &ha); date_time_to_hps(b, &hb);
    return (int)hps_dt_compare(&ha, &hb);
}

static inline int date_time_get_dayof_year(int Month, int day) {
    if (Month < 1 || Month > 12 || day < 1 || day > 31) return 0;
    return (int)hps_dt_solar_day_of_year((uint8_t)Month, (uint8_t)day);
}

static inline unsigned char time_is_equal(const DateTime *const a, const DateTime *const b) {
    hps_datetime_t ha, hb;
    if (!a && !b) return 1u;
    if (!a || !b) return 0u;
    if (a == b) return 1u;
    date_time_to_hps(a, &ha); date_time_to_hps(b, &hb);
    return hps_dt_equals(&ha, &hb) ? 1u : 0u;
}

static inline void date_time_copy_time(DateTime *dst, const DateTime *const src) {
    if (!dst || !src) return;
    if (date_time_is_valid_date_time(src)) *dst = *src;
}

#define dateTime_debug(debug_level, file, function, line, title, thisDateTime) ((void)0)

#ifdef __cplusplus
}
#endif


typedef struct {
    DateTime start;
    DateTime end;
} interval_date_time;

static inline void interval_date_time_set_start(interval_date_time *iv, short y, char m, char d, char h, char min, char s, char wd) {
    if (!iv) return;
    date_time_set_year(&iv->start, y); date_time_set_month(&iv->start, m); date_time_set_day(&iv->start, d);
    date_time_set_hours(&iv->start, h); date_time_set_minutes(&iv->start, min); date_time_set_second(&iv->start, s); date_time_set_week_day(&iv->start, wd);
}
static inline void interval_date_time_set_end(interval_date_time *iv, short y, char m, char d, char h, char min, char s, char wd) {
    if (!iv) return;
    date_time_set_year(&iv->end, y); date_time_set_month(&iv->end, m); date_time_set_day(&iv->end, d);
    date_time_set_hours(&iv->end, h); date_time_set_minutes(&iv->end, min); date_time_set_second(&iv->end, s); date_time_set_week_day(&iv->end, wd);
}

#endif /* _DATE_TIME_H */
