#ifndef HPS_REGION_INTERNAL_H
#define HPS_REGION_INTERNAL_H

#include "hps/base/hps_common.h"

size_t hps_region_alignment_padding(const void *p, size_t alignment);
hps_status hps_region_check(const void *handle, size_t handle_size,
                            const void *buffer, size_t capacity);

#endif /* HPS_REGION_INTERNAL_H */
