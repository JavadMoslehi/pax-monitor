#ifndef HPS_MEMORY_HPS_ARENA_H
#define HPS_MEMORY_HPS_ARENA_H

#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_arena_s {
    unsigned char *buffer;
    size_t capacity;
    size_t used;
} hps_arena_t;

hps_status hps_arena_init(hps_arena_t *arena, void *buffer, size_t capacity);
/* Alignment is a nonzero power of two in bytes. Zero size/exhaustion returns NULL. */
void *hps_arena_alloc(hps_arena_t *arena, size_t size, size_t alignment);
/* Ends the lifetime of every reservation. Payload bytes are not erased. */
void hps_arena_reset(hps_arena_t *arena);

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_ARENA_H */
