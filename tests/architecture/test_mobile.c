#include "hal/net/hal_network_io.h"
#include <assert.h>
#include "app/terminal/terminal.h"
static unsigned char mode;
static unsigned char link = CONNECTION_TYPE_GPRS;
static unsigned int paints;
unsigned char terminal_config_get_connection_type(void) { return link; }
void screen_icon_set(unsigned char icon, unsigned char value)
{
    if (icon == SCREEN_ICON_SIGNAL) {
        mode = value;
        ++paints;
    }
}
#include "app/config/terminal_config.h"
#include "hal/net/hal_net.h"
#include "pal/net/pal_network_io.h"
#include "pal/device/pal_timer.h"
#include "hal/device/hal_timer.h"

network_settings_t g_terminal_network_settings;
bool g_sim_card;
static uint32_t now;
static int phase;
static int init_calls;
static int init_rc;
static bool ppp_pending;
static int samples;
static int checks;

uint32_t pal_timer_get_count(void) { return now; }
void timer_create_delay(unsigned short n) { now += n; }
void pal_net_cellular_power(unsigned char enabled) { (void)enabled; assert(0); }
void pal_net_cellular_logout(void) { assert(0); }
int pal_net_cellular_select(unsigned char slot)
{
    assert(slot == 0 && phase == 0);
    phase = 1;
    return 0;
}
int pal_net_cellular_init(const unsigned char *pin)
{
    assert(phase == 1 && !pin);
    ++init_calls;
    if (init_rc) {
        now += 184065u;
        phase = 0;
        return init_rc;
    }
    phase = 2;
    return 0;
}
int pal_net_cellular_login(unsigned char *apn, unsigned char *user, unsigned char *pass,
                           long auth, int timeout, int alive)
{
    assert(phase == 2 && timeout == 0 && auth == 1 && alive == 10000);
    assert(apn && user && pass);
    phase = 3;
    return -13;
}
int pal_net_cellular_check(void)
{
    assert(phase >= 3);
    ++checks;
    return ppp_pending ? 1 : 0;
}
int pal_net_set_route(int route)
{
    assert(checks && route == PAL_NET_ROUTE_CELLULAR);
    phase = 4;
    return 0;
}
int pal_net_cellular_signal(unsigned char *level)
{
    assert(phase >= 2);
    ++samples;
    if (samples == 1) { *level = 2u; return 0; }
    if (now >= 22000u) { *level = 5u; return 0; }
    if (now >= 18000u) { *level = now < 20000u ? 0u : 4u; return 0; }
    *level = 0xffu;
    return -1;
}

const hal_network_io_t hal_network_io = {
    .cellular_init = pal_net_cellular_init,
    .cellular_select = pal_net_cellular_select,
    .cellular_logout = pal_net_cellular_logout,
    .cellular_check = pal_net_cellular_check,
    .cellular_login = pal_net_cellular_login,
    .cellular_signal = pal_net_cellular_signal,
    .cellular_power = pal_net_cellular_power,
    .time_ms = pal_timer_get_count,
    .set_route = pal_net_set_route,
    .cellular_route = PAL_NET_ROUTE_CELLULAR
};

static void test_recovery(void)
{
    int i;
    wl_pause_saved();
    assert(!wl_poll_saved() && !wl_wait_ready() && !init_calls);
    g_terminal_network_settings.gprs.apn[0] = 'I';
    init_rc = -211;
    assert(!wl_startup_ready());
    assert(init_calls == 1 && wl_last_init_error() == -211);
    for (i = 0; i < 80; ++i) {
        now += 5000u;
        assert(!wl_poll_saved());
    }
    assert(init_calls == 1 && !g_sim_card && !checks);
    init_rc = 0;
    g_terminal_network_settings.gprs.apn[0] = 'M';
    assert(wl_init("") == 0 && init_calls == 2 && g_sim_card);
}

static void test_ppp_timeout(void)
{
    ppp_pending = true;
    assert(!wl_startup_ready());
    assert(g_sim_card && now >= 30000u && now <= 40000u);
    now += 60000u;
    assert(!wl_poll_saved() && init_calls == 1);
}

int main(int argc, char **argv)
{
    wl_status_t status;
    int before;
    if (argc > 1) {
        if (argv[1][0] == 's') test_recovery();
        else test_ppp_timeout();
        return 0;
    }
    assert(!terminal_poll_mobile_data(now) && phase == 1);
    assert(!terminal_poll_mobile_data(now) && phase == 2);
    assert(!terminal_poll_mobile_data(now) && phase == 3);
    now = 199u;
    assert(!terminal_poll_mobile_data(now) && checks == 0);
    now = 200u;
    assert(!terminal_poll_mobile_data(now) && checks == 1);
    assert(terminal_poll_mobile_data(now) && phase == 4);
    assert(paints == 1u && mode == 3u);
    now = 2300u;
    assert(terminal_poll_mobile_data(now));
    before = samples;
    wl_get_status(&status);
    assert(status.signal_valid && status.held && status.signal_bars == 2);
    now = 16000u;
    wl_get_status(&status);
    assert(!status.signal_valid && !status.held && status.signal_bars == 0xff);
    assert(samples == before && paints == 1u);
    assert(terminal_poll_mobile_data(now) && mode == 1u);
    now = 18000u;
    assert(terminal_poll_mobile_data(now) && mode == 1u);
    wl_get_status(&status);
    assert(status.signal_valid && status.signal_bars == 0u);
    now = 20000u;
    assert(terminal_poll_mobile_data(now) && mode == 5u);
    assert(paints == 3u);
    terminal_refresh_mobile_data_icon();
    assert(paints == 4u && mode == 5u);
    now = 22000u;
    assert(terminal_poll_mobile_data(now) && mode == 6u);
    wl_get_status(&status);
    assert(status.signal_valid && status.sample == 5u && status.signal_bars == 5u);
    link = CONNECTION_TYPE_WIFI;
    terminal_refresh_mobile_data_icon();
    assert(mode == SCREEN_ICON_DISABLE);
    return 0;
}
