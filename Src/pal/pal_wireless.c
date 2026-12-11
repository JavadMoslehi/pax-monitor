
#include "app/primitive_types.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "app/protocol/messaging.h"
#include "app/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "pal/pal_timer.h"
//#include <posapi.h>
#include "pal/sdk/ssl.h"
#include "pal/sdk/net.h"
#include "app/utility.h"

int _netSock = -1;

int wl_init(const char* sSIMPIN) {
	int ret;
	g_sim_card = true;

	WlPppLogout();
	WlSelSim(0);

	LOG_DBG(LOG_MOD_GPRS, "Initializing cellular modem");
	ret = WlInit((unsigned char*)sSIMPIN);
	if (ret != 0) {
		display_gif_stop(0);
		if (ret == -212) { /* already initialized */
			ret = 0;
		}
		else if (ret == -209) {
			LOG_ERR(LOG_MOD_GPRS, "Cellular modem reports no SIM: sdk_rc=-209");
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("سیم کارت شناسایی نشد", "No SIM card detected"),
			               TR("سیم کارت را بررسی کنید", "Check the SIM card"));
			g_sim_card = false;
			return -1;
		}
		else {
			LOG_ERR(LOG_MOD_GPRS, "Cellular modem initialization failed: sdk_rc=%d", ret);
			return -1;
		}
	}
	ret = WlPppLogin((unsigned char*)terminalConfig.netSetting.gprs.apn, 0, 0, 0x01, -1, 10000);
	LOG_DBG(LOG_MOD_GPRS, "Cellular data login returned: sdk_rc=%d", ret);
	if (ret != 0) {
		if (ret == -13) { /* timeout: continue async */
			return 0;
		}
		LOG_ERR(LOG_MOD_GPRS, "Cellular data login failed: sdk_rc=%d", ret);
		return -1;
	}
	return 0;
}

#include "pal/pal_font.h"
#include "app/language.h"

bool wl_check(void) {
	int ret;

	while (1 == (ret = WlPppCheck())) {
		timer_create_delay(100);
	}

	if (ret < 0) {
		if (ret == -202) {
			char buffer[64];
			screen_clear();
			hps_cstr_copy(buffer, sizeof(buffer), TR("آنتن پیدا نشد", "No Signal"));
			screen_show_string_on_center(0, buffer);
			hps_cstr_copy(buffer, sizeof(buffer), TR("راه اندازی مجدد", "Restarting"));
			screen_show_string_on_center(2, buffer);
			pal_timer_delay_ms(5000u);
			Reboot();
		}
		return (wl_init("") == 0);
	}
	return true;
}

void wl_disconnect(void) {


	if (terminal_config_get_ssl_status()) {
		//set timeout for ssl connect speed
		if (m_force_disconnect) {
			ssl_disconnect();
			m_force_disconnect = false;
		}
		else {
			if (timer_is_timed_out(&sslDisconnectTimer)) {
				ssl_disconnect();
				timer_start(&sslDisconnectTimer);
			}
		}

	}
	else if (_netSock >= 0) {
		NetCloseSocket(_netSock);
		_netSock = -1;
	}
}

int wl_connect(void) {
	int gif_no;
	const char *error_message = TR("اتصال به سرور برقرار نشد", "Could not connect to server");
	gif_no = show_message_box(TR("اتصال به سرور", "Connecting to server"), TR("لطفا صبر کنید", "Please wait"), MB_WAITING, BOTTOM, NULL);

	wl_disconnect();

	switch (terminal_config_get_connection_type()) {
	case CONNECTION_TYPE_WIFI: {
		char w_ip[20] = { 0 }, wMask[20] = { 0 }, wGw[20] = { 0 }, wDns[20] = { 0 };
		int r_route = RouteSetDefault(WIFI_ROUTE_NUM);
		int r_dev = NetDevGet(WIFI_ROUTE_NUM, w_ip, wMask, wGw, wDns);
		if ((r_dev != 0 || w_ip[0] == '\0' || hps_cstr_compare(w_ip, "0.0.0.0") == 0) &&
		    terminalConfig.netSetting.wifi.dhcp_flag == DHCP_IP) {
			int t = 0;
			DhcpStart();
			while (t++ < 20) {
				timer_create_delay(150);
				hps_zero_obj(w_ip);
				r_dev = NetDevGet(WIFI_ROUTE_NUM, w_ip, wMask, wGw, wDns);
				if (r_dev == 0 && w_ip[0] != '\0' && hps_cstr_compare(w_ip, "0.0.0.0") != 0) {
					break;
				}
			}
		}
		if (r_dev != 0 || w_ip[0] == '\0' || hps_cstr_compare(w_ip, "0.0.0.0") == 0) {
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
		RouteSetDefault(GPRS_ROUTE_NUM);
		break;
	}
	//==================================================================================================
	{
		const char* dst_ip = _netConnect2Management ? m_managementCenter.transaction_ip : terminalConfig.netSetting.gprs.host_ip;
		unsigned short dst_port = _netConnect2Management ? (unsigned short)hps_cstr_to_int(m_managementCenter.transaction_port) : terminalConfig.netSetting.gprs.host_port;
		net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
		if (net_connect_endpoint(dst_ip, dst_port, proto, false, false) != 0) {
			goto error;
		}
	}
	display_gif_stop(gif_no);
	return 0;

error:
	display_gif_stop(gif_no);
	if (!_netConnect2Management) {
		show_message_box(error_message, NULL, MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
	}
	return -1;
}

int wl_send_transaction(Transaction* transaction, int flag_show_title) {
	hps_byte_buffer_t iso8583Message = { 0 };
	unsigned char sending_buffer[1024] = { 0 };
	unsigned char recieving_buffer[1024] = { 0 };
	int ret = 0;
	size_t tx_len;
	size_t rx_len;
	int use_ssl;

	hps_zero_obj(recieving_buffer);
	hps_zero_obj(sending_buffer);

	if (hps_byte_buffer_init(&iso8583Message, sending_buffer + 2, sizeof(sending_buffer) - 2) != HPS_OK ||
	    iso8583_message_pack_message(&iso8583Message, transaction) < 0) {
		return false;
	}

	tx_len = hps_byte_buffer_length(&iso8583Message);
	sending_buffer[0] = (uint8_t)(tx_len >> 8);
	sending_buffer[1] = (uint8_t)tx_len;
	

	use_ssl = terminal_config_get_ssl_status() == true;
	if (use_ssl) {
	
		//----------------------------------------------------------
		if (flag_show_title) {
			ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("درخواست", "Request"), TR("در حال ارسال", "Sending"));
		}
		if ((ret = ssl_send((char*)sending_buffer, (int)(tx_len + 2u))) < 0) {
			LOG_ERR(LOG_MOD_SSL, "TLS request write failed: sdk_rc=%d", ret);
			transaction->communication_error = COMM_ERR_SENDINGFAILED;
			switch (transaction->c_iso_msg_type) {
}

			return false;
		}
		LOG_DBG(LOG_MOD_NET, "Request write returned: transport=%s requested_bytes=%u sdk_rc=%d",
		        use_ssl ? "tls" : "tcp", (unsigned)(tx_len + 2u), ret);
		transaction->communication_error = COMM_ERR_RECEIVEERROR;
		switch (transaction->c_iso_msg_type) {
}
		transaction_save_in_last_transaction_file(transaction);

		//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<============================================
		if (flag_show_title) {
			ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("پاسخ سرور", "Server response"), TR("در حال دریافت", "Receiving"));
		}

		//if (0 > (ret = ssl_Recv((char*)bBuffRes, 512))) {
		if ((ret = ssl_recv((char*)recieving_buffer, 1024)) < 0) {
			LOG_ERR(LOG_MOD_SSL, "TLS response read failed: sdk_rc=%d", ret);

			/*DEBUG("rec.....fail");
			DEBUGDWORD(ret);*/
			transaction->communication_error = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
			return false;
		}
	} 
	else {
		//---------------------------------------------------------------
		if (flag_show_title) {
			ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("درخواست", "Request"), TR("در حال ارسال", "Sending"));
		}
		if ((ret = NetSend(_netSock, (char*)sending_buffer, (int)(tx_len + 2u), 0)) < 0) {
			LOG_ERR(LOG_MOD_NET, "TCP request write failed: sdk_rc=%d", ret);

			transaction->communication_error = COMM_ERR_SENDINGFAILED;
			
			switch (transaction->c_iso_msg_type) {
}

			return false;
		}
		LOG_DBG(LOG_MOD_NET, "Request write returned: transport=%s requested_bytes=%u sdk_rc=%d",
		        use_ssl ? "tls" : "tcp", (unsigned)(tx_len + 2u), ret);
		transaction->communication_error = COMM_ERR_RECEIVEERROR;
		switch (transaction->c_iso_msg_type) {
}
		transaction_save_in_last_transaction_file(transaction);
		//---------------------------------------------------------------
		if (flag_show_title) {
			ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("پاسخ سرور", "Server response"), TR("در حال دریافت", "Receiving"));
		}

		//if (0 > NetRecv(_netSock, (char*)bBuffRes, 512, 0)) {
		if ((ret = net_recv_framed_tcp(_netSock, recieving_buffer, sizeof(recieving_buffer))) < 0) {
			transaction->communication_error = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
			return false;
		}
	}


	transaction->communication_error = 0;
	
	/* SSL returns its final read size, while TCP returns the full frame size. */
	if (ret == 0 || (!use_ssl && ret < 2)) {
		transaction->communication_error = COMM_ERR_RECEIVEERROR;
		return false;
	}

	rx_len = ((size_t)recieving_buffer[0] << 8) | (size_t)recieving_buffer[1];
	if (rx_len == 0u || rx_len > 1000u || (!use_ssl && rx_len > (size_t)(ret - 2))) {
		transaction->communication_error = COMM_ERR_NOTIMPLEMENTED;
		return false;
	}
	if (hps_byte_buffer_reset(&iso8583Message) != HPS_OK ||
	    hps_byte_buffer_assign(&iso8583Message, recieving_buffer + 2, rx_len) != HPS_OK ||
	    iso8583_message_unpack_message(hps_byte_buffer_data(&iso8583Message), (int)rx_len, transaction) < 0) {
		return false;
	}
	return true;
}

void wl_cleanup(void) {
	wl_disconnect();
	WlPppLogout();
}

