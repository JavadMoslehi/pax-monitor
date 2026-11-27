#include "hps/hps_mempool.h"
#include <string.h>

void hps_mempool_init(hps_mempool *pool,
                      void *storage,
                      unsigned short *free_stack,
                      unsigned char *in_use,
                      size_t block_size,
                      size_t capacity) {
    if (!pool || !storage || !free_stack || !in_use || block_size == 0u || capacity == 0u) {
        return;
    }
    pool->storage     = (unsigned char *)storage;
    pool->free_stack  = free_stack;
    pool->in_use      = in_use;
    pool->block_size  = block_size;
    pool->capacity    = capacity;
    pool->initialized = true;
    hps_mempool_reset(pool);
}

void hps_mempool_reset(hps_mempool *pool) {
    if (!pool || !pool->initialized) return;

    memset(pool->storage, 0, pool->capacity * pool->block_size);
    memset(pool->in_use,  0, pool->capacity);

    for (size_t i = 0u; i < pool->capacity; ++i) {
        pool->free_stack[i] = (unsigned short)(pool->capacity - 1u - i);
    }
    pool->free_top  = pool->capacity;
    pool->used      = 0u;
    pool->peak_used = 0u;
}

void *hps_mempool_alloc(hps_mempool *pool) {
    if (!pool || !pool->initialized || pool->free_top == 0u) {
        return NULL;
    }
    const unsigned short idx = pool->free_stack[--pool->free_top];
    if ((size_t)idx >= pool->capacity || pool->in_use[idx] != 0u) {
        return NULL;
    }

    pool->in_use[idx] = 1u;
    pool->used += 1u;
    if (pool->used > pool->peak_used) {
        pool->peak_used = pool->used;
    }

    unsigned char *blk = pool->storage + ((size_t)idx * pool->block_size);
    memset(blk, 0, pool->block_size);
    return (void *)blk;
}

bool hps_mempool_owns(const hps_mempool *pool, const void *ptr) {
    if (!pool || !pool->initialized || !ptr) return false;
    const unsigned char *p = (const unsigned char *)ptr;
    const unsigned char *begin = pool->storage;
    const unsigned char *end   = pool->storage + (pool->capacity * pool->block_size);
    if (p < begin || p >= end) return false;
    return (((size_t)(p - begin) % pool->block_size) == 0u);
}

hps_status hps_mempool_free(hps_mempool *pool, void *ptr) {
    if (!pool || !pool->initialized) return HPS_ERR_NULL_ARG;
    if (!ptr) return HPS_OK;
    if (!hps_mempool_owns(pool, ptr)) return HPS_ERR_OUT_OF_RANGE;

    const unsigned char *p = (const unsigned char *)ptr;
    const size_t idx = (size_t)(p - pool->storage) / pool->block_size;
    if (pool->in_use[idx] == 0u) {
        return HPS_ERR_CORRUPT_STATE;
    }

    memset(ptr, 0, pool->block_size);
    pool->in_use[idx] = 0u;
    pool->free_stack[pool->free_top++] = (unsigned short)idx;
    if (pool->used > 0u) {
        pool->used -= 1u;
    }
    return HPS_OK;
}

hps_mempool_stats hps_mempool_get_stats(const hps_mempool *pool) {
    hps_mempool_stats st = { 0u, 0u, 0u, 0u };
    if (!pool || !pool->initialized) return st;
    st.capacity   = pool->capacity;
    st.used       = pool->used;
    st.peak_used  = pool->peak_used;
    st.free_count = pool->free_top;
    return st;
}
