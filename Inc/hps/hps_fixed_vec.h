#ifndef HPS_FIXED_VEC_H
#define HPS_FIXED_VEC_H

/*
 * hps_fixed_vec.h — Generic typed fixed-capacity containers (zero heap).
 *
 * 1) HPS_VEC_FIXED_DEFINE(name, elem_type, cap, elem_policy_fn)
 *    Like C++26 std::inplace_vector<T, N> / boost::static_vector<T, N>.
 *    Layout: { size_t length; elem_type data[cap]; }
 *    Unifies (buffer + length) pairs like raw_de48 + raw_de48_len into one
 *    type-safe container with optional per-element policy validation.
 *
 * 2) HPS_ARRAY_FIXED_DEFINE(name, elem_type, count, elem_policy_fn)
 *    Like std::array<T, N> for exact-length values (PIN block, MAC, key).
 *
 * 3) HPS_SPAN_DEFINE(name, elem_type)
 *    Non-owning typed view { const elem_type *data; size_t length; }.
 */

#include "hps_common.h"
#include "hps_policy.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Shared type-erased vector core (compiled once) ------------------ */
void         hps_vec_init(void *data, size_t *len, size_t cap, size_t elem_sz);
void         hps_vec_wipe(void *data, size_t *len, size_t cap, size_t elem_sz);
hps_status_t hps_vec_validate(const void *src, size_t count, size_t elem_sz, hps_elem_policy_fn policy);
hps_status_t hps_vec_assign(void *data, size_t *len, size_t cap, size_t elem_sz,
                            const void *src, size_t count, hps_elem_policy_fn policy);
hps_status_t hps_vec_append(void *data, size_t *len, size_t cap, size_t elem_sz,
                            const void *src, size_t count, hps_elem_policy_fn policy);
hps_status_t hps_vec_push(void *data, size_t *len, size_t cap, size_t elem_sz,
                          const void *elem, hps_elem_policy_fn policy);
hps_status_t hps_vec_pop(void *data, size_t *len, size_t elem_sz, void *out_elem);
hps_status_t hps_vec_get_at(const void *data, size_t len, size_t elem_sz, size_t index, void *out_elem);
hps_status_t hps_vec_set_at(void *data, size_t len, size_t elem_sz, size_t index,
                            const void *elem, hps_elem_policy_fn policy);
hps_status_t hps_vec_erase_at(void *data, size_t *len, size_t elem_sz, size_t index);
bool         hps_vec_equals(const void *a, size_t len_a, const void *b, size_t len_b, size_t elem_sz);

/* ---- Non-owning Typed Span Generator --------------------------------- */
#define HPS_SPAN_DEFINE(name_, elem_type_) \
    typedef struct name_##_s { \
        const elem_type_ *data; \
        size_t            length; \
    } name_##_t;

/* ---- Generic Fixed-Capacity Vector Generator ------------------------- */
#define HPS_VEC_FIXED_DEFINE(name_, elem_type_, cap_, policy_fn_) \
    typedef struct name_##_s { \
        size_t     length; \
        elem_type_ data[HPS_CHECKED_CAP_((cap_), HPS_VEC_MAX_CAP)]; \
    } name_##_t; \
    HPS_STATIC_INLINE size_t name_##_capacity(void) { return (size_t)(cap_); } \
    HPS_STATIC_INLINE void name_##_init(name_##_t *self) { \
        if (self) hps_vec_init(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_)); \
    } \
    HPS_STATIC_INLINE void name_##_clear(name_##_t *self) { name_##_init(self); } \
    HPS_STATIC_INLINE void name_##_wipe(name_##_t *self) { \
        if (self) hps_vec_wipe(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_)); \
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
    HPS_STATIC_INLINE elem_type_ *name_##_data(name_##_t *self) { \
        return self ? self->data : (elem_type_ *)0; \
    } \
    HPS_STATIC_INLINE const elem_type_ *name_##_const_data(const name_##_t *self) { \
        return self ? self->data : (const elem_type_ *)0; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set(name_##_t *self, const elem_type_ *src, size_t count) { \
        return self ? hps_vec_assign(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_), src, count, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_append(name_##_t *self, const elem_type_ *src, size_t count) { \
        return self ? hps_vec_append(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_), src, count, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_push(name_##_t *self, elem_type_ elem) { \
        return self ? hps_vec_push(self->data, &self->length, (size_t)(cap_), sizeof(elem_type_), &elem, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_pop(name_##_t *self, elem_type_ *out_elem) { \
        return self ? hps_vec_pop(self->data, &self->length, sizeof(elem_type_), out_elem) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_get(const name_##_t *self, size_t index, elem_type_ *out_elem) { \
        return self ? hps_vec_get_at(self->data, self->length, sizeof(elem_type_), index, out_elem) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set_at(name_##_t *self, size_t index, elem_type_ elem) { \
        return self ? hps_vec_set_at(self->data, self->length, sizeof(elem_type_), index, &elem, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_erase_at(name_##_t *self, size_t index) { \
        return self ? hps_vec_erase_at(self->data, &self->length, sizeof(elem_type_), index) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE bool name_##_equals(const name_##_t *a, const name_##_t *b) { \
        if (!a || !b) return false; \
        return hps_vec_equals(a->data, a->length, b->data, b->length, sizeof(elem_type_)); \
    }

/* ---- Exact-Size Fixed Array Generator (like std::array<T, N>) -------- */
#define HPS_ARRAY_FIXED_DEFINE(name_, elem_type_, count_, policy_fn_) \
    typedef struct name_##_s { \
        elem_type_ data[HPS_CHECKED_CAP_((count_), HPS_VEC_MAX_CAP)]; \
    } name_##_t; \
    HPS_STATIC_INLINE size_t name_##_size(void) { return (size_t)(count_); } \
    HPS_STATIC_INLINE void name_##_init(name_##_t *self) { \
        size_t dummy_len = 0u; \
        if (self) hps_vec_init(self->data, &dummy_len, (size_t)(count_), sizeof(elem_type_)); \
    } \
    HPS_STATIC_INLINE void name_##_wipe(name_##_t *self) { \
        size_t dummy_len = 0u; \
        if (self) hps_vec_wipe(self->data, &dummy_len, (size_t)(count_), sizeof(elem_type_)); \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set_exact(name_##_t *self, const elem_type_ *src, size_t src_count) { \
        size_t dummy_len = 0u; \
        if (!self || !src) return HPS_ERR_NULL_ARG; \
        if (src_count != (size_t)(count_)) return HPS_ERR_EXACT_LEN; \
        return hps_vec_assign(self->data, &dummy_len, (size_t)(count_), sizeof(elem_type_), src, src_count, (policy_fn_)); \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_get(const name_##_t *self, size_t index, elem_type_ *out_elem) { \
        return self ? hps_vec_get_at(self->data, (size_t)(count_), sizeof(elem_type_), index, out_elem) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE hps_status_t name_##_set_at(name_##_t *self, size_t index, elem_type_ elem) { \
        return self ? hps_vec_set_at(self->data, (size_t)(count_), sizeof(elem_type_), index, &elem, (policy_fn_)) : HPS_ERR_NULL_ARG; \
    } \
    HPS_STATIC_INLINE bool name_##_equals(const name_##_t *a, const name_##_t *b) { \
        if (!a || !b) return false; \
        return hps_vec_equals(a->data, (size_t)(count_), b->data, (size_t)(count_), sizeof(elem_type_)); \
    }

#ifdef __cplusplus
}
#endif

#endif /* HPS_FIXED_VEC_H */
