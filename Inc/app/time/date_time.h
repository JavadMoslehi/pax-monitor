#ifndef _DATE_TIME_H
#define _DATE_TIME_H
#include "app/i18n/text.h"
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

unsigned char date_time_is_valid_year(int year);
unsigned char date_time_is_valid_month(int month);
unsigned char date_time_is_valid_day(int day);
unsigned char date_time_is_valid_hour(int hour);
unsigned char date_time_is_valid_minute(int minute);
unsigned char date_time_is_valid_second(int second);
unsigned char date_time_is_valid_week_day(int day_of_week);

short int date_time_get_year(const hps_datetime_t *const dt);
char date_time_get_month(const hps_datetime_t *const dt);
char date_time_get_day(const hps_datetime_t *const dt);
char date_time_get_hours(const hps_datetime_t *const dt);
char date_time_get_minutes(const hps_datetime_t *const dt);
char date_time_get_second(const hps_datetime_t *const dt);
char date_time_get_week_day(const hps_datetime_t *const dt);

void date_time_set_year(hps_datetime_t *dt, short int year);
void date_time_set_month(hps_datetime_t *dt, char month);
void date_time_set_day(hps_datetime_t *dt, char day);
void date_time_set_hours(hps_datetime_t *dt, char hours);
void date_time_set_minutes(hps_datetime_t *dt, char minutes);
void date_time_set_second(hps_datetime_t *dt, char second);
void date_time_set_week_day(hps_datetime_t *dt, char weekDay);

unsigned char date_time_is_valid_date_time(const hps_datetime_t *const t);

uint64_t date_time_to_epoc(const hps_datetime_t *const dt);

char *date_time_get_string_of_week_day(hps_datetime_t *dt);

char *date_time_to_string_in_format_yyyy_mm_dd_hh_mm_ss(const hps_datetime_t *const dt, char *out, int cap);

char *date_time_to_string(hps_datetime_t *dt, char arr[], int len);

unsigned int date_time_generate_random_number_from_this_time(const hps_datetime_t *dt);

void date_time_convert_time_to_string(hps_datetime_t *dt, char *out);

void date_time_convert_time_to_string_format_hhmm(hps_datetime_t *dt, char *out);

void date_time_convert_time_to_string_format_hhmmss(hps_datetime_t *dt, char *out);

void date_time_convert_date_to_string(hps_datetime_t *dt, char *out);

void date_time_convert_date_to_string_format_yymmdd(hps_datetime_t *dt, char *out);

void date_time_convert_hhmm_string_time_to_date_time(hps_datetime_t *out, char in[]);

hps_datetime_t *dateTime_convertStringToDateTime(hps_datetime_t *out, char *in);

void date_time_convert_string_shamsi_to_miladi(char date[], hps_datetime_t *dtPersian);

bool date_time_is_solar_year_leap_or_not(int yr);

int date_time_get_left_days_to_end_of_solar_year(hps_datetime_t *dt);

int date_time_get_spent_days_from_start_of_solar_year(hps_datetime_t *dt);

void date_time_copy_time_from_gregorian_to_persian(const hps_datetime_t *g, hps_datetime_t *p);

void date_time_convert_date_from_gregorian_to_persian(hps_datetime_t *outP, const hps_datetime_t *inG);

void date_time_convert_date_from_persian_to_gregorian(hps_datetime_t *outG, const hps_datetime_t *inP);

int date_time_compare(hps_datetime_t *a, hps_datetime_t *b);

int date_time_get_dayof_year(int Month, int day);

unsigned char time_is_equal(const hps_datetime_t *const a, const hps_datetime_t *const b);

void date_time_copy_time(hps_datetime_t *dst, const hps_datetime_t *const src);

#define dateTime_debug(debug_level, file, function, line, title, thisDateTime) ((void)0)

#ifdef __cplusplus
}
#endif

#include "app/time/interval_date_time.h"

#endif /* _DATE_TIME_H */
