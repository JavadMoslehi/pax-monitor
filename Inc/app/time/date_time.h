#ifndef _DATE_TIME_H
#define _DATE_TIME_H
#include "hps/string/hps_fixed_str.h"

/*
 * Application date/time helpers built on the HPS datetime type and operations.
 */

#include "hps/base/hps_bool_type.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hps/time/hps_datetime.h"
#include "app/i18n/language.h"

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

#include "app/time/time_type.h"

#include "app/time/week_day.h"

static inline unsigned char date_time_is_valid_year(int year)       { return hps_dt_is_valid_year((int32_t)year) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_month(int month)     { return hps_dt_is_valid_month((int32_t)month) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_day(int day)         { return hps_dt_is_valid_day((int32_t)day) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_hour(int hour)       { return hps_dt_is_valid_hour((int32_t)hour) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_minute(int minute)   { return hps_dt_is_valid_minute((int32_t)minute) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_second(int second)   { return hps_dt_is_valid_second((int32_t)second) ? 1u : 0u; }
static inline unsigned char date_time_is_valid_week_day(int day_of_week) { return hps_dt_is_valid_weekday((int32_t)day_of_week) ? 1u : 0u; }

static inline short int date_time_get_year(const hps_datetime_t *const dt)    { return dt ? dt->year : -1; }
static inline char      date_time_get_month(const hps_datetime_t *const dt)   { return dt ? dt->month : -1; }
static inline char      date_time_get_day(const hps_datetime_t *const dt)     { return dt ? dt->day : -1; }
static inline char      date_time_get_hours(const hps_datetime_t *const dt)   { return dt ? dt->hour : -1; }
static inline char      date_time_get_minutes(const hps_datetime_t *const dt) { return dt ? dt->minute : -1; }
static inline char      date_time_get_second(const hps_datetime_t *const dt)  { return dt ? dt->second : -1; }
static inline char      date_time_get_week_day(const hps_datetime_t *const dt) { return dt ? dt->weekday : -1; }

static inline void date_time_set_year(hps_datetime_t *dt, short int year)   { if (dt && date_time_is_valid_year(year))     dt->year = year; }
static inline void date_time_set_month(hps_datetime_t *dt, char month)      { if (dt && date_time_is_valid_month(month))   dt->month = month; }
static inline void date_time_set_day(hps_datetime_t *dt, char day)          { if (dt && date_time_is_valid_day(day))       dt->day = day; }
static inline void date_time_set_hours(hps_datetime_t *dt, char hours)      { if (dt && date_time_is_valid_hour(hours))    dt->hour = hours; }
static inline void date_time_set_minutes(hps_datetime_t *dt, char minutes)  { if (dt && date_time_is_valid_minute(minutes))dt->minute = minutes; }
static inline void date_time_set_second(hps_datetime_t *dt, char second)    { if (dt && date_time_is_valid_second(second)) dt->second = second; }
static inline void date_time_set_week_day(hps_datetime_t *dt, char weekDay)  { if (dt && date_time_is_valid_day(weekDay))   dt->weekday = weekDay; }

static inline unsigned char date_time_is_valid_date_time(const hps_datetime_t *const t) {
    if (!t) return 0u;
    return (unsigned char)(
        date_time_is_valid_year(t->year) && date_time_is_valid_month(t->month) &&
        date_time_is_valid_day(t->day) && date_time_is_valid_hour(t->hour) &&
        date_time_is_valid_minute(t->minute) && date_time_is_valid_second(t->second) &&
        date_time_is_valid_week_day(t->weekday));
}

static inline uint64_t date_time_to_epoc(const hps_datetime_t *const dt) {
    return dt ? hps_dt_to_epoch(dt) : 0u;
}

static inline char *date_time_get_string_of_week_day(hps_datetime_t *dt) {
    bool is_fa = lang_is_persian();
    if (!dt) return (char *)"";
    switch (dt->weekday) {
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

static inline char *date_time_to_string_in_format_yyyy_mm_dd_hh_mm_ss(const hps_datetime_t *const dt, char *out, int cap) {
    if (!dt || !out || cap < 15) return out ? out : NULL;
    hps_memset(out, 0, (size_t)cap);
    hps_dt_format_compact(dt, out, (size_t)cap);
    return out;
}

static inline char *date_time_to_string(hps_datetime_t *dt, char arr[], int len) {
    hps_cstr_define(tmp, 14);
    if (!dt || !arr || len <= 0) return arr;
    hps_dt_format_compact(dt, tmp, sizeof(tmp));
    hps_memset(arr, 0, (size_t)len);
    hps_cstr_copy_padded(arr, tmp, (size_t)(len - 1));
    arr[len - 1] = '\0';
    return arr;
}

static inline unsigned int date_time_generate_random_number_from_this_time(const hps_datetime_t *dt) {
    return dt ? (unsigned int)hps_dt_random_seed(dt) : 0u;
}

static inline void date_time_convert_time_to_string(hps_datetime_t *dt, char *out) {
    if (!dt || !out) return;
    hps_dt_format_time_hm_compact(dt, out, 5u);
}

static inline void date_time_convert_time_to_string_format_hhmm(hps_datetime_t *dt, char *out) {
    if (!dt || !out) return;
    hps_dt_format_time_hm_colon(dt, out, 6u);
}

static inline void date_time_convert_time_to_string_format_hhmmss(hps_datetime_t *dt, char *out) {
    if (!dt || !out) return;
    hps_dt_format_time_colon(dt, out, 9u);
}

static inline void date_time_convert_date_to_string(hps_datetime_t *dt, char *out) {
    if (!dt || !out) return;
    hps_dt_format_date_compact(dt, out, 9u);
}

static inline void date_time_convert_date_to_string_format_yymmdd(hps_datetime_t *dt, char *out) {
    if (!dt || !out) return;
    hps_dt_format_date_dot(dt, out, 11u);
}

static inline void date_time_convert_hhmm_string_time_to_date_time(hps_datetime_t *out, char in[]) {
    if (out && in) {
        (void)hps_dt_parse_hhmm(in, out);
    }
}

static inline hps_datetime_t *dateTime_convertStringToDateTime(hps_datetime_t *out, char *in) {
    if (out && in) {
        (void)hps_dt_parse_compact(in, out);
    }
    return out;
}

static inline void date_time_convert_string_shamsi_to_miladi(char date[], hps_datetime_t *dtPersian) {
    (void)hps_dt_parse_jalali_date(date, dtPersian);
}

static inline bool date_time_is_solar_year_leap_or_not(int yr) {
    if (yr < 0 || yr > 65535) return false;
    return hps_dt_is_leap_jalali((uint16_t)yr);
}

static inline int date_time_get_left_days_to_end_of_solar_year(hps_datetime_t *dt) {
    return dt ? (int)hps_dt_solar_days_left(dt) : -1;
}

static inline int date_time_get_spent_days_from_start_of_solar_year(hps_datetime_t *dt) {
    if (!dt) return -1;
    return (int)hps_dt_solar_day_of_year((uint8_t)dt->month, (uint8_t)dt->day);
}

static inline void date_time_copy_time_from_gregorian_to_persian(const hps_datetime_t *g, hps_datetime_t *p) {
    if (!g || !p) return;
    p->hour = g->hour; p->minute = g->minute; p->second = g->second;
}

static inline void date_time_convert_date_from_gregorian_to_persian(hps_datetime_t *outP, const hps_datetime_t *inG) {
    (void)hps_dt_gregorian_to_jalali(inG, outP);
}

static inline void date_time_convert_date_from_persian_to_gregorian(hps_datetime_t *outG, const hps_datetime_t *inP) {
    hps_datetime_t g;
    if (!outG || !inP) return;
    if (hps_dt_jalali_to_gregorian(inP, &g) == HPS_OK) {
        outG->year = g.year;
        outG->month = g.month;
        outG->day = g.day;
    }
}

static inline int date_time_compare(hps_datetime_t *a, hps_datetime_t *b) {
    return (int)hps_dt_compare(a, b);
}

static inline int date_time_get_dayof_year(int Month, int day) {
    if (Month < 1 || Month > 12 || day < 1 || day > 31) return 0;
    return (int)hps_dt_solar_day_of_year((uint8_t)Month, (uint8_t)day);
}

static inline unsigned char time_is_equal(const hps_datetime_t *const a, const hps_datetime_t *const b) {
    return hps_dt_equals(a, b) ? 1u : 0u;
}

static inline void date_time_copy_time(hps_datetime_t *dst, const hps_datetime_t *const src) {
    if (!dst || !src) return;
    if (date_time_is_valid_date_time(src)) *dst = *src;
}

#define dateTime_debug(debug_level, file, function, line, title, thisDateTime) ((void)0)

#ifdef __cplusplus
}
#endif


#include "app/time/interval_date_time.h"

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
