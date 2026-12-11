#ifndef HPS_MEMORY_HPS_ALLOCATOR_OPS_H
#define HPS_MEMORY_HPS_ALLOCATOR_OPS_H

#include "hps/sync/hps_sync.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_allocator_ops_s {
    void *(*malloc)(void *ctx, size_t size);
    void *(*calloc)(void *ctx, size_t count, size_t elem_size);
    void *(*realloc)(void *ctx, void *ptr, size_t new_size);
    void  (*free)(void *ctx, void *ptr);
} hps_allocator_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_ALLOCATOR_OPS_H */
