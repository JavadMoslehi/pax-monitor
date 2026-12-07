#include "hps/hps_containers.h"
/* ==================== Common ==================== */

void hps_secure_zero(void *ptr, size_t len) {
    volatile unsigned char *p = (volatile unsigned char *)ptr;
    if (!p) return;
    while (len-- > 0u) {
        *p++ = 0u;
    }
}

/* ==================== Built-in Policies ==================== */

bool hps_char_any(char ch)         { (void)ch; return true; }
bool hps_char_ascii(char ch)       { return ((unsigned char)ch) <= 0x7Fu; }
bool hps_char_printable(char ch)   { const unsigned char u = (unsigned char)ch; return (u >= 0x20u && u <= 0x7Eu); }
bool hps_char_graphical(char ch)   { const unsigned char u = (unsigned char)ch; return (u >= 0x21u && u <= 0x7Eu); }
bool hps_char_digit(char ch)       { return (ch >= '0' && ch <= '9'); }
bool hps_char_alpha_lower(char ch) { return (ch >= 'a' && ch <= 'z'); }
bool hps_char_alpha_upper(char ch) { return (ch >= 'A' && ch <= 'Z'); }
bool hps_char_alpha(char ch)       { return hps_char_alpha_lower(ch) || hps_char_alpha_upper(ch); }
bool hps_char_alnum(char ch)       { return hps_char_alpha(ch) || hps_char_digit(ch); }
bool hps_char_alnum_space(char ch) { return hps_char_alnum(ch) || (ch == ' '); }
bool hps_char_hex_upper(char ch)   { return hps_char_digit(ch) || (ch >= 'A' && ch <= 'F'); }
bool hps_char_hex_lower(char ch)   { return hps_char_digit(ch) || (ch >= 'a' && ch <= 'f'); }
bool hps_char_hex(char ch)         { return hps_char_hex_upper(ch) || hps_char_hex_lower(ch); }
bool hps_char_ipv4(char ch)        { return hps_char_digit(ch) || (ch == '.'); }
bool hps_char_phone(char ch)       { return hps_char_digit(ch) || (ch == '+') || (ch == '-') || (ch == ' '); }
bool hps_char_identifier(char ch)  { return hps_char_alnum(ch) || (ch == '_') || (ch == '-'); }

bool hps_elem_any(const void *elem)        { (void)elem; return true; }
bool hps_elem_u8_nonzero(const void *elem) { return elem && (*(const unsigned char *)elem != 0u); }
bool hps_elem_u8_ascii(const void *elem)   { return elem && (*(const unsigned char *)elem <= 0x7Fu); }

/* ==================== Fixed String (Runtime) ==================== */

static size_t hps_bounded_strlen(const char *s, size_t max_len) {
    if (!s) return 0u;
    size_t i = 0u;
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
    if (src_len > cap) return HPS_ERR_OVERFLOW;
    if (src_len > 0u && !src) return HPS_ERR_NULL_ARG;
    for (size_t i = 0u; i < src_len; ++i) {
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
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    buf[cap] = '\0';
    const size_t actual = hps_bounded_strlen(buf, cap);
    const hps_status st = hps_str_rt_validate_range(buf, actual, cap, policy);
    if (st != HPS_OK) return st;
    *len = actual;
    return HPS_OK;
}

hps_status hps_str_rt_assign_n(char *buf, size_t *len, size_t cap,
                                 const char *src, size_t src_len, hps_char_policy_fn policy) {
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    const hps_status st = hps_str_rt_validate_range(src, src_len, cap, policy);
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
    if (!buf || !len || !src) return HPS_ERR_NULL_ARG;
    const size_t slen = hps_bounded_strlen(src, cap + 1u);
    if (slen > cap) return HPS_ERR_OVERFLOW;
    return hps_str_rt_assign_n(buf, len, cap, src, slen, policy);
}

hps_status hps_str_rt_assign_exact(char *buf, size_t *len, size_t cap,
                                     const char *src, hps_char_policy_fn policy) {
    if (!buf || !len || !src) return HPS_ERR_NULL_ARG;
    const size_t slen = hps_bounded_strlen(src, cap + 1u);
    if (slen != cap) return HPS_ERR_EXACT_LEN;
    return hps_str_rt_assign_n(buf, len, cap, src, slen, policy);
}

hps_status hps_str_rt_append_n(char *buf, size_t *len, size_t cap,
                                 const char *src, size_t src_len, hps_char_policy_fn policy) {
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (src_len > (cap - *len)) return HPS_ERR_OVERFLOW;
    const hps_status st = hps_str_rt_validate_range(src, src_len, cap - *len, policy);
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
    if (!buf || !len || !src) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    const size_t slen = hps_bounded_strlen(src, (cap - *len) + 1u);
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
    if (!buf || !len) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (target_len > cap) return HPS_ERR_OVERFLOW;
    if (target_len <= *len) return HPS_OK;
    if (pad_ch == '\0' || (policy && !policy(pad_ch))) return HPS_ERR_POLICY_VIOLATION;
    const size_t pad = target_len - *len;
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
    if (!buf || !other) return false;
    const size_t olen = hps_bounded_strlen(other, len + 1u);
    if (olen != len) return false;
    return (len == 0u) ? true : (hps_memcmp(buf, other, len) == 0);
}

size_t hps_str_rt_find_char(const char *buf, size_t len, char needle, size_t start_pos) {
    if (!buf || start_pos >= len) return HPS_NPOS;
    for (size_t i = start_pos; i < len; ++i) {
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
    if (!buf) return HPS_ERR_NULL_ARG;
    buf[cap] = '\0';
    const size_t len = hps_bounded_strlen(buf, cap);
    const hps_status st = hps_str_rt_validate_range(buf, len, cap, policy);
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

/* ==================== Generic Typed Fixed Vector ==================== */

void hps_vec_rt_init(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz) {
    if (!data || !len) return;
    hps_memset(data, 0, cap * elem_sz);
    *len = 0u;
}

void hps_vec_rt_wipe(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz) {
    if (!data || !len) return;
    hps_secure_zero(data, cap * elem_sz);
    *len = 0u;
}

hps_status hps_vec_rt_validate(const void *src, size_t count, size_t elem_sz, hps_elem_policy_fn policy) {
    if (count > 0u && !src) return HPS_ERR_NULL_ARG;
    if (!policy) return HPS_OK;
    const unsigned char *bytes = (const unsigned char *)src;
    for (size_t i = 0u; i < count; ++i) {
        if (!policy(bytes + (i * elem_sz))) {
            return HPS_ERR_POLICY_VIOLATION;
        }
    }
    return HPS_OK;
}

hps_status hps_vec_rt_assign(void *data, size_t *len, size_t cap, size_t elem_sz,
                            const void *src, size_t count, hps_elem_policy_fn policy) {
    if (!data || !len) return HPS_ERR_NULL_ARG;
    if (count > cap) return HPS_ERR_OVERFLOW;
    const hps_status st = hps_vec_rt_validate(src, count, elem_sz, policy);
    if (st != HPS_OK) return st;
    if (count > 0u) {
        hps_memmove(data, src, count * elem_sz);
    }
    if (count < cap) {
        hps_memset((unsigned char *)data + (count * elem_sz), 0, (cap - count) * elem_sz);
    }
    *len = count;
    return HPS_OK;
}

hps_status hps_vec_rt_append(void *data, size_t *len, size_t cap, size_t elem_sz,
                            const void *src, size_t count, hps_elem_policy_fn policy) {
    if (!data || !len) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (count > (cap - *len)) return HPS_ERR_OVERFLOW;
    const hps_status st = hps_vec_rt_validate(src, count, elem_sz, policy);
    if (st != HPS_OK) return st;
    if (count > 0u) {
        hps_memmove((unsigned char *)data + (*len * elem_sz), src, count * elem_sz);
        *len += count;
    }
    return HPS_OK;
}

hps_status hps_vec_rt_push(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz,
                          const void *HPS_RESTRICT elem, hps_elem_policy_fn policy) {
    if (!data || !len || !elem) return HPS_ERR_NULL_ARG;
    if (*len > cap) return HPS_ERR_CORRUPT_STATE;
    if (*len == cap) return HPS_ERR_OVERFLOW;
    if (policy && !policy(elem)) return HPS_ERR_POLICY_VIOLATION;
    hps_memcpy((unsigned char *)data + (*len * elem_sz), elem, elem_sz);
    *len += 1u;
    return HPS_OK;
}

hps_status hps_vec_rt_pop(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t elem_sz, void *HPS_RESTRICT out_elem) {
    if (!data || !len) return HPS_ERR_NULL_ARG;
    if (*len == 0u) return HPS_ERR_UNDERFLOW;
    *len -= 1u;
    if (out_elem) {
        hps_memcpy(out_elem, (unsigned char *)data + (*len * elem_sz), elem_sz);
    }
    hps_memset((unsigned char *)data + (*len * elem_sz), 0, elem_sz);
    return HPS_OK;
}

hps_status hps_vec_rt_get_at(const void *HPS_RESTRICT data, size_t len, size_t elem_sz, size_t index, void *HPS_RESTRICT out_elem) {
    if (!data || !out_elem) return HPS_ERR_NULL_ARG;
    if (index >= len) return HPS_ERR_OUT_OF_RANGE;
    hps_memcpy(out_elem, (const unsigned char *)data + (index * elem_sz), elem_sz);
    return HPS_OK;
}

hps_status hps_vec_rt_set_at(void *HPS_RESTRICT data, size_t len, size_t elem_sz, size_t index,
                            const void *HPS_RESTRICT elem, hps_elem_policy_fn policy) {
    if (!data || !elem) return HPS_ERR_NULL_ARG;
    if (index >= len) return HPS_ERR_OUT_OF_RANGE;
    if (policy && !policy(elem)) return HPS_ERR_POLICY_VIOLATION;
    hps_memcpy((unsigned char *)data + (index * elem_sz), elem, elem_sz);
    return HPS_OK;
}

hps_status hps_vec_rt_erase_at(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t elem_sz, size_t index) {
    if (!data || !len) return HPS_ERR_NULL_ARG;
    if (index >= *len) return HPS_ERR_OUT_OF_RANGE;
    unsigned char *bytes = (unsigned char *)data;
    if (index + 1u < *len) {
        hps_memmove(bytes + (index * elem_sz),
                bytes + ((index + 1u) * elem_sz),
                (*len - index - 1u) * elem_sz);
    }
    *len -= 1u;
    hps_memset(bytes + (*len * elem_sz), 0, elem_sz);
    return HPS_OK;
}

bool hps_vec_rt_equals(const void *a, size_t len_a, const void *b, size_t len_b, size_t elem_sz) {
    if (!a || !b || len_a != len_b) return false;
    return (len_a == 0u) ? true : (hps_memcmp(a, b, len_a * elem_sz) == 0);
}
