/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CONTAINER_VECTOR_H
#define HPS_CONTAINER_VECTOR_H

#include "hps/container/traits.h"
#include "hps/memory/hps_memory.h"
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_common.h"
#include "hps/memory/hps_mempool.h"
#include "hps/base/hps_common.h"
/* Header-only, typed vector generators for C11.
 * FIXED owns an inline array; VECTOR borrows a caller-owned buffer.
 * Only trivially copyable/value-semantic element types are supported:
 * copies and erases never call destructors or deep-copy pointers.
 * Mutation invalidates pointers/references at or after shifted elements.
 * No function is internally synchronized. Constructors evaluate inputs once.
 * A positive fixed capacity is required. */

/* Shared operations: cap_expr_ and valid_expr_ refer to `v_`.
 * Use a real function for every operation: no repeated evaluation of
 * user expressions, type checking on arguments, and debugger-friendly calls. */
#define HPS_VECTOR_INTERNAL_METHODS(type_, name_, cap_expr_, valid_expr_)           \
    static hps_inline HPS_CONTAINER_UNUSED size_t name_##_size(const name_##_t *v_) {                  \
        return v_ ? v_->len : 0;                                                   \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED size_t name_##_capacity(const name_##_t *v_) {              \
        return v_ ? (cap_expr_) : 0;                                               \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_empty(const name_##_t *v_) {                    \
        return !v_ || v_->len == 0;                                                \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED void name_##_clear(name_##_t *v_) {                         \
        if (v_) v_->len = 0;                                                       \
    }                                                                              \
    typedef int (*name_##_equal_fn)(const type_ *, const type_ *);                  \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_find_index(const name_##_t *v_,             \
        const type_ *wanted_, name_##_equal_fn equal_, size_t *index_) {           \
        size_t i_;                                                                 \
        if (!v_ || !(valid_expr_) || !wanted_ || !equal_) return 0;               \
        for (i_ = 0; i_ < v_->len; ++i_) {                                         \
            if (equal_(&v_->data[i_], wanted_)) {                                  \
                if (index_) *index_ = i_;                                          \
                return 1;                                                          \
            }                                                                      \
        }                                                                          \
        if (index_) *index_ = v_->len;                                             \
        return 0;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_contains(const name_##_t *v_,               \
        const type_ *wanted_, name_##_equal_fn equal_) {                            \
        return name_##_find_index(v_, wanted_, equal_, NULL);                      \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED void name_##_reverse(name_##_t *v_) {                    \
        size_t i_, j_;                                                             \
        if (!v_ || !(valid_expr_) || v_->len < 2) return;                         \
        for (i_ = 0, j_ = v_->len - 1; i_ < j_; ++i_, --j_) {                      \
            type_ temp_ = v_->data[i_];                                            \
            v_->data[i_] = v_->data[j_];                                           \
            v_->data[j_] = temp_;                                                  \
        }                                                                          \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_data(name_##_t *v_) {                        \
        return v_ ? v_->data : NULL;                                               \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED const type_ *name_##_cdata(const name_##_t *v_) {           \
        return v_ ? v_->data : NULL;                                               \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_at(name_##_t *v_, size_t i_) {                \
        return v_ && (valid_expr_) && i_ < v_->len ? &v_->data[i_] : NULL;         \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED const type_ *name_##_cat(const name_##_t *v_, size_t i_) {  \
        return v_ && (valid_expr_) && i_ < v_->len ? &v_->data[i_] : NULL;         \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_front(name_##_t *v_) {                      \
        return name_##_at(v_, 0);                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_back(name_##_t *v_) {                       \
        return v_ && v_->len ? name_##_at(v_, v_->len - 1) : NULL;                 \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_begin(name_##_t *v_) {                      \
        return name_##_data(v_);                                                   \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_end(name_##_t *v_) {                        \
        return v_ && v_->data ? v_->data + v_->len : NULL;                    \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_push_back(name_##_t *v_, type_ value_) {        \
        if (!v_ || !(valid_expr_) || v_->len >= (cap_expr_)) return 0;             \
        v_->data[v_->len++] = value_;                                              \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_pop_back(name_##_t *v_, type_ *out_) {          \
        if (!v_ || !(valid_expr_) || !v_->len) return 0;                          \
        if (out_) *out_ = v_->data[v_->len - 1];                                    \
        --v_->len;                                                                 \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_insert(name_##_t *v_, size_t i_, type_ val_) {  \
        if (!v_ || !(valid_expr_) || i_ > v_->len || v_->len >= (cap_expr_))       \
            return 0;                                                              \
        hps_memmove(&v_->data[i_ + 1], &v_->data[i_],                            \
                (v_->len - i_) * sizeof(type_));                                    \
        v_->data[i_] = val_;                                                       \
        ++v_->len;                                                                 \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_erase(name_##_t *v_, size_t i_) {               \
        if (!v_ || !(valid_expr_) || i_ >= v_->len) return 0;                     \
        hps_memmove(&v_->data[i_], &v_->data[i_ + 1],                           \
                (v_->len - i_ - 1) * sizeof(type_));                               \
        --v_->len;                                                                 \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_resize(name_##_t *v_, size_t n_, type_ fill_) { \
        if (!v_ || !(valid_expr_) || n_ > (cap_expr_)) return 0;                   \
        while (v_->len < n_) v_->data[v_->len++] = fill_;                          \
        v_->len = n_;                                                              \
        return 1;                                                                  \
    }                                                                              \
    typedef name_##_t name_##_declaration_end_t

#define hps_fixed_vector_declare(name_, type_, cap_) \
    typedef struct name_##_s { \
        type_ data[(cap_) + 0u * HPS_CT_CHECK_((cap_) > 0)]; \
        size_t len; \
    } name_##_t

#define HPS_FIXED_VECTOR_DEFINE(type_, cap_, name_)                               \
    hps_fixed_vector_declare(name_, type_, cap_); \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t name_##_make(void) {                              \
        name_##_t v_ = HPS_CONTAINER_ZERO_INIT;                                                        \
        return v_;                                                                 \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t *name_##_init(                \
        name_##_t *self_) {                                                        \
        if (!self_) return NULL;                                                   \
        *self_ = name_##_make();                                                   \
        return self_;                                                              \
    }                                                                              \
    HPS_VECTOR_INTERNAL_METHODS(type_, name_, (cap_), 1)

#define hps_buffer_vector_declare(name_, type_) \
    typedef struct name_##_s { \
        type_ *data; \
        size_t len; \
        size_t cap; \
    } name_##_t

#define HPS_VECTOR_DEFINE(type_, name_)                                           \
    hps_buffer_vector_declare(name_, type_); \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t name_##_make(type_ *data_, size_t cap_) {         \
        name_##_t v_;                                                              \
        v_.data = data_;                                                           \
        v_.len = 0u;                                                               \
        v_.cap = cap_;                                                             \
        return v_;                                                                 \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t *name_##_init(                \
        name_##_t *self_, type_ *data_, size_t cap_) {                             \
        if (!self_) return NULL;                                                   \
        *self_ = name_##_make(data_, cap_);                                        \
        return self_;                                                              \
    }                                                                              \
    HPS_VECTOR_INTERNAL_METHODS(type_, name_, v_->cap, (v_->cap == 0 || v_->data != NULL))

#define HPS_FIXED_VECTOR_MAKE(name_) name_##_make()
#define HPS_VECTOR_MAKE(name_, data_, cap_) name_##_make((data_), (cap_))
#define HPS_FIXED_VECTOR_STATIC_INIT { {0}, 0 }
#define HPS_VECTOR_STATIC_INIT(data_, cap_) { (data_), 0, (cap_) }


/* Optional heap-owning vector, for cases where capacity must grow at runtime.
 * Unlike HPS_VECTOR_DEFINE it OWNS its allocation, and make returns a pointer
 * to an opaque-by-convention handle. Never free data manually; call destroy.
 * realloc invalidates all pointers/iterators on growth. Element copies are
 * shallow and no element destructor exists. Not thread-safe. */
#define hps_owning_vector_declare(name_, type_) \
    typedef struct name_##_s { \
        hps_allocator_t alloc; \
        type_ *data; \
        size_t len; \
        size_t cap; \
    } name_##_t

#define HPS_OWNING_VECTOR_DEFINE(type_, name_)                                    \
    hps_owning_vector_declare(name_, type_); \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t *name_##_make(hps_allocator_t alloc_) {          \
        name_##_t *v_ = (name_##_t *)hps_allocator_calloc(&alloc_, 1u, sizeof(name_##_t)); \
        if (v_) v_->alloc = alloc_;                                                \
        return v_;                                                                 \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED void name_##_destroy(name_##_t *v_) {                      \
        hps_allocator_t a_;                                                        \
        if (!v_) return;                                                           \
        a_ = v_->alloc;                                                            \
        hps_allocator_free(&a_, v_->data);                                         \
        hps_allocator_free(&a_, v_);                                               \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED size_t name_##_size(const name_##_t *v_) {                  \
        return v_ ? v_->len : 0;                                                   \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED size_t name_##_capacity(const name_##_t *v_) {              \
        return v_ ? v_->cap : 0;                                                   \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_empty(const name_##_t *v_) {                    \
        return !v_ || v_->len == 0;                                                \
    }                                                                              \
    typedef int (*name_##_equal_fn)(const type_ *, const type_ *);                  \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_find_index(const name_##_t *v_,             \
        const type_ *wanted_, name_##_equal_fn equal_, size_t *index_) {           \
        size_t i_;                                                                 \
        if (!v_ || !wanted_ || !equal_) return 0;                                  \
        for (i_ = 0; i_ < v_->len; ++i_) {                                         \
            if (equal_(&v_->data[i_], wanted_)) {                                  \
                if (index_) *index_ = i_;                                          \
                return 1;                                                          \
            }                                                                      \
        }                                                                          \
        if (index_) *index_ = v_->len;                                             \
        return 0;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_contains(const name_##_t *v_,               \
        const type_ *wanted_, name_##_equal_fn equal_) {                            \
        return name_##_find_index(v_, wanted_, equal_, NULL);                      \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED void name_##_reverse(name_##_t *v_) {                    \
        size_t i_, j_;                                                             \
        if (!v_ || v_->len < 2) return;                                            \
        for (i_ = 0, j_ = v_->len - 1; i_ < j_; ++i_, --j_) {                      \
            type_ temp_ = v_->data[i_];                                            \
            v_->data[i_] = v_->data[j_];                                           \
            v_->data[j_] = temp_;                                                  \
        }                                                                          \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_data(name_##_t *v_) {                        \
        return v_ ? v_->data : NULL;                                               \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_at(name_##_t *v_, size_t i_) {                \
        return v_ && i_ < v_->len ? &v_->data[i_] : NULL;                           \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED const type_ *name_##_cat(const name_##_t *v_, size_t i_) {  \
        return v_ && i_ < v_->len ? &v_->data[i_] : NULL;                           \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_front(name_##_t *v_) {                      \
        return name_##_at(v_, 0);                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_back(name_##_t *v_) {                       \
        return v_ && v_->len ? name_##_at(v_, v_->len - 1) : NULL;                 \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_begin(name_##_t *v_) {                      \
        return name_##_data(v_);                                                   \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED type_ *name_##_end(name_##_t *v_) {                        \
        return v_ && v_->data ? v_->data + v_->len : NULL;                         \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_reserve(name_##_t *v_, size_t n_) {             \
        type_ *next_;                                                              \
        if (!v_) return 0;                                                         \
        if (n_ <= v_->cap) return 1;                                               \
        if (n_ > SIZE_MAX / sizeof(type_)) return 0;                               \
        next_ = (type_ *)hps_allocator_realloc(&v_->alloc, v_->data, n_ * sizeof(type_)); \
        if (!next_) return 0;                                                      \
        v_->data = next_;                                                          \
        v_->cap = n_;                                                              \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_shrink_to_fit(name_##_t *v_) {                  \
        type_ *next_;                                                              \
        if (!v_) return 0;                                                         \
        if (v_->len == v_->cap) return 1;                                          \
        if (v_->len == 0) {                                                        \
            hps_allocator_free(&v_->alloc, v_->data);                              \
            v_->data = NULL;                                                       \
            v_->cap = 0;                                                           \
            return 1;                                                              \
        }                                                                          \
        next_ = (type_ *)hps_allocator_realloc(&v_->alloc, v_->data, v_->len * sizeof(type_)); \
        if (!next_) return 0;                                                      \
        v_->data = next_;                                                          \
        v_->cap = v_->len;                                                         \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_grow_for_one(name_##_t *v_) {                   \
        size_t max_;                                                               \
        size_t n_;                                                                 \
        if (!v_) return 0;                                                         \
        if (v_->len < v_->cap) return 1;                                           \
        max_ = SIZE_MAX / sizeof(type_);                                           \
        if (v_->cap >= max_) return 0;                                             \
        n_ = v_->cap <= max_ / 2 ? v_->cap * 2 : max_;                              \
        if (n_ < 4) n_ = max_ >= 4 ? 4 : max_;                                     \
        return name_##_reserve(v_, n_);                                            \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_push_back(name_##_t *v_, type_ x_) {           \
        if (!name_##_grow_for_one(v_)) return 0;                                  \
        v_->data[v_->len++] = x_;                                                  \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_insert(name_##_t *v_, size_t i_, type_ x_) {    \
        if (!v_ || i_ > v_->len || !name_##_grow_for_one(v_)) return 0;            \
        hps_memmove(&v_->data[i_ + 1], &v_->data[i_],                            \
            (v_->len - i_) * sizeof(type_));                                       \
        v_->data[i_] = x_;                                                         \
        ++v_->len;                                                                 \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_erase(name_##_t *v_, size_t i_) {               \
        if (!v_ || i_ >= v_->len) return 0;                                       \
        hps_memmove(&v_->data[i_], &v_->data[i_ + 1],                            \
            (v_->len - i_ - 1) * sizeof(type_));                                   \
        --v_->len;                                                                 \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_pop_back(name_##_t *v_, type_ *out_) {          \
        if (!v_ || !v_->len) return 0;                                             \
        if (out_) *out_ = v_->data[v_->len - 1];                                    \
        --v_->len;                                                                 \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_resize(name_##_t *v_, size_t n_, type_ fill_) { \
        if (!v_ || (n_ > v_->cap && !name_##_reserve(v_, n_))) return 0;            \
        while (v_->len < n_) v_->data[v_->len++] = fill_;                          \
        v_->len = n_;                                                              \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED void name_##_clear(name_##_t *v_) {                         \
        if (v_) v_->len = 0;                                                       \
    }                                                                              \
    typedef name_##_t name_##_declaration_end_t

#define HPS_OWNING_VECTOR_MAKE(name_) name_##_make()

#endif /* HPS_CONTAINER_VECTOR_H */
