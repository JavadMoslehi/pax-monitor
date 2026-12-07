#include "hps/memory/hps_mempool.h"
#include "hps/memory/hps_memory.h"
hps_status hps_allocator_init(hps_allocator_t *out, const hps_allocator_ops_t *ops, void *ctx) {
    if (!out || !ops) {
        return HPS_ERR_NULL_ARG;
    }
    if (!ops->malloc || !ops->free) {
        out->ops = (const hps_allocator_ops_t *)0;
        out->ctx = (void *)0;
        return HPS_ERR_INVALID_ARG;
    }
    out->ops = ops;
    out->ctx = ctx;
    return HPS_OK;
}

hps_status hps_allocator_validate(const hps_allocator_t *alloc) {
    if (!alloc) {
        return HPS_ERR_NULL_ARG;
    }
    if (!alloc->ops || !alloc->ops->malloc || !alloc->ops->free) {
        return HPS_ERR_INVALID_STATE;
    }
    return HPS_OK;
}

void *hps_allocator_malloc(const hps_allocator_t *alloc, size_t size) {
    if (hps_allocator_validate(alloc) != HPS_OK) {
        return NULL;
    }
    return alloc->ops->malloc(alloc->ctx, size);
}

void *hps_allocator_calloc(const hps_allocator_t *alloc, size_t count, size_t elem_size) {
    size_t total;
    void *p;
    if (hps_allocator_validate(alloc) != HPS_OK) {
        return NULL;
    }
    if (alloc->ops->calloc) {
        return alloc->ops->calloc(alloc->ctx, count, elem_size);
    }
    if (count != 0u && elem_size > (SIZE_MAX / count)) {
        return NULL;
    }
    total = count * elem_size;
    p = alloc->ops->malloc(alloc->ctx, total);
    if (p && total > 0u) {
        hps_memset(p, 0, total);
    }
    return p;
}

void *hps_allocator_realloc(const hps_allocator_t *alloc, void *ptr, size_t new_size) {
    if (hps_allocator_validate(alloc) != HPS_OK) {
        return NULL;
    }
    if (!alloc->ops->realloc) {
        return NULL;
    }
    return alloc->ops->realloc(alloc->ctx, ptr, new_size);
}

void hps_allocator_free(const hps_allocator_t *alloc, void *ptr) {
    if (!ptr || hps_allocator_validate(alloc) != HPS_OK) {
        return;
    }
    alloc->ops->free(alloc->ctx, ptr);
}

static bool mempool_enter(hps_mempool *pool) {
    if (!pool || !pool->initialized) {
        return false;
    }
    if (hps_lock_acquire(&pool->lock) != HPS_OK) {
        return false;
    }
    if (pool->faulted) {
        (void)hps_lock_release(&pool->lock);
        return false;
    }
    return true;
}

static bool mempool_leave(hps_mempool *pool) {
    if (hps_lock_release(&pool->lock) != HPS_OK) {
        pool->faulted = true;
        return false;
    }
    return true;
}

static void mempool_reset_unlocked(hps_mempool *pool) {
    size_t i;
    hps_memset(pool->storage, 0, pool->capacity * pool->block_size);
    hps_memset(pool->in_use,  0, pool->capacity);
    for (i = 0u; i < pool->capacity; ++i) {
        pool->free_stack[i] = (unsigned short)(pool->capacity - 1u - i);
    }
    pool->free_top  = pool->capacity;
    pool->used      = 0u;
    pool->peak_used = 0u;
}

hps_status hps_mempool_init_with_lock(hps_mempool *pool,
                                      void *storage,
                                      unsigned short *free_stack,
                                      unsigned char *in_use,
                                      size_t block_size,
                                      size_t capacity,
                                      hps_lock_t lock) {
    hps_status st;
    if (!pool || !storage || !free_stack || !in_use) {
        return HPS_ERR_NULL_ARG;
    }
    if (block_size == 0u || capacity == 0u || capacity > HPS_POOL_MAX_CAP) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    if (block_size > (size_t)-1 / capacity || capacity - 1u > (unsigned short)-1) {
        return HPS_ERR_OVERFLOW;
    }
    st = hps_lock_validate(&lock);
    if (st != HPS_OK) {
        return st;
    }

    pool->storage     = (unsigned char *)storage;
    pool->free_stack  = free_stack;
    pool->in_use      = in_use;
    pool->block_size  = block_size;
    pool->capacity    = capacity;
    pool->lock        = lock;
    pool->initialized = true;
    pool->faulted     = false;
    mempool_reset_unlocked(pool);
    return HPS_OK;
}

void hps_mempool_init(hps_mempool *pool,
                      void *storage,
                      unsigned short *free_stack,
                      unsigned char *in_use,
                      size_t block_size,
                      size_t capacity) {
    (void)hps_mempool_init_with_lock(pool, storage, free_stack, in_use,
                                     block_size, capacity, hps_lock_single_owner());
}

void hps_mempool_reset(hps_mempool *pool) {
    if (!mempool_enter(pool)) {
        return;
    }
    mempool_reset_unlocked(pool);
    (void)mempool_leave(pool);
}

void *hps_mempool_alloc(hps_mempool *pool) {
    unsigned short idx;
    unsigned char *blk = NULL;
    if (!mempool_enter(pool)) {
        return NULL;
    }
    if (pool->free_top > 0u) {
        idx = pool->free_stack[--pool->free_top];
        if ((size_t)idx < pool->capacity && pool->in_use[idx] == 0u) {
            pool->in_use[idx] = 1u;
            pool->used += 1u;
            if (pool->used > pool->peak_used) {
                pool->peak_used = pool->used;
            }
            blk = pool->storage + ((size_t)idx * pool->block_size);
            hps_memset(blk, 0, pool->block_size);
        }
    }
    if (!mempool_leave(pool)) {
        return NULL;
    }
    return (void *)blk;
}

void *hps_mempool_malloc(hps_mempool *pool, size_t size) {
    if (!pool || !pool->initialized || size == 0u || size > pool->block_size) {
        return NULL;
    }
    return hps_mempool_alloc(pool);
}

void *hps_mempool_calloc(hps_mempool *pool, size_t count, size_t elem_size) {
    size_t total;
    if (!pool || !pool->initialized || count == 0u || elem_size == 0u) {
        return NULL;
    }
    if (elem_size > (SIZE_MAX / count)) {
        return NULL;
    }
    total = count * elem_size;
    if (total > pool->block_size) {
        return NULL;
    }
    return hps_mempool_alloc(pool);
}

void *hps_mempool_realloc(hps_mempool *pool, void *ptr, size_t new_size) {
    size_t index;
    bool live;
    if (!pool || !pool->initialized) {
        return NULL;
    }
    if (!ptr) {
        return hps_mempool_malloc(pool, new_size);
    }
    if (new_size == 0u) {
        (void)hps_mempool_free(pool, ptr);
        return NULL;
    }
    if (!hps_mempool_owns(pool, ptr)) {
        return NULL;
    }
    if (new_size > pool->block_size || !mempool_enter(pool)) {
        return NULL;
    }
    index = (size_t)((uintptr_t)ptr - (uintptr_t)pool->storage) / pool->block_size;
    live = pool->in_use[index] != 0u;
    if (!mempool_leave(pool)) return NULL;
    return live ? ptr : NULL;
}

bool hps_mempool_owns(const hps_mempool *pool, const void *ptr) {
    uintptr_t offset;
    if (!pool || !pool->initialized || !ptr || (uintptr_t)ptr < (uintptr_t)pool->storage) {
        return false;
    }
    offset = (uintptr_t)ptr - (uintptr_t)pool->storage;
    return offset < pool->capacity * pool->block_size && offset % pool->block_size == 0u;
}

hps_status hps_mempool_free(hps_mempool *pool, void *ptr) {
    size_t idx;
    hps_status st;

    if (!pool || !pool->initialized) {
        return HPS_ERR_NULL_ARG;
    }
    if (!ptr) {
        return HPS_OK;
    }
    if (!hps_mempool_owns(pool, ptr)) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    if (!mempool_enter(pool)) {
        return pool->faulted ? HPS_ERR_FAULTED : HPS_ERR_INVALID_STATE;
    }

    idx = (size_t)((uintptr_t)ptr - (uintptr_t)pool->storage) / pool->block_size;
    if (pool->in_use[idx] == 0u) {
        st = HPS_ERR_CORRUPT_STATE;
    } else {
        hps_memset(ptr, 0, pool->block_size);
        pool->in_use[idx] = 0u;
        pool->free_stack[pool->free_top++] = (unsigned short)idx;
        if (pool->used > 0u) {
            pool->used -= 1u;
        }
        st = HPS_OK;
    }

    if (!mempool_leave(pool)) {
        return HPS_ERR_FAULTED;
    }
    return st;
}

hps_mempool_stats hps_mempool_get_stats(const hps_mempool *pool) {
    hps_mempool_stats st = { 0u, 0u, 0u, 0u };
    if (!pool || !pool->initialized) {
        return st;
    }
    st.capacity   = pool->capacity;
    st.used       = pool->used;
    st.peak_used  = pool->peak_used;
    st.free_count = pool->free_top;
    return st;
}

static void *mp_alloc_malloc(void *ctx, size_t size) {
    return hps_mempool_malloc((hps_mempool *)ctx, size);
}
static void *mp_alloc_calloc(void *ctx, size_t count, size_t elem_size) {
    return hps_mempool_calloc((hps_mempool *)ctx, count, elem_size);
}
static void *mp_alloc_realloc(void *ctx, void *ptr, size_t new_size) {
    return hps_mempool_realloc((hps_mempool *)ctx, ptr, new_size);
}
static void mp_alloc_free(void *ctx, void *ptr) {
    (void)hps_mempool_free((hps_mempool *)ctx, ptr);
}

static const hps_allocator_ops_t s_mempool_allocator_ops = {
    mp_alloc_malloc,
    mp_alloc_calloc,
    mp_alloc_realloc,
    mp_alloc_free
};

hps_allocator_t hps_mempool_allocator_view(hps_mempool *pool) {
    hps_allocator_t view;
    view.ops = &s_mempool_allocator_ops;
    view.ctx = pool;
    return view;
}

hps_status hps_slab_pool_init(hps_slab_pool_t *slab,
                              hps_mempool *const *classes,
                              size_t class_count) {
    size_t i, j;
    if (!slab || !classes) {
        return HPS_ERR_NULL_ARG;
    }
    if (class_count == 0u || class_count > HPS_SLAB_MAX_CLASSES) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    for (i = 0u; i < class_count; ++i) {
        if (!classes[i] || !classes[i]->initialized) {
            return HPS_ERR_INVALID_ARG;
        }
        slab->classes[i] = classes[i];
    }
    slab->class_count = class_count;

    for (i = 1u; i < class_count; ++i) {
        hps_mempool *key = slab->classes[i];
        j = i;
        while (j > 0u && slab->classes[j - 1u]->block_size > key->block_size) {
            slab->classes[j] = slab->classes[j - 1u];
            --j;
        }
        slab->classes[j] = key;
    }
    return HPS_OK;
}

void *hps_slab_pool_malloc(hps_slab_pool_t *slab, size_t size) {
    size_t i;
    if (!slab || size == 0u) {
        return NULL;
    }
    for (i = 0u; i < slab->class_count; ++i) {
        if (slab->classes[i]->block_size >= size) {
            void *p = hps_mempool_malloc(slab->classes[i], size);
            if (p) {
                return p;
            }
        }
    }
    return NULL;
}

void *hps_slab_pool_calloc(hps_slab_pool_t *slab, size_t count, size_t elem_size) {
    if (!slab || count == 0u || elem_size == 0u) {
        return NULL;
    }
    if (elem_size > (SIZE_MAX / count)) {
        return NULL;
    }
    return hps_slab_pool_malloc(slab, count * elem_size);
}

void *hps_slab_pool_realloc(hps_slab_pool_t *slab, void *ptr, size_t new_size) {
    size_t i;
    hps_mempool *owner = NULL;
    void *next;

    if (!slab) {
        return NULL;
    }
    if (!ptr) {
        return hps_slab_pool_malloc(slab, new_size);
    }
    if (new_size == 0u) {
        (void)hps_slab_pool_free(slab, ptr);
        return NULL;
    }

    for (i = 0u; i < slab->class_count; ++i) {
        if (hps_mempool_owns(slab->classes[i], ptr)) {
            owner = slab->classes[i];
            break;
        }
    }
    if (!owner || !hps_mempool_realloc(owner, ptr, owner->block_size)) {
        return NULL;
    }
    if (new_size <= owner->block_size) {
        return ptr;
    }

    next = hps_slab_pool_malloc(slab, new_size);
    if (!next) {
        return NULL;
    }
    hps_memcpy(next, ptr, owner->block_size);
    (void)hps_mempool_free(owner, ptr);
    return next;
}

hps_status hps_slab_pool_free(hps_slab_pool_t *slab, void *ptr) {
    size_t i;
    if (!slab) {
        return HPS_ERR_NULL_ARG;
    }
    if (!ptr) {
        return HPS_OK;
    }
    for (i = 0u; i < slab->class_count; ++i) {
        if (hps_mempool_owns(slab->classes[i], ptr)) {
            return hps_mempool_free(slab->classes[i], ptr);
        }
    }
    return HPS_ERR_OUT_OF_RANGE;
}

bool hps_slab_pool_owns(const hps_slab_pool_t *slab, const void *ptr) {
    size_t i;
    if (!slab || !ptr) {
        return false;
    }
    for (i = 0u; i < slab->class_count; ++i) {
        if (hps_mempool_owns(slab->classes[i], ptr)) {
            return true;
        }
    }
    return false;
}

static void *slab_alloc_malloc(void *ctx, size_t size) {
    return hps_slab_pool_malloc((hps_slab_pool_t *)ctx, size);
}
static void *slab_alloc_calloc(void *ctx, size_t count, size_t elem_size) {
    return hps_slab_pool_calloc((hps_slab_pool_t *)ctx, count, elem_size);
}
static void *slab_alloc_realloc(void *ctx, void *ptr, size_t new_size) {
    return hps_slab_pool_realloc((hps_slab_pool_t *)ctx, ptr, new_size);
}
static void slab_alloc_free(void *ctx, void *ptr) {
    (void)hps_slab_pool_free((hps_slab_pool_t *)ctx, ptr);
}

static const hps_allocator_ops_t s_slab_allocator_ops = {
    slab_alloc_malloc,
    slab_alloc_calloc,
    slab_alloc_realloc,
    slab_alloc_free
};

hps_allocator_t hps_slab_pool_allocator_view(hps_slab_pool_t *slab) {
    hps_allocator_t view;
    view.ops = &s_slab_allocator_ops;
    view.ctx = slab;
    return view;
}
