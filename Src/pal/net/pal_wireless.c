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

/* One modem operation per idle tick. SDK calls themselves are synchronous. */
enum mobile_phase { MOBILE_OFF, MOBILE_CHECK, MOBILE_LOGOUT, MOBILE_SELECT,
    MOBILE_INIT, MOBILE_LOGIN, MOBILE_WAIT, MOBILE_ROUTE, MOBILE_READY, MOBILE_BACKOFF, MOBILE_MANUAL_RETRY };
static enum mobile_phase mobile_state;
static int mobile_init_error;

int wl_last_init_error(void)
{
    return mobile_init_error;
}

static uint32_t mobile_since;
static uint32_t mobile_last_poll;
static unsigned char mobile_slot;

static void mobile_begin(bool force)
{
    mobile_init_error = 0;
    mobile_slot = g_terminal_network_settings.simcard_status == 1u ? 1u : 0u;
    mobile_state = force ? MOBILE_LOGOUT : MOBILE_CHECK;
    g_sim_card = false;
    LOG_INFO(LOG_MOD_NET, "Cellular start slot=%u reconfigure=%d",
             (unsigned int)mobile_slot + 1u, (int)force);
}

void wl_start_saved(void)
{
    mobile_begin(false);
}

static void mobile_step(const char *pin)
{
    const uint32_t now = pal_timer_get_count();
    int rc = 0;
    int phase = (int)mobile_state;
    if (mobile_state == MOBILE_BACKOFF) {
        if ((uint32_t)(now - mobile_since) >= 30000u) mobile_begin(false);
        return;
    }
    if (mobile_state == MOBILE_OFF || mobile_state == MOBILE_READY || mobile_state == MOBILE_MANUAL_RETRY) return;
    if (mobile_state == MOBILE_WAIT && (uint32_t)(now - mobile_last_poll) < 200u) return;
    switch (mobile_state) {
    case MOBILE_CHECK:
        LOG_INFO(LOG_MOD_NET, "Cellular: WlPppCheck");
        rc = WlPppCheck();
        if (rc == 0) { g_sim_card = true; mobile_state = MOBILE_ROUTE; }
        else if (rc == 1) { mobile_since = now; mobile_last_poll = now; mobile_state = MOBILE_WAIT; }
        else mobile_state = MOBILE_SELECT;
        break;
    case MOBILE_LOGOUT:
        LOG_INFO(LOG_MOD_NET, "Cellular: resetting data session");
        rc = WlPppCheck();
        if (rc == 0 || rc == 1) WlPppLogout();
        mobile_state = MOBILE_SELECT;
        break;
    case MOBILE_SELECT:
        LOG_INFO(LOG_MOD_NET, "Cellular: WlSelSim");
        rc = WlSelSim(mobile_slot);
        mobile_state = (rc == 0 || mobile_slot == 0u) ? MOBILE_INIT : MOBILE_BACKOFF;
        break;
    case MOBILE_INIT:
        LOG_INFO(LOG_MOD_NET, "Cellular: WlInit");
        rc = WlInit((const unsigned char *)pin);
        g_sim_card = (rc == 0 || rc == -212);
        if (!g_sim_card && (rc == -211 || rc == -209 ||
            (uint32_t)(pal_timer_get_count() - now) >= 16000u)) {
            mobile_init_error = rc;
            mobile_state = MOBILE_MANUAL_RETRY;
            LOG_WARN(LOG_MOD_NET, "WlInit failed rc=%d, automatic retry paused until manual setup", rc);
        } else {
            mobile_state = g_sim_card ? MOBILE_LOGIN : MOBILE_BACKOFF;
        }
        break;
    case MOBILE_LOGIN:
        LOG_INFO(LOG_MOD_NET, "Cellular: WlPppLogin");
        rc = WlPppLogin((unsigned char*)g_terminal_network_settings.gprs.apn, 0, 0, 0x01, 3000, 10000);
        mobile_since = pal_timer_get_count();
        mobile_last_poll = mobile_since;
        mobile_state = (rc == 0 || rc == -13 || rc == 1) ? MOBILE_WAIT : MOBILE_BACKOFF;
        break;
    case MOBILE_WAIT:
        mobile_last_poll = now;
        rc = WlPppCheck();
        if (rc == 1 && (uint32_t)(now - mobile_since) < 10000u) return;
        mobile_state = rc == 0 ? MOBILE_ROUTE : MOBILE_BACKOFF;
        break;
    case MOBILE_ROUTE:
        LOG_INFO(LOG_MOD_NET, "Cellular: selecting route");
        rc = RouteSetDefault(PAL_NET_ROUTE_CELLULAR);
        mobile_state = rc == 0 ? MOBILE_READY : MOBILE_BACKOFF;
        if (rc == 0) g_sim_card = true;
        break;
    default: return;
    }
    LOG_INFO(LOG_MOD_NET, "Cellular phase=%d rc=%d elapsed_ms=%lu next=%d", phase, rc,
             (unsigned long)(uint32_t)(pal_timer_get_count() - now), (int)mobile_state);
    if (mobile_state == MOBILE_BACKOFF) {
        mobile_since = pal_timer_get_count();
        LOG_WARN(LOG_MOD_NET, "Cellular unavailable rc=%d retry_s=30", rc);
    }
}

bool wl_poll_saved(void)
{
    if (mobile_state == MOBILE_OFF) mobile_begin(false);
    if (mobile_state == MOBILE_READY &&
        (uint32_t)(pal_timer_get_count() - mobile_last_poll) >= 5000u) {
        mobile_last_poll = pal_timer_get_count();
        if (WlPppCheck() != 0) mobile_begin(false);
    }
    mobile_step("");
    return mobile_state == MOBILE_READY;
}

int wl_init(const char* sim_pin)
{
    const uint32_t start = pal_timer_get_count();
    mobile_begin(true);
    do {
        mobile_step(sim_pin);
        if (mobile_state == MOBILE_READY) return 0;
        if (mobile_state == MOBILE_MANUAL_RETRY) return mobile_init_error;
        if (mobile_state == MOBILE_BACKOFF) return -1;
        timer_create_delay(50);
    } while ((uint32_t)(pal_timer_get_count() - start) < 16000u);
    mobile_state = MOBILE_MANUAL_RETRY;
    mobile_init_error = -13;
    return mobile_init_error;
}

bool wl_check(void)
{
    return wl_poll_saved() && RouteSetDefault(PAL_NET_ROUTE_CELLULAR) == 0;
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
	const char *error_message = TR("اتصال به سرور برقرار نشد", "Could not connect to server");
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
	case CONNECTION_TYPE_GPRS:
		RouteSetDefault(PAL_NET_ROUTE_CELLULAR);
		break;
	}
	//==================================================================================================
	{
		const char *dst_ip = g_terminal_network_settings.gprs.host_ip;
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
    g_sim_card = false;
	wl_disconnect();
	WlPppLogout();
}

