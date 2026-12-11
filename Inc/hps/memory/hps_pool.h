#ifndef HPS_MEMORY_HPS_POOL_H
#define HPS_MEMORY_HPS_POOL_H

#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_pool_s {
    unsigned char *buffer;
    size_t capacity;
} hps_pool_t;

/* Guaranteed payload alignment in bytes on the supported flat-address targets. */
#define HPS_POOL_ALIGNMENT 16u

hps_status hps_pool_init(hps_pool_t *pool, void *buffer, size_t capacity);
void *hps_pool_malloc(hps_pool_t *pool, size_t size);
void *hps_pool_calloc(hps_pool_t *pool, size_t count, size_t size);
/* NULL means allocate. A live pointer and zero size means release.
 * If a positive request fails, the original allocation remains live. */
void *hps_pool_realloc(hps_pool_t *pool, void *ptr, size_t new_size);
hps_status hps_pool_free(hps_pool_t *pool, void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_POOL_H */
