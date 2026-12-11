#include "hps/memory/hps_mempool.h"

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
