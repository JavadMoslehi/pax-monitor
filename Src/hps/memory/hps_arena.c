#include "hps/memory/hps_arena.h"
#include "hps_region_internal.h"

hps_status hps_arena_init(hps_arena_t *arena, void *buffer, size_t capacity)
{
    hps_status status = hps_region_check(arena, sizeof(*arena), buffer, capacity);
    if (status != HPS_OK) return status;
    arena->buffer = (unsigned char *)buffer;
    arena->capacity = capacity;
    arena->used = 0u;
    return HPS_OK;
}

void *hps_arena_alloc(hps_arena_t *arena, size_t size, size_t alignment)
{
    size_t padding, remaining;
    unsigned char *start;
    if (!arena || !arena->buffer || arena->used >= arena->capacity || size == 0u ||
        alignment == 0u || (alignment & (alignment - 1u)) != 0u)
        return NULL;
    start = arena->buffer + arena->used;
    padding = hps_region_alignment_padding(start, alignment);
    remaining = arena->capacity - arena->used;
    if (padding > remaining || size > remaining - padding) return NULL;
    arena->used += padding + size;
    return start + padding;
}

void hps_arena_reset(hps_arena_t *arena)
{
    if (arena) arena->used = 0u;
}
