#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "hps/sync/hps_sync.h"
#include "hps/time/hps_monotonic.h"
#include "hps/time/hps_timeout.h"
#include "hps/time/hps_timer.h"
#include "hps/cache/cache.h"
#include "hps/memory/hps_mempool.h"

#if defined(_WIN32)
#  include "pal/win32/pal_win32_sync.h"
#else
#  include "pal/posix/pal_posix_sync.h"
#  include <pthread.h>
#endif

typedef struct {
    uint64_t   now;
    hps_status next_err;
} fake_clock_t;

static hps_status fake_clock_now(void *ctx, uint64_t *out_ms) {
    fake_clock_t *fc = (fake_clock_t *)ctx;
    if (fc->next_err != HPS_OK) {
        return fc->next_err;
    }
    *out_ms = fc->now;
    return HPS_OK;
}
static const hps_monotonic_ops_t s_fake_clock_ops = { fake_clock_now };

typedef struct {
    hps_status lock_rc;
    hps_status unlock_rc;
} fault_lock_ctx_t;

static hps_status fault_lock_fn(void *ctx)   { return ((fault_lock_ctx_t *)ctx)->lock_rc; }
static hps_status fault_unlock_fn(void *ctx) { return ((fault_lock_ctx_t *)ctx)->unlock_rc; }
static const hps_lock_ops_t s_fault_lock_ops = { fault_lock_fn, NULL, fault_unlock_fn };

static void test_lock_and_quarantine(void) {
    hps_lock_t bad_lock;
    hps_lock_t fl;
    fault_lock_ctx_t fl_ctx = { HPS_OK, HPS_OK };
    fake_clock_t fc = { 1000u, HPS_OK };
    hps_monotonic_t clk;
    hps_timer_t t;
    hps_timer_snapshot_t snap;

    memset(&bad_lock, 0, sizeof(bad_lock));
    assert(hps_lock_validate(&bad_lock) == HPS_ERR_INVALID_STATE);
    assert(hps_lock_acquire(&bad_lock) == HPS_ERR_INVALID_STATE);
    assert(hps_lock_release(&bad_lock) == HPS_ERR_INVALID_STATE);

    assert(hps_monotonic_init(&clk, &s_fake_clock_ops, &fc) == HPS_OK);
    assert(hps_lock_init(&fl, &s_fault_lock_ops, &fl_ctx) == HPS_OK);
    assert(hps_timer_init(&t, clk, fl) == HPS_OK);

    fl_ctx.lock_rc = HPS_ERR_BUSY;
    assert(hps_timer_start(&t, 500u) == HPS_ERR_BUSY);
    fl_ctx.lock_rc = HPS_OK;
    assert(hps_timer_snapshot(&t, &snap) == HPS_OK);
    assert(snap.state == HPS_TIMER_IDLE);

    fl_ctx.unlock_rc = HPS_ERR_CORRUPT_STATE;
    assert(hps_timer_start(&t, 500u) == HPS_ERR_CORRUPT_STATE);
    fl_ctx.unlock_rc = HPS_OK;
    assert(hps_timer_snapshot(&t, &snap) == HPS_ERR_FAULTED);
    assert(hps_timer_reset(&t) == HPS_ERR_FAULTED);
}

static void test_timer_state_machine_and_timeout(void) {
    fake_clock_t fc = { 100u, HPS_OK };
    hps_monotonic_t clk;
    hps_timer_t t;
    hps_timer_snapshot_t snap;
    hps_timeout_t to;
    uint64_t rem = 0u;
    bool exp = false;

    assert(hps_monotonic_init(&clk, &s_fake_clock_ops, &fc) == HPS_OK);
    assert(hps_timer_init(&t, clk, hps_lock_single_owner()) == HPS_OK);

    assert(hps_timer_snapshot(&t, &snap) == HPS_OK);
    assert(snap.state == HPS_TIMER_IDLE && !snap.expired);

    assert(hps_timer_start(&t, 1000u) == HPS_OK);
    fc.now = 350u;
    assert(hps_timer_snapshot(&t, &snap) == HPS_OK);
    assert(snap.state == HPS_TIMER_RUNNING && snap.elapsed_ms == 250u && snap.remaining_ms == 750u && !snap.expired);

    assert(hps_timer_pause(&t) == HPS_OK);
    fc.now = 9999u;
    assert(hps_timer_snapshot(&t, &snap) == HPS_OK);
    assert(snap.state == HPS_TIMER_PAUSED && snap.elapsed_ms == 250u && snap.remaining_ms == 750u && !snap.expired);

    assert(hps_timer_resume(&t) == HPS_OK);
    fc.now = 10749u;
    assert(hps_timer_snapshot(&t, &snap) == HPS_OK);
    assert(snap.state == HPS_TIMER_RUNNING && snap.elapsed_ms == 1000u && snap.remaining_ms == 0u && snap.expired);

    fc.now = 100u;
    assert(hps_timer_snapshot(&t, &snap) == HPS_ERR_CORRUPT_STATE);

    fc.now = 10800u;
    assert(hps_timer_stop(&t) == HPS_OK);
    assert(hps_timer_snapshot(&t, &snap) == HPS_OK);
    assert(snap.state == HPS_TIMER_STOPPED && snap.expired);
    assert(hps_timer_reset(&t) == HPS_OK);
    assert(hps_timer_snapshot(&t, &snap) == HPS_OK);
    assert(snap.state == HPS_TIMER_IDLE && snap.duration_ms == 1000u && snap.elapsed_ms == 0u && !snap.expired);

    assert(hps_timer_start(&t, 0u) == HPS_OK);
    assert(hps_timer_snapshot(&t, &snap) == HPS_OK);
    assert(snap.expired && snap.remaining_ms == 0u);

    to = hps_timeout_start_at(5000u, 200u);
    assert(hps_timeout_remaining_at(to, 4999u, &rem) == HPS_ERR_CORRUPT_STATE);
    assert(hps_timeout_remaining_at(to, 5050u, &rem) == HPS_OK && rem == 150u);
    assert(hps_timeout_expired_at(to, 5200u, &exp) == HPS_OK && exp == true);
}

#if !defined(_WIN32)
typedef struct {
    hps_lock_t lock;
    uint64_t   ticks;
} mt_clock_t;

static hps_status mt_clock_now(void *ctx, uint64_t *out_ms) {
    mt_clock_t *c = (mt_clock_t *)ctx;
    hps_status st = hps_lock_acquire(&c->lock);
    if (st != HPS_OK) return st;
    c->ticks += 1u;
    *out_ms = c->ticks;
    return hps_lock_release(&c->lock);
}
static const hps_monotonic_ops_t s_mt_clock_ops = { mt_clock_now };

typedef struct {
    int          id;
    hps_timer_t *timer;
    hps_cache_t *cache;
} worker_arg_t;

static void *posix_worker(void *arg) {
    worker_arg_t *w = (worker_arg_t *)arg;
    char key[16];
    char val[32];
    char out[32];
    size_t out_len = 0u;
    hps_timer_snapshot_t snap;
    int i;

    for (i = 0; i < 25000; ++i) {
        if ((i & 3) == 0) {
            assert(hps_timer_start(w->timer, 100000u) == HPS_OK);
        } else {
            assert(hps_timer_snapshot(w->timer, &snap) == HPS_OK);
            assert(snap.elapsed_ms + snap.remaining_ms == snap.duration_ms);
        }
        sprintf(key, "k%d_%d", w->id, i & 15);
        sprintf(val, "v%d_%d", w->id, i);
        assert(hps_cache_put(w->cache, key, strlen(key), val, strlen(val)) == HPS_CACHE_OK);
        assert(hps_cache_get_copy(w->cache, key, strlen(key), out, sizeof(out), &out_len) == HPS_CACHE_OK);
    }
    return NULL;
}

static void test_multithreaded_stress(void) {
    pthread_mutex_t clk_mtx, tmr_mtx, cache_mtx;
    hps_lock_t clk_lock, tmr_lock, cache_lock;
    mt_clock_t mt_clk;
    hps_monotonic_t clk_view;
    hps_timer_t timer;
    hps_cache_t *cache;
    pthread_t th[4];
    worker_arg_t args[4];
    int i;

    assert(pthread_mutex_init(&clk_mtx, NULL) == 0);
    assert(pthread_mutex_init(&tmr_mtx, NULL) == 0);
    assert(pthread_mutex_init(&cache_mtx, NULL) == 0);

    assert(pal_posix_lock_bind(&clk_lock, &clk_mtx) == HPS_OK);
    assert(pal_posix_lock_bind(&tmr_lock, &tmr_mtx) == HPS_OK);
    assert(pal_posix_lock_bind(&cache_lock, &cache_mtx) == HPS_OK);

    mt_clk.lock  = clk_lock;
    mt_clk.ticks = 1u;
    assert(hps_monotonic_init(&clk_view, &s_mt_clock_ops, &mt_clk) == HPS_OK);
    assert(hps_timer_init(&timer, clk_view, tmr_lock) == HPS_OK);
    assert(hps_timer_start(&timer, 100000u) == HPS_OK);

    cache = hps_cache_create_with_capacity(64, cache_lock);
    assert(cache != NULL);

    for (i = 0; i < 4; ++i) {
        args[i].id    = i;
        args[i].timer = &timer;
        args[i].cache = cache;
        assert(pthread_create(&th[i], NULL, posix_worker, &args[i]) == 0);
    }
    for (i = 0; i < 4; ++i) {
        assert(pthread_join(th[i], NULL) == 0);
    }

    hps_cache_destroy(cache);
    pthread_mutex_destroy(&cache_mtx);
    pthread_mutex_destroy(&tmr_mtx);
    pthread_mutex_destroy(&clk_mtx);
}
#endif


HPS_BUFFER_POOL_DEFINE(test_small_pool, 32u, 4u)
HPS_BUFFER_POOL_DEFINE(test_large_pool, 128u, 2u)

static void test_mempool_allocator_interface(void) {
    hps_slab_pool_t slab;
    hps_mempool *classes[2];
    hps_allocator_t alloc;
    char *p1;
    char *p2;
    hps_mempool_stats st;
    hps_mempool oversized;
    unsigned short indices[2];
    unsigned char storage[2], in_use[2];

    assert(hps_mempool_init_with_lock(&oversized, storage, indices, in_use,
        (size_t)-1, 2u, hps_lock_single_owner()) == HPS_ERR_OVERFLOW);
    assert(test_small_pool_init(hps_lock_single_owner()) == HPS_OK);
    assert(test_large_pool_init(hps_lock_single_owner()) == HPS_OK);

    p1 = (char *)test_small_pool_calloc(1u, 16u);
    assert(p1 != NULL && p1[0] == 0 && p1[15] == 0);
    memcpy(p1, "hps-pool", 9u);
    assert(test_small_pool_realloc(p1, 24u) == p1);
    assert(test_small_pool_realloc(p1, 64u) == NULL);
    assert(strcmp(p1, "hps-pool") == 0);
    assert(test_small_pool_free_ptr(p1) == HPS_OK);
    assert(test_small_pool_free_ptr(p1) == HPS_ERR_CORRUPT_STATE);
    assert(test_small_pool_realloc(p1, 8u) == NULL);

    st = test_small_pool_stats();
    assert(st.used == 0u && st.peak_used == 1u && st.free_count == 4u);

    classes[0] = test_large_pool_raw();
    classes[1] = test_small_pool_raw();
    assert(hps_slab_pool_init(&slab, classes, 2u) == HPS_OK);
    alloc = hps_slab_pool_allocator_view(&slab);
    assert(hps_allocator_validate(&alloc) == HPS_OK);

    p1 = (char *)hps_allocator_malloc(&alloc, 16u);
    assert(p1 != NULL && test_small_pool_owns(p1));
    memcpy(p1, "grow-me", 8u);

    p2 = (char *)hps_allocator_realloc(&alloc, p1, 64u);
    assert(p2 != NULL && test_large_pool_owns(p2) && !test_small_pool_owns(p2));
    assert(strcmp(p2, "grow-me") == 0);

    assert(hps_allocator_realloc(&alloc, p1, 12u) == NULL);
    hps_allocator_free(&alloc, p2);
    assert(test_small_pool_stats().used == 0u);
    assert(test_large_pool_stats().used == 0u);
}

int main(void) {
    test_mempool_allocator_interface();
    test_lock_and_quarantine();
    test_timer_state_machine_and_timeout();
#if !defined(_WIN32)
    test_multithreaded_stress();
#endif
    printf("PASS: lock, quarantine, state machine, timeout, 4x25000 MT timer/cache stress\n");
    return 0;
}
