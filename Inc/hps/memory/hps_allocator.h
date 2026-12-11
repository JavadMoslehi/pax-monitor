#ifndef HPS_MEMORY_HPS_ALLOCATOR_H
#define HPS_MEMORY_HPS_ALLOCATOR_H

#include "hps/memory/hps_allocator_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_ALLOCATOR_H */
