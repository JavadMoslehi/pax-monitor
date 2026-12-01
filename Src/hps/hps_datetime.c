#include "hps/hps_datetime.h"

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
    static const uint8_t k_days[12] = { 31u, 28u, 31u, 30u, 31u, 30u, 31u, 31u, 30u, 31u, 30u, 31u };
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
    static const int32_t g_d_m[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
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
    static const int32_t sal_a[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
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

hps_status hps_clock_now(const hps_clock_ops_t *ops, void *ctx, hps_datetime_t *out_dt) {
    if (!ops || !ops->get_time || !out_dt) return HPS_ERR_NULL_ARG;
    return ops->get_time(out_dt, ctx);
}

hps_status hps_clock_now_jalali(const hps_clock_ops_t *ops, void *ctx, hps_datetime_t *out_jalali) {
    hps_datetime_t greg;
    hps_status st;
    if (!ops || !ops->get_time || !out_jalali) return HPS_ERR_NULL_ARG;
    st = ops->get_time(&greg, ctx);
    if (st != HPS_OK) return st;
    return hps_dt_gregorian_to_jalali(&greg, out_jalali);
}
