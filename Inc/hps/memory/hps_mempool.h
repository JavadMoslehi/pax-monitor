#ifndef HPS_MEMPOOL_H
#define HPS_MEMPOOL_H

/*
 * hps_mempool.h -- Deterministic O(1) static memory pool & allocator interface.
 *
 * Standards : Strict ISO C99..C23 & C++98..C++23.
 * Properties: Zero dynamic heap, zero fragmentation, double-free safe,
 *             bounds & alignment checked, injected hps_lock_t with fault
 *             quarantine, and standard malloc/calloc/realloc/free interface.
 */

#include "hps/base/hps_common.h"
#include "hps/sync/hps_sync.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef HPS_POOL_MAX_CAP
#  define HPS_POOL_MAX_CAP  4096u
#endif

#include "hps/memory/hps_mempool_limits.h"

/* ==========================================================================
 * 1. Standard Allocator Interface (malloc / calloc / realloc / free)
 * ========================================================================== */
#include "hps/memory/hps_allocator_ops.h"

#include "hps/memory/hps_allocator.h"

/* ==========================================================================
 * 2. Fixed-Block Static Memory Pool (`hps_mempool_t` / `hps_mempool`)
 * ========================================================================== */
#include "hps/memory/hps_mempool_stats.h"


#include "hps/memory/hps_mempool_type.h"


/* ==========================================================================
 * 3. Multi-Size Static Slab Pool (`hps_slab_pool_t`)
 * ========================================================================== */
#include "hps/memory/hps_slab_pool.h"

/* ==========================================================================
 * 4. Typed Static Memory Pool Generator (zero heap, per-module ownership)
 * ========================================================================== */
#define HPS_MEMPOOL_DEFINE_EX(linkage_, name_, elem_type_, cap_) \
    static elem_type_     name_##_storage_[HPS_CHECKED_CAP_((cap_), HPS_POOL_MAX_CAP)]; \
    static unsigned short name_##_free_stack_[HPS_CHECKED_CAP_((cap_), HPS_POOL_MAX_CAP)]; \
    static unsigned char  name_##_in_use_[HPS_CHECKED_CAP_((cap_), HPS_POOL_MAX_CAP)]; \
    static hps_mempool    name_##_ctrl_ = { NULL, NULL, NULL, 0u, 0u, 0u, 0u, 0u, { NULL, NULL, HPS_LOCK_INVALID }, false, false }; \
    linkage_ hps_status name_##_init(hps_lock_t lock_) { \
        return hps_mempool_init_with_lock(&name_##_ctrl_, name_##_storage_, \
                                          name_##_free_stack_, name_##_in_use_, \
                                          sizeof(elem_type_), (size_t)(cap_), lock_); \
    } \
    static hps_inline void name_##_ensure_init_(void) { \
        if (!name_##_ctrl_.initialized) { \
            (void)hps_mempool_init_with_lock(&name_##_ctrl_, name_##_storage_, \
                                             name_##_free_stack_, name_##_in_use_, \
                                             sizeof(elem_type_), (size_t)(cap_), \
                                             hps_lock_single_owner()); \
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
    linkage_ void *name_##_malloc(size_t size_) { \
        name_##_ensure_init_(); \
        return hps_mempool_malloc(&name_##_ctrl_, size_); \
    } \
    linkage_ void *name_##_calloc(size_t count_, size_t elem_sz_) { \
        name_##_ensure_init_(); \
        return hps_mempool_calloc(&name_##_ctrl_, count_, elem_sz_); \
    } \
    linkage_ void *name_##_realloc(void *ptr_, size_t new_size_) { \
        name_##_ensure_init_(); \
        return hps_mempool_realloc(&name_##_ctrl_, ptr_, new_size_); \
    } \
    linkage_ hps_status name_##_free(elem_type_ *ptr_) { \
        if (!ptr_) return HPS_OK; \
        name_##_ensure_init_(); \
        return hps_mempool_free(&name_##_ctrl_, (void *)ptr_); \
    } \
    linkage_ hps_status name_##_free_ptr(void *ptr_) { \
        if (!ptr_) return HPS_OK; \
        name_##_ensure_init_(); \
        return hps_mempool_free(&name_##_ctrl_, ptr_); \
    } \
    linkage_ bool name_##_owns(const void *ptr_) { \
        if (!name_##_ctrl_.initialized) return false; \
        return hps_mempool_owns(&name_##_ctrl_, ptr_); \
    } \
    linkage_ hps_mempool_stats name_##_stats(void) { \
        name_##_ensure_init_(); \
        return hps_mempool_get_stats(&name_##_ctrl_); \
    } \
    linkage_ hps_mempool *name_##_raw(void) { \
        name_##_ensure_init_(); \
        return &name_##_ctrl_; \
    } \
    linkage_ hps_allocator_t name_##_allocator(void) { \
        name_##_ensure_init_(); \
        return hps_mempool_allocator_view(&name_##_ctrl_); \
    }

#define HPS_MEMPOOL_DEFINE(name_, elem_type_, cap_) \
    HPS_MEMPOOL_DEFINE_EX(static hps_inline, name_, elem_type_, cap_)

#define HPS_BUFFER_POOL_DEFINE(name_, block_bytes_, cap_) \
    typedef union name_##_blk_u { \
        uint64_t      align_u64_; \
        void         *align_ptr_; \
        unsigned char bytes_[(block_bytes_)]; \
    } name_##_blk_t; \
    HPS_MEMPOOL_DEFINE(name_, name_##_blk_t, (cap_))

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMPOOL_H */
