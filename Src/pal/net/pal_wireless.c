#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"
#include <posapi.h>

#include "app/base/primitive_types.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "pal/sdk/UI.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
#include "pal/monitor/pal_timer.h"
//#include <posapi.h>
#include "pal/sdk/ssl.h"
#include "pal/sdk/net.h"
#include "app/ui/utility.h"

int g_network_socket = -1;

/* SDK calls are synchronous; never sample signal from the TCP exchange path. */
enum mobile_phase {
    MOBILE_OFF, MOBILE_CHECK, MOBILE_LOGOUT, MOBILE_SELECT,
    MOBILE_INIT, MOBILE_LOGIN, MOBILE_WAIT, MOBILE_ROUTE, MOBILE_READY,
    MOBILE_BACKOFF, MOBILE_MANUAL_RETRY, MOBILE_LOGOUT_WAIT
};
#define MOBILE_PPP_POLL_MS       200u
#define MOBILE_STATUS_POLL_MS   2000u
#define MOBILE_SIGNAL_MAX_AGE_MS 15000u
#define MOBILE_LOGIN_WAIT_MS    30000u
#define MOBILE_LOGOUT_WAIT_MS   10000u
#define MOBILE_RETRY_MS          5000u
#define MOBILE_SETUP_WAIT_MS    40000u
/* Monitor 20.5: non-Q26Elite PPP keepalive interval in seconds. */
#define MOBILE_PPP_ALIVE_SECONDS 10000

static enum mobile_phase mobile_state;
static int mobile_init_error;
static uint32_t mobile_since;
static uint32_t mobile_last_poll;
static uint32_t mobile_signal_at;
static uint32_t mobile_signal_poll_at;
static unsigned char mobile_slot;
static char mobile_apn[sizeof(g_terminal_network_settings.gprs.apn)];
static bool mobile_profile_known;
static bool mobile_force_pending;
static bool mobile_initialized;
static bool mobile_signal_valid;
static bool mobile_signal_polled;
static bool mobile_power_cycled;
static int mobile_ppp_result = -1;
static int mobile_signal_result = -1;
static bool mobile_signal_held;
static unsigned char mobile_signal_sample = 0xffu;
static unsigned char mobile_signal_raw = 0xffu;
static unsigned int mobile_login_failures;

int wl_last_init_error(void)
{
    return mobile_init_error;
}

static unsigned char mobile_selected_slot(void)
{
    return g_terminal_network_settings.simcard_status == 1u ? 1u : 0u;
}

static bool mobile_profile_matches(void)
{
    return mobile_profile_known && mobile_slot == mobile_selected_slot() &&
        hps_cstr_compare(mobile_apn, g_terminal_network_settings.gprs.apn) == 0;
}

static void mobile_clear_signal(void)
{
    mobile_signal_sample = 0xffu;
    mobile_signal_held = false;
    mobile_signal_valid = false;
    mobile_signal_polled = false;
    mobile_signal_result = -1;
    mobile_signal_raw = 0xffu;
}

static void mobile_power_cycle(void)
{
    LOG_WARN(LOG_MOD_NET, "Cellular: power cycling modem");
    WlSwitchPower(0);
    timer_create_delay(1000);
    WlSwitchPower(1);
    timer_create_delay(2000);
}

static unsigned char mobile_sample_signal(void)
{
    unsigned char raw = 0xffu;
    mobile_signal_result = pal_net_cellular_signal(&raw);
    mobile_signal_sample = raw;
    mobile_signal_poll_at = pal_timer_get_count();
    mobile_signal_polled = true;
    /* During PPP the SDK returns cached samples. Bridge a short gap only. */
    mobile_signal_held = mobile_signal_valid && mobile_signal_raw < 5u &&
        (mobile_signal_result != 0 || raw >= 5u) &&
        (uint32_t)(mobile_signal_poll_at - mobile_signal_at) < MOBILE_SIGNAL_MAX_AGE_MS;
    if (mobile_signal_held) return raw;
    if (mobile_signal_result != 0 || raw >= 5u) mobile_signal_valid = false;
    if (mobile_signal_result == 0 && raw < 5u) {
        mobile_signal_raw = raw;
        mobile_signal_at = mobile_signal_poll_at;
        mobile_signal_valid = true;
    }
    return raw;
}

void wl_get_status(wl_status_t* status)
{
    if (!status) return;
    status->sim_initialized = g_sim_card;
    status->ppp_result = mobile_ppp_result;
    status->signal_result = mobile_signal_result;
    status->signal_valid = mobile_signal_valid &&
        (uint32_t)(pal_timer_get_count() - mobile_signal_at) < MOBILE_SIGNAL_MAX_AGE_MS;
    status->sample = mobile_signal_sample;
    status->held = mobile_signal_held && status->signal_valid;
    status->signal_raw = status->signal_valid ? mobile_signal_raw : 0xffu;
}

static int mobile_check_ppp(void)
{
    mobile_ppp_result = WlPppCheck();
    mobile_last_poll = pal_timer_get_count();
    return mobile_ppp_result;
}

static void mobile_begin(bool force)
{
    const bool changed = mobile_profile_known && !mobile_profile_matches();
    const bool same_slot = mobile_profile_known && mobile_slot == mobile_selected_slot();
    if (force || changed || mobile_force_pending || !mobile_profile_known) {
        if (!same_slot) {
            mobile_initialized = false;
            g_sim_card = false;
            mobile_power_cycled = false;
        }
        mobile_clear_signal();
        mobile_login_failures = 0u;
    }
    mobile_init_error = 0;
    mobile_slot = mobile_selected_slot();
    hps_cstr_copy(mobile_apn, sizeof(mobile_apn), g_terminal_network_settings.gprs.apn);
    mobile_profile_known = true;
    mobile_force_pending = force || changed || mobile_force_pending;

    /* Never call WlPppCheck before WlInit on a cold modem; go straight to WlSelSim -> WlInit. */
    if (!mobile_initialized) {
        mobile_state = MOBILE_SELECT;
    }
    else {
        mobile_state = mobile_force_pending ? MOBILE_LOGOUT : MOBILE_CHECK;
    }
    mobile_ppp_result = -1;
    LOG_INFO(LOG_MOD_NET, "Cellular start slot=%u reconfigure=%d init=%d",
        (unsigned int)mobile_slot + 1u, (int)mobile_force_pending, (int)mobile_initialized);
}

void wl_start_saved(void)
{
    if (mobile_state == MOBILE_OFF || !mobile_profile_matches()) mobile_begin(false);
}

static void mobile_step(const char* pin)
{
    const uint32_t now = pal_timer_get_count();
    int rc = 0;
    int phase = (int)mobile_state;
    if (mobile_state == MOBILE_BACKOFF) {
        if ((uint32_t)(now - mobile_since) >= MOBILE_RETRY_MS) mobile_begin(false);
        return;
    }
    if (mobile_state == MOBILE_OFF || mobile_state == MOBILE_READY || mobile_state == MOBILE_MANUAL_RETRY) return;
    if ((mobile_state == MOBILE_WAIT || mobile_state == MOBILE_LOGOUT_WAIT) &&
        (uint32_t)(now - mobile_last_poll) < MOBILE_PPP_POLL_MS) return;
    switch (mobile_state) {
    case MOBILE_CHECK:
        LOG_INFO(LOG_MOD_NET, "Cellular: WlPppCheck");
        rc = mobile_check_ppp();
        if (rc == 0) { g_sim_card = true; mobile_state = MOBILE_ROUTE; }
        else if (rc == 1) { mobile_since = now; mobile_state = MOBILE_WAIT; }
        else if (rc == 2) { mobile_since = now; mobile_state = MOBILE_LOGOUT_WAIT; }
        else mobile_state = mobile_initialized ? MOBILE_LOGIN : MOBILE_SELECT;
        break;
    case MOBILE_LOGOUT:
        LOG_INFO(LOG_MOD_NET, "Cellular: resetting data session");
        rc = mobile_check_ppp();
        if (rc == 0 || rc == 1) WlPppLogout();
        if (rc == 0 || rc == 1 || rc == 2) {
            mobile_since = pal_timer_get_count();
            mobile_last_poll = mobile_since;
            mobile_state = MOBILE_LOGOUT_WAIT;
        }
        else {
            mobile_state = mobile_initialized ? MOBILE_LOGIN : MOBILE_SELECT;
            if (mobile_initialized) mobile_force_pending = false;
        }
        break;
    case MOBILE_LOGOUT_WAIT:
        rc = mobile_check_ppp();
        if (rc == 0 || rc == 1 || rc == 2) {
            if ((uint32_t)(now - mobile_since) < MOBILE_LOGOUT_WAIT_MS) return;
            mobile_state = MOBILE_BACKOFF;
        }
        else {
            mobile_state = mobile_initialized ? MOBILE_LOGIN : MOBILE_SELECT;
            if (mobile_initialized) mobile_force_pending = false;
        }
        break;
    case MOBILE_SELECT:
        LOG_INFO(LOG_MOD_NET, "Cellular: WlSelSim slot=%u", (unsigned int)mobile_slot + 1u);
        rc = WlSelSim(mobile_slot);
        /* Preserve slot-1 fallback for single-slot Monitor devices. */
        mobile_state = (rc == 0 || mobile_slot == 0u) ? MOBILE_INIT : MOBILE_BACKOFF;
        break;
    case MOBILE_INIT: {
        const unsigned char* effective_pin = (pin && pin[0] != '\0') ? (const unsigned char*)pin : NULL;
        LOG_INFO(LOG_MOD_NET, "Cellular: WlInit");
        rc = WlInit(effective_pin);
        g_sim_card = (rc == 0 || rc == -212);
        mobile_initialized = g_sim_card;
        if (!g_sim_card) {
            mobile_init_error = rc;
            if (rc == -211 && !mobile_power_cycled) {
                mobile_power_cycled = true;
                mobile_power_cycle();
                mobile_state = MOBILE_SELECT;
                LOG_WARN(LOG_MOD_NET, "WlInit rc=-211, retrying once after modem power cycle");
            }
            else if (rc == -211 || rc == -209 ||
                (uint32_t)(pal_timer_get_count() - now) >= MOBILE_SETUP_WAIT_MS) {
                mobile_state = MOBILE_MANUAL_RETRY;
                LOG_WARN(LOG_MOD_NET, "WlInit failed rc=%d (no SIM or no network reg), pausing auto-retry", rc);
            }
            else {
                mobile_state = MOBILE_BACKOFF;
                LOG_WARN(LOG_MOD_NET, "WlInit failed rc=%d, will retry after backoff", rc);
            }
        }
        else {
            mobile_init_error = 0;
            mobile_power_cycled = false;
            mobile_force_pending = false;
            (void)mobile_sample_signal();
            mobile_state = MOBILE_LOGIN;
        }
        break;
    }
    case MOBILE_LOGIN: {
        static unsigned char empty_cred[] = "";
        /* Guide 20.4: query the modem directly before PPP starts. */
        mobile_clear_signal();
        (void)mobile_sample_signal();
        LOG_INFO(LOG_MOD_GPRS, "Signal before PPP: rc=%d raw=%u apn='%s'",
            mobile_signal_result, (unsigned int)mobile_signal_sample, mobile_apn);
        LOG_INFO(LOG_MOD_NET, "Cellular: WlPppLogin timeout_ms=0 alive_s=%d",
            MOBILE_PPP_ALIVE_SECONDS);
        /* PAX Guide 20.5: timeout zero starts PPP; -13 is an accepted
         * asynchronous start, not a failed login. Keep existing PAP policy. */
        rc = WlPppLogin((unsigned char*)mobile_apn, empty_cred, empty_cred, 0x01, 0, MOBILE_PPP_ALIVE_SECONDS);
        mobile_ppp_result = rc;
        mobile_since = pal_timer_get_count();
        mobile_last_poll = mobile_since;
        mobile_state = (rc == 0 || rc == -13 || rc == 1) ? MOBILE_WAIT : MOBILE_BACKOFF;
        break;
    }
    case MOBILE_WAIT:
        rc = mobile_check_ppp();
        if (rc == 1 && (uint32_t)(now - mobile_since) < MOBILE_LOGIN_WAIT_MS) return;
        mobile_state = rc == 0 ? MOBILE_ROUTE : MOBILE_BACKOFF;
        break;
    case MOBILE_ROUTE:
        LOG_INFO(LOG_MOD_NET, "Cellular: selecting route");
        rc = RouteSetDefault(PAL_NET_ROUTE_CELLULAR);
        mobile_state = rc == 0 ? MOBILE_READY : MOBILE_BACKOFF;
        if (rc == 0) {
            g_sim_card = true;
            mobile_initialized = true;
            mobile_login_failures = 0u;
        }
        break;
    default: return;
    }
    LOG_INFO(LOG_MOD_NET, "Cellular phase=%d rc=%d elapsed_ms=%lu next=%d", phase, rc,
        (unsigned long)(uint32_t)(pal_timer_get_count() - now), (int)mobile_state);
    if (mobile_state == MOBILE_BACKOFF) {
        mobile_since = pal_timer_get_count();
        if (phase == MOBILE_LOGIN || phase == MOBILE_WAIT) {
            if (++mobile_login_failures >= 2u) {
                LOG_WARN(LOG_MOD_NET, "Repeated PPP failure; keeping modem initialized");
                mobile_login_failures = 0u;
            }
        }
        LOG_WARN(LOG_MOD_NET, "Cellular unavailable rc=%d retry_s=%u", rc, (unsigned int)(MOBILE_RETRY_MS / 1000u));
    }
}

bool wl_poll_saved(void)
{
    uint32_t now;
    if (mobile_state == MOBILE_OFF || !mobile_profile_matches()) mobile_begin(false);
    now = pal_timer_get_count();
    if (mobile_state == MOBILE_READY &&
        (uint32_t)(now - mobile_last_poll) >= MOBILE_STATUS_POLL_MS) {
        const int rc = mobile_check_ppp();
        if (rc != 0) {
            mobile_begin(false);
            mobile_ppp_result = rc;
        }
    }
    mobile_step("");
    now = pal_timer_get_count();
    if (mobile_initialized &&
        (mobile_state == MOBILE_READY || mobile_state == MOBILE_BACKOFF) &&
        (!mobile_signal_polled || (uint32_t)(now - mobile_signal_poll_at) >= MOBILE_STATUS_POLL_MS)) {
        mobile_sample_signal();
    }
    return mobile_state == MOBILE_READY;
}

int wl_init(const char* sim_pin)
{
    const uint32_t start = pal_timer_get_count();
    if (mobile_state == MOBILE_READY && mobile_profile_matches() && wl_check()) return 0;
    if (mobile_state == MOBILE_OFF || mobile_state == MOBILE_MANUAL_RETRY ||
        !mobile_profile_matches()) {
        mobile_power_cycled = false;
        mobile_begin(true);
    }
    else if (mobile_state == MOBILE_BACKOFF) {
        mobile_begin(false);
    }
    do {
        mobile_step(sim_pin);
        if (mobile_state == MOBILE_READY) {
            (void)mobile_sample_signal();
            return 0;
        }
        if (mobile_state == MOBILE_MANUAL_RETRY) return mobile_init_error;
        if (mobile_state == MOBILE_BACKOFF) return -1;
        timer_create_delay(50);
    } while ((uint32_t)(pal_timer_get_count() - start) < MOBILE_SETUP_WAIT_MS);
    /* A UI timeout is not proof of a SIM error. Let an in-flight PPP finish. */
    return -13;
}

bool wl_check(void)
{
    int rc;
    if (!mobile_profile_matches()) return false;
    /* A login can complete while the UI is outside the idle loop. */
    if (mobile_state == MOBILE_WAIT || mobile_state == MOBILE_ROUTE) {
        rc = mobile_check_ppp();
        if (rc != 0) return false;
        mobile_state = MOBILE_ROUTE;
        mobile_step("");
        return mobile_state == MOBILE_READY;
    }
    if (mobile_state != MOBILE_READY) return false;
    if (mobile_ppp_result == 0 &&
        (uint32_t)(pal_timer_get_count() - mobile_last_poll) < MOBILE_STATUS_POLL_MS) {
        rc = 0;
    }
    else {
        rc = mobile_check_ppp();
    }
    if (rc != 0) {
        LOG_WARN(LOG_MOD_NET, "Cellular link not ready: ppp=%d", rc);
        mobile_begin(false);
        mobile_ppp_result = rc;
        return false;
    }
    if (RouteGetDefault() != PAL_NET_ROUTE_CELLULAR) {
        const int route_rc = RouteSetDefault(PAL_NET_ROUTE_CELLULAR);
        if (route_rc != 0) {
            LOG_WARN(LOG_MOD_NET, "Cellular route selection failed: sdk_rc=%d", route_rc);
            mobile_state = MOBILE_ROUTE;
            return false;
        }
    }
    return true;
}

/* Bounded readiness barrier for startup and GPRS preconnect. Unlike the
 * legacy infinite wait, an absent SIM or failed login cannot trap the UI. */
bool wl_wait_ready(void)
{
    const uint32_t started = pal_timer_get_count();
    if (wl_check()) return true;
    do {
        if (wl_poll_saved()) return true;
        if (mobile_state == MOBILE_MANUAL_RETRY || mobile_state == MOBILE_BACKOFF)
            return false;
        timer_create_delay(50);
    } while ((uint32_t)(pal_timer_get_count() - started) < MOBILE_SETUP_WAIT_MS);
    LOG_WARN(LOG_MOD_NET, "Cellular readiness wait expired; leaving pending PPP intact");
    return false;
}

void wl_disconnect(void) {


    if (terminal_config_get_ssl_status()) {
        //set timeout for ssl connect speed
        if (m_force_disconnect) {
            ssl_disconnect();
            m_force_disconnect = false;
        }
        else {
            if (timer_is_timed_out(&g_ssl_disconnect_timer)) {
                ssl_disconnect();
                timer_start(&g_ssl_disconnect_timer);
            }
        }

    }
    else if (g_network_socket >= 0) {
        NetCloseSocket(g_network_socket);
        g_network_socket = -1;
    }
}

int wl_connect(void) {
    int gif_no;
    const char* error_message = TR("اتصال به سرور برقرار نشد", "Could not connect to server");

    /* Fast path: reuse TCP socket already opened during GPRS preconnect. */
    if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS &&
        !terminal_config_get_ssl_status() &&
        !g_connect_to_management &&
        g_network_socket >= 0) {
        if (wl_check()) {
            LOG_INFO(LOG_MOD_GPRS, "Cellular TCP fast-path: reusing socket=%d", g_network_socket);
            return 0;
        }
        wl_disconnect();
    }

    gif_no = show_message_box(TR("اتصال به سرور", "Connecting to server"), TR("لطفا صبر کنید", "Please wait"), MB_WAITING, BOTTOM, NULL);

    wl_disconnect();

    switch (terminal_config_get_connection_type()) {
    case CONNECTION_TYPE_WIFI: {
        hps_cstr_define(wifi_ip, 19);
        hps_cstr_define(wifi_mask, 19);
        hps_cstr_define(wifi_gateway, 19);
        hps_cstr_define(wifi_dns, 19);
        int r_route = RouteSetDefault(PAL_NET_ROUTE_WIFI);
        int r_dev = NetDevGet(PAL_NET_ROUTE_WIFI, wifi_ip, wifi_mask, wifi_gateway, wifi_dns);
        if ((r_dev != 0 || wifi_ip[0] == '\0' || hps_cstr_compare(wifi_ip, "0.0.0.0") == 0) &&
            g_terminal_network_settings.wifi.dhcp_flag == DHCP_IP) {
            int t = 0;
            DhcpStart();
            while (t++ < 20) {
                timer_create_delay(150);
                hps_zero_obj(wifi_ip);
                r_dev = NetDevGet(PAL_NET_ROUTE_WIFI, wifi_ip, wifi_mask, wifi_gateway, wifi_dns);
                if (r_dev == 0 && wifi_ip[0] != '\0' && hps_cstr_compare(wifi_ip, "0.0.0.0") != 0) {
                    break;
                }
            }
        }
        if (r_dev != 0 || wifi_ip[0] == '\0' || hps_cstr_compare(wifi_ip, "0.0.0.0") == 0) {
            LOG_ERR(LOG_MOD_WIFI, "Wi-Fi transport unavailable: no IPv4 address; route_rc=%d interface_rc=%d", r_route, r_dev);
            error_message = TR("وای فای آدرس آی پی ندارد", "Wi-Fi has no IP address");
            goto error;
        }
        if (r_route != 0) {
            LOG_WARN(LOG_MOD_WIFI, "Wi-Fi default route setup returned sdk_rc=%d", r_route);
        }
        break;
    }
    case CONNECTION_TYPE_GPRS: {
        wl_status_t status;
        if (!wl_check() && !wl_wait_ready()) {
            error_message = TR("اتصال داده سیم کارت برقرار نیست", "Mobile data is not connected");
            goto error;
        }
        if (RouteGetDefault() != PAL_NET_ROUTE_CELLULAR &&
            RouteSetDefault(PAL_NET_ROUTE_CELLULAR) != 0) {
            error_message = TR("مسیر ارتباط سیم کارت برقرار نیست", "Mobile route unavailable");
            goto error;
        }
        wl_get_status(&status);
        LOG_INFO(LOG_MOD_GPRS, "Cellular TCP/SSL link: ppp=%d signal_rc=%d signal=%u valid=%d route=%d",
            status.ppp_result, status.signal_result, (unsigned int)status.signal_raw,
            (int)status.signal_valid, RouteGetDefault());
        break;
    }
    }
    //==================================================================================================
    {
        const char* dst_ip = g_terminal_network_settings.gprs.host_ip;
        unsigned short dst_port = g_terminal_network_settings.gprs.host_port;
        if (g_connect_to_management) {
            terminal_get_management_endpoint(terminal_config_get_connection_type(), &dst_ip, &dst_port);
        }
        net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
        if (net_connect_endpoint(dst_ip, dst_port, proto, false, false) != 0) {
            goto error;
        }
    }
    display_gif_stop(gif_no);
    return 0;

error:
    display_gif_stop(gif_no);
    if (!g_connect_to_management) {
        show_message_box(error_message, NULL, MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
    }
    return -1;
}

void wl_cleanup(void) {
    mobile_state = MOBILE_OFF;
    mobile_initialized = false;
    mobile_power_cycled = false;
    mobile_force_pending = true;
    mobile_ppp_result = -1;
    mobile_clear_signal();
    g_sim_card = false;
    wl_disconnect();
    WlPppLogout();
}
