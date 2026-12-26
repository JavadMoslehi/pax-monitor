/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CONTAINER_MAP_H
#define HPS_CONTAINER_MAP_H

#include "hps/enum/traits.h"

#include "hps/container/traits.h"
#include "hps/memory/hps_memory.h"
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_common.h"
/* Flat associative map generators: FIXED owns arrays; MAP borrows buffers.
 * This is NOT an ordered std::map: lookup is O(n) with linear search.
 * The caller supplies a typed key-equality function: object-representation
 * comparisons (memcmp) are NOT suitable for structs with padding/pointers.
 * Elements are shallow-assigned; no ownership transfer or destruction.
 * No heap allocation, implicit growth, iterator stability, or locks. */

typedef enum hps_flat_map_result_e {
    HPS_FLAT_MAP_INVALID_ARGUMENT = -1,
    HPS_FLAT_MAP_FULL = 0,
    HPS_FLAT_MAP_INSERTED = 1,
    HPS_FLAT_MAP_ASSIGNED = 2
} hps_flat_map_result_t;

#define HPS_FLAT_MAP_RESULT_ITEMS(item_) \
    item_(HPS_FLAT_MAP_INVALID_ARGUMENT, "HPS_FLAT_MAP_INVALID_ARGUMENT") \
    item_(HPS_FLAT_MAP_FULL, "HPS_FLAT_MAP_FULL") \
    item_(HPS_FLAT_MAP_INSERTED, "HPS_FLAT_MAP_INSERTED") \
    item_(HPS_FLAT_MAP_ASSIGNED, "HPS_FLAT_MAP_ASSIGNED")

#ifdef __cplusplus
extern "C" {
#endif
HPS_ENUM_DECLARE(hps_flat_map_result_t, hps_flat_map_result, HPS_FLAT_MAP_RESULT_ITEMS);
#ifdef __cplusplus
}
#endif


#define hps_map_pair_declare(name_, key_type_, val_type_) \
    typedef struct name_##_s { \
        key_type_ key; \
        val_type_ value; \
    } name_##_t

#define HPS_MAP_PAIR_DEFINE(key_type_, val_type_, name_)                          \
    hps_map_pair_declare(name_, key_type_, val_type_); \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t name_##_make(key_type_ k_, val_type_ v_) {        \
        name_##_t pair_;                                                           \
        pair_.key = k_;                                                            \
        pair_.value = v_;                                                          \
        return pair_;                                                              \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t *name_##_init(                \
        name_##_t *self_, key_type_ k_, val_type_ v_) {                            \
        if (!self_) return NULL;                                                   \
        *self_ = name_##_make(k_, v_);                                             \
        return self_;                                                              \
    }                                                                              \
    typedef name_##_t name_##_declaration_end_t

/* cap_expr_/valid_expr_ refer to `m_`; passing them as expressions avoids
 * allocating or mixing fixed/buffer-backed map ownership. */
#define HPS_MAP_INTERNAL_METHODS(key_type_, val_type_, name_, cap_expr_, valid_expr_) \
    typedef int (*name_##_equal_fn)(const key_type_ *, const key_type_ *);         \
    static hps_inline HPS_CONTAINER_UNUSED size_t name_##_size(const name_##_t *m_) {                  \
        return m_ ? m_->len : 0;                                                   \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED size_t name_##_capacity(const name_##_t *m_) {              \
        return m_ ? (cap_expr_) : 0;                                               \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_empty(const name_##_t *m_) {                    \
        return !m_ || m_->len == 0;                                                \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED void name_##_clear(name_##_t *m_) {                         \
        if (m_) m_->len = 0;                                                       \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_find_index(const name_##_t *m_,                \
        const key_type_ *key_, name_##_equal_fn eq_, size_t *idx_) {                \
        size_t i_;                                                                 \
        if (!m_ || !(valid_expr_) || !key_ || !eq_) return 0;                     \
        for (i_ = 0; i_ < m_->len; ++i_) {                                         \
            if (eq_(&m_->keys[i_], key_)) {                                        \
                if (idx_) *idx_ = i_;                                              \
                return 1;                                                          \
            }                                                                      \
        }                                                                          \
        if (idx_) *idx_ = m_->len;                                                 \
        return 0;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_contains(const name_##_t *m_,                  \
        const key_type_ *key_, name_##_equal_fn eq_) {                              \
        return name_##_find_index(m_, key_, eq_, NULL);                            \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED val_type_ *name_##_find(name_##_t *m_,                     \
        const key_type_ *key_, name_##_equal_fn eq_) {                              \
        size_t i_;                                                                 \
        return name_##_find_index(m_, key_, eq_, &i_) ? &m_->values[i_] : NULL;    \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED const val_type_ *name_##_cfind(const name_##_t *m_,        \
        const key_type_ *key_, name_##_equal_fn eq_) {                              \
        size_t i_;                                                                 \
        return name_##_find_index(m_, key_, eq_, &i_) ? &m_->values[i_] : NULL;    \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED hps_flat_map_result_t name_##_insert_or_assign(           \
        name_##_t *m_, key_type_ k_, val_type_ v_, name_##_equal_fn eq_) {         \
        size_t i_;                                                                 \
        if (!m_ || !(valid_expr_) || !eq_ || m_->len > (cap_expr_))                \
            return HPS_FLAT_MAP_INVALID_ARGUMENT;                                 \
        if (name_##_find_index(m_, &k_, eq_, &i_)) {                               \
            m_->values[i_] = v_;                                                   \
            return HPS_FLAT_MAP_ASSIGNED;                                         \
        }                                                                          \
        if (m_->len >= (cap_expr_)) return HPS_FLAT_MAP_FULL;                    \
        m_->keys[m_->len] = k_;                                                    \
        m_->values[m_->len] = v_;                                                  \
        ++m_->len;                                                                 \
        return HPS_FLAT_MAP_INSERTED;                                             \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_try_insert(name_##_t *m_,                      \
        key_type_ k_, val_type_ v_, name_##_equal_fn eq_) {                        \
        if (!m_ || !(valid_expr_) || !eq_ || m_->len > (cap_expr_) ||       \
            m_->len >= (cap_expr_) ||            \
            name_##_contains(m_, &k_, eq_)) return 0;                              \
        m_->keys[m_->len] = k_;                                                    \
        m_->values[m_->len] = v_;                                                  \
        ++m_->len;                                                                 \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_erase_index(name_##_t *m_, size_t i_) {         \
        if (!m_ || !(valid_expr_) || i_ >= m_->len) return 0;                     \
        hps_memmove(&m_->keys[i_], &m_->keys[i_ + 1],                            \
            (m_->len - i_ - 1) * sizeof(key_type_));                               \
        hps_memmove(&m_->values[i_], &m_->values[i_ + 1],                        \
            (m_->len - i_ - 1) * sizeof(val_type_));                               \
        --m_->len;                                                                 \
        return 1;                                                                  \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED int name_##_erase(name_##_t *m_,                           \
        const key_type_ *key_, name_##_equal_fn eq_) {                              \
        size_t i_;                                                                 \
        if (!name_##_find_index(m_, key_, eq_, &i_)) return 0;                     \
        return name_##_erase_index(m_, i_);                                        \
    }                                                                              \
    typedef name_##_t name_##_declaration_end_t

#define hps_fixed_map_declare(name_, key_type_, val_type_, cap_) \
    typedef struct name_##_s { \
        key_type_ keys[(cap_) + 0u * HPS_CT_CHECK_((cap_) > 0)]; \
        val_type_ values[(cap_) + 0u * HPS_CT_CHECK_((cap_) > 0)]; \
        size_t len; \
    } name_##_t

#define HPS_FIXED_MAP_DEFINE(key_type_, val_type_, cap_, name_)                   \
    hps_fixed_map_declare(name_, key_type_, val_type_, cap_); \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t name_##_make(void) {                              \
        name_##_t m_ = HPS_CONTAINER_ZERO_INIT;                                                        \
        return m_;                                                                 \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t *name_##_init(                \
        name_##_t *self_) {                                                        \
        if (!self_) return NULL;                                                   \
        *self_ = name_##_make();                                                   \
        return self_;                                                              \
    }                                                                              \
    HPS_MAP_INTERNAL_METHODS(key_type_, val_type_, name_, (cap_), 1)

#define hps_map_declare(name_, key_type_, val_type_) \
    typedef struct name_##_s { \
        key_type_ *keys; \
        val_type_ *values; \
        size_t len; \
        size_t cap; \
    } name_##_t

#define HPS_MAP_DEFINE(key_type_, val_type_, name_)                               \
    hps_map_declare(name_, key_type_, val_type_); \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t name_##_make(key_type_ *ks_,                      \
        val_type_ *vs_, size_t cap_) {                                             \
        name_##_t m_;                                                              \
        m_.keys = ks_;                                                             \
        m_.values = vs_;                                                           \
        m_.len = 0u;                                                               \
        m_.cap = cap_;                                                             \
        return m_;                                                                 \
    }                                                                              \
    static hps_inline HPS_CONTAINER_UNUSED name_##_t *name_##_init(                \
        name_##_t *self_, key_type_ *ks_, val_type_ *vs_, size_t cap_) {           \
        if (!self_) return NULL;                                                   \
        *self_ = name_##_make(ks_, vs_, cap_);                                     \
        return self_;                                                              \
    }                                                                              \
    HPS_MAP_INTERNAL_METHODS(key_type_, val_type_, name_, m_->cap,               \
        (m_->cap == 0 || (m_->keys != NULL && m_->values != NULL)))

#define HPS_MAP_PAIR_MAKE(name_, key_, val_) name_##_make((key_), (val_))
#define HPS_FIXED_MAP_MAKE(name_) name_##_make()
#define HPS_MAP_MAKE(name_, keys_, vals_, cap_) name_##_make((keys_), (vals_), (cap_))
#define HPS_MAP_PAIR_STATIC_INIT(key_, val_) { (key_), (val_) }
#define HPS_FIXED_MAP_STATIC_INIT { {0}, {0}, 0 }
#define HPS_MAP_STATIC_INIT(keys_, vals_, cap_) { (keys_), (vals_), 0, (cap_) }

#endif /* HPS_CONTAINER_MAP_H */
