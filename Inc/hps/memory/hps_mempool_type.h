#ifndef HPS_MEMORY_HPS_MEMPOOL_TYPE_H
#define HPS_MEMORY_HPS_MEMPOOL_TYPE_H

#include "hps/memory/hps_allocator.h"
#include "hps/memory/hps_mempool_stats.h"

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_MEMPOOL_TYPE_H */
