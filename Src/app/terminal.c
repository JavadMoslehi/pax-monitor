#include "app/terminal.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "hps/memory/hps_mempool.h"
#include "pal/pal_clock.h"
//===============================================================================================================================================

#include "protocol/monitor_ecd_bridge.h"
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
void merchant_wifi_search(void) {
	unsigned char signal_level = -1;
	bool is_empty_param = true;
	bool first_time_flag= true;
	wifi_connection_config wifiConnectionConfig;
	memset(&wifiConnectionConfig, 0, sizeof(wifiConnectionConfig));

	screen_clear();
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("رمز وای فای :", "Connecting WiFi"), NULL/*MB_LOADING*/, BOTTOM, NULL);
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);

	if (strlen(terminalConfig.netSetting.wifi.ssid) == 0) {
		is_empty_param = true;
	}
	else {
		is_empty_param = false;
		wifi_get_wifi_connection_config(&wifiConnectionConfig);
	}

	if (!is_empty_param) {
		unsigned char user_pessed_key = NONE_KEY;
		if (ui_show_dialog(DIALOG_OK_CANCEL, 2, TR("تنظیمات وای فای", "WiFi Search Again"), TR("عدم ارتباط با وای فای", "WiFi Search Again"))) {
			first_time_flag = true;
		}
		else {
			first_time_flag = false;
		}
	}
	else {
		first_time_flag = true;
	}
	if (wifi_search_network(&wifiConnectionConfig, terminalConfig.netSetting.wifi.dhcp_flag, &signal_level, first_time_flag, false, false) == SUCCESSFULL) {
		terminal_config_set_connection_type(CONNECTION_TYPE_WIFI);
		terminal_config_save_file();
		m_force_disconnect = true;
		LOG_INFO(LOG_MOD_WIFI, "Connection type switched to WIFI (%d) and saved", (int)CONNECTION_TYPE_WIFI);
	}

	screen_color_gif_stop(0);
}
void merchant_wifi_off(void) {
	int f_ret = wifi_close_wifi();
	if (f_ret != SUCCESSFULL)
		f_ret = 0;
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
}
void merchant_wifi_on(void) {
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
	wifi_power_on_wifi(false, false, false);
}
void merchant_change_lan_local_ip(void) {
	if (ui_net_setting_lan_change_local_ip()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(terminalConfig.netSetting.lan.local_ip, 0, 0, 0))) {
			DEBUGDWORD(ret);
		}
		terminal_config_save_file();
	}
}
void merchant_change_lan_gateway(void) {
	if (ui_net_setting_lan_change_gateway_ip()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(0, 0, terminalConfig.netSetting.lan.broadcast_ip_address, 0))) {
			DEBUGDWORD(ret);
		}
		terminal_config_save_file();
	}
}
void merchant_change_lan_subnet_mask(void) {
	if (ui_net_setting_lan_change_subnet_mask_ip()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(0, terminalConfig.netSetting.lan.sub_network_mask, 0, 0))) {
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
	char sz_password[5] = { 0 };
	char sz_new_password1[5] = { 0 };
	char sz_new_password2[5] = { 0 };
	if (ui_get_pin(sz_password, false, 0)) {
		if (atol(sz_password) == terminalConfig.supportSetting.static_password) {
			if (ui_get_new_pin(sz_new_password1)) {
				if (ui_reget_new_pin(sz_new_password2)) {
					if (strcmp(sz_new_password1, sz_new_password2) == 0) {
						terminalConfig.supportSetting.static_password = atol(sz_new_password1);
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

bool terminal_has_business_id() {
#ifndef _CFG_TST
	if ((strlen(terminal_config_get_main_terminal_id()) == 0)  ||
		(strlen(terminal_config_get_main_merchant_id()) == 0)  ||
		(strlen(terminal_config_get_charge_terminal_id()) == 0)||
		(strlen(terminal_config_get_charge_merchant_id()) == 0)) {
		return false;
	}
	else {
		return true;
	}
#else
	if (*terminalConfig.voucherId == '\0' || *terminalConfig.merchantBusinessId.voucherId== '\0') {
		return false;
	}
	else {
		return true;
	}
#endif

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
		terminal_config_save_file();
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
void terminal_change_connection_apn(void) {
	if (ui_change_connection_apn()) {
		terminal_config_save_file();
		ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
		net_cleanup();
		net_init();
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
		id = TR("مشتری", "Customer Purchase");
		break;
	case 1:
		id = TR("شماره پایانه", "Customer Balance");
		break;
	case 2:
		id = TR("همراه اول", "Customer Bill Payment");
		break;
	case 3:
		id = TR("انجام گردید", "Customer Mobile Top-Up");
		break;
	case 4:
		if (0)
			id = TR("یکشنبه", "Customer Payment Service");
		else
			id = TR("شناسه پرداخت:", "Customer Sale with ID");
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
		terminal_config_save_file();


		ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
		net_cleanup();
		net_init();
	}
}

void merchant_change_receipt_sign_lines(int lines) {
	switch (lines) {
	case 4:
		if (terminalConfig.receipt_sign_lines == 4)
			return;

		terminalConfig.receipt_sign_lines = 4;
		terminal_config_save_file();
		break;
	case 8:
		if (terminalConfig.receipt_sign_lines == 8)
			return;

		terminalConfig.receipt_sign_lines = 8;
		break;
	case 12:
		if (terminalConfig.receipt_sign_lines == 12)
			return;

		terminalConfig.receipt_sign_lines = 12;
		break;

	default:
		terminalConfig.receipt_sign_lines = 12;
		break;
	}

	terminal_config_save_file();
}
int merchant_change_connection_type(int connType) {
	int ret = -1;
	switch (connType) {
	case CONNECTION_TYPE_HDLC:
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC)
			return ret;
		terminal_config_set_connection_type(CONNECTION_TYPE_HDLC);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connType == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connType == CONNECTION_TYPE_LAN ? TR("شبکه", "LAN") : (connType == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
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
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connType == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connType == CONNECTION_TYPE_LAN ? TR("شبکه", "LAN") : (connType == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
		terminal_config_save_file();
		return_value = net_init();
	}
	break;
	//==============================================================================================================
	case CONNECTION_TYPE_WIFI:
	{
		int ret1 = -1;
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
			return ret;
		}
		terminal_config_set_connection_type(CONNECTION_TYPE_WIFI);

		ret1 = net_init();
		if (ret1 == -1) {
			terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
			terminal_config_save_file();
			return ret1;
		}
		else {
			m_force_disconnect = true;
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connType == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connType == CONNECTION_TYPE_LAN ? TR("شبکه", "LAN") : (connType == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
		}
	}
	break;
	//==============================================================================================================
	case CONNECTION_TYPE_GPRS:
	{
		int ret1 = -1;
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS)
			return ret;

		if (ui_show_dialog(DIALOG_CANCEL_OK, 1, TR("چاپ رسید دوم", "Ask Poweroff"))) {
			terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
			screen_show_string_on_center(2, TR_CP1256("در حال بارگذاری ...", "Please Wait"));
			terminal_config_save_file();
			m_force_disconnect = true;
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connType == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connType == CONNECTION_TYPE_LAN ? TR("شبکه", "LAN") : (connType == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
			pal_system_reboot();//PowerOff();
		}
		else {
			return ret;
		}
	}
	break;
	//==============================================================================================================
	default:
		switch (deviceModel) {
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
		terminalConfig.merchant_password = 0;
	terminal_config_save_file();

	show_message_box(TR("مغایرت مانده سرفصل", "Enter Terminal PIN"), TR("نوع شیفت به ", "Change Shift Type Succeeded"), NULL/*MB_SUCCESSFULL*/, BOTTOM, DIALOG_SHOW_ANY_KEY);

	return SUCCESSFULL;
}
int merchant_change_pass(int flag_Type) {
	char lpsz_new_pin[5] = { 0 };
	char lpsz_new_confirm_pin[5] = { 0 };

	screen_clear();

	while (true) {
		//get new pass
		memset(lpsz_new_pin, 0, sizeof(lpsz_new_pin));
		if (ui_get_new_pin_admin(lpsz_new_pin, 1) == 0)
			return FAIL;
		if (flag_Type == 1) {
			terminalConfig.merchant_password = atol(lpsz_new_pin);
			terminal_config_save_file();
			show_message_box(TR("کاربری تعریف نشده.", "Change Shift Change PIN Succeeded"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
			//keyboard_waitForPressingKey();
			return SUCCESSFULL;
		}
		else {
			//get confirm pass
			memset(lpsz_new_confirm_pin, 0, sizeof(lpsz_new_confirm_pin));
			if (ui_get_new_pin_admin(lpsz_new_confirm_pin, 2) == 0)
				return FAIL;

			//check confirm pass
			if (strcmp(lpsz_new_pin, lpsz_new_confirm_pin) == 0) {
				terminalConfig.supportSetting.static_password = atol(lpsz_new_confirm_pin);
				terminal_config_save_file();

				show_message_box(TR("کاربری تعریف نشده.", "Change Shift Change PIN Succeeded"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
				//keyboard_waitForPressingKey();
				return SUCCESSFULL;
			}
			else {
				show_message_box(TR("توجه", "Warning"), TR("کاربر مورد نظر یافت نشد", "Shift User Badpin"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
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
void terminal_get_date_time(DateTime* outputDateTime) {
	uint8_t ar_date[7] = { 0 };
	pal_clock_read_bcd(ar_date);
	date_time_set_year(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[0]) + 2000);
	date_time_set_month(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[1]));
	date_time_set_day(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[2]) );
	date_time_set_hours(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[3]));
	date_time_set_minutes(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[4]));
	date_time_set_second(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[5]) );
	date_time_set_week_day(outputDateTime, unsigned_char_convert_from_bcd_to_integer(ar_date[6]));
}
void terminal_set_date_time(DateTime* inputDateTime) {
	unsigned char ar_date[7] = {0};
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
				screen_show_string_on_center(1, TR_CP1256("فاقد ماژول غیر تماسی", "Picc Detected"));
				//for delying
				ui_get_confirm_from_user(time);
				return PICC_OK;
			}
			else if (result == PICC_RESPONSE_INTERFACE_CHIP_DOES_NOT_EXIST_OR_ANORMAL) {
				screen_clear();
				screen_show_string_on_center(1, TR_CP1256("لغو توسط کاربر", "Picc Not Detected"));
				ui_get_confirm_from_user(time);
				return PICC_NOT_OK;
			}
			else if (keyboard_is_pressed_cancle_key()) { //if cancel is pressed just return
				//timer_createDelay(100 MILISECONDS);
				screen_clear();
				screen_show_string_on_center(1, TR_CP1256("شناسایی موفق", "Picc Canceled"));
				ui_get_confirm_from_user(time);
				return PICC_CANCELED;
			}
		}
		screen_clear();
		screen_show_string_on_center(1, TR_CP1256("لغو توسط کاربر", "Picc Not Detected"));
		ui_get_confirm_from_user(time);
		return PICC_NOT_OK;
		break;
	case false:
		screen_clear();
		screen_show_string_on_center(1, TR_CP1256(" کارت خود را مقابل دستگاه بگیرید", "Picc Not Exist"));
		ui_get_confirm_from_user(time);
		return PICC_NOT_EXIST;
	default:
		return 0;
	}

}

