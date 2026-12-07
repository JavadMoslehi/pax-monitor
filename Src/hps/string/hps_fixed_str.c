#include "hps/string/hps_fixed_str.h"
#include "hps/memory/hps_memory.h"

/* ==================== Fixed String (Runtime) ==================== */

static size_t hps_bounded_strlen(const char *s, size_t max_len) {
    size_t i;
    if (!s) return 0u;
    i = 0u;
    while (i < max_len && s[i] != '\0') {
        i++;
    }
    return i;
}

void hps_str_rt_init(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap) {
    if (!buf || !len) return;
    hps_memset(buf, 0, cap + 1u);
    *len = 0u;
}

void hps_str_rt_wipe(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap) {
    if (!buf || !len) return;
    hps_secure_zero(buf, cap + 1u);
    *len = 0u;
}

hps_status hps_str_rt_validate_range(const char *src, size_t src_len, size_t cap, hps_char_policy_fn policy) {
    size_t i;
    if (src_len > cap) return HPS_ERR_OVERFLOW;
    if (src_len > 0u && !src) return HPS_ERR_NULL_ARG;
    for (i = 0u; i < src_len; ++i) {
        if (src[i] == '\0') return HPS_ERR_POLICY_VIOLATION;
        if (policy && !policy(src[i])) return HPS_ERR_POLICY_VIOLATION;
    }
    return HPS_OK;
}

bool hps_str_rt_is_valid(const char *buf, size_t len, size_t cap, hps_char_policy_fn policy) {
    if (!buf || len > cap || buf[len] != '\0') return false;
    return (hps_str_rt_validate_range(buf, len, cap, policy) == HPS_OK);
}

hps_status hps_str_rt_sync_length(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, hps_char_policy_fn policy) {
    size_t actual;
    hps_status st;
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    buf[cap] = '\0';
    actual = hps_bounded_strlen(buf, cap);
    st = hps_str_rt_validate_range(buf, actual, cap, policy);
    if (st != HPS_OK) return st;
    *len = actual;
    return HPS_OK;
}

hps_status hps_str_rt_assign_n(char *buf, size_t *len, size_t cap,
                                 const char *src, size_t src_len, hps_char_policy_fn policy) {
    hps_status st;
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    st = hps_str_rt_validate_range(src, src_len, cap, policy);
    if (st != HPS_OK) return st;
    if (src_len > 0u) {
        hps_memmove(buf, src, src_len);
    }
    buf[src_len] = '\0';
    if (src_len < cap) {
        hps_memset(buf + src_len + 1u, 0, cap - src_len);
    }
    *len = src_len;
    return HPS_OK;
}

hps_status hps_str_rt_assign(char *buf, size_t *len, size_t cap,
                               const char *src, hps_char_policy_fn policy) {
    size_t slen;
    if (!buf || !len || !src) return HPS_ERR_NULL_ARG;
    slen = hps_bounded_strlen(src, cap + 1u);
    if (slen > cap) return HPS_ERR_OVERFLOW;
    return hps_str_rt_assign_n(buf, len, cap, src, slen, policy);
}

hps_status hps_str_rt_assign_exact(char *buf, size_t *len, size_t cap,
                                     const char *src, hps_char_policy_fn policy) {
    size_t slen;
    if (!buf || !len || !src) return HPS_ERR_NULL_ARG;
    slen = hps_bounded_strlen(src, cap + 1u);
    if (slen != cap) return HPS_ERR_EXACT_LEN;
    return hps_str_rt_assign_n(buf, len, cap, src, slen, policy);
}

hps_status hps_str_rt_append_n(char *buf, size_t *len, size_t cap,
                                 const char *src, size_t src_len, hps_char_policy_fn policy) {
    hps_status st;
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (src_len > (cap - *len)) return HPS_ERR_OVERFLOW;
    st = hps_str_rt_validate_range(src, src_len, cap - *len, policy);
    if (st != HPS_OK) return st;
    if (src_len > 0u) {
        hps_memmove(buf + *len, src, src_len);
        *len += src_len;
        buf[*len] = '\0';
    }
    return HPS_OK;
}

hps_status hps_str_rt_append(char *buf, size_t *len, size_t cap,
                               const char *src, hps_char_policy_fn policy) {
    size_t slen;
    if (!buf || !len || !src) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    slen = hps_bounded_strlen(src, (cap - *len) + 1u);
    return hps_str_rt_append_n(buf, len, cap, src, slen, policy);
}

hps_status hps_str_rt_push(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, char ch, hps_char_policy_fn policy) {
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (*len == cap) return HPS_ERR_OVERFLOW;
    if (ch == '\0' || (policy && !policy(ch))) return HPS_ERR_POLICY_VIOLATION;
    buf[*len] = ch;
    *len += 1u;
    buf[*len] = '\0';
    return HPS_OK;
}

hps_status hps_str_rt_pop(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, char *HPS_RESTRICT out_ch) {
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    if (*len == 0u) return HPS_ERR_UNDERFLOW;
    *len -= 1u;
    if (out_ch) *out_ch = buf[*len];
    buf[*len] = '\0';
    return HPS_OK;
}

hps_status hps_str_rt_pad_left(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap,
                                 size_t target_len, char pad_ch, hps_char_policy_fn policy) {
    size_t pad;
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (target_len > cap) return HPS_ERR_OVERFLOW;
    if (target_len <= *len) return HPS_OK;
    if (pad_ch == '\0' || (policy && !policy(pad_ch))) return HPS_ERR_POLICY_VIOLATION;
    pad = target_len - *len;
    hps_memmove(buf + pad, buf, *len);
    hps_memset(buf, (unsigned char)pad_ch, pad);
    *len = target_len;
    buf[*len] = '\0';
    return HPS_OK;
}

hps_status hps_str_rt_pad_right(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap,
                                  size_t target_len, char pad_ch, hps_char_policy_fn policy) {
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (target_len > cap) return HPS_ERR_OVERFLOW;
    if (target_len <= *len) return HPS_OK;
    if (pad_ch == '\0' || (policy && !policy(pad_ch))) return HPS_ERR_POLICY_VIOLATION;
    hps_memset(buf + *len, (unsigned char)pad_ch, target_len - *len);
    *len = target_len;
    buf[*len] = '\0';
    return HPS_OK;
}

bool hps_str_rt_equals_cstr(const char *buf, size_t len, const char *other) {
    size_t olen;
    if (!buf || !other) return false;
    olen = hps_bounded_strlen(other, len + 1u);
    if (olen != len) return false;
    return (len == 0u) ? true : (hps_memcmp(buf, other, len) == 0);
}

size_t hps_str_rt_find_char(const char *buf, size_t len, char needle, size_t start_pos) {
    size_t i;
    if (!buf || start_pos >= len) return HPS_NPOS;
    for (i = start_pos; i < len; ++i) {
        if (buf[i] == needle) return i;
    }
    return HPS_NPOS;
}

/* ==================== Fixed String (Storage) ==================== */

void hps_str_st_init(char *buf, size_t cap) {
    if (buf) hps_memset(buf, 0, cap + 1u);
}

void hps_str_st_wipe(char *buf, size_t cap) {
    if (buf) hps_secure_zero(buf, cap + 1u);
}

size_t hps_str_st_length(const char *buf, size_t cap) {
    return hps_bounded_strlen(buf, cap);
}

hps_status hps_str_st_normalize(char *buf, size_t cap, hps_char_policy_fn policy) {
    size_t len;
    hps_status st;
    if (!buf) return HPS_ERR_NULL_ARG;
    buf[cap] = '\0';
    len = hps_bounded_strlen(buf, cap);
    st = hps_str_rt_validate_range(buf, len, cap, policy);
    if (st != HPS_OK) return st;
    if (len < cap) {
        hps_memset(buf + len + 1u, 0, cap - len);
    }
    return HPS_OK;
}

hps_status hps_str_st_assign_n(char *buf, size_t cap, const char *src, size_t src_len, hps_char_policy_fn policy) {
    size_t dummy_len = 0u;
    return hps_str_rt_assign_n(buf, &dummy_len, cap, src, src_len, policy);
}

hps_status hps_str_st_assign(char *buf, size_t cap, const char *src, hps_char_policy_fn policy) {
    size_t dummy_len = 0u;
    return hps_str_rt_assign(buf, &dummy_len, cap, src, policy);
}
