/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CONTAINER_SPAN_H
#define HPS_CONTAINER_SPAN_H

#include "hps/container/traits.h"
#include "hps/base/hps_stddef.h"

/* A borrowed, non-owning view. No bounds check at construction.
 * Both const spans and mutable spans store a byte/element count in `len`.
 * `void` is supported for raw byte spans; no sizeof(void)/pointer arithmetic.
 * Referenced memory must remain alive while the span is in use. */
#define HPS_SPAN_TYPE_(qual_, type_, name_)                      \
    typedef struct name_##_s {                                            \
        HPS_SPAN_QUAL_##qual_ type_ *data;                                                \
        size_t len;                                                       \
    } name_##_t

#define HPS_SPAN_QUAL_RO const
#define HPS_SPAN_QUAL_RW

#define hps_span_declare(name_, elem_type_) \
    HPS_SPAN_TYPE_(RO, elem_type_, name_)

#define hps_span_mut_declare(name_, elem_type_) \
    HPS_SPAN_TYPE_(RW, elem_type_, name_)

#define HPS_SPAN_INTERNAL_DEFINE(qual_, type_, name_) \
    HPS_SPAN_TYPE_(qual_, type_, name_); \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t name_##_make(HPS_SPAN_QUAL_##qual_ type_ *ptr_, size_t n_) { \
        name_##_t s_;                                                     \
        s_.data = ptr_;                                                   \
        s_.len = n_;                                                      \
        return s_;                                                        \
    }                                                                    \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t *name_##_init(                \
        name_##_t *self_, HPS_SPAN_QUAL_##qual_ type_ *ptr_, size_t n_) {          \
        if (!self_) return NULL;                                                   \
        *self_ = name_##_make(ptr_, n_);                                           \
        return self_;                                                              \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED size_t name_##_size(const name_##_t *s_) {        \
        return s_ ? s_->len : 0;                                         \
    }                                                                    \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_empty(const name_##_t *s_) {          \
        return !s_ || s_->len == 0;                                      \
    }                                                                    \
    typedef name_##_t name_##_declaration_end_t

#define HPS_SPAN_DEFINE(type_, name_) \
    HPS_SPAN_INTERNAL_DEFINE(RO, type_, name_)
#define HPS_SPAN_MUT_DEFINE(type_, name_) \
    HPS_SPAN_INTERNAL_DEFINE(RW, type_, name_)

/* Use a function for consistent C89/C99/C++ semantics and single evaluation. */
#define HPS_SPAN_MAKE(name_, data_, len_) name_##_make((data_), (len_))
#define HPS_SPAN_MUT_MAKE(name_, data_, len_) name_##_make((data_), (len_))
#define HPS_SPAN_STATIC_INIT(data_, len_) { (data_), (len_) }
#define HPS_SPAN_MUT_STATIC_INIT(data_, len_) { (data_), (len_) }

#endif /* HPS_CONTAINER_SPAN_H */
