/*  */
/* Created by j-moslehi on 17.10.26. */
/* Refactored with CSEP Linkage & Generation Pattern */
/* MISRA-C:2012 aware. Declaration/Implementation/Header-only. */
/*  */

#ifndef OPEN5GS_HPS_RANGE_H
#define OPEN5GS_HPS_RANGE_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_inline.h"

/*
 * Contracts for type_:
 *   - must support <= and >= (typically integer or enum)
 *   - must be comparable with the same type for bounds
 * No arithmetic (length/distance) is performed on type_ anywhere.
 * type_ is NOT allocated; values are returned by value (no heap, no state).
 */

/* ============================ Linkage knobs ============================ */
/* Users may override these before including this header. */

#ifndef HPS_RANGE_EXTERNAL
#define HPS_RANGE_EXTERNAL extern
#endif

#ifndef HPS_RANGE_INTERNAL
#define HPS_RANGE_INTERNAL static hps_inline
#endif

/* ============================ Type definition ============================ */

#define HPS_RANGE_DEFINE_TYPE(name_, type_)                 \
    typedef struct hps_range_##name_##_s {                  \
        type_ first;                                         \
        type_ last;                                          \
    } hps_range_##name_##_t

#define HPS_RANGE_INIT(first_, last_) { (first_), (last_) }

#if HPS_C_IS_C99
#define hps_range_make(name_, first_, last_) \
    HPS_LVALUE(hps_range_##name_##_t, .first = (first_), .last = (last_))
#else
#define hps_range_make(name_, first_, last_) \
    hps_range_##name_##_make((first_), (last_))
#endif

/* ==================== Declaration generator (for headers) ==================== */

#define HPS_RANGE_INT_DECLARE_WITH_LINKAGE(name_, type_, linkage)          \
    linkage hps_range_##name_##_t *hps_range_##name_##_init(                       \
        hps_range_##name_##_t *self, type_ first, type_ last);                     \
    linkage hps_range_##name_##_t                                          \
        hps_range_##name_##_make(type_ first, type_ last);                 \
    linkage void hps_range_##name_##_set_first(hps_range_##name_##_t *r, type_ value);\
    linkage type_ hps_range_##name_##_get_first(const hps_range_##name_##_t *r);\
    linkage void hps_range_##name_##_set_last(hps_range_##name_##_t *r, type_ value);\
    linkage type_ hps_range_##name_##_get_last(const hps_range_##name_##_t *r); \
    linkage bool hps_range_##name_##_is_valid(                             \
        const hps_range_##name_##_t *r);                                   \
    linkage bool hps_range_##name_##_contains(                             \
        const hps_range_##name_##_t *r, type_ val)

#define HPS_RANGE_DECLARE(name_, type_)                                   \
    HPS_RANGE_DEFINE_TYPE(name_, type_);                                  \
    HPS_RANGE_INT_DECLARE_WITH_LINKAGE(name_, type_, HPS_RANGE_EXTERNAL)

/* ==================== Implementation generator (for .c files) ==================== */

#define HPS_RANGE_INT_IMPLEMENT_WITH_LINKAGE(name_, type_, linkage)        \
    linkage hps_range_##name_##_t *hps_range_##name_##_init(                       \
        hps_range_##name_##_t *self, type_ first, type_ last)                      \
    {                                                                              \
        if (!self) return NULL;                                                    \
        self->first = first;                                                       \
        self->last = last;                                                         \
        return self;                                                               \
    }                                                                              \
    linkage hps_range_##name_##_t                                          \
        hps_range_##name_##_make(type_ first, type_ last)                  \
    {                                                                       \
        hps_range_##name_##_t r;                                           \
        r.first = first;                                                    \
        r.last  = last;                                                     \
        return r;                                                           \
    }                                                                       \
                                                                            \
    linkage void hps_range_##name_##_set_first(hps_range_##name_##_t *r, type_ value)\
    {                                                                           \
        if (r) r->first = value;                                                \
    }                                                                           \
    linkage type_ hps_range_##name_##_get_first(const hps_range_##name_##_t *r) \
    {                                                                           \
        return r ? r->first : (type_)0;                                         \
    }                                                                           \
    linkage void hps_range_##name_##_set_last(hps_range_##name_##_t *r, type_ value)\
    {                                                                           \
        if (r) r->last = value;                                                 \
    }                                                                           \
    linkage type_ hps_range_##name_##_get_last(const hps_range_##name_##_t *r)  \
    {                                                                           \
        return r ? r->last : (type_)0;                                          \
    }                                                                           \
    linkage bool hps_range_##name_##_is_valid(                             \
        const hps_range_##name_##_t *r)                                    \
    {                                                                       \
        return (r != (const hps_range_##name_##_t *)0) &&                  \
               (r->first <= r->last);                                       \
    }                                                                       \
                                                                            \
    linkage bool hps_range_##name_##_contains(                             \
        const hps_range_##name_##_t *r, type_ val)                         \
    {                                                                       \
        return hps_range_##name_##_is_valid(r) &&                          \
               (val >= r->first) && (val <= r->last);                       \
    }

#define HPS_RANGE_IMPLEMENT(name_, type_)                                 \
    HPS_RANGE_INT_IMPLEMENT_WITH_LINKAGE(name_, type_, HPS_RANGE_EXTERNAL)

/* ==================== Header-only generator ==================== */

#define HPS_RANGE_HEADER_ONLY(name_, type_)                               \
    HPS_RANGE_DEFINE_TYPE(name_, type_);                                  \
    HPS_RANGE_INT_IMPLEMENT_WITH_LINKAGE(name_, type_, HPS_RANGE_INTERNAL)

#endif /* OPEN5GS_HPS_RANGE_H */
