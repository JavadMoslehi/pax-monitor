#ifndef HPS_FIXED_VEC_H
#define HPS_FIXED_VEC_H

/*
 * hps_fixed_vec.h -- Generic typed fixed-capacity containers (C89..C23 & C++, zero heap).
 *
 * Declare a type once, then use it for fields and objects.
 *
 *     hps_carray_declare(rx_storage, unsigned char, 64);
 *     hps_carray_define(raw, rx_storage_t);
 *     hps_vec_declare(rx_vector, unsigned char, 64);
 *     hps_vec_define(rx, rx_vector_t);
 *     hps_vec_define_from(tpdu, rx_vector_t, unsigned char, 0x60, 0x01); // C99+
 *
 * The uppercase generators also provide typed operations and element policies.
 */

#include "hps/base/hps_common.h"
#include "hps/memory/hps_memory.h"
#include "hps/base/hps_policy.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Shared type-erased vector core (compiled once in hps_fixed_vec.c) */
void       hps_vec_rt_init(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz);
void       hps_vec_rt_wipe(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz);
hps_status hps_vec_rt_validate(const void *src, size_t count, size_t elem_sz, hps_elem_policy_fn policy);
hps_status hps_vec_rt_assign(void *data, size_t *len, size_t cap, size_t elem_sz,
                             const void *src, size_t count, hps_elem_policy_fn policy);
hps_status hps_vec_rt_append(void *data, size_t *len, size_t cap, size_t elem_sz,
                             const void *src, size_t count, hps_elem_policy_fn policy);
hps_status hps_vec_rt_push(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t cap, size_t elem_sz,
                           const void *HPS_RESTRICT elem, hps_elem_policy_fn policy);
hps_status hps_vec_rt_pop(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t elem_sz, void *HPS_RESTRICT out_elem);
hps_status hps_vec_rt_get_at(const void *HPS_RESTRICT data, size_t len, size_t elem_sz, size_t index, void *HPS_RESTRICT out_elem);
hps_status hps_vec_rt_set_at(void *HPS_RESTRICT data, size_t len, size_t elem_sz, size_t index,
                             const void *HPS_RESTRICT elem, hps_elem_policy_fn policy);
hps_status hps_vec_rt_erase_at(void *HPS_RESTRICT data, size_t *HPS_RESTRICT len, size_t elem_sz, size_t index);
bool       hps_vec_rt_equals(const void *a, size_t len_a, const void *b, size_t len_b, size_t elem_sz);

/* Storage-only form for fixed binary layouts and SDK buffers. Unlike a
 * length-tracked vector it adds no metadata to the caller's object. */
#define hps_vec_storage(name_, elem_type_, count_) \
    elem_type_ name_[HPS_CHECKED_CAP_((count_), HPS_VEC_MAX_CAP)]

/* Fixed raw array typedef and object definitions. */
#define hps_carray_declare(name_, elem_type_, count_) \
    typedef elem_type_ name_##_t[HPS_CHECKED_CAP_((count_), HPS_VEC_MAX_CAP)]

#define hps_carray_field(name_, array_type_) \
    array_type_ name_

#define hps_carray_define(name_, array_type_) \
    hps_carray_field(name_, array_type_) = HPS_ZERO_INIT_

#define hps_carray_define_ex(linkage_, name_, array_type_) \
    linkage_ hps_carray_define(name_, array_type_)

#define hps_carray_count(arr_)  HPS_ARR_LEN(arr_)
#define hps_carray_wipe(arr_)   hps_secure_zero((arr_), sizeof(arr_))

/* Fixed vector typedef and object definitions. */
#define HPS_VEC_TYPE_(tag_, type_, elem_type_, cap_) \
    typedef struct tag_ { \
        size_t length; \
        hps_vec_storage(data, elem_type_, cap_); \
    } type_

#define hps_vec_declare(name_, elem_type_, cap_) \
    HPS_VEC_TYPE_(name_##_s, name_##_t, elem_type_, cap_)

#define hps_vec_field(name_, vec_type_) \
    vec_type_ name_

#define hps_vec_define(name_, vec_type_) \
    hps_vec_field(name_, vec_type_) = HPS_ZERO_INIT_

#define hps_vec_define_ex(linkage_, name_, vec_type_) \
    linkage_ hps_vec_define(name_, vec_type_)

/* C99+ value-list initializers. The vector count uses the declared element
 * type passed as elem_type_. The compiler checks the array initializer size. */
#if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define HPS_VEC_INIT_COUNT_(elem_type_, ...) \
       (sizeof((elem_type_[]){ __VA_ARGS__ }) / sizeof(elem_type_))

#  define hps_carray_define_from(name_, array_type_, ...) \
       hps_carray_field(name_, array_type_) = { __VA_ARGS__ }

#  define hps_carray_define_from_ex(linkage_, name_, array_type_, ...) \
       linkage_ hps_carray_define_from(name_, array_type_, __VA_ARGS__)

#  define hps_vec_define_from(name_, vec_type_, elem_type_, ...) \
       enum { name_##_elements_fit_ = HPS_CT_CHECK_( \
           HPS_VEC_INIT_COUNT_(elem_type_, __VA_ARGS__) <= \
           HPS_ARR_LEN(((vec_type_ *)0)->data)) }; \
       hps_vec_field(name_, vec_type_) = \
           { HPS_VEC_INIT_COUNT_(elem_type_, __VA_ARGS__), { __VA_ARGS__ } }

#  define hps_vec_define_from_ex(linkage_, name_, vec_type_, elem_type_, ...) \
       linkage_ hps_vec_define_from(name_, vec_type_, elem_type_, __VA_ARGS__)
#endif

/* Generic operations on inline fixed-capacity vectors. */
#define hps_vec_elem_size(v_)                       sizeof((v_).data[0])
#define hps_vec_cap(v_)                             (sizeof((v_).data) / sizeof((v_).data[0]))
#define hps_vec_len(v_)                             ((v_).length)
#define hps_vec_remaining(v_)                       (((v_).length <= hps_vec_cap(v_)) ? (hps_vec_cap(v_) - (v_).length) : 0u)
#define hps_vec_is_empty(v_)                        ((v_).length == 0u)
#define hps_vec_is_full(v_)                         ((v_).length == hps_vec_cap(v_))
#define hps_vec_data(v_)                            ((v_).data)
#define hps_vec_const_data(v_)                      ((const void *)(v_).data)
#define hps_vec_init(v_)                            hps_vec_rt_init((v_).data, &(v_).length, hps_vec_cap(v_), hps_vec_elem_size(v_))
#define hps_vec_clear(v_)                           hps_vec_rt_init((v_).data, &(v_).length, hps_vec_cap(v_), hps_vec_elem_size(v_))
#define hps_vec_wipe(v_)                            hps_vec_rt_wipe((v_).data, &(v_).length, hps_vec_cap(v_), hps_vec_elem_size(v_))
#define hps_vec_set(v_, src_, cnt_, pol_)           hps_vec_rt_assign((v_).data, &(v_).length, hps_vec_cap(v_), hps_vec_elem_size(v_), (src_), (cnt_), (pol_))
#define hps_vec_append(v_, src_, cnt_, pol_)        hps_vec_rt_append((v_).data, &(v_).length, hps_vec_cap(v_), hps_vec_elem_size(v_), (src_), (cnt_), (pol_))
#define hps_vec_push_ptr(v_, elem_p_, pol_)         hps_vec_rt_push((v_).data, &(v_).length, hps_vec_cap(v_), hps_vec_elem_size(v_), (elem_p_), (pol_))
#define hps_vec_pop(v_, out_p_)                     hps_vec_rt_pop((v_).data, &(v_).length, hps_vec_elem_size(v_), (out_p_))
#define hps_vec_get(v_, idx_, out_p_)               hps_vec_rt_get_at((v_).data, (v_).length, hps_vec_elem_size(v_), (idx_), (out_p_))
#define hps_vec_set_at_ptr(v_, idx_, elem_p_, pol_) hps_vec_rt_set_at((v_).data, (v_).length, hps_vec_elem_size(v_), (idx_), (elem_p_), (pol_))
#define hps_vec_erase_at(v_, idx_)                  hps_vec_rt_erase_at((v_).data, &(v_).length, hps_vec_elem_size(v_), (idx_))
#define hps_vec_equals(a_, b_)                      hps_vec_rt_equals((a_).data, (a_).length, (b_).data, (b_).length, hps_vec_elem_size(a_))

/* ======================================================================
 * Tier 3: Named Reusable Typed Container Generators (File Scope, no `_t`)
 * ====================================================================== */

/* ---- Non-owning Typed Span Generator --------------------------------- */
#define HPS_FIXED_SPAN_DEFINE(name_, elem_type_) \
    typedef struct name_##_s { \
        const elem_type_ *data; \
        size_t            length; \
    } name_;

/* ---- Generic Fixed-Capacity Vector Generator ------------------------- */
#define HPS_VEC_FIXED_DEFINE_EX(linkage_, name_, elem_type_, cap_, policy_fn_) \
    HPS_VEC_TYPE_(name_##_s, name_, elem_type_, cap_); \
    linkage_ size_t name_##_capacity(void) { return (size_t)(cap_); } \
    linkage_ void name_##_init(name_ *self) { \
        if (self) hps_vec_rt_init(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_)); \
    } \
    linkage_ void name_##_clear(name_ *self) { name_##_init(self); } \
    linkage_ void name_##_wipe(name_ *self) { \
        if (self) hps_vec_rt_wipe(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_)); \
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
    linkage_ elem_type_ *name_##_data(name_ *self) { \
        return self ? self->data : (elem_type_ *)0; \
    } \
    linkage_ const elem_type_ *name_##_const_data(const name_ *self) { \
        return self ? self->data : (const elem_type_ *)0; \
    } \
    linkage_ hps_status name_##_set(name_ *self, const elem_type_ *src, size_t count) { \
        return self ? hps_vec_rt_assign(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_), src, count, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_append(name_ *self, const elem_type_ *src, size_t count) { \
        return self ? hps_vec_rt_append(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_), src, count, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_push(name_ *self, elem_type_ elem) { \
        return self ? hps_vec_rt_push(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_), &elem, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_pop(name_ *self, elem_type_ *out_elem) { \
        return self ? hps_vec_rt_pop(self->data, &self->length, sizeof(elem_type_), out_elem) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_get(const name_ *self, size_t index, elem_type_ *out_elem) { \
        return self ? hps_vec_rt_get_at(self->data, self->length, sizeof(elem_type_), index, out_elem) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_set_at(name_ *self, size_t index, elem_type_ elem) { \
        return self ? hps_vec_rt_set_at(self->data, self->length, sizeof(elem_type_), index, &elem, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_erase_at(name_ *self, size_t index) { \
        return self ? hps_vec_rt_erase_at(self->data, &self->length, sizeof(elem_type_), index) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ bool name_##_equals(const name_ *a, const name_ *b) { \
        if (!a || !b) return false; \
        return hps_vec_rt_equals(a->data, a->length, b->data, b->length, sizeof(elem_type_)); \
    }

#define HPS_VEC_FIXED_DEFINE(name_, elem_type_, cap_, policy_fn_) \
    HPS_VEC_FIXED_DEFINE_EX(static hps_inline, name_, elem_type_, cap_, policy_fn_)

/* ---- Exact-Size Fixed Array Generator (like std::array<T, N>) -------- */
#define HPS_ARRAY_FIXED_TYPE_(tag_, type_, elem_type_, count_) \
    typedef struct tag_ { \
        elem_type_ data[HPS_CHECKED_CAP_((count_), HPS_VEC_MAX_CAP)]; \
    } type_

#define hps_fixed_array_declare(name_, elem_type_, count_) \
    HPS_ARRAY_FIXED_TYPE_(name_##_s, name_##_t, elem_type_, count_)

#define HPS_ARRAY_FIXED_DEFINE_EX(linkage_, name_, elem_type_, count_, policy_fn_) \
    HPS_ARRAY_FIXED_TYPE_(name_##_s, name_, elem_type_, count_); \
    linkage_ size_t name_##_size(void) { return (size_t)(count_); } \
    linkage_ void name_##_init(name_ *self) { \
        size_t dummy_len = 0u; \
        if (self) hps_vec_rt_init(self->data, &dummy_len, (size_t)(count_), sizeof(elem_type_)); \
    } \
    linkage_ void name_##_wipe(name_ *self) { \
        size_t dummy_len = 0u; \
        if (self) hps_vec_rt_wipe(self->data, &dummy_len, (size_t)(count_), sizeof(elem_type_)); \
    } \
    linkage_ hps_status name_##_set_exact(name_ *self, const elem_type_ *src, size_t src_count) { \
        size_t dummy_len = 0u; \
        if (!self || !src) return HPS_ERR_NULL_ARG; \
        if (src_count != (size_t)(count_)) return HPS_ERR_EXACT_LEN; \
        return hps_vec_rt_assign(self->data, &dummy_len, (size_t)(count_), sizeof(elem_type_), src, src_count, (policy_fn_)); \
    } \
    linkage_ hps_status name_##_get(const name_ *self, size_t index, elem_type_ *out_elem) { \
        return self ? hps_vec_rt_get_at(self->data, (size_t)(count_), sizeof(elem_type_), index, out_elem) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ hps_status name_##_set_at(name_ *self, size_t index, elem_type_ elem) { \
        return self ? hps_vec_rt_set_at(self->data, (size_t)(count_), sizeof(elem_type_), index, &elem, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    linkage_ bool name_##_equals(const name_ *a, const name_ *b) { \
        if (!a || !b) return false; \
        return hps_vec_rt_equals(a->data, (size_t)(count_), b->data, (size_t)(count_), sizeof(elem_type_)); \
    }

#define HPS_ARRAY_FIXED_DEFINE(name_, elem_type_, count_, policy_fn_) \
    HPS_ARRAY_FIXED_DEFINE_EX(static hps_inline, name_, elem_type_, count_, policy_fn_)

#ifdef __cplusplus
}
#endif

#endif /* HPS_FIXED_VEC_H */
