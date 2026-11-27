#ifndef HPS_MEMPOOL_H
#define HPS_MEMPOOL_H

/*
 * hps_mempool.h -- Deterministic O(1) fixed-block static memory pool.
 *
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero fragmentation, double-free safe,
 *             bounds & alignment checked, live used/peak telemetry.
 *
 * Usage:
 *   HPS_MEMPOOL_DEFINE(menu_pool, Menu, 128)
 *
 *   Menu *m = menu_pool_alloc();
 *   menu_pool_free(m);
 */

#include "hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef HPS_POOL_MAX_CAP
#  define HPS_POOL_MAX_CAP  4096u
#endif

typedef struct hps_mempool_stats_s {
    size_t capacity;
    size_t used;
    size_t peak_used;
    size_t free_count;
} hps_mempool_stats;

typedef struct hps_mempool_s {
    unsigned char  *storage;     /* contiguous array of `capacity` blocks */
    unsigned short *free_stack;  /* O(1) LIFO stack of free block indices */
    unsigned char  *in_use;      /* 1 = allocated, 0 = free (double-free guard) */
    size_t          block_size;
    size_t          capacity;
    size_t          free_top;
    size_t          used;
    size_t          peak_used;
    bool            initialized;
} hps_mempool;

/* Core runtime functions (compiled once in Src/hps/hps_mempool.c) */
void              hps_mempool_init(hps_mempool *pool,
                                   void *storage,
                                   unsigned short *free_stack,
                                   unsigned char *in_use,
                                   size_t block_size,
                                   size_t capacity);
void              hps_mempool_reset(hps_mempool *pool);
void             *hps_mempool_alloc(hps_mempool *pool);
hps_status        hps_mempool_free(hps_mempool *pool, void *ptr);
bool              hps_mempool_owns(const hps_mempool *pool, const void *ptr);
hps_mempool_stats hps_mempool_get_stats(const hps_mempool *pool);

/* ======================================================================
 * Typed Static Memory Pool Generator (zero heap, auto lazy-init on first alloc)
 *   Example: HPS_MEMPOOL_DEFINE(menu_pool, Menu, 128)
 * ====================================================================== */
#define HPS_MEMPOOL_DEFINE_EX(linkage_, name_, elem_type_, cap_) \
    static elem_type_     name_##_storage_[HPS_CHECKED_CAP_((cap_), HPS_POOL_MAX_CAP)]; \
    static unsigned short name_##_free_stack_[HPS_CHECKED_CAP_((cap_), HPS_POOL_MAX_CAP)]; \
    static unsigned char  name_##_in_use_[HPS_CHECKED_CAP_((cap_), HPS_POOL_MAX_CAP)]; \
    static hps_mempool    name_##_ctrl_ = HPS_ZERO_INIT_; \
    HPS_STATIC_INLINE void name_##_ensure_init_(void) { \
        if (!name_##_ctrl_.initialized) { \
            hps_mempool_init(&name_##_ctrl_, name_##_storage_, \
                             name_##_free_stack_, name_##_in_use_, \
                             sizeof(elem_type_), (size_t)(cap_)); \
        } \
    } \
    linkage_ void name_##_reset(void) { \
        name_##_ensure_init_(); \
        hps_mempool_reset(&name_##_ctrl_); \
    } \
    linkage_ elem_type_ *name_##_alloc(void) { \
        name_##_ensure_init_(); \
        return (elem_type_ *)hps_mempool_alloc(&name_##_ctrl_); \
    } \
    linkage_ hps_status name_##_free(elem_type_ *ptr) { \
        if (!ptr) return HPS_OK; \
        name_##_ensure_init_(); \
        return hps_mempool_free(&name_##_ctrl_, (void *)ptr); \
    } \
    linkage_ hps_mempool_stats name_##_stats(void) { \
        name_##_ensure_init_(); \
        return hps_mempool_get_stats(&name_##_ctrl_); \
    }

#define HPS_MEMPOOL_DEFINE(name_, elem_type_, cap_) \
    HPS_MEMPOOL_DEFINE_EX(HPS_STATIC_INLINE, name_, elem_type_, cap_)

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMPOOL_H */
