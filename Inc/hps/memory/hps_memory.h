#ifndef HPS_MEMORY_H
#define HPS_MEMORY_H

#include "hps/base/hps_stddef.h"
#include "hps/base/hps_status.h"

#ifndef HPS_MEMORY_INLINE
# define HPS_MEMORY_INLINE 0
#endif
#if HPS_MEMORY_INLINE != 0 && HPS_MEMORY_INLINE != 1
# error "HPS_MEMORY_INLINE must be 0 or 1"
#endif
#if HPS_MEMORY_INLINE || defined(HPS_MEMORY_IMPLEMENTATION_)
# include "hps/base/hps_stdint.h"
# include "hps/base/hps_inline.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Ordinary RAM. memcpy requires disjoint ranges (identical addresses are OK).
 * memmove accepts overlap. memcmp compares unsigned bytes, stopping at a difference. */
#if HPS_MEMORY_INLINE || defined(HPS_MEMORY_IMPLEMENTATION_)
# if defined(HPS_MEMORY_IMPLEMENTATION_)
#  define HPS_MEMORY_LINKAGE_
# else
#  define HPS_MEMORY_LINKAGE_ static hps_inline
# endif
# include "hps/memory/detail/hps_memory_bytes.inc"
# undef HPS_MEMORY_LINKAGE_
#else
void *hps_memset(void *dst, int value, size_t size);
void *hps_memcpy(void *dst, const void *src, size_t size);
void *hps_memmove(void *dst, const void *src, size_t size);
int hps_memcmp(const void *left, const void *right, size_t size);
void hps_secure_zero(void *ptr, size_t size);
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
typedef struct HpsPool {
    unsigned char *buffer;
    size_t capacity;
} HpsPool;

typedef struct HpsArena {
    unsigned char *buffer;
    size_t capacity;
    size_t used;
} HpsArena;

/* Guaranteed payload alignment in bytes on the supported flat-address targets. */
#define HPS_POOL_ALIGNMENT 16u

hps_status hps_pool_init(HpsPool *pool, void *buffer, size_t capacity);
void *hps_pool_malloc(HpsPool *pool, size_t size);
void *hps_pool_calloc(HpsPool *pool, size_t count, size_t size);
/* NULL means allocate. A live pointer and zero size means release.
 * If a positive request fails, the original allocation remains live. */
void *hps_pool_realloc(HpsPool *pool, void *ptr, size_t new_size);
hps_status hps_pool_free(HpsPool *pool, void *ptr);

hps_status hps_arena_init(HpsArena *arena, void *buffer, size_t capacity);
/* Alignment is a nonzero power of two in bytes. Zero size/exhaustion returns NULL. */
void *hps_arena_alloc(HpsArena *arena, size_t size, size_t alignment);
/* Ends the lifetime of every reservation. Payload bytes are not erased. */
void hps_arena_reset(HpsArena *arena);

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_H */
