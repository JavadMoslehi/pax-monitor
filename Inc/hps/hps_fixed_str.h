#ifndef HPS_FIXED_STR_H
#define HPS_FIXED_STR_H

/*
 * hps_fixed_str.h — Policy-enforced fixed-capacity owned strings (C99).
 *
 * Two layouts:
 *  1) Runtime:  HPS_STR_FIXED_DEFINE(name, cap, policy_fn)
 *     Layout:   { size_t length; char data[cap + 1]; }
 *
 *  2) Storage:  HPS_STR_STORAGE_DEFINE(name, cap, policy_fn)
 *     Layout:   packed { char data[cap + 1]; }
 */

#include "hps_common.h"
#include "hps_policy.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Shared runtime core (compiled once in hps_containers.c) --------- */
void         hps_str_rt_init(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap);
void         hps_str_rt_wipe(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap);
hps_status_t hps_str_rt_validate_range(const char *src, size_t src_len, size_t cap, hps_char_policy_fn policy);
bool         hps_str_rt_is_valid(const char *buf, size_t len, size_t cap, hps_char_policy_fn policy);
hps_status_t hps_str_rt_sync_length(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, hps_char_policy_fn policy);
hps_status_t hps_str_rt_assign_n(char *buf, size_t *len, size_t cap, const char *src, size_t src_len, hps_char_policy_fn policy);
hps_status_t hps_str_rt_assign(char *buf, size_t *len, size_t cap, const char *src, hps_char_policy_fn policy);
hps_status_t hps_str_rt_assign_exact(char *buf, size_t *len, size_t cap, const char *src, hps_char_policy_fn policy);
hps_status_t hps_str_rt_append_n(char *buf, size_t *len, size_t cap, const char *src, size_t src_len, hps_char_policy_fn policy);
hps_status_t hps_str_rt_append(char *buf, size_t *len, size_t cap, const char *src, hps_char_policy_fn policy);
hps_status_t hps_str_rt_push(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, char ch, hps_char_policy_fn policy);
hps_status_t hps_str_rt_pop(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, char *HPS_RESTRICT out_ch);
hps_status_t hps_str_rt_pad_left(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, size_t target_len, char pad_ch, hps_char_policy_fn policy);
hps_status_t hps_str_rt_pad_right(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, size_t target_len, char pad_ch, hps_char_policy_fn policy);
bool         hps_str_rt_equals_cstr(const char *buf, size_t len, const char *other);
size_t       hps_str_rt_find_char(const char *buf, size_t len, char needle, size_t start_pos);

/* ---- Shared storage core (compiled once in hps_containers.c) --------- */
void         hps_str_st_init(char *buf, size_t cap);
void         hps_str_st_wipe(char *buf, size_t cap);
size_t       hps_str_st_length(const char *buf, size_t cap);
hps_status_t hps_str_st_normalize(char *buf, size_t cap, hps_char_policy_fn policy);
hps_status_t hps_str_st_assign_n(char *buf, size_t cap, const char *src, size_t src_len, hps_char_policy_fn policy);
hps_status_t hps_str_st_assign(char *buf, size_t cap, const char *src, hps_char_policy_fn policy);

/* ======================================================================
 * Runtime Fixed String Generator
 *   Example: HPS_STR_FIXED_DEFINE(merchant_id, 15, hps_char_digit)
 * ====================================================================== */
#define HPS_STR_FIXED_DEFINE(name_, cap_, policy_fn_) \
    typedef struct name_##_s { \
        size_t length; \
        char   data[HPS_CHECKED_CAP_((cap_), HPS_STR_MAX_CAP) + 1u]; \
    } name_##_t; \
    HPS_STATIC_INLINE size_t name_##_capacity(void) { return (size_t)(cap_); } \
    HPS_STATIC_INLINE void name_##_init(name_##_t *self) { \
        if (self) hps_str_rt_init(self->data, &self->length, (size_t)(cap_)); \
    } \
    HPS_STATIC_INLINE void name_##_clear(name_##_t *self) { name_##_init(self); } \
    HPS_STATIC_INLINE void name_##_wipe(name_##_t *self) { \
        if (self) hps_str_rt_wipe(self->data, &self->length, (size_t)(cap_)); \
    } \
    HPS_STATIC_INLINE size_t name_##_len(const name_##_t *self) { \
        return self ? self->length : 0u; \
    } \
    HPS_STATIC_INLINE size_t name_##_remaining(const name_##_t *self) { \
        return (self && self->length <= (size_t)(cap_)) ? ((size_t)(cap_) - self->length) : 0u; \
    } \
    HPS_STATIC_INLINE bool name_##_is_empty(const name_##_t *self) { \
        return (!self || self->length == 0u); \
    } \
    HPS_STATIC_INLINE bool name_##_is_full(const name_##_t *self) { \
        return (self && self->length == (size_t)(cap_)); \
    } \
    HPS_STATIC_INLINE const char *name_##_cstr(const name_##_t *self) { \
        return self ? self->data : ""; \
    } \
    HPS_STATIC_INLINE hps_str_view_t name_##_view(const name_##_t *self) { \
        return hps_str_view_make(self ? self->data : "", self ? self->length : 0u); \
    } \
    HPS_STATIC_INLINE bool name_##_is_valid(const name_##_t *self) { \
        return self ? hps_str_rt_is_valid(self->data, self->length, (size_t)(cap_), (policy_fn_)) : false; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_sync(name_##_t *self) { \
        return self ? hps_str_rt_sync_length(self->data, &self->length, (size_t)(cap_), (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set(name_##_t *self, const char *src) { \
        return self ? hps_str_rt_assign(self->data, &self->length, (size_t)(cap_), src, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set_n(name_##_t *self, const char *src, size_t src_len) { \
        return self ? hps_str_rt_assign_n(self->data, &self->length, (size_t)(cap_), src, src_len, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set_view(name_##_t *self, hps_str_view_t view) { \
        return self ? hps_str_rt_assign_n(self->data, &self->length, (size_t)(cap_), view.data, view.length, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set_exact(name_##_t *self, const char *src) { \
        return self ? hps_str_rt_assign_exact(self->data, &self->length, (size_t)(cap_), src, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_append(name_##_t *self, const char *src) { \
        return self ? hps_str_rt_append(self->data, &self->length, (size_t)(cap_), src, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_append_n(name_##_t *self, const char *src, size_t src_len) { \
        return self ? hps_str_rt_append_n(self->data, &self->length, (size_t)(cap_), src, src_len, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_push(name_##_t *self, char ch) { \
        return self ? hps_str_rt_push(self->data, &self->length, (size_t)(cap_), ch, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_pop(name_##_t *self, char *out_ch) { \
        return self ? hps_str_rt_pop(self->data, &self->length, out_ch) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_pad_left(name_##_t *self, size_t width, char pad_ch) { \
        return self ? hps_str_rt_pad_left(self->data, &self->length, (size_t)(cap_), width, pad_ch, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_pad_right(name_##_t *self, size_t width, char pad_ch) { \
        return self ? hps_str_rt_pad_right(self->data, &self->length, (size_t)(cap_), width, pad_ch, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE bool name_##_equals_cstr(const name_##_t *self, const char *other) { \
        return self ? hps_str_rt_equals_cstr(self->data, self->length, other) : false; \
    } \
    HPS_STATIC_INLINE size_t name_##_find_char(const name_##_t *self, char needle, size_t pos) { \
        return self ? hps_str_rt_find_char(self->data, self->length, needle, pos) : HPS_NPOS; \
    }

/* ======================================================================
 * Storage Fixed String Generator (packed, no size_t — for binary files)
 * ====================================================================== */
#define HPS_STR_STORAGE_DEFINE(name_, cap_, policy_fn_) \
    typedef HPS_PACKED_PREFIX struct name_##_s { \
        char data[HPS_CHECKED_CAP_((cap_), HPS_STR_MAX_CAP) + 1u]; \
    } HPS_PACKED_SUFFIX name_##_t; \
    HPS_STATIC_INLINE size_t name_##_capacity(void) { return (size_t)(cap_); } \
    HPS_STATIC_INLINE void name_##_init(name_##_t *self) { \
        if (self) hps_str_st_init(self->data, (size_t)(cap_)); \
    } \
    HPS_STATIC_INLINE void name_##_wipe(name_##_t *self) { \
        if (self) hps_str_st_wipe(self->data, (size_t)(cap_)); \
    } \
    HPS_STATIC_INLINE size_t name_##_len(const name_##_t *self) { \
        return self ? hps_str_st_length(self->data, (size_t)(cap_)) : 0u; \
    } \
    HPS_STATIC_INLINE const char *name_##_cstr(const name_##_t *self) { \
        return self ? self->data : ""; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_normalize(name_##_t *self) { \
        return self ? hps_str_st_normalize(self->data, (size_t)(cap_), (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set(name_##_t *self, const char *src) { \
        return self ? hps_str_st_assign(self->data, (size_t)(cap_), src, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set_n(name_##_t *self, const char *src, size_t src_len) { \
        return self ? hps_str_st_assign_n(self->data, (size_t)(cap_), src, src_len, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    }

#ifdef __cplusplus
}
#endif

#endif /* HPS_FIXED_STR_H */
