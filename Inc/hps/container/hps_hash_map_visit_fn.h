#ifndef HPS_CONTAINER_HPS_HASH_MAP_VISIT_FN_H
#define HPS_CONTAINER_HPS_HASH_MAP_VISIT_FN_H

#include "hps/container/hps_bytes.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*hps_hash_map_visit_fn)(const hps_bytes_t *key,
    const hps_bytes_t *value, void *context);

#ifdef __cplusplus
}
#endif

#endif /* HPS_CONTAINER_HPS_HASH_MAP_VISIT_FN_H */
