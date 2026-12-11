#ifndef HPS_DATETIME_H
#define HPS_DATETIME_H

/*
 * hps_datetime.h -- Brand-agnostic, thread-safe Date/Time & Jalali/Gregorian
 *                   calendar utilities with injectable RTC clock interface.
 *
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, zero SDK/brand coupling.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "hps/time/hps_weekday.h"

#include "hps/time/hps_datetime_type.h"

#include "hps/time/hps_interval_datetime.h"

/* Brand-agnostic RTC / Clock interface (inject PAX GetTime, Linux clock_gettime, Tianyu RTC, etc.) */
#include "hps/time/hps_clock_ops.h"

/* Single-field & struct validation */
bool hps_dt_is_valid_year(int32_t year);
bool hps_dt_is_valid_month(int32_t month);
bool hps_dt_is_valid_day(int32_t day);
bool hps_dt_is_valid_hour(int32_t hour);
bool hps_dt_is_valid_minute(int32_t minute);
bool hps_dt_is_valid_second(int32_t second);
bool hps_dt_is_valid_weekday(int32_t weekday);

bool hps_dt_is_leap_gregorian(uint16_t year);
bool hps_dt_is_leap_jalali(uint16_t year);
bool hps_dt_is_valid_gregorian(const hps_datetime_t *dt);
bool hps_dt_is_valid_jalali(const hps_datetime_t *dt);

/* Calendar conversions & Solar day-of-year helpers (pure, thread-safe) */
hps_status hps_dt_gregorian_to_jalali(const hps_datetime_t *greg, hps_datetime_t *out_jalali);
hps_status hps_dt_jalali_to_gregorian(const hps_datetime_t *jalali, hps_datetime_t *out_greg);
int32_t    hps_dt_solar_day_of_year(uint8_t month, uint8_t day);
int32_t    hps_dt_solar_days_left(const hps_datetime_t *jalali);

/* Comparison, equality, epoch & deterministic seed */
int32_t  hps_dt_compare(const hps_datetime_t *a, const hps_datetime_t *b);
bool     hps_dt_equals(const hps_datetime_t *a, const hps_datetime_t *b);
uint64_t hps_dt_to_epoch(const hps_datetime_t *dt);
uint32_t hps_dt_random_seed(const hps_datetime_t *dt);

/* Formatting (freestanding, zero snprintf/stdio dependency) */
hps_status hps_dt_format_iso(const hps_datetime_t *dt, char *out_buf, size_t out_cap);          /* "YYYY-MM-DD HH:MM:SS" */
hps_status hps_dt_format_date_slash(const hps_datetime_t *dt, char *out_buf, size_t out_cap);     /* "YYYY/MM/DD" */
hps_status hps_dt_format_date_dot(const hps_datetime_t *dt, char *out_buf, size_t out_cap);       /* "YYYY.MM.DD" */
hps_status hps_dt_format_date_compact(const hps_datetime_t *dt, char *out_buf, size_t out_cap);   /* "YYYYMMDD" */
hps_status hps_dt_format_time_colon(const hps_datetime_t *dt, char *out_buf, size_t out_cap);     /* "HH:MM:SS" */
hps_status hps_dt_format_time_hm_colon(const hps_datetime_t *dt, char *out_buf, size_t out_cap);  /* "HH:MM" */
hps_status hps_dt_format_time_hm_compact(const hps_datetime_t *dt, char *out_buf, size_t out_cap);/* "HHMM" */
hps_status hps_dt_format_compact(const hps_datetime_t *dt, char *out_buf, size_t out_cap);        /* "YYYYMMDDHHMMSS" */

/* Parsing (freestanding, zero atoi/stdlib dependency) */
hps_status hps_dt_parse_hhmm(const char *str, hps_datetime_t *out_dt);
hps_status hps_dt_parse_compact(const char *str, hps_datetime_t *out_dt);
hps_status hps_dt_parse_jalali_date(const char *str, hps_datetime_t *out_jalali);

/* Clock interface helpers */
#ifdef __cplusplus
}
#endif

#endif /* HPS_DATETIME_H */
