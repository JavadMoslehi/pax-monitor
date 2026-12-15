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

/* PPP reports 1 while establishing the data link and 0 when ready. */
static int wl_wait_for_data(void)
{
    int remaining = 200;
    int status = WlPppCheck();

    while (status == 1 && remaining-- > 0) {
        timer_create_delay(50);
        status = WlPppCheck();
    }
    return status;
}

int wl_init(const char* sim_pin)
{
    int ret;
    const unsigned char sim_slot = g_terminal_network_settings.simcard_status == 1u ? 1u : 0u;

    /* Avoid a redundant logout on a cold modem. Preserve forced reconfiguration
     * for an active session when the user changes slot or APN. */
    g_sim_card = false;
    ret = WlPppCheck();
    if (ret == 0 || ret == 1) {
        WlPppLogout();
    }
    ret = WlSelSim(sim_slot);
    if (ret != 0) {
        LOG_WARN(LOG_MOD_GPRS, "Could not select SIM slot: slot=%u sdk_rc=%d",
                 (unsigned int)sim_slot + 1u, ret);
        /* Some single-SIM devices have no slot selector. Try the default slot. */
        if (sim_slot != 0u) {
            return -1;
        }
    }

    ret = WlInit((const unsigned char *)sim_pin);
    if (ret == -209) {
        LOG_WARN(LOG_MOD_GPRS, "No SIM detected: slot=%u sdk_rc=%d",
                 (unsigned int)sim_slot + 1u, ret);
        return -1;
    }
    if (ret != 0 && ret != -212) {
        LOG_ERR(LOG_MOD_GPRS, "Cellular modem initialization failed: sdk_rc=%d", ret);
        return -1;
    }
    g_sim_card = true;

    ret = WlPppLogin((unsigned char*)g_terminal_network_settings.gprs.apn, 0, 0, 0x01, -1, 10000);
    if (ret == 0 || ret == -13) {
        ret = wl_wait_for_data();
    }
    if (ret != 0) {
        LOG_WARN(LOG_MOD_GPRS, "Cellular data link unavailable: slot=%u sdk_rc=%d",
                 (unsigned int)sim_slot + 1u, ret);
        return -1;
    }
    ret = RouteSetDefault(PAL_NET_ROUTE_CELLULAR);
    if (ret != 0) {
        LOG_WARN(LOG_MOD_GPRS, "Could not select cellular route: sdk_rc=%d", ret);
        return -1;
    }
    LOG_INFO(LOG_MOD_GPRS, "Cellular data link ready: slot=%u", (unsigned int)sim_slot + 1u);
    return 0;
}

bool wl_check(void)
{
    if (g_sim_card && wl_wait_for_data() == 0) {
        return RouteSetDefault(PAL_NET_ROUTE_CELLULAR) == 0;
    }
    return wl_init("") == 0;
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
	wl_disconnect();
	WlPppLogout();
}

