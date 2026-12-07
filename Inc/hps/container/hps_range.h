/*  */
/* Created by j-moslehi on 17.10.26. */
/* Refactored with CSEP Linkage & Generation Pattern */
/* MISRA-C:2012 aware. Declaration/Implementation/Header-only. */
/*  */

#ifndef OPEN5GS_HPS_RANGE_H
#define OPEN5GS_HPS_RANGE_H

#include "hps/base/hps_common.h"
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

/* ==================== Declaration generator (for headers) ==================== */

#define HPS_RANGE_INT_DECLARE_WITH_LINKAGE(name_, type_, linkage)          \
    linkage hps_range_##name_##_t                                          \
        hps_range_##name_##_make(type_ first, type_ last);                 \
    linkage bool hps_range_##name_##_is_valid(                             \
        const hps_range_##name_##_t *r);                                   \
    linkage bool hps_range_##name_##_contains(                             \
        const hps_range_##name_##_t *r, type_ val)

#define HPS_RANGE_DECLARE(name_, type_)                                   \
    HPS_RANGE_DEFINE_TYPE(name_, type_);                                  \
    HPS_RANGE_INT_DECLARE_WITH_LINKAGE(name_, type_, HPS_RANGE_EXTERNAL)

/* ==================== Implementation generator (for .c files) ==================== */

#define HPS_RANGE_INT_IMPLEMENT_WITH_LINKAGE(name_, type_, linkage)        \
    linkage hps_range_##name_##_t                                          \
        hps_range_##name_##_make(type_ first, type_ last)                  \
    {                                                                       \
        hps_range_##name_##_t r;                                           \
        r.first = first;                                                    \
        r.last  = last;                                                     \
        return r;                                                           \
    }                                                                       \
                                                                            \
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
