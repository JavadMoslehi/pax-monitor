unsigned long m_h_main_handle = 0;
#include "app/event_management.h"
#include "pal/pal_system.h"
//=============================================================================================================================================

#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"

#include "pal/pal_font.h"
#include "app/language.h"
#include "pal/sdk/net.h"
#include "pal/sdk/Wifi.h"
#include "app/utility.h"
#include "pal/sdk/arabic_farsi_api.h"
#include "pal/sdk/wl.h"
#include "hal/card/hal_smart.h"
#include "app/terminal.h"
//=================================================================================================================================

//=================================================================================================================================
int i_ImageIndex = 0;
//===============================================================================================================================
void display_string_on_lcd(char* input_string, int x_coordinate, int y_coordinate) {
	ScrGotoxy(x_coordinate, y_coordinate);
	Lcdprintf(input_string);
}
void display_to_user_this_version_is_debug() {
#ifndef RELEASE
	LOG_INIT();
	LOG_INFO(LOG_MOD_APP, "Application boot: USB debug logging enabled");
	screen_clear();
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_YELLOW_GREEN));
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_color_set_back_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_CYAN));
	//-----------------------------------------------------------------------------------------------------------------------------
	ScrFontSet(ASCII);
	//-----------------------------------------------------------------------------------------------------------------------------
	display_string_on_lcd("Debug Version is", 0, 0);
	display_string_on_lcd("active on com port", 0, 2);
	display_string_on_lcd("Press Enter key", 0, 4);
	display_string_on_lcd("to continue", 0, 6);
	while (true) {
		if (keyboard_get_key() == KEYENTER) {
			screen_clear();

			break;
		}
	}
#endif
}
//=================================================================================================================================
bool b_is_menu_second;

void event_management_manage_all_events() {
	int gif_no = 0;
	DateTime local = { 0 };
	char serialNumber[50 + 1] = { 0 };
	pal_system_read_sn(serialNumber);
	//=========================================================================================================
	display_to_user_this_version_is_debug();
	//=========================================================================================================
	timer_initialize_timers();
	//=========================================================================================================
	m_auto_change_connection = false;
	m_force_disconnect = false;
	b_is_menu_second = false;
	//===========================================================================================================================================
	beh_initialize_device();
	beh_initialize_classes();
	//===========================================================================================================================================
	{
		unsigned char terminal_information[32] = { 0 };
		memset(&terminal_information, 0, sizeof(terminal_information));
		pal_system_get_term_info(terminal_information);
		//=========================================================================================================================
		if (terminal_information[12] != 0) {
			thisDevice.has_contactless_reader = true;
		}
		else {
			thisDevice.has_contactless_reader = false;
		}
		//=========================================================================================================================
		if (terminal_information[15] != 0) {
			thisDevice.has_contact_reader = true;
		}
		else {
			thisDevice.has_contact_reader = false;
		}
//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
//		uint8_t i;
//		for (i = 0; i < ARRAY_LENGTH(terminal_information); i++) {
//			LOG_DBG(LOG_MOD_APP, "terminalInformation[%d]: %d, ", (int)(i), (int)(terminal_information[i]));
//		}
//#endif
		//=========================================================================================================================
		switch (terminal_information[0]) {
		case 16:
		{
			deviceModel = DEVICE_MODEL_D210_COLOR;
			thisDevice.model = DEVICE_MODEL_D210_COLOR;
		}
		break;

		case 7:
		{
			ST_LCD_INFO lcd;
			memset(&lcd, 0, sizeof(lcd));
			if (terminal_information[9] == 0) {
				pal_system_read_ver_info(terminal_information);
				if (terminal_information[1] == 3) {
					CLcdGetInfo(&lcd);
					if (lcd.height > 65) {
						deviceModel = DEVICE_MODEL_S80_COLOR;
						thisDevice.model = DEVICE_MODEL_S80_COLOR;
					}
					else {
						deviceModel = DEVICE_MODEL_S80_MONO;
						thisDevice.model = DEVICE_MODEL_S80_MONO;
					}
				}
			}
			else {
				pal_system_read_ver_info(terminal_information);
				if (terminal_information[1] == 3) {
					CLcdGetInfo(&lcd);
					if (lcd.height > 65) {
						deviceModel = DEVICE_MODEL_S80_COLOR_GPRS;
						thisDevice.model = DEVICE_MODEL_S80_COLOR_GPRS;
					}
					else {
						deviceModel = DEVICE_MODEL_S80_MONO_GPRS;
						thisDevice.model = DEVICE_MODEL_S80_MONO_GPRS;
					}
				}
			}
		}
		break;

		case 10:
		{
			ST_LCD_INFO lcd;
			memset(&lcd, 0, sizeof(ST_LCD_INFO));
			pal_system_read_ver_info(terminal_information);
			if (terminal_information[1] == 3) {
				CLcdGetInfo(&lcd);
				if (lcd.height > 65) {
					deviceModel = DEVICE_MODEL_S90_COLOR;
					thisDevice.model = DEVICE_MODEL_S90_COLOR;
				}
				else {
					deviceModel = DEVICE_MODEL_S90_MONO;
					thisDevice.model = DEVICE_MODEL_S90_MONO;
				}
			}
		}
		break;

		case 26:
		{
			ST_LCD_INFO lcd;
			memset(&lcd, 0, sizeof(ST_LCD_INFO));
			pal_system_read_ver_info(terminal_information);
			if (terminal_information[1] == 3) {
				CLcdGetInfo(&lcd);
				if (lcd.height > 65) {
					deviceModel = DEVICE_MODEL_S910_COLOR;
					thisDevice.model = DEVICE_MODEL_S910_COLOR;
				}
				else {
					deviceModel = DEVICE_MODEL_S910_MONO;
					thisDevice.model = DEVICE_MODEL_S910_MONO;
				}
			}
		}
		break;

		case 14:
		{
			ST_LCD_INFO lcd;
			memset(&lcd, 0, sizeof(ST_LCD_INFO));
			pal_system_read_ver_info(terminal_information);
			if (terminal_information[1] == 3) {
				CLcdGetInfo(&lcd);
				if (lcd.height > 65) {
					deviceModel = DEVICE_MODEL_S58_COLOR;
					thisDevice.model = DEVICE_MODEL_S58_COLOR;
				}
				else {
					deviceModel = DEVICE_MODEL_S58_MONO;
					thisDevice.model = DEVICE_MODEL_S58_MONO;
				}
			}
		}
		break;

		default:
		{
			deviceModel = DEVICE_MODEL_UNKNOWN;
			thisDevice.model = DEVICE_MODEL_UNKNOWN;
		}
		break;
		}
		//=========================================================================================================================
		(void)font_init();
		screen_arabic_font_initialize();
		printer_arabic_font_initialize();
		//=========================================================================================================================
		if (deviceModel == DEVICE_MODEL_UNKNOWN || thisDevice.model == DEVICE_MODEL_UNKNOWN) {
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("دستگاه ناشناخته", "Unknown Device"));
			return;
		}
		//=========================================================================================================================
	}
	//===========================================================================================================================================
	terminal_config_load_config();
	//===========================================================================================================================================
	keyboard_set_key_beep_status(terminal_config_get_key_beep_status());
	//===========================================================================================================================================
	terminal_config_load_all_shifts();
	//===========================================================================================================================================
	//show_message_box(TR("در حال بارگذاری ...", "Please Wait"),
	//	TR("کد خطا", "System Loading"), MB_LOADING, BOTTOM, NULL);
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"),NULL, MB_LOADING, BOTTOM, NULL);
	//===========================================================================================================================================
	if (terminal_has_business_id()) {
		net_init();
	} else {
		g_sim_card = false;
	}
	display_gif_stop(gif_no);
	//===========================================================================================================================================
	beh_reset_idle();
	//===========================================================================================================================================
	screen_set_back_light(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
	//===========================================================================================================================================
	terminal_config_resume_current_pc_pos_status();
	//===========================================================================================================================================
	//===========================================================================================================================================
	if (terminalConfig.sleep_status == true) {
		timer_start(&sleepTimer);
	}
	timer_start(&backlightTimer);
	timer_start(&sslDisconnectTimer);


	//tms_changeNextDateTimeToSchedule(&local, serialNumber);
	//terminalConfig_setLocalDateTimeToConnectToTms(&local);

	//terminalConfig_debugTime(&local);

	////===========================================================================================================================================
	//switch (thisDevice.hasContactlessReader) {
	//case true:
	//{
	//	unsigned char result = iso14443_openPiccReader();
	//	//communicationPort_usb_int_sendAsDecimal("result of opening picc reader: ", result, ", ");
	//	////result = piccReader_setupParameters('r', piccReaderParameters);
	//	////communicationPort_usb_int_sendAsDecimal("result of setting up parameters picc reader: ", result, ", ");
	//}
	//break;
	//case 0:
	//	break;
	//}
	//===========================================================================================================================================
	//switch (thisDevice.hasContactlessReader) {
	//case true:
	//{
	//	unsigned char result = iso14443_openPiccReader();
	//	////result = piccReader_setupParameters('r', piccReaderParameters);
	//	////communicationPort_usb_int_sendAsDecimal("result of setting up parameters picc reader: ", result, ", ");
	//	
	//	
	//}
	//break;
	//case 0:
	//	break;
	//}
	//===========================================================================================================================================
	if (!terminal_has_business_id()) {
		event_management_detect_time_connect_to_configuration_server(NULL, NULL);
	}
	while (true) {//34 20 43
		//=======================================================================================================================================
		event_management_detect_has_timers_been_timedout(NULL, NULL);
		//=======================================================================================================================================
		event_management_detect_time_to_sending_reverse_transaction(NULL, NULL);
		//=======================================================================================================================================
		event_management_detect_magnetic_card_swipping(NULL, NULL);
		//=======================================================================================================================================
		event_management_detect_pc_pos(NULL, NULL);
		//=======================================================================================================================================
		event_management_detectkey_pressed(NULL, NULL);
		//=======================================================================================================================================
		
		//eventManagement_detectTimeToGettingSharing(NULL, NULL);//commented by Moslehi		
		//eventManagement_detectTimeToGetUpdatingConfigFromManagementCenter(NULL, NULL);//last connecting to tms
		
		//=======================================================================================================================================
		event_management_detect_time_connect_to_configuration_server(NULL, NULL);
		event_management_detect_time_to_download_application(NULL, NULL);
		//if (m_managementCenter.updateStatus) {
		//	bool resultOfConnectingToTms = (terminal_connectToTmsAndDownloadingAndInstalling());
		//	terminal_saveManagement();
		//	terminalConfig_saveFile();
		//}
		//=======================================================================================================================================

		pal_system_idle();
		//=======================================================================================================================================
	}
	//=============================================================================================================================
	beh_uninitialize_device();
	//=============================================================================================================================
	net_cleanup();
	//=========================================================================================================================
}



void beh_initialize_device(void) {
	pal_system_init();
	screen_set_back_light(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
	m_h_main_handle = 0;
	magnetic_card_reader_open();
	printer_open();

	WlSwitchPower(1);
}

void beh_reset_status_bar(void) {
	//==================================================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
		screen_icon_set(SCREEN_ICON_BATTERY, SCREEN_ICON_DISABLE);
	}
	//==================================================================================================================
	{
		unsigned char usig = 5;
		int ret;

		if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
			wifi_is_established_network();
		}
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS && g_sim_card == true) {
			screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
			if (0 == (ret = WlPppCheck())) {
				WlGetSignal(&usig);
			}
			else {
				usig = 5;
				if (ret < 0) {
					WlPppLogin((unsigned char*)terminalConfig.netSetting.gprs.apn, 0, 0, 0x01, 0, 10000);
				}
			}
		}
		screen_icon_set(SCREEN_ICON_SIGNAL, usig == 5 ? SCREEN_ICON_DISABLE : 6 - usig); //sim antenna
	}
	//==================================================================================================================
	screen_icon_set(SCREEN_ICON_LOCK, terminal_check_is_there_any_transaction_for_sending() ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
	//==================================================================================================================
}

void beh_reset_idle(void) {
	terminalConfig.pc_pos_status = false;
	terminal_config_save_file();
	//==================================================================================================================
	keyboard_clear_buffer();
	//==================================================================================================================
	cust_customer_reset();
	//==================================================================================================================
	screen_clear();
	//==================================================================================================================
	bmp_draw_logo();
	//==================================================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
		screen_icon_set(SCREEN_ICON_BATTERY, SCREEN_ICON_DISABLE);
		break;
	}
	//==================================================================================================================
	{
		unsigned char signal = 5;
		switch (terminal_config_get_connection_type()) {
		case CONNECTION_TYPE_WIFI:
			
			wifi_is_established_network();
			
			//if (wifi_isEstablishedNetwork() == false) {
			//	net_Refresh();
			//	wifi_isEstablishedNetwork();
			//}
			break;
		case CONNECTION_TYPE_GPRS:
			if (g_sim_card) {
				
				screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
				int ret;
				if ((ret = WlPppCheck()) == 0) {
					WlGetSignal(&signal);
				}
				else {
					signal = 5;
					if (ret < 0) {
						WlPppLogin((unsigned char*)terminalConfig.netSetting.gprs.apn, 0, 0, 0x01, 0, 10000);
					}
				}
			}
			break;
		case CONNECTION_TYPE_HDLC:
			OnHook();
			break;
		}
		screen_icon_set(SCREEN_ICON_SIGNAL, (signal == 5 ? SCREEN_ICON_DISABLE : 6 - signal)); //sim antenna
	}
	//==================================================================================================================
	screen_icon_set(SCREEN_ICON_LOCK, ((terminal_check_is_there_any_transaction_for_sending() == true) ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE));
	//==================================================================================================================
	magnetic_card_reader_reset();
	//==================================================================================================================
	timer_start(&menuTimer);
	//==================================================================================================================
	i_ImageIndex++;
	//==================================================================================================================
}

void beh_uninitialize_device(void) {
	magnetic_card_reader_close();
	printer_close();
}

void beh_initialize_classes() {
	cust_customer_reset();
}


int _n_alpha_sec = -1;
int event_management_detect_has_timers_been_timedout(char* output_string, char* input_string) {
	i18n_t f;
	(timer_is_timed_out(&menuTimer)) ? (beh_reset_idle()) : (NULL);
	//=======================================================================================================================================
	(terminalConfig.sleep_status && timer_is_timed_out(&sleepTimer)) ? (beh_reset_idle()) : (NULL);
	//=======================================================================================================================================
	switch (timer_is_timed_out(&backlightTimer)) {
	case true:
		switch (deviceModel) {
		case DEVICE_MODEL_S80_COLOR:case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S58_COLOR:case DEVICE_MODEL_S58_MONO:
		case DEVICE_MODEL_S80_COLOR_GPRS:case DEVICE_MODEL_S80_MONO_GPRS:
			break;
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S90_MONO:case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S910_COLOR:case DEVICE_MODEL_S910_MONO:
			screen_set_back_light(SCREEN_BACK_LIGHT_TURN_OFF);
			break;
		}
		b_is_menu_second = true;
		break;
	case false:
		break;
	}
	//=======================================================================================================================================
	switch (terminalConfig.sleep_status && timer_is_timed_out(&sleepTimer)) {
	case true:
		//=========================================================================================================================================
		magnetic_card_reader_close();
		switch (deviceModel) {
		case DEVICE_MODEL_S80_COLOR:case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S58_MONO:case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S80_COLOR_GPRS:case DEVICE_MODEL_S80_MONO_GPRS:
			break;
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S90_MONO:case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S910_COLOR:case DEVICE_MODEL_S910_MONO:
			ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 3, TR("گزارش تغییر شیفت", "System Sleep Msg"), TR("در حال ذخیره انرژی", "System Sleep Msg"), TR("برای شروع کلیدی", "System Sleep Msg"));
			break;
		}
		//============================================================================================================================================
		if (pal_system_sleep(NULL) > 0) {
			LOG_DBG(LOG_MOD_BATTERY, "System was in sleep mode and successfully waked up");
		} else {
			LOG_DBG(LOG_MOD_BATTERY, "System can't go to in sleep mode");
		}
		//============================================================================================================================================
		magnetic_card_reader_open();
		m_force_disconnect = true;
		wl_disconnect();
		timer_start(&sleepTimer);
		timer_start(&backlightTimer);
		//beh_ResetIdle();
		(terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) ?
		(
		//onSleepWifi()
		wifi_power_on_wifi(true, true, true)
		)
		:
		(NULL);
		beh_reset_idle();
		//============================================================================================================================================
		break;
	case false:
		break;
	}
	//===========================================================================================================================================
	return 0;
}

int event_management_detect_time_to_sending_reverse_transaction(char* output_string, char* input_string) {
	if (terminal_check_is_there_any_transaction_for_sending()&&/*(timer_getTimeOut(&transactionReverseTimer) < 30001) &&*/ (timer_is_timed_out(&transactionReverseTimer) == true)) {


		if (terminal_send_the_remaining_transaction(true)) {
			timer_set_time_out(&transactionReverseTimer, 30001);
		}
		else {
			if (timer_get_time_out(&transactionReverseTimer) < 15000) {
				timer_set_time_out(&transactionReverseTimer, (timer_get_time_out(&transactionReverseTimer) * 2));
			}
			else {
				timer_set_time_out(&transactionReverseTimer, 30000);
			}
			timer_start(&transactionReverseTimer);
			//uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
		}
		beh_reset_idle();
	}
	//===========================================================================================================================================
	return 0;
}
//int eventManagement_detectContactlessDevice(char* outputString, char* inputString) {
//	int result = -1;
//	if (thisDevice.hasContactlessReader && ((result = iso14443_openPiccReader()) == 0)) {
//		unsigned char mode = 0;
//		unsigned char* cardType = NULL;
//		unsigned char* serialNumber = NULL;
//		unsigned char* cardLogicalChannel = NULL;
//		unsigned char* detailedError = NULL;
//		if ((result = iso14443_detectPicc(mode, cardType, serialNumber, cardLogicalChannel, detailedError)) == 0) {
//			//screen_setBackLight(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
//			customer_contactLessTransaction();
//		}
//		iso14443_closePiccReader();
//	}
//	//===========================================================================================================================================
//	return (int)result;
//}

int event_management_detect_magnetic_card_swipping(char* output_string, char* input_string) {
	char customer_card_track2[50] = { 0 };
	if (magnetic_card_reader_read_without_waitting(customer_card_track2)) {
		screen_set_back_light(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
		//--------------------------------------------------
		int send_reversal_status = true;
		if (terminal_check_is_there_any_transaction_for_sending()) {
			int i;
			send_reversal_status = false;
			for (i = 0; i < 3; i++) {
				if (terminal_send_the_remaining_transaction(true)) {
					timer_set_time_out(&transactionReverseTimer, 30001);
					transaction_set_ok_last_transaction();
					send_reversal_status = true;
					break;
				}
			}
		}

		//--------------------------------------------------
		if (send_reversal_status) {
			menu_show_customer_menu_after_getting_card_track2(customer_card_track2);
		}
		else {
			magnetic_card_reader_reset();
			timer_start(&transactionReverseTimer);
		}
		//--------------------------------------------------
		memset(customer_card_track2, NULL, sizeof(customer_card_track2));
		if (terminalConfig.sleep_status == true) {
			timer_start(&sleepTimer);
		}
		timer_start(&backlightTimer);
		beh_reset_idle();
	}
	//===========================================================================================================================================
	return 0;
}
int event_management_detect_pc_pos(char* output_string, char* input_string) {

	return 0;
}
int event_management_detectkey_pressed(char* output_string, char* input_string) {
	char key_pressed_by_user = '\0';
	if ((key_pressed_by_user = keyboard_get_key()) != '\0') {
		screen_set_back_light(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
		key_pressed_detect_key(key_pressed_by_user);
		if (terminalConfig.sleep_status == true) {
			timer_start(&sleepTimer);
		}
		timer_start(&backlightTimer);
		beh_reset_idle();
	}
	//===========================================================================================================================================
	return 0;
}
//main function
//2.314 version for p001 changes
int event_management_detect_time_to_getting_sharing(char* o, char* i) { (void)o; (void)i; return 0; }
int event_management_detect_time_to_get_updating_config_from_management_center_1(char* output_string, char* input_string) {
	LOG_DBG(LOG_MOD_TMS, "terminalConfig.configUpdateDateTime: %s", terminalConfig.config_update_date_time);
	if (m_managementCenter.update_status) {
	
		DateTime currentDateTime = { 0 };
		terminal_get_date_time(&currentDateTime);
		char dateTime[12 + 1] = { 0 };
		sprintf(dateTime, "%02d%02d%02d%02d%02d%02d",
			date_time_get_year(&currentDateTime) - 2000,
			date_time_get_month(&currentDateTime),
			date_time_get_day(&currentDateTime),
			date_time_get_hours(&currentDateTime),
			date_time_get_minutes(&currentDateTime),
			date_time_get_second(&currentDateTime));
#ifndef _CFG_TST
		if ((*terminalConfig.config_update_date_time == '\0') || (strcmp(dateTime, terminalConfig.config_update_date_time) >= 0)) {
			bool b_res = terminal_connect_to_tms();
			LOG_DBG(LOG_MOD_TMS, "bRes: %s", string_boolalpha(b_res));
			if (!b_res) {
				char m_day[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

				if ((date_time_get_year(&currentDateTime) % 4) == 0) {
					LOG_MARK(LOG_MOD_TMS);
					m_day[1] = 29;
				}
				LOG_MARK(LOG_MOD_TMS);
				date_time_set_hours(&currentDateTime, date_time_get_hours(&currentDateTime) + 4);//currentDateTime.hour += 4;

				if (date_time_get_hours(&currentDateTime) > 23) {
					date_time_set_hours(&currentDateTime, date_time_get_hours(&currentDateTime) - 24);//currentDateTime.hour -= 24;
					date_time_set_day(&currentDateTime, date_time_get_day(&currentDateTime) + 1);//currentDateTime.day++;
					if (date_time_get_day(&currentDateTime) > m_day[date_time_get_month(&currentDateTime) - 1]) {
						date_time_set_day(&currentDateTime, 1);// currentDateTime.day = 1;
						date_time_set_month(&currentDateTime, date_time_get_month(&currentDateTime) + 1);//currentDateTime.month++;
						if (date_time_get_month(&currentDateTime) > 12) {
							date_time_set_month(&currentDateTime, 1);
							date_time_set_year(&currentDateTime, (date_time_get_year(&currentDateTime)) + 1);//currentDateTime.year++;
						}
					}
				}
				sprintf(terminalConfig.config_update_date_time,
					"%02d%02d%02d%02d%02d%02d",
					date_time_get_year(&currentDateTime) - 2000,
					date_time_get_month(&currentDateTime),
					date_time_get_day(&currentDateTime),
					date_time_get_hours(&currentDateTime),
					date_time_get_minutes(&currentDateTime),
					date_time_get_second(&currentDateTime));
				terminal_config_save_file();
			}
		}
#endif
	}
	//===========================================================================================================================================
	return 0;
}
int event_management_detect_time_to_get_updating_config_from_management_center_2(char* output_string, char* input_string) {
	if (terminal_has_business_id()) {
		DateTime localDateTimeToConnectToTms = { 0 };
		terminal_get_date_time(&localDateTimeToConnectToTms);
		terminal_config_set_local_date_time_to_connect_to_tms(&localDateTimeToConnectToTms);
		terminal_config_save_file();
	}
	if (tms_is_it_time_to_connec_to_tms_for_downloading(terminal_config_get_local_date_time_to_connect_to_tms())) {
		//----------------------------------------------------------------------------------------------------------------------------------------------------		
		bool today_tms_remote_download_status = terminal_connect_to_tms_and_downloading_and_installing();
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		uint8_t serialNumber[32 + 1] = { 0 };
		pal_system_read_sn(serialNumber);
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		DateTime local = { 0 };
		memcpy(&local, terminal_config_get_local_date_time_to_connect_to_tms(), sizeof(local));
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		tms_change_next_date_time_to_schedule(&local, serialNumber, today_tms_remote_download_status);
		terminal_config_set_local_date_time_to_connect_to_tms(&local);
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		terminal_config_save_file();
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		//----------------------------------------------------------------------------------------------------------------------------------------------------
	}
	//===========================================================================================================================================
	return 0;
}
int event_management_detect_time_to_get_updating_config_from_management_center_3(char* output_string, char* input_string) {
	return tms_connect(false);
}
int event_management_detect_time_to_get_updating_config_from_management_center(char* output_string, char* input_string) {
	return tms_connect(false);
}
int event_management_detect_time_connect_to_configuration_server_1(char* output_string, char* input_string) {
	LOG_MARK(LOG_MOD_EVENT);
	//--------------------------------------------------------------------------------------------------------------------
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	bool first_time_status = terminal_config_configuration_server_if_it_is_need_it_should_be_set_date_time();
	//--------------------------------------------------------------------------------------------------------------------
	DateTime currentDateTime = { 0 };
	terminal_get_date_time(&currentDateTime);
	//--------------------------------------------------------------------------------------------------------------------
	if ((result = terminal_config_configuration_server_is_it_time_to_connect(&currentDateTime, first_time_status)) == true) {
		int ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
		terminal_config_save_file();
		terminal_save_management();
		//--------------------------------------------------------------------------------------------------------------------
		m_managementCenter.update_status ? terminal_connect_to_tms_and_downloading_and_installing() : NULL;
		terminal_save_management();
		//--------------------------------------------------------------------------------------------------------------------
		if (terminal_config_get_sub_length_business_id() > 0) {
			management_center m = m_managementCenter;//V2.3.61
			terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
			m_managementCenter = m;//V2.3.61
			//m_managementCenter.updateStatus = false;//V2.3.61
			terminal_config_save_file();//V2.3.61
		}
		if (0) {}
		//=====================================================================================================================
		DateTime dt = (*terminal_config_configuration_server_get_last_connection_date_time());
		date_time_set_day(&dt, date_time_get_day(&dt) + 1);
		terminal_config_configuration_server_set_last_connection_date_time(&dt);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("موجودی گاز مایع خودرویی", "TMS Conneting Tommorow"), TR("زمان اتصال فردا", "TMS Has Been Set"));
		//=====================================================================================================================
		terminal_config_save_file();
		//=====================================================================================================================

		terminal_config_save_file();
		//=====================================================================================================================
		ret ? pal_system_reboot() : NULL;
		//=====================================================================================================================
	}
	return result ? 0 : -1;
}
int event_management_detect_time_connect_to_configuration_server_2(char* output_string, char* input_string) {
	LOG_MARK(LOG_MOD_EVENT);
	//--------------------------------------------------------------------------------------------------------------------
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	DateTime currentDateTime = { 0 };
	terminal_get_date_time(&currentDateTime);
	//--------------------------------------------------------------------------------------------------------------------
	bool first_time_status = terminal_config_configuration_server_is_the_first_time();
	//--------------------------------------------------------------------------------------------------------------------


	//--------------------------------------------------------------------------------------------------------------------
	if (first_time_status
		||
		(result = terminal_config_configuration_server_is_it_time_to_connect(&currentDateTime, first_time_status)) == true) {
		int ret = terminal_connect_to_management(terminal_has_business_id() ? TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID : TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, first_time_status ? true : false);
		terminal_config_save_file();
		terminal_save_management();
		//--------------------------------------------------------------------------------------------------------------------
		//bool resultOfConnectingToTms = (m_managementCenter.updateStatus) ? (terminal_connectToTmsAndDownloadingAndInstalling()) : (false);
		//terminal_saveManagement();
		//--------------------------------------------------------------------------------------------------------------------
		if (terminal_config_get_sub_length_business_id() > 0) {
			management_center m = m_managementCenter;//V2.3.61
			terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
			m_managementCenter = m;//V2.3.61
			//m_managementCenter.updateStatus = false;//V2.3.61
			terminal_config_save_file();//V2.3.61
		}
		if (0) {}
		//=====================================================================================================================
		if (terminal_has_business_id()) {
			DateTime dt = (*terminal_config_configuration_server_get_last_connection_date_time());
			date_time_set_day(&dt, date_time_get_day(&dt) + 1);
			terminal_config_configuration_server_set_last_connection_date_time(&dt);
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("موجودی گاز مایع خودرویی", "TMS Conneting Tommorow"), TR("زمان اتصال فردا", "TMS Has Been Set"));
		}
		//=====================================================================================================================
		terminal_config_save_file();
		//=====================================================================================================================
		ret ? pal_system_reboot() : NULL;
		//=====================================================================================================================
	}
	return result ? 0 : -1;
}
int event_management_detect_time_connect_to_configuration_server_33333333(char* output_string, char* input_string) {
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	DateTime currentDateTime = { 0 };
	terminal_get_date_time(&currentDateTime);
	//--------------------------------------------------------------------------------------------------------------------
	terminal_config_configuration_server_if_it_is_need_it_should_be_set_date_time();
	//--------------------------------------------------------------------------------------------------------------------
	switch (terminal_has_business_id()) {
	case false:
		LOG_MARK(LOG_MOD_EVENT);
		menu_terminal_config_change_business_id();
		LOG_MARK(LOG_MOD_EVENT);
		break;
	case true:
		LOG_MARK(LOG_MOD_EVENT);
		//--------------------------------------------------------------------------------------------------------------------
		bool first_time_status = terminal_config_configuration_server_is_the_first_time();
		LOG_DBG(LOG_MOD_TMS, "firstTimeStatus: %s", string_boolalpha(first_time_status));
		//--------------------------------------------------------------------------------------------------------------------
		if (first_time_status
			||
			(result = terminal_config_configuration_server_is_it_time_to_connect(&currentDateTime, first_time_status)) == true) {
			int ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
			LOG_DBG(LOG_MOD_TMS, "ret: %d", ret);
			terminal_config_save_file();
			terminal_save_management();
			//--------------------------------------------------------------------------------------------------------------------
			//bool resultOfConnectingToTms = (m_managementCenter.updateStatus) ? (terminal_connectToTmsAndDownloadingAndInstalling()) : (false);
			//terminal_saveManagement();
			//--------------------------------------------------------------------------------------------------------------------
			if (terminal_config_get_sub_length_business_id() > 0) {
				management_center m = m_managementCenter;//V2.3.61
				terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminal_config_save_file();//V2.3.61
			}
			if (0) {}
			//=====================================================================================================================
			if (terminal_has_business_id()) {
				DateTime dt = (*terminal_config_configuration_server_get_last_connection_date_time());
				date_time_set_day(&dt, date_time_get_day(&dt) + 1);
				terminal_config_configuration_server_set_last_connection_date_time(&dt);
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("موجودی گاز مایع خودرویی", "TMS Conneting Tommorow"), TR("زمان اتصال فردا", "TMS Has Been Set"));
			}
			//=====================================================================================================================
			terminal_config_save_file();
			//=====================================================================================================================
			ret ? pal_system_reboot() : NULL;
			//=====================================================================================================================
		}
		break;
	}


	return result ? 0 : -1;
}
static unsigned char s_first_boot_selected_conn = 0;

static menu_result first_boot_pick_wifi(void)  { s_first_boot_selected_conn = CONNECTION_TYPE_WIFI; return MENU_EXIT_ALL; }
static menu_result first_boot_pick_gprs(void)  { s_first_boot_selected_conn = CONNECTION_TYPE_GPRS; return MENU_EXIT_ALL; }
static menu_result first_boot_pick_lan(void)   { s_first_boot_selected_conn = CONNECTION_TYPE_LAN;  return MENU_EXIT_ALL; }
static menu_result first_boot_pick_modem(void) { s_first_boot_selected_conn = CONNECTION_TYPE_HDLC; return MENU_EXIT_ALL; }

static bool event_management_run_first_boot_connection_wizard(void) {
	unsigned char term_info[32] = { 0 };
	bool has_modem, hasLan, hasGprs, hasWifi;
	Menu *connMenu;
	net_setting previous_settings;
	bool previous_sim = g_sim_card;
	bool ready = false;

	pal_system_get_term_info(term_info);
	has_modem = (term_info[2]  != 0);
	hasLan   = (term_info[8]  != 0);
	hasGprs  = (term_info[9]  != 0);
	hasWifi  = (term_info[11] != 0);

	LOG_INFO(LOG_MOD_APP, "Network capabilities: wifi=%d gprs=%d ethernet=%d dialup=%d",
	         (int)hasWifi, (int)hasGprs, (int)hasLan, (int)has_modem);

	if (!hasWifi && !hasGprs && !hasLan && !has_modem) {
		LOG_WARN(LOG_MOD_APP, "Network setup unavailable: no supported interface found");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("امکان اتصال شبکه یافت نشد", "No network interface found"));
		return false;
	}

	s_first_boot_selected_conn = 0;
	connMenu = menu_create_i18n(I18N_FA_EN("نوع اتصال را انتخاب کنید", "Select network type"), NULL, NULL);
	if (!connMenu) {
		LOG_ERR(LOG_MOD_APP, "Could not create the network selection menu");
		return false;
	}

	if (hasWifi) menu_add_sub_i18n(connMenu, I18N_FA_EN("وای فای", "Wi-Fi"), first_boot_pick_wifi, NULL);
	if (hasGprs) menu_add_sub_i18n(connMenu, I18N_FA_EN("سیم کارت", "Mobile data (GPRS)"), first_boot_pick_gprs, NULL);
	if (hasLan) menu_add_sub_i18n(connMenu, I18N_FA_EN("شبکه کابلی", "Ethernet (LAN)"), first_boot_pick_lan, NULL);
	if (has_modem) menu_add_sub_i18n(connMenu, I18N_FA_EN("خط تلفن", "Dial-up"), first_boot_pick_modem, NULL);

	ui_show_menu(connMenu);
	menu_destroy_menu(connMenu);
	if (s_first_boot_selected_conn == 0) {
		LOG_INFO(LOG_MOD_APP, "Network setup ended without a network selection");
		return false;
	}

	LOG_INFO(LOG_MOD_APP, "Network selected: %s", net_connection_type_name(s_first_boot_selected_conn));
	previous_settings = terminalConfig.netSetting;
	terminal_config_set_connection_type(s_first_boot_selected_conn);
	switch (s_first_boot_selected_conn) {
	case CONNECTION_TYPE_WIFI:
		ready = ui_get_merchant_host_ip() &&
		        ui_get_merchant_host_port() &&
		        ui_change_connection_ssl() &&
		        merchant_wifi_search();
		break;
	case CONNECTION_TYPE_GPRS:
		if (ui_change_connection_apn() &&
		    ui_get_merchant_host_ip() &&
		    ui_get_merchant_host_port() &&
		    ui_change_connection_ssl()) {
			ready = net_init() == 0;
			if (!ready && g_sim_card) {
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1,
				               TR("اتصال سیم کارت برقرار نشد", "Mobile data setup failed"));
			}
		}
		break;
	case CONNECTION_TYPE_LAN:
		ready = ui_net_setting_lan_change_dhcp();
		if (ready && strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") != 0) {
			ready = ui_net_setting_lan_change_local_ip() &&
			        ui_net_setting_lan_change_subnet_mask_ip() &&
			        ui_net_setting_lan_change_gateway_ip();
		}
		if (ready && ui_net_setting_lan_change_host_ip() &&
		    ui_net_setting_lan_change_port_number() && ui_change_connection_ssl()) {
			ready = net_init() != 0;
			if (!ready) {
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1,
				               TR("اتصال شبکه کابلی برقرار نشد", "Ethernet setup failed"));
			}
		} else {
			ready = false;
		}
		break;
	case CONNECTION_TYPE_HDLC:
		ready = ui_net_setting_hdlc_change_tel_number(1) &&
		        terminalConfig.netSetting.hdlc.telephone_number1[0] != '\0';
		if (ready) {
			terminal_config_set_ssl_status(false);
		}
		break;
	}

	if (!ready) {
		LOG_WARN(LOG_MOD_APP, "Network setup incomplete: network=%s", net_connection_type_name(s_first_boot_selected_conn));
		if (s_first_boot_selected_conn == CONNECTION_TYPE_LAN) {
			DhcpStop();
		}
		terminalConfig.netSetting = previous_settings;
		g_sim_card = previous_sim;
		return false;
	}
	if (s_first_boot_selected_conn != CONNECTION_TYPE_WIFI && !terminal_config_save_file()) {
		LOG_ERR(LOG_MOD_APP, "Could not save network settings");
		terminalConfig.netSetting = previous_settings;
		g_sim_card = previous_sim;
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("ذخیره تنظیمات انجام نشد", "Could not save settings"));
		return false;
	}
	m_force_disconnect = true;
	LOG_INFO(LOG_MOD_APP, "Network setup complete: network=%s",
	         net_connection_type_name(s_first_boot_selected_conn));
	return true;
}

int event_management_detect_time_connect_to_configuration_server(char* output_string, char* input_string) {
	bool result = false;
	//DateTime currentDateTime = { 0 };
	//terminal_getDateTime(&currentDateTime);
	////--------------------------------------------------------------------------------------------------------------------
	//terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
	//--------------------------------------------------------------------------------------------------------------------
	switch (terminal_has_business_id()) {
	case false: {
		static bool s_auto_config_tried = false;
		if (!s_auto_config_tried) {
			s_auto_config_tried = true;
			LOG_INFO(LOG_MOD_APP, "Terminal is unprovisioned; starting network setup");
			if (!event_management_run_first_boot_connection_wizard()) {
				break;
			}
			if (!terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, false)) {
				break;
			}
			terminal_config_configuration_server_set_next_date_time_to_schedule();
			terminal_config_configuration_server_set_need_to_connect_today(false);
			terminal_config_save_file();

		}
		break;
	}
	case true:
		//--------------------------------------------------------------------------------------------------------------------
		bool first_time_status = terminal_config_configuration_server_is_the_first_time();
		if (string_has_content(input_string)) {
			first_time_status = (strcmp(input_string, "{firstTimeStatus: true}") == 0);
		}
		//--------------------------------------------------------------------------------------------------------------------
		DateTime currentDateTime = { 0 };
		terminal_get_date_time(&currentDateTime);
		//terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
		if ((result = terminal_config_configuration_server_is_it_time_to_connect(&currentDateTime, first_time_status)) == true) {
			int ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
			LOG_DBG(LOG_MOD_EVENT, "Scheduled terminal configuration result=%d", ret);
			terminal_config_save_file();
			terminal_save_management();
			//--------------------------------------------------------------------------------------------------------------------
			//bool resultOfConnectingToTms = (m_managementCenter.updateStatus) ? (terminal_connectToTmsAndDownloadingAndInstalling()) : (false);
			//terminal_saveManagement();
			//--------------------------------------------------------------------------------------------------------------------
			if (terminal_config_get_sub_length_business_id() > 0) {
				management_center m = m_managementCenter;//V2.3.61
				ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
				LOG_DBG(LOG_MOD_EVENT, "Scheduled secondary configuration result=%d", ret);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminal_config_save_file();//V2.3.61
			}
			if (0) {}
			//=====================================================================================================================
			if (ret) {
				//DateTime dt = (*terminalConfig_configurationServer_getLastConnectionDateTime());
				//dateTime_setDay(&dt, dateTime_getDay(&dt) + 1);
				//terminalConfig_configurationServer_setLastConnectionDateTime(&dt);
				//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("موجودی گاز مایع خودرویی", "TMS Conneting Tommorow"), TR("زمان اتصال فردا", "TMS Has Been Set"));


				terminal_config_configuration_server_set_next_date_time_to_schedule();
				terminal_config_configuration_server_set_need_to_connect_today(false);
				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("موجودی گاز مایع خودرویی", "TMS Conneting Tommorow"), TR("زمان اتصال فردا", "TMS Has Been Set"));
			}
			//=====================================================================================================================
			terminal_config_save_file();
			//=====================================================================================================================
			ret ? pal_system_reboot() : NULL;
			//=====================================================================================================================
		}
		break;
	}


	return result ? 0 : -1;
}
int event_management_detect_time_to_download_application(char* output_string, char* input_string) {
	//bool resultOfConnectingToTms = (m_managementCenter.updateStatus) ? (terminal_connectToTmsAndDownloadingAndInstalling()) : (false);
	bool result_of_connecting_to_tms = false;
	if (m_managementCenter.update_status) {
		result_of_connecting_to_tms = terminal_connect_to_tms_and_downloading_and_installing();
		LOG_DBG(LOG_MOD_EVENT, "resultOfConnectingToTms: %s", string_boolalpha(result_of_connecting_to_tms));
		terminal_save_management();
		terminal_config_save_file();
	}
	return 0;

	
}


void key_pressed_detect_key(char character) {
	switch (character) {
		//========================================================================================================
	case KEYATM1:
		break;
		//========================================================================================================
	case KEYATM2:
		break;
		//========================================================================================================
	case KEYATM3:
		break;
		//========================================================================================================
	case KEYATM4:
		break;
		//========================================================================================================
	case KEYALPHA: {
		DateTime dateTime = { 0 };
		terminal_get_date_time(&dateTime);
		_n_alpha_sec = date_time_get_second(&dateTime);
	} break;
	//========================================================================================================
	case KBD_MENU:{
		menu_main_menu();
		magnetic_card_reader_read_without_waitting(NULL);
	} break;
	//========================================================================================================
	case KBD_FUNC:
	{
		menu_main_menu();
		magnetic_card_reader_read_without_waitting(NULL);
	}
	break;
	//========================================================================================================
	case KBD_CANCEL:
	{
		ui_show_about();
	}
	break;
	//========================================================================================================
	case KBD_CLEAR:{
		if (terminal_has_business_id() == false) {
			ui_show_terminal_has_no_config();
		}
		else {
		}
	}break;
	//========================================================================================================
	case KEYUP:{
		switch (screen_is_color()) {
		case true:{
			if (menu_check_terminal_password(TR("شیفت غیر فعال میباشد", "Show Transactions"))) {
				report_trans_scroll();
			}
		}break;
		case false:
			break;
		}
	}break;
	case KEYDOWN:{
		switch (screen_is_color()) {
		case true:
		{
			if (menu_check_terminal_password(TR("بر اساس تاریخ", "Merchant Reports Last Transaction"))) {
				 terminal_show_transaction_last();
			}
		}
		break;
		case false:
			break;
		}
	}
	//========================================================================================================
	case KBD_ENTER:
	{
		if (deviceModel == DEVICE_MODEL_D210_COLOR && terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
			wifi_is_established_network();
		}
	}
	break;
	//========================================================================================================
#ifdef _DEBUG_ME
	//case KEY8:
	//{
	//	printer_PrintBarCode("1234567890120500000000", 'L');
	//}
	//break;
#endif
	//========================================================================================================
	case KEY0:
	{
		if (terminal_has_business_id()) {
			if (!net_preconnect(true)) {
				if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
					show_message_box(TR("تغییر خودکار", "Can Not Connect"), NULL, MB_WARRNING, TOP, NULL);
					timer_start(&menuTimer);
					while (!(keyboard_get_key())) {
						if (timer_is_timed_out(&menuTimer)) {
							net_post_disconnect();
						}
						timer_create_delay(100);
						continue;
					}
					net_post_disconnect();
				}
				else if (terminal_config_get_connection_type() != CONNECTION_TYPE_WIFI) {
					ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
				}
				net_post_disconnect();
			}
			else {
				menu_customer_quick_purchase_normal();
			}
		}
	}
	break;
	//========================================================================================================
	case KEY1:
	{
		if (menu_check_manager_dynamic_password(TR("پشتیبان", "Printcnnsettings"))) {
			merchant_print_cnn_settings();
		}
	}
	break;
	//========================================================================================================
	case KEY2:
	{
		if (menu_check_terminal_password(TR("شیفت جدید آغاز شد", "Connection Type"))) {
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S58_COLOR:
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S58_MONO:
			case DEVICE_MODEL_S80_COLOR_GPRS:
			case DEVICE_MODEL_S80_MONO_GPRS:
				screen_clear();
				menu2_manager_connection_type_short_key();
				break;
			}
		}
	}
	break;
	//========================================================================================================
	case KEY3:
	{
		//if (menu_CheckManagerDynamicPassword()) {
		//	terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID , true);
		//	if (terminalConfig.menuStatus[8] == 1) {
		//		terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING , false);
		//		terminalConfig.menuStatus[8] = 0;
		//	}
		//	//added by v.j
		//	terminalConfig_saveFile();
		//}

		if (terminalConfig.menu_status[7] == MENU_STATUS_SPECIAL_SERVICES_ACTIVE) {
		}
	}
	break;
	//========================================================================================================
	case KEY4:
	{
		if (menu_check_terminal_password(TR("تراکنشها", "Merchant Reports"))) {
			menu_transaction_show_reports_menu();
		}
	}
	break;
	//========================================================================================================
	case KEY5:
	{
		if (menu_check_terminal_password(TR("گزارش سرجمع کل", "Merchant Reporttotally Currentdate"))) {
			terminal_show_transaction_totally_current_date();
			//terminal_showTransactionTotally();
		}
	}
	break;
	//========================================================================================================
	case KEY6:
	{
		char nfield[32];
		sprintf(nfield, "%d", TR("تنظیمات اولیه", "Change Merchant"));
		if (menu_check_manager_static_password(nfield)) {
			if (strcmp(nfield, "0852") == 0) {
				menu_test();
				memset(nfield, 0, sizeof(nfield));
			}
			else {
				menu_terminal_config_change_business_id();
			}
		}

	}
	break;
	//========================================================================================================
	case KEY7:
	{
#ifndef RELEASE
#endif
	}
	break;
	//========================================================================================================
	case KEY8:{
#ifndef RELEASE
		pal_system_reboot();
#endif
	} break;
	//========================================================================================================
	case KEY9:
	{
	}
	break;
	//========================================================================================================	
	}
}

void beh_feed_paper(void) {
	printer_feed_paper();
}

void beh_reset_menu(void) {
	static bool Index = false;
	Index = !Index;
	screen_clear();
	beh_show_menu(Index);
}

void beh_show_menu(bool Index) {
	static bool last_index = -1;
	timer_start(&menuTimer);

	if (last_index == Index)
		return;
	last_index = Index;


	if (Index) {
		bmp_draw_logo();
	}
	else {
		bmp_draw_logo();
		// ui_showMenuSecond();
	}
}

void beh_showmenu_card() {
	timer_start(&menuTimer);
	ui_show_menu_second();
}
int on_sleep_wifi(void) {
	

	
	int i_ret = false;
	
	wifi_connection_config s_wifi_conn;
	ST_WIFI_AP aps;
	ST_WIFI_PARAM WifiParam;
	uchar wifiKey[64] = { 0 };

	memset((void*)&s_wifi_conn, 0, sizeof(wifi_connection_config));
	memset((void*)&aps, 0, sizeof(ST_WIFI_AP));
	memset(&WifiParam, 0, sizeof(WifiParam));

	WifiClose();
	i_ret = WifiOpen();
	LOG_DBG(LOG_MOD_WIFI, "onSleepWifi() 1, iRet: %d", i_ret);



	wifi_get_wifi_connection_config(&s_wifi_conn);
	strcpy((char*)aps.Ssid, s_wifi_conn.ssid);

	if (strlen((char*)aps.Ssid) == 0) {
		show_message_box(TR("در حال اتصال به وای فای", "Can Not Connect WiFi"), NULL, NULL, BOTTOM, DIALOG_SHOW_SLEEP);
		WifiClose();
		return false;
	}

	aps.SecMode = s_wifi_conn.secure_mode_status;
	strcpy((char*)wifiKey, s_wifi_conn.password);

	WifiParam.DhcpEnable = 1;

	if (aps.SecMode == WLAN_SEC_WEP) {
		strcpy((char*)WifiParam.Wep.Key[WifiParam.Wep.Idx], (char*)wifiKey);
	}
	else if (aps.SecMode != WLAN_SEC_UNSEC) {
		strcpy((char*)WifiParam.Wpa, (char*)wifiKey);
	}

	i_ret = WifiConnect(&aps, &WifiParam);
	LOG_DBG(LOG_MOD_WIFI, "onSleepWifi() 2, iRet: %d", i_ret);
	if (i_ret != SUCCESSFULL) {
		show_message_box(TR("در حال اتصال به وای فای", "Can Not Connect WiFi"), NULL, NULL, BOTTOM, DIALOG_SHOW_SLEEP);
		WifiClose();
		return false;
	}
	//=============================================================================================================================================
	i_ret = -1;
	int sig_level = 0;
	while (i_ret <= 0) {
		i_ret = WifiCheck(&aps);
		if (i_ret > 0) {
			sig_level = i_ret;
			break;
		}
		if (i_ret == 0) {
			screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_ENABLE);
		}
	}
	screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)(sig_level));
	//=============================================================================================================================================
	return true;
}



