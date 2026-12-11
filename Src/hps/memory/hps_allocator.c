#include "hps/memory/hps_allocator.h"
#include "hps/memory/hps_memory_bytes.h"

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
