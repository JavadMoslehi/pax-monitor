#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"
#include "app/terminal/terminal.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/monitor/pal_system.h"
#include "pal/monitor/pal_serial.h"
#include "hps/memory/hps_mempool.h"
#include "pal/monitor/pal_clock.h"
//===============================================================================================================================================

#include "app/protocol/monitor_ecd_bridge.h"
//===============================================================================================================================================
void merchant_format(void) {
	//   baseinfo_WaitForInformation();
}
void terminal_terminal_config_change_hdlc_tel1(void) {
	if (ui_net_setting_hdlc_change_tel_number(1)) {
		terminal_config_save_file();
	}
}
void terminal_terminal_config_change_hdlc_tel2(void) {

	if (ui_net_setting_hdlc_change_tel_number(2)) {
		terminal_config_save_file();
	}
}
void merchant_change_hdlc_nii(void) {
	if (ui_net_setting_hdlc_change_nii()) {
		terminal_config_save_file();
	}
}
void merchant_change_hdlc_tone(void) {
	if (ui_net_setting_hdlc_change_tone()) {
		terminal_config_save_file();
	}
}
void merchant_change_lan_host_ip(void) {
	if (ui_net_setting_lan_change_host_ip()) {
		terminal_config_save_file();
	}
}
void merchant_change_lan_port_no(void) {
	if (ui_net_setting_lan_change_port_number()) {
		terminal_config_save_file();
	}
}
void merchant_change_lan_local_port_no(void) {
	if (ui_net_setting_lan_change_local_port_number()) {
		terminal_config_save_file();
	}
}
void merchant_change_lan_dhcp(void) {
	if (ui_net_setting_lan_change_dhcp())
		terminal_config_save_file();
}
void merchant_change_wifi_dhcp(void) {
	if (ui_net_setting_wifi_change_dhcp())
		terminal_config_save_file();
}
bool merchant_wifi_search(void) {
	unsigned char signal_level = 0;
	wifi_connection_config_t config = { 0 };
	bool scan;
	unsigned char previous_type = terminal_config_get_connection_type();
	int previous_route = pal_net_get_route();
	int result;

	wifi_get_wifi_connection_config(&config);
	scan = !config.ssid[0] ||
	       ui_show_dialog(DIALOG_OK_CANCEL, 3,
	                      TR("تنظیمات وای فای", "Wi-Fi setup"),
	                      TR("جستجوی شبکه جدید؟", "Search for a new network?"),
	                      TR("لغو: شبکه ذخیره شده", "Cancel: use saved network"));
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
	terminal_config_set_connection_type(CONNECTION_TYPE_WIFI);
	if (scan) {
		result = wifi_search_network(&config, g_terminal_network_settings.wifi.dhcp_flag,
		                             &signal_level, true, false, false);
	} else {
		pal_wifi_enable_saved_link();
		result = pal_wifi_connect_saved();
		if (result == SUCCESSFULL) {
			(void)terminal_config_save_network();
		}
	}
	if (result != SUCCESSFULL) {
		terminal_config_set_connection_type(previous_type);
		if (previous_route >= 0) {
			(void)pal_net_set_route(previous_route);
		}
		screen_color_gif_stop(0);
		return false;
	}
	m_force_disconnect = true;
	screen_color_gif_stop(0);
	return true;
}
void merchant_wifi_off(void) {
	int f_ret = wifi_close_wifi();
	if (f_ret != SUCCESSFULL)
		f_ret = 0;
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
}
void merchant_wifi_on(void) {
	const int previous_route = pal_net_get_route();

	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
	pal_wifi_enable_saved_link();
	if (pal_wifi_connect_saved() == SUCCESSFULL) {
		terminal_config_set_connection_type(CONNECTION_TYPE_WIFI);
		m_force_disconnect = true;
		(void)terminal_config_save_network();
	} else if (previous_route >= 0) {
		(void)pal_net_set_route(previous_route);
	}
}
void merchant_change_lan_local_ip(void) {
	if (ui_net_setting_lan_change_local_ip()) {
		int ret;
		pal_net_dhcp_stop();
		if (0 != (ret = pal_net_ethernet_set(g_terminal_network_settings.lan.local_ip, 0, 0, 0))) {
			DEBUGDWORD(ret);
		}
		terminal_config_save_file();
	}
}
void merchant_change_lan_gateway(void) {
	if (ui_net_setting_lan_change_gateway_ip()) {
		int ret;
		pal_net_dhcp_stop();
		if (0 != (ret = pal_net_ethernet_set(0, 0, g_terminal_network_settings.lan.broadcast_ip_address, 0))) {
			DEBUGDWORD(ret);
		}
		terminal_config_save_file();
	}
}
void merchant_change_lan_subnet_mask(void) {
	if (ui_net_setting_lan_change_subnet_mask_ip()) {
		int ret;
		pal_net_dhcp_stop();
		if (0 != (ret = pal_net_ethernet_set(0, g_terminal_network_settings.lan.sub_network_mask, 0, 0))) {
			DEBUGDWORD(ret);
		}
		terminal_config_save_file();
    }
}
void merchant_change_host_ip(void) {
	if (ui_get_merchant_host_ip())
		terminal_config_save_file();
}
void merchant_change_sub_network_mask(void) {
	if (ui_get_merchant_sub_network_mask()) {
		terminal_config_save_file();
	}
}
void merchant_change_broadcast_ip_address(void) {
	if (ui_get_merchant_broadcast_ip_ip()) {
		terminal_config_save_file();
	}
}
void merchant_change_host_port(void) {
	if (ui_get_merchant_host_port()) {
		terminal_config_save_file();
	}
}
void merchant_change_local_ip(void) {
	if (ui_get_merchant_local_ip())
		terminal_config_save_file();
}
void merchant_change_wifi_ip(void) {
	if (ui_get_merchant_wifi_ip())
		terminal_config_save_file();
}
void merchant_change_wifi_mask(void) {
	if (ui_get_merchant_wifi_mask())
		terminal_config_save_file();
}
void merchant_change_wifi_gat(void) {
	if (ui_get_merchant_wifi_gat())
		terminal_config_save_file();
}
//=========================================================================================================================
void merchant_show_terminal_info(void) {
	ui_show_terminal_info();
}
//=========================================================================================================================

void merchant_change_manager_password(void) {
	hps_cstr_define(sz_password, 4);
	hps_cstr_define(sz_new_password1, 4);
	hps_cstr_define(sz_new_password2, 4);
	if (ui_get_pin(sz_password, false, 0)) {
		if (hps_cstr_to_long(sz_password) == g_terminal_support_settings.static_password) {
			if (ui_get_new_pin(sz_new_password1)) {
				if (ui_reget_new_pin(sz_new_password2)) {
					if (hps_cstr_compare(sz_new_password1, sz_new_password2) == 0) {
						g_terminal_support_settings.static_password = hps_cstr_to_long(sz_new_password1);
						terminal_config_save_file();
						ui_show_password_changed();
					}
					else {
						ui_show_password_does_not_match();
					}
				}
			}
		}
		else {
			ui_show_invalid_pin();
		}
	}
	else {
	}
}

bool terminal_has_business_id(void)
{
#ifndef _CFG_TST
    return hps_cstr_has_content(terminal_config_get_main_terminal_id()) &&
           hps_cstr_has_content(terminal_config_get_main_merchant_id());
#else
    return *terminalConfig.voucherId != '\0' &&
           *terminalConfig.merchantBusinessId.voucherId != '\0';
#endif
}

bool terminal_has_charge_business_id(void)
{
    return hps_cstr_has_content(terminal_config_get_charge_terminal_id()) &&
           hps_cstr_has_content(terminal_config_get_charge_merchant_id());
}

bool terminal_is_provisioned(void)
{
    return terminal_has_business_id() && terminal_config_has_working_keys();
}










void terminal_change_merchant_tel(void) {
	if (ui_change_merchant_tel_number()) {
		terminal_config_save_file();
	}
}
void terminal_change_merchant_zip(void) {
    if (ui_merchant_information_change_zip()) {
		terminal_config_save_file();
    }
}
void terminal_change_merchant_number(void) {
    if (ui_change_merchant_number()) {
		terminal_config_save_file();
    }
}
void merchant_change_vouch_merchant_number(void) {
	if (ui_change_vouch_merchant_number()) {
		terminal_config_save_file();
    }
}
void merchant_change_voucher_number(void) {
    if (ui_change_voucher_number()) {
		terminal_config_save_file();
    }
}
void merchant_change_terminal_number(void) {
    if (ui_change_terminal_number()) {
		terminal_config_save_main_terminal_id();
    }
}
void merchant_change_merchant_name(void) {
	if (ui_change_merchant_name()) {
		terminal_config_save_file();
    }
}
void merchant_change_merchant_address(void) {
	if (ui_change_merchant_address()) {
		terminal_config_save_file();
    }
}
void terminal_refresh_mobile_data_icon(void)
{
    static int previous_ppp = -2;
    static int previous_signal_result = -2;
    static unsigned char previous_signal = 0xffu;
    static int previous_sim = -1;
    static bool previous_held;
    wl_status_t status;
    unsigned char icon_mode = SCREEN_ICON_DISABLE;

    if (terminal_config_get_connection_type() != CONNECTION_TYPE_GPRS) {
        screen_icon_set(SCREEN_ICON_SIGNAL, SCREEN_ICON_DISABLE);
        previous_ppp = -2;
        previous_sim = -1;
        return;
    }

    screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
    wl_get_status(&status);
    if (status.sim_initialized && status.signal_valid && status.signal_raw <= 5u) {
        /* Monitor guide: INITSIGNAL=1, INITSIGNAL+5=6 (strongest).
         * Raw 5 means no/unknown signal: show the empty signal frame. */
        icon_mode = (unsigned char)(6u - status.signal_raw);
    } else if (status.sim_initialized && status.ppp_result == 0) {
        /* PPP is online, but signal sample is stale/unavailable. Display
         * zero bars, not a fabricated last-known positive signal. */
        icon_mode = 1u;
    }
    screen_icon_set(SCREEN_ICON_SIGNAL, icon_mode);
    if (status.ppp_result != previous_ppp || status.signal_result != previous_signal_result ||
        status.held != previous_held || status.signal_raw != previous_signal || (int)status.sim_initialized != previous_sim) {
        LOG_DBG(LOG_MOD_GPRS, "Mobile status: sim=%d ppp=%d signal_rc=%d signal=%u icon=%u valid=%d held=%d sample=%u",
                (int)status.sim_initialized, status.ppp_result, status.signal_result,
                (unsigned int)status.signal_raw, (unsigned int)icon_mode, (int)status.signal_valid, (int)status.held, (unsigned int)status.sample);
        previous_held = status.held;
        previous_ppp = status.ppp_result;
        previous_signal_result = status.signal_result;
        previous_signal = status.signal_raw;
        previous_sim = (int)status.sim_initialized;
    }
}

int terminal_prepare_mobile_data(void)
{
	int progress;
	int result;

	progress = show_message_box(TR("در حال آماده‌سازی سیم‌کارت", "Initializing SIM card"),
	                            TR("لطفاً صبر کنید", "Please wait"), MB_LOADING, BOTTOM,
	                            DIALOG_SHOW_NO_SLEEP);
	result = net_init();
	if (progress >= 0) {
		display_gif_stop(progress);
	}
	terminal_refresh_mobile_data_icon();
	if (result == -211) {
        ui_show_dialog(DIALOG_SHOW_SLEEP, 2,
                       TR("خطای راه‌اندازی سیم‌کارت", "SIM init failed"),
                       TR("کد خطا -211", "Error -211"));
    } else if (result != 0) {
        ui_show_dialog_text(DIALOG_SHOW_ANY_KEY, g_sim_card
		    ? TR("اتصال سیم کارت برقرار نشد", "Could not connect to mobile data")
		    : TR("سیم کارت و شیار انتخابی را بررسی کنید", "Check the SIM card and selected slot"),
		    UI_DIALOG_END);
	}
	return result;
}

void terminal_change_connection_apn(void) {
	if (ui_change_connection_apn()) {
		terminal_config_save_network();
		net_cleanup();
		(void)terminal_prepare_mobile_data();
	}
}
void merchant_change_connection_ssl(void) {
	if (ui_change_connection_ssl()) {
		terminal_config_save_file();
	}
}
void merchant_change_keyboard_beep(void) {
	if (ui_change_keyboard_beep()) {
		terminal_config_save_file();
    }
}
void merchant_change_two_line(void) {
	if (ui_change_two_line()) {
		terminal_config_save_file();
	}
}
void terminal_change_sleep(void) {
	if (ui_change_sleep()) {
		terminal_config_save_file();
	}
}
void terminal_auto_change_connection(void) {
	if (ui_auto_change_connection()) {
		terminal_config_save_file();
    }
}
void merchant_change_connection_local_port(void) {
	if (ui_change_connection_local_port()) {
		terminal_config_save_file();
	}
}
void merchant_change_show_transaction(int index) {
	int id;

	switch (index) {
	case 0:
		id = TR("خرید", "Purchase");
		break;
	case 1:
		id = TR("موجودی کارت", "Balance inquiry");
		break;
	case 2:
		id = TR("پرداخت قبض", "Bill payment");
		break;
	case 3:
		id = TR("خرید شارژ", "Mobile top-up");
		break;
	case 4:
		if (0)
			id = TR("خدمات پرداخت", "Payment services");
		else
			id = TR("خرید با شناسه", "Purchase with ID");
		break;
	default:
		return;
	}
	if (ui_change_show_transaction(id, index)) {
		terminal_config_save_file();
	}
}
void merchant_change_active_sim(void) {
	if (ui_show_change_active_sim()) {
		terminal_config_save_network();
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			net_cleanup();
			(void)terminal_prepare_mobile_data();
		}
	}
}

void merchant_change_receipt_sign_lines(int lines) {
	switch (lines) {
	case 4:
		if (g_terminal_receipt_sign_lines == 4)
			return;

		g_terminal_receipt_sign_lines = 4;
		terminal_config_save_file();
		break;
	case 8:
		if (g_terminal_receipt_sign_lines == 8)
			return;

		g_terminal_receipt_sign_lines = 8;
		break;
	case 12:
		if (g_terminal_receipt_sign_lines == 12)
			return;

		g_terminal_receipt_sign_lines = 12;
		break;

	default:
		g_terminal_receipt_sign_lines = 12;
		break;
	}

	terminal_config_save_file();
}
int merchant_change_connection_type(int connection_kind) {
	int ret = -1;
	switch (connection_kind) {
	case CONNECTION_TYPE_HDLC:
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC)
			return ret;
		terminal_config_set_connection_type(CONNECTION_TYPE_HDLC);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connection_kind == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connection_kind == CONNECTION_TYPE_LAN ? TR("شبکه کابلی", "Ethernet") : (connection_kind == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
		terminal_config_save_file();

		net_init();
		break;
	//==============================================================================================================
	case CONNECTION_TYPE_LAN:
	{
		int return_value;
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN)
			return ret;

		terminal_config_set_connection_type(CONNECTION_TYPE_LAN);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connection_kind == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connection_kind == CONNECTION_TYPE_LAN ? TR("شبکه کابلی", "Ethernet") : (connection_kind == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
		terminal_config_save_file();
		return_value = net_init();
	}
	break;
	//==============================================================================================================
	case CONNECTION_TYPE_WIFI:
	case CONNECTION_TYPE_GPRS:
	{
		const unsigned char previous_type = terminal_config_get_connection_type();
		const int previous_route = pal_net_get_route();
		const bool wifi = connection_kind == CONNECTION_TYPE_WIFI;
		bool ready;

		terminal_config_set_connection_type((unsigned char)connection_kind);
		if (wifi) {
			pal_wifi_enable_saved_link();
			ready = pal_wifi_connect_saved() == SUCCESSFULL;
		} else {
			ready = terminal_prepare_mobile_data() == 0;
		}
		if (!ready) {
			terminal_config_set_connection_type(previous_type);
			if (previous_route >= 0) {
				(void)pal_net_set_route(previous_route);
			}
			if (wifi) {
				ui_show_dialog_text(DIALOG_SHOW_ANY_KEY,
				                    TR("اتصال وای فای برقرار نشد", "Could not connect to Wi-Fi"), UI_DIALOG_END);
			}
			return -1;
		}

		g_terminal_network_settings.gprs.saved_setup_type = (unsigned char)connection_kind;
		m_force_disconnect = true;
		(void)terminal_config_save_network();
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("نوع اتصال تغییر کرد", "Connection type changed"),
		               wifi ? TR("وای فای", "Wi-Fi") : TR("داده سیم کارت", "Mobile data (GPRS)"));
		return 1;
	}

	default:
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			//ids = TR("تلفن", "Connection Type GPRS");
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				return ret;
			}
			terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
			break;
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			//ids = TR("جی پی آر اس", "Connection Type LAN");
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				return ret;
			}
			terminal_config_set_connection_type(CONNECTION_TYPE_LAN);
			break;
		}
		break;
	//==============================================================================================================
	}
	terminal_config_save_file();
	return ret;
}

int	merchant_reset_pass(int flag_Type) {
	screen_clear();

	if (flag_Type == 1)
		g_terminal_merchant_password = 0;
	terminal_config_save_file();

	show_message_box(TR("مغایرت مانده سرفصل", "Enter Terminal PIN"), TR("نوع شیفت تغییر کرد", "Shift type changed"), NULL/*MB_SUCCESSFULL*/, BOTTOM, DIALOG_SHOW_ANY_KEY);

	return SUCCESSFULL;
}
int merchant_change_pass(int flag_Type) {
	hps_cstr_define(lpsz_new_pin, 4);
	hps_cstr_define(lpsz_new_confirm_pin, 4);

	screen_clear();

	while (true) {
		//get new pass
		hps_zero_obj(lpsz_new_pin);
		if (ui_get_new_pin_admin(lpsz_new_pin, 1) == 0)
			return FAIL;
		if (flag_Type == 1) {
			g_terminal_merchant_password = hps_cstr_to_long(lpsz_new_pin);
			terminal_config_save_file();
			show_message_box(TR("رمز کاربر تغییر کرد", "User PIN changed"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
			//keyboard_waitForPressingKey();
			return SUCCESSFULL;
		}
		else {
			//get confirm pass
			hps_zero_obj(lpsz_new_confirm_pin);
			if (ui_get_new_pin_admin(lpsz_new_confirm_pin, 2) == 0)
				return FAIL;

			//check confirm pass
			if (hps_cstr_compare(lpsz_new_pin, lpsz_new_confirm_pin) == 0) {
				g_terminal_support_settings.static_password = hps_cstr_to_long(lpsz_new_confirm_pin);
				terminal_config_save_file();

				show_message_box(TR("رمز کاربر تغییر کرد", "User PIN changed"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
				//keyboard_waitForPressingKey();
				return SUCCESSFULL;
			}
			else {
				show_message_box(TR("توجه", "Warning"), TR("رمز کاربر شیفت نادرست است", "Incorrect shift PIN"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
				//keyboard_waitForPressingKey();
			}
		}
	}
	return FAIL;
}
//-------------------------------------------------------------------------------------------------------------

unsigned char unsigned_char_convert_from_integer_to_bcd(unsigned char input) {
	unsigned char c1 = input / 10;
	unsigned char c2 = input % 10;
	unsigned char output = (c1 * 16) + c2;
	return output;
}
unsigned char unsigned_char_convert_from_bcd_to_integer(unsigned char input) {
	unsigned char output = ((((input) >> 4) & 0xf) * 10 + ((input) & 0xf));
	return output;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
void terminal_get_date_time(hps_datetime_t* outputDateTime) {
	hps_vec_storage(ar_date, uint8_t, 7) = { 0 };
	pal_clock_read_bcd(ar_date);
	date_time_set_year(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[0]) + 2000);
	date_time_set_month(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[1]));
	date_time_set_day(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[2]) );
	date_time_set_hours(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[3]));
	date_time_set_minutes(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[4]));
	date_time_set_second(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[5]) );
	date_time_set_week_day(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[6]));
}
void terminal_set_date_time(hps_datetime_t* inputDateTime) {
	hps_vec_storage(ar_date, unsigned char, 7) = {0};
	if (date_time_get_year(inputDateTime) > 2000) {
		ar_date[0] = unsigned_char_convert_from_integer_to_bcd((unsigned char)(date_time_get_year(inputDateTime) - 2000));
	}
	else {
		ar_date[0] = unsigned_char_convert_from_integer_to_bcd((unsigned char)date_time_get_year(inputDateTime));
	}
	ar_date[1] = unsigned_char_convert_from_integer_to_bcd(date_time_get_month(inputDateTime));
	ar_date[2] = unsigned_char_convert_from_integer_to_bcd(date_time_get_day(inputDateTime));
	ar_date[3] = unsigned_char_convert_from_integer_to_bcd(date_time_get_hours(inputDateTime));
	ar_date[4] = unsigned_char_convert_from_integer_to_bcd(date_time_get_minutes(inputDateTime));
	ar_date[5] = unsigned_char_convert_from_integer_to_bcd(date_time_get_second(inputDateTime));
	ar_date[6] = unsigned_char_convert_from_integer_to_bcd(date_time_get_week_day(inputDateTime));
	pal_clock_write_bcd(ar_date);
}
int terminal_picc_detector() {
	unsigned char result;
	bool contactless_reader;
	unsigned short time = 2 SECONDS;

	contactless_reader = has_contactless_reader();

	switch (contactless_reader) {
	case true:
		ui_show_approximate_smart_card_or_mobile();
		unsigned char  mode = 0;
		Timer timer;
		timer_set_timer_number(&timer, 0);
		timer_set_time_out(&timer, 15 SECONDS);
		timer_start(&timer);
		while (!timer_is_timed_out(&timer)) {
			result = iso14443_detect_picc(mode, NULL, NULL, NULL, NULL);
			LOG_DBG(LOG_MOD_TERMINAL, "piccReader: %02X", (unsigned int)(unsigned char)(result));
			if (result == PICC_RESPONSE_SUCCESSFULLY_DETECTED) {
				screen_clear();
				pal_system_beep();
				screen_show_string_on_center(1, TR("کارت شناسایی شد", "Card detected"));
				//for delying
				ui_get_confirm_from_user(time);
				return PICC_OK;
			}
			else if (result == PICC_RESPONSE_INTERFACE_CHIP_DOES_NOT_EXIST_OR_ANORMAL) {
				screen_clear();
				screen_show_string_on_center(1, TR("کارت شناسایی نشد", "Card not detected"));
				ui_get_confirm_from_user(time);
				return PICC_NOT_OK;
			}
			else if (keyboard_is_pressed_cancle_key()) { //if cancel is pressed just return
				//timer_createDelay(100 MILISECONDS);
				screen_clear();
				screen_show_string_on_center(1, TR("آزمون لغو شد", "Test canceled"));
				ui_get_confirm_from_user(time);
				return PICC_CANCELED;
			}
		}
		screen_clear();
		screen_show_string_on_center(1, TR("کارت شناسایی نشد", "Card not detected"));
		ui_get_confirm_from_user(time);
		return PICC_NOT_OK;
		break;
	case false:
		screen_clear();
		screen_show_string_on_center(1, TR("کارتخوان غیرتماسی موجود نیست", "No contactless reader"));
		ui_get_confirm_from_user(time);
		return PICC_NOT_EXIST;
	default:
		return 0;
	}

}

