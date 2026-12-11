#include "hps/memory/hps_pool.h"
#include "hps/memory/hps_memory_bytes.h"
#include "hps_region_internal.h"

/* On-buffer headers are copied as bytes. The backing array is allowed to be a
 * declared unsigned-char array and need not be aligned at its start. */
typedef struct {
    size_t span;       /* Header, payload and any tail padding, in bytes. */
    size_t requested;  /* Zero denotes a free block. */
} pool_block;

#define HEADER_BYTES \
    (((sizeof(pool_block) + HPS_POOL_ALIGNMENT - 1u) / HPS_POOL_ALIGNMENT) * HPS_POOL_ALIGNMENT)
#define MIN_SPAN (HEADER_BYTES + HPS_POOL_ALIGNMENT)

HPS_STATIC_ASSERT(pool_power_of_two,
    HPS_POOL_ALIGNMENT > 0u && (HPS_POOL_ALIGNMENT & (HPS_POOL_ALIGNMENT - 1u)) == 0u);

static void write_block(hps_pool_t *pool, size_t offset, size_t span, size_t requested)
{
    pool_block block;
    block.span = span;
    block.requested = requested;
    hps_memcpy(pool->buffer + offset, &block, sizeof(block));
}

static bool read_block(const hps_pool_t *pool, size_t offset, pool_block *block)
{
    size_t remaining = pool->capacity - offset;
    if (remaining < MIN_SPAN) return false;
    hps_memcpy(block, pool->buffer + offset, sizeof(*block));
    return block->span >= MIN_SPAN && block->span <= remaining &&
           block->span % HPS_POOL_ALIGNMENT == 0u &&
           block->requested <= block->span - HEADER_BYTES;
}

/* capacity is a multiple of the alignment. This precheck bounds both additions. */
static size_t required_span(const hps_pool_t *pool, size_t size)
{
    if (!pool || !pool->buffer || pool->capacity < MIN_SPAN ||
        size == 0u || size > pool->capacity - HEADER_BYTES)
        return 0u;
    return HEADER_BYTES + ((size - 1u) / HPS_POOL_ALIGNMENT + 1u) * HPS_POOL_ALIGNMENT;
}

hps_status hps_pool_init(hps_pool_t *pool, void *buffer, size_t capacity)
{
    size_t padding;
    hps_status status = hps_region_check(pool, sizeof(*pool), buffer, capacity);
    if (status != HPS_OK) return status;
    padding = hps_region_alignment_padding(buffer, HPS_POOL_ALIGNMENT);
    if (padding >= capacity) return HPS_ERR_OUT_OF_RANGE;
    capacity -= padding;
    capacity -= capacity % HPS_POOL_ALIGNMENT;
    if (capacity < MIN_SPAN) return HPS_ERR_OUT_OF_RANGE;

    pool->buffer = (unsigned char *)buffer + padding;
    pool->capacity = capacity;
    write_block(pool, 0u, capacity, 0u);
    return HPS_OK;
}

static void reserve_block(hps_pool_t *pool, size_t offset, size_t available,
                          size_t required, size_t requested)
{
    size_t tail = available - required;
    if (tail >= MIN_SPAN) {
        write_block(pool, offset + required, tail, 0u);
        available = required;
    }
    write_block(pool, offset, available, requested);
}

void *hps_pool_malloc(hps_pool_t *pool, size_t size)
{
    pool_block block;
    size_t offset;
    size_t required = required_span(pool, size);
    if (required == 0u) return NULL;
    for (offset = 0u; offset < pool->capacity; offset += block.span) {
        if (!read_block(pool, offset, &block)) return NULL;
        if (block.requested == 0u && block.span >= required) {
            reserve_block(pool, offset, block.span, required, size);
            return pool->buffer + offset + HEADER_BYTES;
        }
    }
    return NULL;
}

void *hps_pool_calloc(hps_pool_t *pool, size_t count, size_t size)
{
    void *p;
    size_t total;
    if (count == 0u || size == 0u || size > (size_t)-1 / count) return NULL;
    total = count * size;
    p = hps_pool_malloc(pool, total);
    if (p) hps_memset(p, 0, total);
    return p;
}

/* Only a live block's exact payload address is accepted, even when caller data
 * happens to resemble an allocation header. capacity marks a missing predecessor. */
static hps_status locate(const hps_pool_t *pool, const void *ptr, size_t *offset,
                         size_t *previous, pool_block *block)
{
    *previous = pool->capacity;
    for (*offset = 0u; *offset < pool->capacity; *offset += block->span) {
        if (!read_block(pool, *offset, block)) return HPS_ERR_CORRUPT_STATE;
        if (ptr == pool->buffer + *offset + HEADER_BYTES)
            return block->requested ? HPS_OK : HPS_ERR_INVALID_ARG;
        *previous = *offset;
    }
    return HPS_ERR_INVALID_ARG;
}

static bool include_free_successor(const hps_pool_t *pool, size_t offset, size_t *span)
{
    size_t next = offset + *span;
    pool_block neighbor;
    if (next == pool->capacity) return true;
    if (!read_block(pool, next, &neighbor)) return false;
    if (neighbor.requested == 0u) *span += neighbor.span;
    return true;
}

hps_status hps_pool_free(hps_pool_t *pool, void *ptr)
{
    size_t offset, previous;
    pool_block block, left;
    hps_status status;
    if (!pool) return HPS_ERR_NULL_ARG;
    if (!pool->buffer) return HPS_ERR_INVALID_STATE;
    if (!ptr) return HPS_OK;
    status = locate(pool, ptr, &offset, &previous, &block);
    if (status != HPS_OK) return status;
    if (!include_free_successor(pool, offset, &block.span)) return HPS_ERR_CORRUPT_STATE;
    if (previous != pool->capacity) {
        if (!read_block(pool, previous, &left)) return HPS_ERR_CORRUPT_STATE;
        if (left.requested == 0u) {
            offset = previous;
            block.span += left.span;
        }
    }
    write_block(pool, offset, block.span, 0u);
    return HPS_OK;
}

void *hps_pool_realloc(hps_pool_t *pool, void *ptr, size_t new_size)
{
    size_t offset, previous, required;
    pool_block block;
    void *replacement;
    if (!ptr) return hps_pool_malloc(pool, new_size);
    if (new_size == 0u) {
        (void)hps_pool_free(pool, ptr);
        return NULL;
    }
    required = required_span(pool, new_size);
    if (required == 0u || locate(pool, ptr, &offset, &previous, &block) != HPS_OK)
        return NULL;
    if (!include_free_successor(pool, offset, &block.span)) return NULL;
    if (required <= block.span) {
        reserve_block(pool, offset, block.span, required, new_size);
        return ptr;
    }
    replacement = hps_pool_malloc(pool, new_size);
    if (!replacement) return NULL;
    hps_memcpy(replacement, ptr, block.requested);
    /* Allocation may have split the old block's predecessor. Look it up again. */
    if (hps_pool_free(pool, ptr) != HPS_OK) {
        (void)hps_pool_free(pool, replacement);
        return NULL;
    }
    return replacement;
}
