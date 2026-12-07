#include "hps/base/hps_attributes.h"
#include "hps/base/hps_common.h"
#include "hps/memory/hps_memory.h"
#include "hps/geometry/coordinate.h"

struct Sample {
    unsigned short sequence;
    unsigned short length;
};

struct SampleAlignment {
    char first;
    Sample sample;
};

HPS_STATIC_ASSERT(sample_alignment_is_power_of_two,
    (offsetof(SampleAlignment, sample) & (offsetof(SampleAlignment, sample) - 1u)) == 0u);

/* Compiled as C++ and linked to objects produced by the C compiler. */
extern "C" int hps_memory_abi_test(void)
{
    unsigned char storage[192], first[4] = {3, 5, 7, 9}, copy[4];
    Sample items[2];
    hps_pool_t pool;
    hps_arena_t arena;
    hps_coordinate_t coordinate = {0u, 0u};
    hps_coordinate_set_x(&coordinate, UINT32_C(4000000000));
    hps_coordinate_set_y(&coordinate, UINT32_C(27));
    hps_coordinate_set_x(0, 1u);
    hps_coordinate_set_y(0, 1u);
    if (hps_coordinate_get_x(&coordinate) != UINT32_C(4000000000) ||
        hps_coordinate_get_y(&coordinate) != UINT32_C(27) ||
        hps_coordinate_get_x(0) != 0u || hps_coordinate_get_y(0) != 0u)
        return 10;
    if (hps_pool_init(&pool, storage, sizeof(storage)) != HPS_OK) return 1;
    unsigned char *p = static_cast<unsigned char *>(hps_pool_calloc(&pool, 4, 1));
    if (!p || p[0] != 0) return 2;
    hps_memcpy(p, first, sizeof(first));
    p = static_cast<unsigned char *>(hps_pool_realloc(&pool, p, 16));
    if (!p || hps_memcmp(p, first, sizeof(first))) return 3;
    hps_move_obj(copy, first);
    hps_zero_obj(first);
    hps_copy_obj(first, copy);
    if (hps_cmp_obj(first, copy)) return 4;
    hps_secure_zero(p, 16);
    if (hps_pool_free(&pool, p) != HPS_OK) return 5;
    p = static_cast<unsigned char *>(hps_pool_malloc(&pool, 2));
    if (!p || hps_pool_free(&pool, p) != HPS_OK) return 6;

    /* The objects already exist. The arena only reserves their storage. */
    if (hps_arena_init(&arena, items, sizeof(items)) != HPS_OK) return 7;
    Sample *s = static_cast<Sample *>(
        hps_arena_alloc(&arena, sizeof(Sample), offsetof(SampleAlignment, sample)));
    if (s != &items[0]) return 8;
    s->sequence = 29;
    s->length = 4;
    hps_arena_reset(&arena);
    return arena.used == 0 && items[0].sequence == 29 ? 0 : 9;
}
