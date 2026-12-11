#ifndef HPS_MEMORY_HPS_SLAB_POOL_H
#define HPS_MEMORY_HPS_SLAB_POOL_H

#include "hps/memory/hps_allocator.h"
#include "hps/memory/hps_mempool_type.h"
#include "hps/memory/hps_mempool_limits.h"

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_SLAB_POOL_H */
