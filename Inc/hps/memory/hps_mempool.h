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

#ifndef HPS_SLAB_MAX_CLASSES
#  define HPS_SLAB_MAX_CLASSES  8u
#endif

/* ==========================================================================
 * 1. Standard Allocator Interface (malloc / calloc / realloc / free)
 * ========================================================================== */
typedef struct hps_allocator_ops_s {
    void *(*malloc)(void *ctx, size_t size);
    void *(*calloc)(void *ctx, size_t count, size_t elem_size);
    void *(*realloc)(void *ctx, void *ptr, size_t new_size);
    void  (*free)(void *ctx, void *ptr);
} hps_allocator_ops_t;

typedef struct hps_allocator_s {
    const hps_allocator_ops_t *ops;
    void                      *ctx;
} hps_allocator_t;

hps_status hps_allocator_init(hps_allocator_t *out, const hps_allocator_ops_t *ops, void *ctx);
hps_status hps_allocator_validate(const hps_allocator_t *alloc);
void      *hps_allocator_malloc(const hps_allocator_t *alloc, size_t size);
void      *hps_allocator_calloc(const hps_allocator_t *alloc, size_t count, size_t elem_size);
void      *hps_allocator_realloc(const hps_allocator_t *alloc, void *ptr, size_t new_size);
void       hps_allocator_free(const hps_allocator_t *alloc, void *ptr);

/* ==========================================================================
 * 2. Fixed-Block Static Memory Pool (`hps_mempool_t` / `hps_mempool`)
 * ========================================================================== */
typedef struct hps_mempool_stats_s {
    size_t capacity;
    size_t used;
    size_t peak_used;
    size_t free_count;
} hps_mempool_stats;

typedef hps_mempool_stats hps_mempool_stats_t;

typedef struct hps_mempool_s {
    unsigned char  *storage;     /* contiguous array of `capacity` blocks */
    unsigned short *free_stack;  /* O(1) LIFO stack of free block indices */
    unsigned char  *in_use;      /* 1 = allocated, 0 = released (double-free guard) */
    size_t          block_size;
    size_t          capacity;
    size_t          free_top;
    size_t          used;
    size_t          peak_used;
    hps_lock_t      lock;
    bool            initialized;
    bool            faulted;
} hps_mempool;

typedef hps_mempool hps_mempool_t;

hps_status        hps_mempool_init_with_lock(hps_mempool *pool,
                                             void *storage,
                                             unsigned short *free_stack,
                                             unsigned char *in_use,
                                             size_t block_size,
                                             size_t capacity,
                                             hps_lock_t lock);

void              hps_mempool_init(hps_mempool *pool,
                                   void *storage,
                                   unsigned short *free_stack,
                                   unsigned char *in_use,
                                   size_t block_size,
                                   size_t capacity);

void              hps_mempool_reset(hps_mempool *pool);
void             *hps_mempool_alloc(hps_mempool *pool);

/* Standard C allocator-style API on fixed-block mempool */
void             *hps_mempool_malloc(hps_mempool *pool, size_t size);
void             *hps_mempool_calloc(hps_mempool *pool, size_t count, size_t elem_size);
void             *hps_mempool_realloc(hps_mempool *pool, void *ptr, size_t new_size);
hps_status        hps_mempool_free(hps_mempool *pool, void *ptr);

bool              hps_mempool_owns(const hps_mempool *pool, const void *ptr);
hps_mempool_stats hps_mempool_get_stats(const hps_mempool *pool);
hps_allocator_t   hps_mempool_allocator_view(hps_mempool *pool);

/* ==========================================================================
 * 3. Multi-Size Static Slab Pool (`hps_slab_pool_t`)
 * ========================================================================== */
typedef struct hps_slab_pool_s {
    hps_mempool *classes[HPS_SLAB_MAX_CLASSES];
    size_t       class_count;
} hps_slab_pool_t;

hps_status      hps_slab_pool_init(hps_slab_pool_t *slab,
                                   hps_mempool *const *classes,
                                   size_t class_count);
void           *hps_slab_pool_malloc(hps_slab_pool_t *slab, size_t size);
void           *hps_slab_pool_calloc(hps_slab_pool_t *slab, size_t count, size_t elem_size);
void           *hps_slab_pool_realloc(hps_slab_pool_t *slab, void *ptr, size_t new_size);
hps_status      hps_slab_pool_free(hps_slab_pool_t *slab, void *ptr);
bool            hps_slab_pool_owns(const hps_slab_pool_t *slab, const void *ptr);
hps_allocator_t hps_slab_pool_allocator_view(hps_slab_pool_t *slab);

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
