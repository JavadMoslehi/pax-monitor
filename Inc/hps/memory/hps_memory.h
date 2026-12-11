#ifndef HPS_MEMORY_H
#define HPS_MEMORY_H

#include "hps/memory/hps_memory_bytes.h"
#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Complete, addressable, fixed-size objects. The paired forms check byte size.
 * The caller is responsible for type, representation, lifetime and overlap. */
#define HPS_OBJECT_BYTES_(left_, right_) \
    (sizeof(left_) + 0u * sizeof(char[(sizeof(left_) == sizeof(right_)) ? 1 : -1]))
#define hps_zero_obj(dst_) hps_memset(&(dst_), 0, sizeof(dst_))
#define hps_copy_obj(dst_, src_) \
    hps_memcpy(&(dst_), &(src_), HPS_OBJECT_BYTES_(dst_, src_))
#define hps_move_obj(dst_, src_) \
    hps_memmove(&(dst_), &(src_), HPS_OBJECT_BYTES_(dst_, src_))
#define hps_cmp_obj(left_, right_) \
    hps_memcmp(&(left_), &(right_), HPS_OBJECT_BYTES_(left_, right_))

/* Each handle borrows one disjoint, writable RAM region for its entire life.
 * Initialize before use. Do not copy a live handle. Serialize shared access.
 * Successful reinitialization invalidates all outstanding allocations. */
#include "hps/memory/hps_pool.h"

#include "hps/memory/hps_arena.h"

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_H */
