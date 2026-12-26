#include "hps/base/hps_object_text.h"
#include "hps/time/hps_datetime_type.h"
#include "hps/container/hps_fixed_vec.h"
#include "hps/time/hps_datetime.h"

static void hps_dt_put2(char *dst, uint32_t v) {
    dst[0] = (char)('0' + ((v / 10u) % 10u));
    dst[1] = (char)('0' + (v % 10u));
}

static void hps_dt_put4(char *dst, uint32_t v) {
    dst[0] = (char)('0' + ((v / 1000u) % 10u));
    dst[1] = (char)('0' + ((v / 100u) % 10u));
    dst[2] = (char)('0' + ((v / 10u) % 10u));
    dst[3] = (char)('0' + (v % 10u));
}

static bool hps_dt_parse_uint(const char *s, size_t len, uint32_t *out_val) {
    size_t i;
    uint32_t acc = 0u;
    if (!s || !out_val || len == 0u) return false;
    for (i = 0u; i < len; ++i) {
        char c = s[i];
        if (c < '0' || c > '9') return false;
        acc = (acc * 10u) + (uint32_t)(c - '0');
    }
    *out_val = acc;
    return true;
}

bool hps_dt_is_valid_year(int32_t year) {
    return (year >= 0 && year <= 9999);
}

bool hps_dt_is_valid_month(int32_t month) {
    return (month >= 1 && month <= 12);
}

bool hps_dt_is_valid_day(int32_t day) {
    return (day >= 1 && day <= 31);
}

bool hps_dt_is_valid_hour(int32_t hour) {
    return (hour >= 0 && hour <= 23);
}

bool hps_dt_is_valid_minute(int32_t minute) {
    return (minute >= 0 && minute <= 59);
}

bool hps_dt_is_valid_second(int32_t second) {
    return (second >= 0 && second <= 59);
}

bool hps_dt_is_valid_weekday(int32_t weekday) {
    return (weekday >= (int32_t)HPS_WEEKDAY_MONDAY && weekday <= (int32_t)HPS_WEEKDAY_SUNDAY);
}

bool hps_dt_is_leap_gregorian(uint16_t year) {
    return ((year % 4u == 0u) && (year % 100u != 0u)) || (year % 400u == 0u);
}

bool hps_dt_is_leap_jalali(uint16_t year) {
    uint32_t r = ((uint32_t)year + 38u) * 31u;
    return ((r % 128u) < 31u);
}

static bool hps_dt_time_valid(const hps_datetime_t *dt) {
    return (dt->hour <= 23u && dt->minute <= 59u && dt->second <= 59u);
}

bool hps_dt_is_valid_gregorian(const hps_datetime_t *dt) {
    static const hps_vec_storage(k_days, uint8_t, 12) = { 31u, 28u, 31u, 30u, 31u, 30u, 31u, 31u, 30u, 31u, 30u, 31u };
    uint8_t max_d;
    if (!dt || dt->month < 1u || dt->month > 12u || !hps_dt_time_valid(dt)) return false;
    max_d = k_days[dt->month - 1u];
    if (dt->month == 2u && hps_dt_is_leap_gregorian(dt->year)) max_d = 29u;
    return (dt->day >= 1u && dt->day <= max_d);
}

bool hps_dt_is_valid_jalali(const hps_datetime_t *dt) {
    uint8_t max_d;
    if (!dt || dt->month < 1u || dt->month > 12u || !hps_dt_time_valid(dt)) return false;
    if (dt->month <= 6u) {
        max_d = 31u;
    } else if (dt->month <= 11u) {
        max_d = 30u;
    } else {
        max_d = hps_dt_is_leap_jalali(dt->year) ? 30u : 29u;
    }
    return (dt->day >= 1u && dt->day <= max_d);
}

hps_status hps_dt_gregorian_to_jalali(const hps_datetime_t *greg, hps_datetime_t *out_jalali) {
    static const hps_vec_storage(g_d_m, int32_t, 12) = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int32_t gy, gm, gd;
    int32_t gy2, days, jy, jm, jd;

    if (!greg || !out_jalali) return HPS_ERR_NULL_ARG;
    if (!hps_dt_is_valid_gregorian(greg)) return HPS_ERR_OUT_OF_RANGE;

    gy = (int32_t)greg->year;
    gm = (int32_t)greg->month;
    gd = (int32_t)greg->day;

    gy2 = (gm > 2) ? (gy + 1) : gy;
    days = 355666 + (365 * gy) + ((gy2 + 3) / 4) - ((gy2 + 99) / 100) + ((gy2 + 399) / 400) + gd + g_d_m[gm - 1];
    jy = -1595 + (33 * (days / 12053));
    days %= 12053;
    jy += 4 * (days / 1461);
    days %= 1461;
    if (days > 365) {
        jy += (days - 1) / 365;
        days = (days - 1) % 365;
    }
    if (days < 186) {
        jm = 1 + (days / 31);
        jd = 1 + (days % 31);
    } else {
        jm = 7 + ((days - 186) / 30);
        jd = 1 + ((days - 186) % 30);
    }

    out_jalali->year    = (uint16_t)jy;
    out_jalali->month   = (uint8_t)jm;
    out_jalali->day     = (uint8_t)jd;
    out_jalali->hour    = greg->hour;
    out_jalali->minute  = greg->minute;
    out_jalali->second  = greg->second;
    out_jalali->weekday = greg->weekday;
    return HPS_OK;
}

hps_status hps_dt_jalali_to_gregorian(const hps_datetime_t *jalali, hps_datetime_t *out_greg) {
    static const hps_vec_storage(sal_a, int32_t, 13) = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int32_t jy, jm, jd;
    int32_t days, gy, gm, gd, v;

    if (!jalali || !out_greg) return HPS_ERR_NULL_ARG;
    if (!hps_dt_is_valid_jalali(jalali)) return HPS_ERR_OUT_OF_RANGE;

    jy = (int32_t)jalali->year + 1595;
    jm = (int32_t)jalali->month;
    jd = (int32_t)jalali->day;

    days = -355668 + (365 * jy) + ((jy / 33) * 8) + (((jy % 33) + 3) / 4) + jd +
           ((jm < 7) ? ((jm - 1) * 31) : (((jm - 7) * 30) + 186));
    gy = 400 * (days / 146097);
    days %= 146097;
    if (days > 36524) {
        gy += 100 * (--days / 36524);
        days %= 36524;
        if (days >= 365) ++days;
    }
    gy += 4 * (days / 1461);
    days %= 1461;
    if (days > 365) {
        gy += (days - 1) / 365;
        days = (days - 1) % 365;
    }
    gd = days + 1;
    for (gm = 1; gm <= 12; ++gm) {
        v = sal_a[gm];
        if (gm == 2 && hps_dt_is_leap_gregorian((uint16_t)gy)) v = 29;
        if (gd <= v) break;
        gd -= v;
    }

    out_greg->year    = (uint16_t)gy;
    out_greg->month   = (uint8_t)gm;
    out_greg->day     = (uint8_t)gd;
    out_greg->hour    = jalali->hour;
    out_greg->minute  = jalali->minute;
    out_greg->second  = jalali->second;
    out_greg->weekday = jalali->weekday;
    return HPS_OK;
}

int32_t hps_dt_solar_day_of_year(uint8_t month, uint8_t day) {
    int32_t days;
    if (month < 1u || month > 12u || day < 1u || day > 31u) return -1;
    if (month <= 6u) {
        days = ((int32_t)month - 1) * 31;
    } else {
        days = 186 + (((int32_t)month - 7) * 30);
    }
    return days + (int32_t)day;
}

int32_t hps_dt_solar_days_left(const hps_datetime_t *jalali) {
    int32_t spent;
    int32_t total;
    if (!jalali) return -1;
    spent = hps_dt_solar_day_of_year(jalali->month, jalali->day);
    if (spent < 0) return -1;
    total = hps_dt_is_leap_jalali(jalali->year) ? 366 : 365;
    return (total >= spent) ? (total - spent) : 0;
}

int32_t hps_dt_compare(const hps_datetime_t *a, const hps_datetime_t *b) {
    if (!a || !b) return 0;
    if (a->year   != b->year)   return (a->year   < b->year)   ? -1 : 1;
    if (a->month  != b->month)  return (a->month  < b->month)  ? -1 : 1;
    if (a->day    != b->day)    return (a->day    < b->day)    ? -1 : 1;
    if (a->hour   != b->hour)   return (a->hour   < b->hour)   ? -1 : 1;
    if (a->minute != b->minute) return (a->minute < b->minute) ? -1 : 1;
    if (a->second != b->second) return (a->second < b->second) ? -1 : 1;
    return 0;
}

bool hps_dt_equals(const hps_datetime_t *a, const hps_datetime_t *b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    return (a->year == b->year) &&
           (a->month == b->month) &&
           (a->day == b->day) &&
           (a->hour == b->hour) &&
           (a->minute == b->minute) &&
           (a->second == b->second) &&
           (a->weekday == b->weekday);
}

uint64_t hps_dt_to_epoch(const hps_datetime_t *dt) {
    static const hps_vec_storage(k_cum_days, uint16_t, 12) = { 0u, 31u, 59u, 90u, 120u, 151u, 181u, 212u, 243u, 273u, 304u, 334u };
    uint32_t y;
    uint64_t days;
    if (!dt || dt->year < 1970u || dt->month < 1u || dt->month > 12u || dt->day < 1u) {
        return 0u;
    }
    days = 0u;
    for (y = 1970u; y < (uint32_t)dt->year; ++y) {
        days += hps_dt_is_leap_gregorian((uint16_t)y) ? 366u : 365u;
    }
    days += (uint64_t)k_cum_days[dt->month - 1u];
    if (dt->month > 2u && hps_dt_is_leap_gregorian(dt->year)) {
        days += 1u;
    }
    days += (uint64_t)(dt->day - 1u);
    return (days * 86400u) +
           ((uint64_t)dt->hour * 3600u) +
           ((uint64_t)dt->minute * 60u) +
           (uint64_t)dt->second;
}

uint32_t hps_dt_random_seed(const hps_datetime_t *dt) {
    if (!dt) return 0u;
    return (uint32_t)dt->year +
           (uint32_t)dt->month +
           (uint32_t)dt->day +
           (uint32_t)dt->hour +
           (uint32_t)dt->minute +
           (uint32_t)dt->second +
           (uint32_t)dt->weekday;
}

hps_status hps_dt_format_date_slash(const hps_datetime_t *dt, char *out_buf, size_t out_cap) {
    if (!dt || !out_buf) return HPS_ERR_NULL_ARG;
    if (out_cap < 11u) return HPS_ERR_OVERFLOW;
    hps_dt_put4(out_buf + 0, dt->year);
    out_buf[4] = '/';
    hps_dt_put2(out_buf + 5, dt->month);
    out_buf[7] = '/';
    hps_dt_put2(out_buf + 8, dt->day);
    out_buf[10] = '\0';
    return HPS_OK;
}

hps_status hps_dt_format_date_dot(const hps_datetime_t *dt, char *out_buf, size_t out_cap) {
    if (!dt || !out_buf) return HPS_ERR_NULL_ARG;
    if (out_cap < 11u) return HPS_ERR_OVERFLOW;
    hps_dt_put4(out_buf + 0, dt->year);
    out_buf[4] = '.';
    hps_dt_put2(out_buf + 5, dt->month);
    out_buf[7] = '.';
    hps_dt_put2(out_buf + 8, dt->day);
    out_buf[10] = '\0';
    return HPS_OK;
}

hps_status hps_dt_format_date_compact(const hps_datetime_t *dt, char *out_buf, size_t out_cap) {
    if (!dt || !out_buf) return HPS_ERR_NULL_ARG;
    if (out_cap < 9u) return HPS_ERR_OVERFLOW;
    hps_dt_put4(out_buf + 0, dt->year);
    hps_dt_put2(out_buf + 4, dt->month);
    hps_dt_put2(out_buf + 6, dt->day);
    out_buf[8] = '\0';
    return HPS_OK;
}

hps_status hps_dt_format_time_colon(const hps_datetime_t *dt, char *out_buf, size_t out_cap) {
    if (!dt || !out_buf) return HPS_ERR_NULL_ARG;
    if (out_cap < 9u) return HPS_ERR_OVERFLOW;
    hps_dt_put2(out_buf + 0, dt->hour);
    out_buf[2] = ':';
    hps_dt_put2(out_buf + 3, dt->minute);
    out_buf[5] = ':';
    hps_dt_put2(out_buf + 6, dt->second);
    out_buf[8] = '\0';
    return HPS_OK;
}

hps_status hps_dt_format_time_hm_colon(const hps_datetime_t *dt, char *out_buf, size_t out_cap) {
    if (!dt || !out_buf) return HPS_ERR_NULL_ARG;
    if (out_cap < 6u) return HPS_ERR_OVERFLOW;
    hps_dt_put2(out_buf + 0, dt->hour);
    out_buf[2] = ':';
    hps_dt_put2(out_buf + 3, dt->minute);
    out_buf[5] = '\0';
    return HPS_OK;
}

hps_status hps_dt_format_time_hm_compact(const hps_datetime_t *dt, char *out_buf, size_t out_cap) {
    if (!dt || !out_buf) return HPS_ERR_NULL_ARG;
    if (out_cap < 5u) return HPS_ERR_OVERFLOW;
    hps_dt_put2(out_buf + 0, dt->hour);
    hps_dt_put2(out_buf + 2, dt->minute);
    out_buf[4] = '\0';
    return HPS_OK;
}

hps_status hps_dt_format_iso(const hps_datetime_t *dt, char *out_buf, size_t out_cap) {
    if (!dt || !out_buf) return HPS_ERR_NULL_ARG;
    if (out_cap < 20u) return HPS_ERR_OVERFLOW;
    hps_dt_put4(out_buf + 0, dt->year);
    out_buf[4] = '-';
    hps_dt_put2(out_buf + 5, dt->month);
    out_buf[7] = '-';
    hps_dt_put2(out_buf + 8, dt->day);
    out_buf[10] = ' ';
    hps_dt_put2(out_buf + 11, dt->hour);
    out_buf[13] = ':';
    hps_dt_put2(out_buf + 14, dt->minute);
    out_buf[16] = ':';
    hps_dt_put2(out_buf + 17, dt->second);
    out_buf[19] = '\0';
    return HPS_OK;
}

hps_status hps_dt_format_compact(const hps_datetime_t *dt, char *out_buf, size_t out_cap) {
    if (!dt || !out_buf) return HPS_ERR_NULL_ARG;
    if (out_cap < 15u) return HPS_ERR_OVERFLOW;
    hps_dt_put4(out_buf + 0, dt->year);
    hps_dt_put2(out_buf + 4, dt->month);
    hps_dt_put2(out_buf + 6, dt->day);
    hps_dt_put2(out_buf + 8, dt->hour);
    hps_dt_put2(out_buf + 10, dt->minute);
    hps_dt_put2(out_buf + 12, dt->second);
    out_buf[14] = '\0';
    return HPS_OK;
}

hps_status hps_dt_parse_hhmm(const char *str, hps_datetime_t *out_dt) {
    uint32_t hh, mm;
    if (!str || !out_dt) return HPS_ERR_NULL_ARG;
    if (!hps_dt_parse_uint(str + 0, 2u, &hh)) return HPS_ERR_INVALID_ARG;
    if (str[2] == ':' || str[2] == '.' || str[2] == '-') {
        if (!hps_dt_parse_uint(str + 3, 2u, &mm)) return HPS_ERR_INVALID_ARG;
    } else {
        if (!hps_dt_parse_uint(str + 2, 2u, &mm)) return HPS_ERR_INVALID_ARG;
    }
    if (!hps_dt_is_valid_hour((int32_t)hh) || !hps_dt_is_valid_minute((int32_t)mm)) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    out_dt->hour   = (uint8_t)hh;
    out_dt->minute = (uint8_t)mm;
    return HPS_OK;
}

hps_status hps_dt_parse_compact(const char *str, hps_datetime_t *out_dt) {
    uint32_t y, m, d, hh, mm, ss;
    if (!str || !out_dt) return HPS_ERR_NULL_ARG;
    if (!hps_dt_parse_uint(str + 0,  4u, &y)  ||
        !hps_dt_parse_uint(str + 4,  2u, &m)  ||
        !hps_dt_parse_uint(str + 6,  2u, &d)  ||
        !hps_dt_parse_uint(str + 8,  2u, &hh) ||
        !hps_dt_parse_uint(str + 10, 2u, &mm) ||
        !hps_dt_parse_uint(str + 12, 2u, &ss)) {
        return HPS_ERR_INVALID_ARG;
    }
    out_dt->year    = (uint16_t)y;
    out_dt->month   = (uint8_t)m;
    out_dt->day     = (uint8_t)d;
    out_dt->hour    = (uint8_t)hh;
    out_dt->minute  = (uint8_t)mm;
    out_dt->second  = (uint8_t)ss;
    out_dt->weekday = 0u;
    return HPS_OK;
}

hps_status hps_dt_parse_jalali_date(const char *str, hps_datetime_t *out_jalali) {
    uint32_t y, m, d;
    if (!str || !out_jalali) return HPS_ERR_NULL_ARG;
    if (!hps_dt_parse_uint(str + 0, 4u, &y)) return HPS_ERR_INVALID_ARG;
    if (str[4] != '/' && str[4] != '-' && str[4] != '.') return HPS_ERR_INVALID_ARG;
    if (!hps_dt_parse_uint(str + 5, 2u, &m)) return HPS_ERR_INVALID_ARG;
    if (str[7] != '/' && str[7] != '-' && str[7] != '.') return HPS_ERR_INVALID_ARG;
    if (!hps_dt_parse_uint(str + 8, 2u, &d)) return HPS_ERR_INVALID_ARG;
    out_jalali->year  = (uint16_t)y;
    out_jalali->month = (uint8_t)m;
    out_jalali->day   = (uint8_t)d;
    return HPS_OK;
}

hps_datetime_t *hps_datetime_init(
    hps_datetime_t *self, uint16_t year, uint8_t month, uint8_t day, uint8_t hour,
    uint8_t minute, uint8_t second, uint8_t weekday)
{
    if (!self) return NULL;
    self->year = year;
    self->month = month;
    self->day = day;
    self->hour = hour;
    self->minute = minute;
    self->second = second;
    self->weekday = weekday;
    return self;
}

hps_datetime_t (hps_datetime_value)(
    uint16_t year_, uint8_t month_, uint8_t day_, uint8_t hour_, uint8_t minute_,
    uint8_t second_, uint8_t weekday_)
{
    hps_datetime_t result;
    (void)hps_datetime_init(&result, year_, month_, day_, hour_, minute_, second_, weekday_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_datetime_make
hps_datetime_t (hps_datetime_make)(
    uint16_t year_, uint8_t month_, uint8_t day_, uint8_t hour_, uint8_t minute_,
    uint8_t second_, uint8_t weekday_)
{
    return hps_datetime_value(year_, month_, day_, hour_, minute_, second_, weekday_);
}

void hps_datetime_set_year(hps_datetime_t *const self, uint16_t value)
{
    if (self) self->year = value;
}

uint16_t hps_datetime_get_year(const hps_datetime_t *const self)
{
    return self ? self->year : (uint16_t)0;
}

void hps_datetime_set_month(hps_datetime_t *const self, uint8_t value)
{
    if (self) self->month = value;
}

uint8_t hps_datetime_get_month(const hps_datetime_t *const self)
{
    return self ? self->month : (uint8_t)0;
}

void hps_datetime_set_day(hps_datetime_t *const self, uint8_t value)
{
    if (self) self->day = value;
}

uint8_t hps_datetime_get_day(const hps_datetime_t *const self)
{
    return self ? self->day : (uint8_t)0;
}

void hps_datetime_set_hour(hps_datetime_t *const self, uint8_t value)
{
    if (self) self->hour = value;
}

uint8_t hps_datetime_get_hour(const hps_datetime_t *const self)
{
    return self ? self->hour : (uint8_t)0;
}

void hps_datetime_set_minute(hps_datetime_t *const self, uint8_t value)
{
    if (self) self->minute = value;
}

uint8_t hps_datetime_get_minute(const hps_datetime_t *const self)
{
    return self ? self->minute : (uint8_t)0;
}

void hps_datetime_set_second(hps_datetime_t *const self, uint8_t value)
{
    if (self) self->second = value;
}

uint8_t hps_datetime_get_second(const hps_datetime_t *const self)
{
    return self ? self->second : (uint8_t)0;
}

void hps_datetime_set_weekday(hps_datetime_t *const self, uint8_t value)
{
    if (self) self->weekday = value;
}

uint8_t hps_datetime_get_weekday(const hps_datetime_t *const self)
{
    return self ? self->weekday : (uint8_t)0;
}

hps_datetime_t *(hps_datetime_default)(hps_datetime_t *self)
{
    static const hps_datetime_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_datetime_t *(hps_datetime_copy)(hps_datetime_t *self, const hps_datetime_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_datetime_t *(hps_datetime_move)(hps_datetime_t *self, hps_datetime_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_datetime_default(other);
    }
    return self;
}

void (hps_datetime_clear)(hps_datetime_t *self)
{
    (void)hps_datetime_default(self);
}

void (hps_datetime_swap)(hps_datetime_t *a, hps_datetime_t *b)
{
    hps_datetime_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_datetime_is_valid)(const hps_datetime_t *self)
{
    return self != NULL && hps_dt_is_valid_year(self->year) && self->weekday <= 7u &&
            (hps_dt_is_valid_gregorian(self) || hps_dt_is_valid_jalali(self));
}

bool (hps_datetime_equals)(const hps_datetime_t *a, const hps_datetime_t *b)
{
    return hps_dt_equals(a, b);
}

bool (hps_datetime_is_default)(const hps_datetime_t *self)
{
    static const hps_datetime_t empty = { 0 };
    return hps_datetime_equals(self, &empty);
}

uint8_t *(hps_datetime_to_string)(const hps_datetime_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "datetime");
    hps_object_text_unsigned(&out, "year=", (uint64_t)self->year);
    hps_object_text_unsigned(&out, ", month=", (uint64_t)self->month);
    hps_object_text_unsigned(&out, ", day=", (uint64_t)self->day);
    hps_object_text_unsigned(&out, ", hour=", (uint64_t)self->hour);
    hps_object_text_unsigned(&out, ", minute=", (uint64_t)self->minute);
    hps_object_text_unsigned(&out, ", second=", (uint64_t)self->second);
    hps_object_text_unsigned(&out, ", weekday=", (uint64_t)self->weekday);
    return hps_object_text_finish(&out);
}
