#ifndef HPS_FIXED_STR_H
#define HPS_FIXED_STR_H

/*
 * hps_fixed_str.h -- Policy-enforced fixed-capacity owned strings (C89..C23 & C++).
 *
 * Three ergonomic tiers (all validated by HPS_CHECKED_CAP_ / HPS_STR_LIT_CHECK_):
 *
 *  1) Local / File-Scope Raw C-String (100% compatible with legacy char* APIs):
 *       hps_cstr_define(pass, 4);                        // char pass[5] = {0};
 *       hps_cstr_define_from(pass, 4, "1234");           // char pass[5] = "1234";
 *       hps_cstr_define_from_ex(static const, tag, 3, "PAX");
 *       hps_cstr_set(pass, "9876", hps_char_digit);
 *       hps_cstr_wipe(pass);
 *
 *  2) Local / File-Scope Owned Struct String (O(1) length, zero-cost bounds):
 *       hps_str_define(buf, 32);                         // works INSIDE any function!
 *       hps_str_define_from(pin, 4, "1234");             // compile error if lit > cap!
 *       hps_str_append(buf, "OK", hps_char_alpha);
 *       hps_str_wipe(pin);
 *
 *  3) Reusable Named Typed String (file scope, generates struct + typed methods):
 *       HPS_STR_FIXED_DEFINE(ecd_terminal_id, 8, hps_char_digit)
 *       HPS_STR_FIXED_DEFINE_EX(HPS_STATIC_INLINE, my_str, 16, hps_char_alnum)
 *       HPS_STR_STORAGE_DEFINE(my_disk_str, 15, hps_char_digit)
 *     NOTE: Generated type name is `name_` (no `_t` suffix).
 */

#include "hps_common.h"
#include "hps_policy.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Shared runtime core (compiled once in hps_containers.c) --------- */
void       hps_str_rt_init(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap);
void       hps_str_rt_wipe(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap);
hps_status hps_str_rt_validate_range(const char *src, size_t src_len, size_t cap, hps_char_policy_fn policy);
bool       hps_str_rt_is_valid(const char *buf, size_t len, size_t cap, hps_char_policy_fn policy);
hps_status hps_str_rt_sync_length(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, hps_char_policy_fn policy);
hps_status hps_str_rt_assign_n(char *buf, size_t *len, size_t cap, const char *src, size_t src_len, hps_char_policy_fn policy);
hps_status hps_str_rt_assign(char *buf, size_t *len, size_t cap, const char *src, hps_char_policy_fn policy);
hps_status hps_str_rt_assign_exact(char *buf, size_t *len, size_t cap, const char *src, hps_char_policy_fn policy);
hps_status hps_str_rt_append_n(char *buf, size_t *len, size_t cap, const char *src, size_t src_len, hps_char_policy_fn policy);
hps_status hps_str_rt_append(char *buf, size_t *len, size_t cap, const char *src, hps_char_policy_fn policy);
hps_status hps_str_rt_push(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, char ch, hps_char_policy_fn policy);
hps_status hps_str_rt_pop(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, char *HPS_RESTRICT out_ch);
hps_status hps_str_rt_pad_left(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, size_t target_len, char pad_ch, hps_char_policy_fn policy);
hps_status hps_str_rt_pad_right(char *HPS_RESTRICT buf, size_t *HPS_RESTRICT len, size_t cap, size_t target_len, char pad_ch, hps_char_policy_fn policy);
bool       hps_str_rt_equals_cstr(const char *buf, size_t len, const char *other);
size_t     hps_str_rt_find_char(const char *buf, size_t len, char needle, size_t start_pos);

/* ---- Shared storage core (compiled once in hps_containers.c) --------- */
void       hps_str_st_init(char *buf, size_t cap);
void       hps_str_st_wipe(char *buf, size_t cap);
size_t     hps_str_st_length(const char *buf, size_t cap);
hps_status hps_str_st_normalize(char *buf, size_t cap, hps_char_policy_fn policy);
hps_status hps_str_st_assign_n(char *buf, size_t cap, const char *src, size_t src_len, hps_char_policy_fn policy);
hps_status hps_str_st_assign(char *buf, size_t cap, const char *src, hps_char_policy_fn policy);

/* ======================================================================
 * Tier 1: Function-Local & File-Scope Raw C-String Macros
 *   char name[cap + 1] with compile-time capacity & literal-fit checks
 * ====================================================================== */


//#define hps_cstr_define(name_, cap_) \
//    char name_[HPS_CHECKED_CAP_((cap_), HPS_STR_MAX_CAP) + 1u] = HPS_ZERO_INIT_
//
//#define hps_cstr_define_from(name_, cap_, lit_) \
//    char name_[HPS_STR_LIT_CHECK_((cap_), (lit_)) + 1u] = lit_
//
//#define hps_cstr_define_ex(linkage_, name_, cap_) \
//    linkage_ char name_[HPS_CHECKED_CAP_((cap_), HPS_STR_MAX_CAP) + 1u] = HPS_ZERO_INIT_
//
//#define hps_cstr_define_from_ex(linkage_, name_, cap_, lit_) \
//    linkage_ char name_[HPS_STR_LIT_CHECK_((cap_), (lit_)) + 1u] = lit_

/* ۱) فیلد داخل struct / union (بدون مقداردهی اولیه و بدون linkage) */
#define hps_cstr_field(name_, cap_) \
    char name_[HPS_CHECKED_CAP_((cap_), HPS_STR_MAX_CAP) + 1u]

/* ۲) اعلان extern در فایل هدر (.h) — بدون مقداردهی اولیه */
#define hps_cstr_extern(name_, cap_) \
    extern hps_cstr_field(name_, cap_)

/* ۳) تعریف متغیر صفرشده (درون تابع یا سطح فایل) */
#define hps_cstr_define(name_, cap_) \
    hps_cstr_field(name_, cap_) = HPS_ZERO_INIT_

#define hps_cstr_define_ex(linkage_, name_, cap_) \
    linkage_ hps_cstr_field(name_, cap_) = HPS_ZERO_INIT_

/* ۴) تعریف متغیر با رشته ثابت (با ولیدیشن طول رشته در زمان کامپایل) */
#define hps_cstr_define_from(name_, cap_, lit_) \
    char name_[HPS_STR_LIT_CHECK_((cap_), (lit_)) + 1u] = lit_

#define hps_cstr_define_from_ex(linkage_, name_, cap_, lit_) \
    linkage_ char name_[HPS_STR_LIT_CHECK_((cap_), (lit_)) + 1u] = lit_



/* Safe operations on arrays declared with hps_cstr_define* (pass array directly, NOT char*) */
#define hps_cstr_cap(arr_)                   (sizeof(arr_) - 1u)
#define hps_cstr_len(arr_)                   hps_str_st_length((arr_), sizeof(arr_) - 1u)
#define hps_cstr_clear(arr_)                 hps_str_st_init((arr_), sizeof(arr_) - 1u)
#define hps_cstr_wipe(arr_)                  hps_str_st_wipe((arr_), sizeof(arr_) - 1u)
#define hps_cstr_set(arr_, src_, pol_)       hps_str_st_assign((arr_), sizeof(arr_) - 1u, (src_), (pol_))
#define hps_cstr_set_n(arr_, src_, n_, pol_) hps_str_st_assign_n((arr_), sizeof(arr_) - 1u, (src_), (n_), (pol_))
#define hps_cstr_normalize(arr_, pol_)       hps_str_st_normalize((arr_), sizeof(arr_) - 1u, (pol_))
#define hps_cstr_view(arr_)                  hps_str_view_make((arr_), hps_str_st_length((arr_), sizeof(arr_) - 1u))

/* ======================================================================
 * Tier 2: Function-Local & File-Scope Owned Struct String Macros
 *   { size_t length; char data[cap + 1]; } — usable inside ANY function!
 * ====================================================================== */
#define hps_str_define(name_, cap_) \
    struct { \
        size_t length; \
        char   data[HPS_CHECKED_CAP_((cap_), HPS_STR_MAX_CAP) + 1u]; \
    } name_ = HPS_ZERO_INIT_

#define hps_str_define_from(name_, cap_, lit_) \
    struct { \
        size_t length; \
        char   data[HPS_STR_LIT_CHECK_((cap_), (lit_)) + 1u]; \
    } name_ = { sizeof(lit_) - 1u, lit_ }

#define hps_str_define_ex(linkage_, name_, cap_) \
    linkage_ hps_str_define(name_, cap_)

#define hps_str_define_from_ex(linkage_, name_, cap_, lit_) \
    linkage_ hps_str_define_from(name_, cap_, lit_)

/* Generic operations on ANY runtime fixed string (both Tier 2 local & Tier 3 named) */
#define hps_str_cap(s_)                      (sizeof((s_).data) - 1u)
#define hps_str_len(s_)                      ((s_).length)
#define hps_str_remaining(s_)                (((s_).length <= hps_str_cap(s_)) ? (hps_str_cap(s_) - (s_).length) : 0u)
#define hps_str_is_empty(s_)                 ((s_).length == 0u)
#define hps_str_is_full(s_)                  ((s_).length == hps_str_cap(s_))
#define hps_str_cstr(s_)                     ((const char *)(s_).data)
#define hps_str_view(s_)                     hps_str_view_make((s_).data, (s_).length)
#define hps_str_init(s_)                     hps_str_rt_init((s_).data, &(s_).length, hps_str_cap(s_))
#define hps_str_clear(s_)                    hps_str_rt_init((s_).data, &(s_).length, hps_str_cap(s_))
#define hps_str_wipe(s_)                     hps_str_rt_wipe((s_).data, &(s_).length, hps_str_cap(s_))
#define hps_str_is_valid(s_, pol_)           hps_str_rt_is_valid((s_).data, (s_).length, hps_str_cap(s_), (pol_))
#define hps_str_sync(s_, pol_)               hps_str_rt_sync_length((s_).data, &(s_).length, hps_str_cap(s_), (pol_))
#define hps_str_set(s_, src_, pol_)          hps_str_rt_assign((s_).data, &(s_).length, hps_str_cap(s_), (src_), (pol_))
#define hps_str_set_n(s_, src_, n_, pol_)    hps_str_rt_assign_n((s_).data, &(s_).length, hps_str_cap(s_), (src_), (n_), (pol_))
#define hps_str_set_exact(s_, src_, pol_)    hps_str_rt_assign_exact((s_).data, &(s_).length, hps_str_cap(s_), (src_), (pol_))
#define hps_str_append(s_, src_, pol_)       hps_str_rt_append((s_).data, &(s_).length, hps_str_cap(s_), (src_), (pol_))
#define hps_str_append_n(s_, src_, n_, pol_) hps_str_rt_append_n((s_).data, &(s_).length, hps_str_cap(s_), (src_), (n_), (pol_))
#define hps_str_push(s_, ch_, pol_)          hps_str_rt_push((s_).data, &(s_).length, hps_str_cap(s_), (ch_), (pol_))
#define hps_str_pop(s_, out_ch_)             hps_str_rt_pop((s_).data, &(s_).length, (out_ch_))
#define hps_str_pad_left(s_, w_, ch_, pol_)  hps_str_rt_pad_left((s_).data, &(s_).length, hps_str_cap(s_), (w_), (ch_), (pol_))
#define hps_str_pad_right(s_, w_, ch_, pol_) hps_str_rt_pad_right((s_).data, &(s_).length, hps_str_cap(s_), (w_), (ch_), (pol_))
#define hps_str_equals_cstr(s_, other_)      hps_str_rt_equals_cstr((s_).data, (s_).length, (other_))
#define hps_str_find_char(s_, ch_, pos_)     hps_str_rt_find_char((s_).data, (s_).length, (ch_), (pos_))

/* ======================================================================
 * Tier 3: Named Reusable Runtime Fixed String Generator (File Scope)
 *   Generates type `name_` (no `_t` suffix) + typed methods with `linkage_`
 * ====================================================================== */
#define HPS_STR_FIXED_DEFINE_EX(linkage_, name_, cap_, policy_fn_) \
    typedef struct name_##_s { \
        size_t length; \
        char   data[HPS_CHECKED_CAP_((cap_), HPS_STR_MAX_CAP) + 1u]; \
    } name_; \
    linkage_ size_t name_##_capacity(void) { return (size_t)(cap_); } \
    linkage_ void name_##_init(name_ *self) { \
        if (self) hps_str_rt_init(self->data, &self->length, (size_t)(cap_)); \
    } \
    linkage_ void name_##_clear(name_ *self) { name_##_init(self); } \
    linkage_ void name_##_wipe(name_ *self) { \
        if (self) hps_str_rt_wipe(self->data, &self->length, (size_t)(cap_)); \
    } \
    linkage_ size_t name_##_len(const name_ *self) { \
        return self ? self->length : 0u; \
    } \
    linkage_ size_t name_##_remaining(const name_ *self) { \
        return (self && self->length <= (size_t)(cap_)) ? ((size_t)(cap_) - self->length) : 0u; \
    } \
    linkage_ bool name_##_is_empty(const name_ *self) { \
        return (bool)(!self || self->length == 0u); \
    } \
    linkage_ bool name_##_is_full(const name_ *self) { \
        return (bool)(self && self->length == (size_t)(cap_)); \
    } \
    linkage_ const char *name_##_cstr(const name_ *self) { \
        return self ? self->data : ""; \
    } \
    linkage_ hps_str_view name_##_view(const name_ *self) { \
        return hps_str_view_make(self ? self->data : "", self ? self->length : 0u); \
    } \
    linkage_ bool name_##_is_valid(const name_ *self) { \
        return self ? hps_str_rt_is_valid(self->data, self->length, (size_t)(cap_), (policy_fn_)) : false; \
    } \
    linkage_ hps_status name_##_sync(name_ *self) { \
        return self ? hps_str_rt_sync_length(self->data, &self->length, (size_t)(cap_), (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_set(name_ *self, const char *src) { \
        return self ? hps_str_rt_assign(self->data, &self->length, (size_t)(cap_), src, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_set_n(name_ *self, const char *src, size_t src_len) { \
        return self ? hps_str_rt_assign_n(self->data, &self->length, (size_t)(cap_), src, src_len, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_set_view(name_ *self, hps_str_view view) { \
        return self ? hps_str_rt_assign_n(self->data, &self->length, (size_t)(cap_), view.data, view.length, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_set_exact(name_ *self, const char *src) { \
        return self ? hps_str_rt_assign_exact(self->data, &self->length, (size_t)(cap_), src, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_append(name_ *self, const char *src) { \
        return self ? hps_str_rt_append(self->data, &self->length, (size_t)(cap_), src, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_append_n(name_ *self, const char *src, size_t src_len) { \
        return self ? hps_str_rt_append_n(self->data, &self->length, (size_t)(cap_), src, src_len, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_push(name_ *self, char ch) { \
        return self ? hps_str_rt_push(self->data, &self->length, (size_t)(cap_), ch, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_pop(name_ *self, char *out_ch) { \
        return self ? hps_str_rt_pop(self->data, &self->length, out_ch) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_pad_left(name_ *self, size_t width, char pad_ch) { \
        return self ? hps_str_rt_pad_left(self->data, &self->length, (size_t)(cap_), width, pad_ch, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_pad_right(name_ *self, size_t width, char pad_ch) { \
        return self ? hps_str_rt_pad_right(self->data, &self->length, (size_t)(cap_), width, pad_ch, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ bool name_##_equals_cstr(const name_ *self, const char *other) { \
        return self ? hps_str_rt_equals_cstr(self->data, self->length, other) : false; \
    } \
    linkage_ size_t name_##_find_char(const name_ *self, char needle, size_t pos) { \
        return self ? hps_str_rt_find_char(self->data, self->length, needle, pos) : HPS_NPOS; \
    }

#define HPS_STR_FIXED_DEFINE(name_, cap_, policy_fn_) \
    HPS_STR_FIXED_DEFINE_EX(HPS_STATIC_INLINE, name_, cap_, policy_fn_)

/* ======================================================================
 * Tier 3b: Storage Fixed String Generator (packed, no size_t — binary files)
 * ====================================================================== */
#define HPS_STR_STORAGE_DEFINE_EX(linkage_, name_, cap_, policy_fn_) \
    typedef HPS_PACKED_PREFIX struct name_##_s { \
        char data[HPS_CHECKED_CAP_((cap_), HPS_STR_MAX_CAP) + 1u]; \
    } HPS_PACKED_SUFFIX name_; \
    linkage_ size_t name_##_capacity(void) { return (size_t)(cap_); } \
    linkage_ void name_##_init(name_ *self) { \
        if (self) hps_str_st_init(self->data, (size_t)(cap_)); \
    } \
    linkage_ void name_##_wipe(name_ *self) { \
        if (self) hps_str_st_wipe(self->data, (size_t)(cap_)); \
    } \
    linkage_ size_t name_##_len(const name_ *self) { \
        return self ? hps_str_st_length(self->data, (size_t)(cap_)) : 0u; \
    } \
    linkage_ const char *name_##_cstr(const name_ *self) { \
        return self ? self->data : ""; \
    } \
    linkage_ hps_status name_##_normalize(name_ *self) { \
        return self ? hps_str_st_normalize(self->data, (size_t)(cap_), (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_set(name_ *self, const char *src) { \
        return self ? hps_str_st_assign(self->data, (size_t)(cap_), src, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_set_n(name_ *self, const char *src, size_t src_len) { \
        return self ? hps_str_st_assign_n(self->data, (size_t)(cap_), src, src_len, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    }

#define HPS_STR_STORAGE_DEFINE(name_, cap_, policy_fn_) \
    HPS_STR_STORAGE_DEFINE_EX(HPS_STATIC_INLINE, name_, cap_, policy_fn_)

#ifdef __cplusplus
}
#endif

#endif /* HPS_FIXED_STR_H */
