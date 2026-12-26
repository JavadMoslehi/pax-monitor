#ifndef _WL_H__INCLUDED
#define _WL_H__INCLUDED

#include "hps/base/hps_expression.h"

#include "hps/base/hps_common.h"




int		wl_init(const char* sSIMPIN);
void	wl_cleanup(void);

int wl_connect(void);
void wl_disconnect(void);
bool wl_check(void);
bool wl_wait_ready(void);
bool wl_startup_ready(void);
void wl_pause_saved(void);
int wl_last_init_error(void);
void wl_start_saved(void);
bool wl_poll_saved(void);

/* Passive snapshot: no modem I/O from the display or transaction path. */
typedef struct {
    bool sim_initialized;
    int ppp_result;
    int signal_result;
    unsigned char signal_bars; /* 0 empty, 5 full, 0xff unavailable. */
    bool signal_valid;
    bool held;
    unsigned char sample; /* Latest HAL sample, before temporary retention. */
} wl_status_t;

void wl_get_status(wl_status_t *status);

#ifdef __cplusplus
extern "C" {
#endif

#define WL_STATUS_INIT(sim_initialized_, ppp_result_, signal_result_, signal_bars_, \
    signal_valid_, held_, sample_) \
    { (sim_initialized_), (ppp_result_), (signal_result_), (signal_bars_), (signal_valid_), \
    (held_), (sample_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
wl_status_t *wl_status_init(
    wl_status_t *self, bool sim_initialized, int ppp_result, int signal_result,
    unsigned char signal_bars, bool signal_valid, bool held, unsigned char sample);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
wl_status_t *(wl_status_default)(wl_status_t *self);
wl_status_t *(wl_status_copy)(wl_status_t *self, const wl_status_t *other);
wl_status_t *(wl_status_move)(wl_status_t *self, wl_status_t *other);
void (wl_status_clear)(wl_status_t *self);
void (wl_status_swap)(wl_status_t *a, wl_status_t *b);
bool (wl_status_is_valid)(const wl_status_t *self);
bool (wl_status_equals)(const wl_status_t *a, const wl_status_t *b);
bool (wl_status_is_default)(const wl_status_t *self);
uint8_t *(wl_status_to_string)(const wl_status_t *self, uint8_t *buffer, size_t capacity);

wl_status_t (wl_status_value)(
    bool sim_initialized_, int ppp_result_, int signal_result_, unsigned char signal_bars_,
    bool signal_valid_, bool held_, unsigned char sample_);
wl_status_t (wl_status_make)(
    bool sim_initialized_, int ppp_result_, int signal_result_, unsigned char signal_bars_,
    bool signal_valid_, bool held_, unsigned char sample_);

#if HPS_C_IS_C99
#define wl_status_make(sim_initialized_, ppp_result_, signal_result_, signal_bars_, \
    signal_valid_, held_, sample_) \
    HPS_LVALUE(wl_status_t, \
    .sim_initialized = (sim_initialized_), .ppp_result = (ppp_result_), \
    .signal_result = (signal_result_), .signal_bars = (signal_bars_), \
    .signal_valid = (signal_valid_), .held = (held_), .sample = (sample_))
#else
#define wl_status_make wl_status_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void wl_status_set_sim_initialized(wl_status_t *const self, bool value);
bool wl_status_get_sim_initialized(const wl_status_t *const self);
void wl_status_set_ppp_result(wl_status_t *const self, int value);
int wl_status_get_ppp_result(const wl_status_t *const self);
void wl_status_set_signal_result(wl_status_t *const self, int value);
int wl_status_get_signal_result(const wl_status_t *const self);
void wl_status_set_signal_bars(wl_status_t *const self, unsigned char value);
unsigned char wl_status_get_signal_bars(const wl_status_t *const self);
void wl_status_set_signal_valid(wl_status_t *const self, bool value);
bool wl_status_get_signal_valid(const wl_status_t *const self);
void wl_status_set_held(wl_status_t *const self, bool value);
bool wl_status_get_held(const wl_status_t *const self);
void wl_status_set_sample(wl_status_t *const self, unsigned char value);
unsigned char wl_status_get_sample(const wl_status_t *const self);

#ifdef __cplusplus
}
#endif

#endif
