#include "hps/base/hps_common.h"
#include "hps/memory/hps_memory.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

HPS_STATIC_ASSERT(alignment_is_at_least_eight, HPS_POOL_ALIGNMENT >= 8u);

static void primitives(void)
{
    unsigned char data[20], reference[20], separate[20];
    size_t i, dst, src, n;
    HPS_STATIC_ASSERT(one_octet, sizeof(unsigned char) == 1u);
    for (i = 0u; i < sizeof(separate); ++i) separate[i] = (unsigned char)i;
    for (dst = 0u; dst < sizeof(data); ++dst) {
        for (src = 0u; src < sizeof(data); ++src) {
            for (n = 0u; n <= sizeof(data) - dst && n <= sizeof(data) - src; ++n) {
                memcpy(data, separate, sizeof(data));
                memcpy(reference, separate, sizeof(reference));
                assert(hps_memmove(data + dst, data + src, n) == data + dst);
                memmove(reference + dst, reference + src, n);
                assert(memcmp(data, reference, sizeof(data)) == 0);
            }
        }
    }
    assert(hps_memmove(data, separate, sizeof(data)) == data);
    assert(memcmp(data, separate, sizeof(data)) == 0);
    assert(hps_memcpy(data, data, sizeof(data)) == data);
    assert(hps_memset(data + 1, 0x1ff, 2u) == data + 1);
    assert(data[0] == 0 && data[1] == 255u && data[2] == 255u && data[3] == 3u);
    assert(hps_memcmp(data, separate, sizeof(data)) > 0);
    assert(hps_memcmp(separate, data, sizeof(data)) < 0);
    assert(hps_memcmp(NULL, NULL, 0) == 0 && hps_memmove(NULL, NULL, 0) == NULL);
    assert(hps_memcmp(NULL, data, 1) < 0 && hps_memcmp(data, NULL, 1) > 0);
    hps_copy_obj(data, separate);
    assert(hps_cmp_obj(data, separate) == 0);
    hps_zero_obj(data);
    hps_move_obj(data, separate);
    assert(memcmp(data, separate, sizeof(data)) == 0);
    hps_secure_zero(data, sizeof(data));
    for (i = 0; i < sizeof(data); ++i) assert(data[i] == 0u);
}

static void pool_contract(void)
{
    hps_pool_t pool = {0, 0}, other = {0, 0};
    unsigned char storage[769], extra[128], *a, *b, *c, *d, *moved;
    size_t i;
    memset(storage, 0xa5, sizeof(storage));
    assert(hps_pool_malloc(&pool, 1) == NULL);
    assert(hps_pool_init(NULL, storage, sizeof(storage)) == HPS_ERR_NULL_ARG);
    assert(hps_pool_init(&pool, NULL, 5) == HPS_ERR_NULL_ARG);
    assert(hps_pool_init(&pool, &pool, sizeof(pool)) == HPS_ERR_INVALID_ARG);
    assert(hps_pool_init(&pool, storage, 1u) == HPS_ERR_OUT_OF_RANGE);
    assert(hps_pool_init(&pool, storage+1, sizeof(storage)-2u) == HPS_OK);
    assert(hps_pool_init(&other, extra, sizeof(extra)) == HPS_OK);
    assert(hps_pool_malloc(&pool, 0u) == NULL);
    assert(hps_pool_calloc(&pool, (size_t)-1, 2u) == NULL);
    assert(hps_pool_calloc(&pool, 0u, (size_t)-1) == NULL);

    a = (unsigned char *)hps_pool_realloc(&pool, NULL, 48u);
    b = (unsigned char *)hps_pool_malloc(&pool, 64u);
    c = (unsigned char *)hps_pool_malloc(&pool, 48u);
    d = (unsigned char *)hps_pool_malloc(&pool, 32u);
    assert(a && b && c && d && (uintptr_t)a % HPS_POOL_ALIGNMENT == 0u);
    memset(a, 0xa3, 48u);
    assert(hps_pool_free(&other, a) == HPS_ERR_INVALID_ARG);
    assert(hps_pool_free(&pool, a+1) == HPS_ERR_INVALID_ARG);
    assert(hps_pool_realloc(&other, a, 16u) == NULL);
    assert(hps_pool_realloc(&pool, a+1, 40u) == NULL);
    assert(hps_pool_free(&pool, NULL) == HPS_OK);
    assert(hps_pool_free(&pool, b) == HPS_OK);
    assert(hps_pool_free(&pool, b) == HPS_ERR_INVALID_ARG);
    assert(hps_pool_realloc(&pool, b, 8u) == NULL);
    assert(hps_pool_realloc(&pool, a, 80u) == a);
    for (i = 0u; i < 48u; ++i) assert(a[i] == 0xa3);
    memset(a, 0x6a, 80u);
    assert(hps_pool_realloc(&pool, a, 24u) == a);
    b = (unsigned char *)hps_pool_calloc(&pool, 4u, 12u);
    assert(b);
    for (i = 0u; i < 48u; ++i) assert(b[i] == 0u);
    assert(hps_pool_init(&pool, storage, 0u) == HPS_ERR_OUT_OF_RANGE);
    assert(hps_pool_realloc(&pool, a, (size_t)-1) == NULL);
    for (i = 0u; i < 24u; ++i) assert(a[i] == 0x6a);
    moved = (unsigned char *)hps_pool_realloc(&pool, a, 160u);
    assert(moved && moved != a);
    for (i = 0u; i < 24u; ++i) assert(moved[i] == 0x6a);
    assert(hps_pool_free(&pool, a) == HPS_ERR_INVALID_ARG);
    assert(hps_pool_free(&pool, b) == HPS_OK);
    assert(hps_pool_free(&pool, d) == HPS_OK);
    assert(hps_pool_free(&pool, c) == HPS_OK); /* Both neighbors are free. */
    assert(hps_pool_realloc(&pool, moved, 0u) == NULL);
    a = (unsigned char *)hps_pool_malloc(&pool, 672u);
    assert(a && hps_pool_free(&pool, a) == HPS_OK);
    assert(storage[0] == 0xa5 && storage[sizeof(storage)-1u] == 0xa5);
}

static void arena_contract(void)
{
    hps_arena_t arena = {0, 0, 0}, other;
    unsigned char raw[257], aux[8], *p, *again;
    size_t mark, left;
    assert(hps_arena_alloc(&arena, 1u, 1u) == NULL);
    assert(hps_arena_init(&arena, &arena, sizeof(arena)) == HPS_ERR_INVALID_ARG);
    assert(hps_arena_init(&arena, raw + 1, sizeof(raw) - 2u) == HPS_OK);
    assert(hps_arena_init(&other, aux, sizeof(aux)) == HPS_OK);
    p = (unsigned char *)hps_arena_alloc(&arena, 7u, 1u);
    assert(p == raw + 1 && arena.used == 7u);
    p = (unsigned char *)hps_arena_alloc(&arena, 9u, 64u);
    assert(p && (uintptr_t)p % 64u == 0u);
    mark = arena.used;
    assert(hps_arena_alloc(&arena, (size_t)-1, 8u) == NULL);
    assert(hps_arena_alloc(&arena, 1u, 3u) == NULL);
    assert(hps_arena_alloc(&arena, 1u, 0u) == NULL);
    assert(hps_arena_alloc(&arena, 0u, 1u) == NULL);
    assert(hps_arena_init(&arena, NULL, 0u) == HPS_ERR_NULL_ARG);
    assert(arena.used == mark);
    left = arena.capacity - mark;
    assert(hps_arena_alloc(&arena, left, 1u) == raw + 1 + mark);
    assert(arena.used == arena.capacity && hps_arena_alloc(&arena, 1u, 1u) == NULL);
    assert(hps_arena_alloc(&other, sizeof(aux), 1u) == aux);
    hps_arena_reset(&arena);
    assert(arena.used == 0 && other.used == sizeof(aux));
    again = (unsigned char *)hps_arena_alloc(&arena, 7u, 1u);
    assert(again == raw + 1);
    assert(hps_arena_alloc(&arena, 9u, 64u) == p);
}

typedef struct {
    unsigned char *ptr;
    size_t size;
    unsigned char tag;
} allocation;

static uint32_t random_state = 0x1305u;
static uint32_t next_random(void)
{
    random_state = random_state * UINT32_C(1664525) + UINT32_C(1013904223);
    return random_state;
}

static void check_slots(const allocation *slots, size_t count)
{
    size_t i, j;
    for (i = 0u; i < count; ++i) {
        if (!slots[i].ptr) continue;
        for (j = 0u; j < slots[i].size; ++j) assert(slots[i].ptr[j] == slots[i].tag);
        for (j = i + 1u; j < count; ++j) {
            if (!slots[j].ptr) continue;
            /* Both reservations are subranges of the same backing array. */
            assert(slots[i].ptr + slots[i].size <= slots[j].ptr ||
                   slots[j].ptr + slots[j].size <= slots[i].ptr);
        }
    }
}

static void pool_trace(void)
{
    allocation slots[16] = {{0, 0, 0}};
    unsigned char raw[1026], *p;
    hps_pool_t pool;
    size_t i, j, size, keep;
    unsigned operation;
    allocation *slot;
    memset(raw, 0xe9, sizeof(raw));
    assert(hps_pool_init(&pool, raw+1, sizeof(raw)-2u) == HPS_OK);
    for (i = 0u; i < 12000u; ++i) {
        slot = &slots[(next_random() >> 16) % 16u];
        size = 1u + ((next_random() >> 16) % 224u);
        operation = (unsigned)(next_random() >> 16) % 3u;
        if (!slot->ptr) {
            p = (unsigned char *)hps_pool_calloc(&pool, size, 1u);
            if (!p) continue;
            for (j = 0u; j < size; ++j) assert(p[j] == 0u);
        } else if (operation == 0u) {
            assert(hps_pool_free(&pool, slot->ptr) == HPS_OK);
            slot->ptr = NULL;
            continue;
        } else {
            p = (unsigned char *)hps_pool_realloc(&pool, slot->ptr, size);
            if (!p) { check_slots(slots, 16u); continue; }
            keep = size < slot->size ? size : slot->size;
            for (j = 0u; j < keep; ++j) assert(p[j] == slot->tag);
        }
        assert((uintptr_t)p % HPS_POOL_ALIGNMENT == 0u);
        assert(p >= raw+1 && p <= raw+sizeof(raw)-1u-size);
        slot->ptr = p;
        slot->size = size;
        slot->tag = (unsigned char)(1u + i % 251u);
        memset(p, slot->tag, size);
        check_slots(slots, 16u);
    }
    check_slots(slots, 16u);
    for (i = 0u; i < 16u; ++i) assert(hps_pool_free(&pool, slots[i].ptr) == HPS_OK);
    assert(hps_pool_malloc(&pool, 960u) != NULL);
    assert(raw[0] == 0xe9 && raw[sizeof(raw)-1u] == 0xe9);
}

int main(void)
{
    primitives();
    pool_contract();
    arena_contract();
    pool_trace();
    puts("PASS: memory primitives, pool, arena and 12000 deterministic allocation operations");
    return 0;
}
