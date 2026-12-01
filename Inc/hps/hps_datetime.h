#ifndef HPS_DATETIME_H
#define HPS_DATETIME_H

/*
 * hps_datetime.h -- Brand-agnostic, thread-safe Date/Time & Jalali/Gregorian
 *                   calendar utilities with injectable RTC clock interface.
 *
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, zero SDK/brand coupling.
 */

#include "hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_datetime_s {
    uint16_t year;    /* e.g. 2026 (Gregorian) or 1405 (Jalali) */
    uint8_t  month;   /* 1..12 */
    uint8_t  day;     /* 1..31 */
    uint8_t  hour;    /* 0..23 */
    uint8_t  minute;  /* 0..59 */
    uint8_t  second;  /* 0..59 */
    uint8_t  weekday; /* 0..6 (optional, 0=Sunday or platform-defined) */
} hps_datetime_t;

/* Brand-agnostic RTC / Clock interface (inject PAX GetTime, Linux clock_gettime, Tianyu RTC, etc.) */
typedef struct hps_clock_ops_s {
    hps_status (*get_time)(hps_datetime_t *out_dt, void *ctx);
    hps_status (*set_time)(const hps_datetime_t *in_dt, void *ctx);
    uint32_t   (*monotonic_ms)(void *ctx);
} hps_clock_ops_t;

/* Validation & Leap Year checks */
bool hps_dt_is_leap_gregorian(uint16_t year);
bool hps_dt_is_leap_jalali(uint16_t year);
bool hps_dt_is_valid_gregorian(const hps_datetime_t *dt);
bool hps_dt_is_valid_jalali(const hps_datetime_t *dt);

/* Calendar conversions (pure, thread-safe, zero global state) */
hps_status hps_dt_gregorian_to_jalali(const hps_datetime_t *greg, hps_datetime_t *out_jalali);
hps_status hps_dt_jalali_to_gregorian(const hps_datetime_t *jalali, hps_datetime_t *out_greg);

/* Comparison: returns <0 if a < b, 0 if a == b, >0 if a > b */
int32_t hps_dt_compare(const hps_datetime_t *a, const hps_datetime_t *b);

/* Formatting (freestanding, zero snprintf/stdio dependency) */
hps_status hps_dt_format_iso(const hps_datetime_t *dt, char *out_buf, size_t out_cap);      /* "YYYY-MM-DD HH:MM:SS" */
hps_status hps_dt_format_date_slash(const hps_datetime_t *dt, char *out_buf, size_t out_cap); /* "YYYY/MM/DD" */
hps_status hps_dt_format_time_colon(const hps_datetime_t *dt, char *out_buf, size_t out_cap); /* "HH:MM:SS" */
hps_status hps_dt_format_compact(const hps_datetime_t *dt, char *out_buf, size_t out_cap);    /* "YYYYMMDDHHMMSS" */

/* Clock interface helpers */
hps_status hps_clock_now(const hps_clock_ops_t *ops, void *ctx, hps_datetime_t *out_dt);
hps_status hps_clock_now_jalali(const hps_clock_ops_t *ops, void *ctx, hps_datetime_t *out_jalali);

#ifdef __cplusplus
}
#endif

#endif /* HPS_DATETIME_H */
