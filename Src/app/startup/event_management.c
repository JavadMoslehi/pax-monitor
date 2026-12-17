#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"
unsigned long m_h_main_handle = 0;
#include "app/startup/event_management.h"
#include "hps/memory/hps_memory.h"
#include "pal/monitor/pal_system.h"
#include "pal/monitor/pal_timer.h"
//=============================================================================================================================================

#include "app/base/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "hal/ui/hal_display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "hal/storage/hal_storage.h"
#include "app/menu/menu.h"
#include "app/menu/app_menu.h"
#include "app/customer/customer.h"
#include "app/ui/app_ui.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"

#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/net/hal_net.h"
#include "pal/net/pal_wifi.h"
#include "app/ui/utility.h"
#include "pal/net/pal_wireless.h"
#include "hal/card/hal_smart.h"
#include "app/terminal/terminal.h"
//=================================================================================================================================

//=================================================================================================================================
//===============================================================================================================================
bool b_is_menu_second;

static bool event_management_initialize(void) {
#ifndef RELEASE
	LOG_INIT();
	LOG_INFO(LOG_MOD_APP, "Application boot: USB debug logging enabled");
#endif
	timer_initialize_timers();
	m_auto_change_connection = false;
	m_force_disconnect = false;
	b_is_menu_second = false;

	beh_initialize_device();
	beh_initialize_classes();
	hal_hw_spec_detect_device();
	LOG_INFO(LOG_MOD_APP, "Terminal detected: model=%u contact_reader=%u contactless_reader=%u",
	         (unsigned int)g_device_model, (unsigned int)g_device.has_contact_reader,
	         (unsigned int)g_device.has_contactless_reader);

	(void)font_init();
	screen_arabic_font_initialize();
	printer_arabic_font_initialize();
	if (g_device_model == DEVICE_MODEL_UNKNOWN) {
		LOG_ERR(LOG_MOD_APP, "Terminal model is unsupported");
		ui_show_dialog_text(DIALOG_SHOW_ANY_KEY, TR("مدل دستگاه شناسایی نشد", "Terminal model not recognized"), UI_DIALOG_END); //ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("مدل دستگاه شناسایی نشد", "Terminal model not recognized"));
		return false;
	}

	terminal_config_load_config();
    /* Start association while the boot notice and shift records are loaded. */
    if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI &&
        g_terminal_network_settings.wifi.ssid[0] != '\0') {
        (void)pal_wifi_poll_saved_link();
    }
#ifndef RELEASE
	ui_show_boot_debug_notice();
#endif
	keyboard_set_key_beep_status(terminal_config_get_key_beep_status());
	terminal_config_load_all_shifts();
	return true;
}

static bool event_management_has_saved_network(void) {
	const network_settings_t *settings = &g_terminal_network_settings;

	switch (settings->connection_type) {
	case CONNECTION_TYPE_WIFI:
		/* Earlier versions already saved the SSID and credentials. */
		return settings->wifi.ssid[0] != '\0';
	case CONNECTION_TYPE_HDLC:
		return settings->hdlc.telephone_number1[0] != '\0';
	case CONNECTION_TYPE_GPRS:
	case CONNECTION_TYPE_LAN:
		return settings->gprs.saved_setup_type == settings->connection_type;
	default:
		return false;
	}
}

static void event_management_start_runtime(void) {
	const bool initialize_network = terminal_has_business_id() || event_management_has_saved_network();

	LOG_INFO(LOG_MOD_EVENT, "Boot network=%s pending=%d",
             terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS ? "gprs" :
             terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI ? "wifi" : "other",
             (int)terminal_has_pending_transactions());
    if (initialize_network && terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
        if (terminal_is_provisioned()) {
            int loading = show_message_box(TR("در حال آماده سازی دستگاه", "Starting terminal"),
                                           NULL, MB_LOADING, BOTTOM, DIALOG_SHOW_NO_SLEEP);
            wl_start_saved();
            (void)wl_wait_ready();
            if (loading >= 0) display_gif_stop(loading);
        } else (void)terminal_prepare_mobile_data();
	} else {
		int loading = show_message_box(TR("در حال آماده سازی دستگاه", "Starting terminal"),
		                               NULL, MB_LOADING, BOTTOM, DIALOG_SHOW_NO_SLEEP);
		if (initialize_network) {
			(void)net_init();
		}
		if (loading >= 0) {
			display_gif_stop(loading);
		}
	}

	beh_reset_idle();
	screen_set_back_light(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
	if (g_terminal_sleep_status) {
		timer_start(&g_sleep_timer);
	}
	timer_start(&g_backlight_timer);
	timer_start(&g_ssl_disconnect_timer);

	if (!terminal_is_provisioned()) {
		//LOG_INFO(LOG_MOD_EVENT, "before");
		event_management_check_configuration(NULL, NULL);
		//LOG_INFO(LOG_MOD_EVENT, "after");
	}
}
static bool update_connection_status(const uint8_t connection) {
	bool ready = true;
	//static bool notified;
	//static uint32_t last_mobile_status_ms;
	//if (connection == CONNECTION_TYPE_WIFI) {
	//	pal_wifi_poll_saved_link();
	//}
	//else if (connection == CONNECTION_TYPE_GPRS && (terminal_has_business_id() || event_management_has_saved_network())) {
	//	const uint32_t now = pal_timer_get_count();
	//	ready = wl_poll_saved();
	//	if (wl_last_init_error() == 0) {
	//		notified = false;
	//	}
	//	if (!ready && wl_last_init_error() != 0) {
	//		if (!notified) {
	//			notified = true;
	//			screen_icon_set(SCREEN_ICON_SIGNAL, SCREEN_ICON_DISABLE);
	//			ui_show_dialog(DIALOG_SHOW_SLEEP,
	//				2,
	//				TR("راه‌اندازی سیم‌کارت ناموفق بود", "SIM setup failed"),
	//				TR("تنظیمات شبکه را بررسی کنید", "Check network settings"));
	//		}
	//	}
	//	if ((uint32_t)(now - last_mobile_status_ms) >= 1000u) {
	//		last_mobile_status_ms = now;
	//		terminal_refresh_mobile_data_icon();
	//	}
	//}
	switch (connection) {
	case CONNECTION_TYPE_WIFI:
		pal_wifi_poll_saved_link();
		break;
	case CONNECTION_TYPE_GPRS: {
		const uint32_t now = pal_timer_get_count();
		ready = wl_poll_saved();
	} break;
	default:
		break;
	}
	event_management_check_timers(NULL, NULL);
	return ready;
}
static void event_management_poll_once(void) {
	if (update_connection_status(terminal_config_get_connection_type())) {
		event_management_check_pending_reversal(NULL, NULL);
	}
	event_management_poll_magstripe(NULL, NULL);
	event_management_poll_keyboard(NULL, NULL);
#if TERMINAL_PERIODIC_CONFIG_ENABLED
    event_management_check_configuration(NULL, NULL);
#else
    if (!terminal_is_provisioned())
        event_management_check_configuration(NULL, NULL);
#endif
	event_management_check_application_download(NULL, NULL);
	pal_system_idle();
}

void event_management_manage_all_events(void) {
	if (!event_management_initialize()) {
		LOG_INFO(LOG_MOD_EVENT, "Event initializing failed");
		return;
	}
	#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    LOG_INFO(LOG_MOD_EVENT, "Support menu v3: followup_tests=1");
#else
    LOG_INFO(LOG_MOD_EVENT, "Support menu v3: followup_tests=0");
#endif
    LOG_INFO(LOG_MOD_EVENT, "Startup policy v2: periodic_config=%d ids=%d keys=%d",
             (int)TERMINAL_PERIODIC_CONFIG_ENABLED, (int)terminal_has_business_id(),
             (int)terminal_config_has_working_keys());
	event_management_start_runtime();
	if (terminal_has_pending_transactions()) {
        timer_set_time_out(&transactionReverseTimer, 5 SECONDS);
        timer_start(&transactionReverseTimer);
    }
    LOG_INFO(LOG_MOD_EVENT, "Event loop started");
	while (true) {
		event_management_poll_once();
	}
}

void beh_initialize_device(void) {
	pal_system_init();
	screen_set_back_light(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
	m_h_main_handle = 0;
	magnetic_card_reader_open();
	printer_open();

	pal_net_cellular_power(1);
}

void beh_reset_status_bar(void) {
	switch (g_device_model) {
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
		screen_icon_set(SCREEN_ICON_BATTERY, SCREEN_ICON_DISABLE);
		break;
	}
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		wifi_is_established_network();
	}
	terminal_refresh_mobile_data_icon();
	screen_icon_set(SCREEN_ICON_LOCK, terminal_has_pending_transactions() ?
	                SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
}

void beh_reset_idle(void) {
	terminal_config_save_file();
	//==================================================================================================================
	keyboard_clear_buffer();
	//==================================================================================================================
	cust_customer_reset();
	//==================================================================================================================
	screen_clear();
	//==================================================================================================================
	ui_show_idle_screen();
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
		pal_net_modem_hangup();
	}
	beh_reset_status_bar();
	magnetic_card_reader_reset();
	//==================================================================================================================
	timer_start(&g_menu_timer);
	//==================================================================================================================
	ui_advance_idle_frame();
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
int event_management_check_timers(char* output_string, char* input_string) {
	i18n_t f;
	(timer_is_timed_out(&g_menu_timer)) ? (beh_reset_idle()) : (NULL);
	//=======================================================================================================================================
	(g_terminal_sleep_status && timer_is_timed_out(&g_sleep_timer)) ? (beh_reset_idle()) : (NULL);
	//=======================================================================================================================================
	switch (timer_is_timed_out(&g_backlight_timer)) {
	case true:
		switch (g_device_model) {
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
	switch (g_terminal_sleep_status && timer_is_timed_out(&g_sleep_timer)) {
	case true:
		//=========================================================================================================================================
		magnetic_card_reader_close();
		switch (g_device_model) {
		case DEVICE_MODEL_S80_COLOR:case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S58_MONO:case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S80_COLOR_GPRS:case DEVICE_MODEL_S80_MONO_GPRS:
			break;
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S90_MONO:case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S910_COLOR:case DEVICE_MODEL_S910_MONO:
			ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 3, TR("حالت خواب", "Sleep mode"), TR("در حال صرفه جویی انرژی", "Saving power"), TR("کلیدی را فشار دهید", "Press any key to wake"));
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
		timer_start(&g_sleep_timer);
		timer_start(&g_backlight_timer);
		//beh_ResetIdle();
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
			pal_wifi_poll_saved_link();
		}
		beh_reset_idle();
		//============================================================================================================================================
		break;
	case false:
		break;
	}
	//===========================================================================================================================================
	return 0;
}

int event_management_check_pending_reversal(char* output_string, char* input_string) {
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    if (terminal_config_debug_hold_active()) return 0;
#endif
    if (terminal_has_pending_transactions()&&/*(timer_getTimeOut(&transactionReverseTimer) < 30001) &&*/ (timer_is_timed_out(&transactionReverseTimer) == true)) {


		if (terminal_send_the_remaining_transaction(true)) {
			timer_set_time_out(&transactionReverseTimer, 5 SECONDS);
		}
		else {
			const unsigned short ticks = timer_get_time_out(&transactionReverseTimer);
            const unsigned short retry = ticks < (5 SECONDS) ? (5 SECONDS)
                : (ticks >= (15 SECONDS) ? (30 SECONDS) : (unsigned short)(ticks * 2u));
            timer_set_time_out(&transactionReverseTimer, retry);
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

int event_management_poll_magstripe(char* output_string, char* input_string) {
	hps_cstr_define(customer_card_track2, 49);
	if (magnetic_card_reader_try_read(customer_card_track2)) {
		screen_set_back_light(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
		//--------------------------------------------------
		int send_reversal_status = true;
		if (terminal_has_pending_transactions()) {
			int i;
			send_reversal_status = false;
			for (i = 0; i < 3; i++) {
				if (terminal_send_the_remaining_transaction(true)) {
					timer_set_time_out(&transactionReverseTimer, 5 SECONDS);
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
		hps_zero_obj(customer_card_track2);
		if (g_terminal_sleep_status == true) {
			timer_start(&g_sleep_timer);
		}
		timer_start(&g_backlight_timer);
		beh_reset_idle();
	}
	//===========================================================================================================================================
	return 0;
}
int event_management_poll_keyboard(char* output_string, char* input_string) {
	char key_pressed_by_user = '\0';
	if ((key_pressed_by_user = keyboard_get_key()) != '\0') {
		screen_set_back_light(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
		key_pressed_detect_key(key_pressed_by_user);
		if (g_terminal_sleep_status == true) {
			timer_start(&g_sleep_timer);
		}
		timer_start(&g_backlight_timer);
		beh_reset_idle();
	}
	//===========================================================================================================================================
	return 0;
}
//main function
//2.314 version for p001 changes
int event_management_detect_time_to_getting_sharing(char* o, char* i) { (void)o; (void)i; return 0; }
int event_management_detect_time_to_get_updating_config_from_management_center_1(char* output_string, char* input_string) {
	LOG_DBG(LOG_MOD_TMS, "terminalConfig.configUpdateDateTime: %s", g_terminal_config_update_date_time);
	if (g_tms_update_pending) {
	
		hps_datetime_t current_date_time = { 0 };
		terminal_get_date_time(&current_date_time);
		hps_cstr_define(dateTime, 12);
		hps_cstr_format(dateTime, sizeof(dateTime), "%02d%02d%02d%02d%02d%02d",
			date_time_get_year(&current_date_time) - 2000,
			date_time_get_month(&current_date_time),
			date_time_get_day(&current_date_time),
			date_time_get_hours(&current_date_time),
			date_time_get_minutes(&current_date_time),
			date_time_get_second(&current_date_time));
#ifndef _CFG_TST
		if ((*g_terminal_config_update_date_time == '\0') || (hps_cstr_compare(dateTime, g_terminal_config_update_date_time) >= 0)) {
			bool b_res = terminal_connect_to_tms();
			LOG_DBG(LOG_MOD_TMS, "bRes: %s", string_boolalpha(b_res));
			if (!b_res) {
				char m_day[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

				if ((date_time_get_year(&current_date_time) % 4) == 0) {
					LOG_MARK(LOG_MOD_TMS);
					m_day[1] = 29;
				}
				LOG_MARK(LOG_MOD_TMS);
				date_time_set_hours(&current_date_time, date_time_get_hours(&current_date_time) + 4);//currentDateTime.hour += 4;

				if (date_time_get_hours(&current_date_time) > 23) {
					date_time_set_hours(&current_date_time, date_time_get_hours(&current_date_time) - 24);//currentDateTime.hour -= 24;
					date_time_set_day(&current_date_time, date_time_get_day(&current_date_time) + 1);//currentDateTime.day++;
					if (date_time_get_day(&current_date_time) > m_day[date_time_get_month(&current_date_time) - 1]) {
						date_time_set_day(&current_date_time, 1);// currentDateTime.day = 1;
						date_time_set_month(&current_date_time, date_time_get_month(&current_date_time) + 1);//currentDateTime.month++;
						if (date_time_get_month(&current_date_time) > 12) {
							date_time_set_month(&current_date_time, 1);
							date_time_set_year(&current_date_time, (date_time_get_year(&current_date_time)) + 1);//currentDateTime.year++;
						}
					}
				}
				hps_cstr_format(g_terminal_config_update_date_time, sizeof(g_terminal_config_update_date_time),
					"%02d%02d%02d%02d%02d%02d",
					date_time_get_year(&current_date_time) - 2000,
					date_time_get_month(&current_date_time),
					date_time_get_day(&current_date_time),
					date_time_get_hours(&current_date_time),
					date_time_get_minutes(&current_date_time),
					date_time_get_second(&current_date_time));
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
		hps_datetime_t scheduled_download_time = { 0 };
		terminal_get_date_time(&scheduled_download_time);
		terminal_config_set_local_date_time_to_connect_to_tms(&scheduled_download_time);
		terminal_config_save_file();
	}
	if (tms_is_download_due(terminal_config_get_local_date_time_to_connect_to_tms())) {
		//----------------------------------------------------------------------------------------------------------------------------------------------------		
		bool today_tms_remote_download_status = terminal_connect_to_tms_and_downloading_and_installing();
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		hps_cstr_bytes_field(serial_number, uint8_t, 32) = { 0 };
		pal_system_read_sn(serial_number);
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		hps_datetime_t local = { 0 };
		hps_copy_obj(local, *terminal_config_get_local_date_time_to_connect_to_tms());
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		tms_schedule_next_download(&local, serial_number, today_tms_remote_download_status);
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
    if (!TERMINAL_PERIODIC_CONFIG_ENABLED) return -1;
	LOG_MARK(LOG_MOD_EVENT);
	//--------------------------------------------------------------------------------------------------------------------
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	bool first_time_status = terminal_config_configuration_server_if_it_is_need_it_should_be_set_date_time();
	//--------------------------------------------------------------------------------------------------------------------
	hps_datetime_t current_date_time = { 0 };
	terminal_get_date_time(&current_date_time);
	//--------------------------------------------------------------------------------------------------------------------
	if ((result = terminal_config_configuration_server_is_it_time_to_connect(&current_date_time, first_time_status)) == true) {
		int ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
		terminal_config_save_file();
		terminal_save_management();
		//--------------------------------------------------------------------------------------------------------------------
		g_tms_update_pending ? terminal_connect_to_tms_and_downloading_and_installing() : NULL;
		terminal_save_management();
		//--------------------------------------------------------------------------------------------------------------------
		if (terminal_config_get_sub_length_business_id() > 0) {

			terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);

			terminal_config_save_file();//V2.3.61
		}
		//=====================================================================================================================
		hps_datetime_t dt = (*terminal_config_configuration_server_get_last_connection_date_time());
		date_time_set_day(&dt, date_time_get_day(&dt) + 1);
		terminal_config_configuration_server_set_last_connection_date_time(&dt);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("اتصال بعدی فردا است", "Next TMS connection tomorrow"), TR("زمان اتصال فردا", "TMS Has Been Set"));
		//=====================================================================================================================
		terminal_config_save_file();
		//=====================================================================================================================

		terminal_config_save_file();
		//=====================================================================================================================
		if (ret) { pal_system_reboot(); }
		//=====================================================================================================================
	}
	return result ? 0 : -1;
}
int event_management_detect_time_connect_to_configuration_server_2(char* output_string, char* input_string) {
    if (!TERMINAL_PERIODIC_CONFIG_ENABLED) return -1;
	LOG_MARK(LOG_MOD_EVENT);
	//--------------------------------------------------------------------------------------------------------------------
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	hps_datetime_t current_date_time = { 0 };
	terminal_get_date_time(&current_date_time);
	//--------------------------------------------------------------------------------------------------------------------
	bool first_time_status = terminal_config_configuration_server_is_the_first_time();
	//--------------------------------------------------------------------------------------------------------------------


	//--------------------------------------------------------------------------------------------------------------------
	if (first_time_status
		||
		(result = terminal_config_configuration_server_is_it_time_to_connect(&current_date_time, first_time_status)) == true) {
		int ret = terminal_connect_to_management(terminal_has_business_id() ? TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID : TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, first_time_status ? true : false);
		terminal_config_save_file();
		terminal_save_management();
		//--------------------------------------------------------------------------------------------------------------------
		//terminal_saveManagement();
		//--------------------------------------------------------------------------------------------------------------------
		if (terminal_config_get_sub_length_business_id() > 0) {

			terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);

			terminal_config_save_file();//V2.3.61
		}
		//=====================================================================================================================
		if (terminal_has_business_id()) {
			hps_datetime_t dt = (*terminal_config_configuration_server_get_last_connection_date_time());
			date_time_set_day(&dt, date_time_get_day(&dt) + 1);
			terminal_config_configuration_server_set_last_connection_date_time(&dt);
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("اتصال بعدی فردا است", "Next TMS connection tomorrow"), TR("زمان اتصال فردا", "TMS Has Been Set"));
		}
		//=====================================================================================================================
		terminal_config_save_file();
		//=====================================================================================================================
		if (ret) { pal_system_reboot(); }
		//=====================================================================================================================
	}
	return result ? 0 : -1;
}
int event_management_detect_time_connect_to_configuration_server_33333333(char* output_string, char* input_string) {
    if (!TERMINAL_PERIODIC_CONFIG_ENABLED) return -1;
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	hps_datetime_t current_date_time = { 0 };
	terminal_get_date_time(&current_date_time);
	//--------------------------------------------------------------------------------------------------------------------
	terminal_config_configuration_server_if_it_is_need_it_should_be_set_date_time();
	//--------------------------------------------------------------------------------------------------------------------
	switch (terminal_is_provisioned()) {
	case false:
		LOG_MARK(LOG_MOD_EVENT);
		menu_terminal_config_change_business_id(NULL, 0u);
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
			(result = terminal_config_configuration_server_is_it_time_to_connect(&current_date_time, first_time_status)) == true) {
			int ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
			LOG_DBG(LOG_MOD_TMS, "ret: %d", ret);
			terminal_config_save_file();
			terminal_save_management();
			//--------------------------------------------------------------------------------------------------------------------
			//terminal_saveManagement();
			//--------------------------------------------------------------------------------------------------------------------
			if (terminal_config_get_sub_length_business_id() > 0) {

				terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);

				terminal_config_save_file();//V2.3.61
			}
			//=====================================================================================================================
			if (terminal_has_business_id()) {
				hps_datetime_t dt = (*terminal_config_configuration_server_get_last_connection_date_time());
				date_time_set_day(&dt, date_time_get_day(&dt) + 1);
				terminal_config_configuration_server_set_last_connection_date_time(&dt);
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("اتصال بعدی فردا است", "Next TMS connection tomorrow"), TR("زمان اتصال فردا", "TMS Has Been Set"));
			}
			//=====================================================================================================================
			terminal_config_save_file();
			//=====================================================================================================================
			if (ret) { pal_system_reboot(); }
			//=====================================================================================================================
		}
		break;
	}


	return result ? 0 : -1;
}
static menu_result first_boot_select(void *obj, size_t size, unsigned char network)
{
    if (!obj || size != sizeof(unsigned char)) return MENU_STAY;
    *(unsigned char *)obj = network;
    return MENU_EXIT_ALL;
}
static menu_result first_boot_pick_wifi(void *obj, size_t size)
{
    return first_boot_select(obj, size, CONNECTION_TYPE_WIFI);
}
static menu_result first_boot_pick_gprs(void *obj, size_t size)
{
    return first_boot_select(obj, size, CONNECTION_TYPE_GPRS);
}
static menu_result first_boot_pick_lan(void *obj, size_t size)
{
    return first_boot_select(obj, size, CONNECTION_TYPE_LAN);
}
static menu_result first_boot_pick_modem(void *obj, size_t size)
{
    return first_boot_select(obj, size, CONNECTION_TYPE_HDLC);
}


static bool event_management_setup_first_boot_mobile_data(void)
{
	if (!menu_apn_choose()) {
		LOG_INFO(LOG_MOD_APP, "Mobile data setup ended without APN selection");
		return false;
	}
	if (!ui_get_merchant_host_ip() || !ui_get_merchant_host_port() ||
	    !ui_change_connection_ssl()) {
		return false;
	}
	return terminal_prepare_mobile_data() == 0;
}

static bool event_management_run_first_boot_connection_wizard(void) {
	bool has_modem, hasLan, hasGprs, hasWifi;
	Menu *connMenu;
    unsigned char selected_network = 0u;
	network_settings_t previous_settings;
	int previous_route = pal_net_get_route();
	bool ready = false;

	pal_terminal_capabilities_t term_info = pal_system_get_capabilities(NULL);
	has_modem = (term_info.has_modem);
	hasLan   = (term_info.has_ethernet);
	hasGprs  = (term_info.has_cellular);
	hasWifi  = (term_info.has_wifi);

	LOG_INFO(LOG_MOD_APP, "Network capabilities: wifi=%d gprs=%d ethernet=%d dialup=%d",
	         (int)hasWifi, (int)hasGprs, (int)hasLan, (int)has_modem);

	if (!hasWifi && !hasGprs && !hasLan && !has_modem) {
		LOG_WARN(LOG_MOD_APP, "Network setup unavailable: no supported interface found");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("امکان اتصال شبکه یافت نشد", "No network interface found"));
		return false;
	}

	connMenu = menu_create_i18n(I18N_FA_EN("نوع اتصال را انتخاب کنید", "Select network type"), NULL, NULL, 0u, NULL, NULL, 0u);
	if (!connMenu) {
		LOG_ERR(LOG_MOD_APP, "Could not create the network selection menu");
		return false;
	}

	if (hasWifi) menu_add_sub_i18n(connMenu, I18N_FA_EN("وای فای", "Wi-Fi"), first_boot_pick_wifi, &selected_network, sizeof(selected_network), NULL, NULL, 0u);
	if (hasGprs) menu_add_sub_i18n(connMenu, I18N_FA_EN("سیم کارت", "Mobile data (GPRS)"), first_boot_pick_gprs, &selected_network, sizeof(selected_network), NULL, NULL, 0u);
	if (hasLan) menu_add_sub_i18n(connMenu, I18N_FA_EN("شبکه کابلی", "Ethernet (LAN)"), first_boot_pick_lan, &selected_network, sizeof(selected_network), NULL, NULL, 0u);
	if (has_modem) menu_add_sub_i18n(connMenu, I18N_FA_EN("خط تلفن", "Dial-up"), first_boot_pick_modem, &selected_network, sizeof(selected_network), NULL, NULL, 0u);

    ui_show_menu(connMenu);
	menu_destroy_menu(connMenu);
	if (selected_network == 0) {
		LOG_INFO(LOG_MOD_APP, "Network setup ended without a network selection");
		return false;
	}

	LOG_INFO(LOG_MOD_APP, "Network selected: %s", net_connection_type_name(selected_network));
	previous_settings = g_terminal_network_settings;
	terminal_config_set_connection_type(selected_network);
	switch (selected_network) {
	case CONNECTION_TYPE_WIFI:
		ready = ui_get_merchant_host_ip() &&
		        ui_get_merchant_host_port() &&
		        ui_change_connection_ssl() &&
		        merchant_wifi_search();
		break;
	case CONNECTION_TYPE_GPRS:
		ready = event_management_setup_first_boot_mobile_data();
		break;
	case CONNECTION_TYPE_LAN:
		ready = ui_net_setting_lan_change_dhcp();
		if (ready && hps_cstr_compare(g_terminal_network_settings.lan.sub_network_mask, "255.255.255.255") != 0) {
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
		        g_terminal_network_settings.hdlc.telephone_number1[0] != '\0';
		if (ready) {
			terminal_config_set_ssl_status(false);
		}
		break;
	}

	if (!ready) {
		LOG_WARN(LOG_MOD_APP, "Network setup incomplete: network=%s", net_connection_type_name(selected_network));
		if (selected_network == CONNECTION_TYPE_LAN) {
			pal_net_dhcp_stop();
		}
		g_terminal_network_settings = previous_settings;
		if (previous_route >= 0) {
			(void)pal_net_set_route(previous_route);
		}
		return false;
	}
	/* The Wi-Fi setup callback already persisted the selected type and credentials. */
	if (selected_network != CONNECTION_TYPE_WIFI) {
		g_terminal_network_settings.gprs.saved_setup_type = selected_network;
	}
	if (selected_network != CONNECTION_TYPE_WIFI && !terminal_config_save_network()) {
		LOG_WARN(LOG_MOD_APP, "Network is ready but settings could not be saved");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("شبکه آماده است ولی تنظیمات ذخیره نشد", "Network ready, but settings could not be saved"));
	}
	m_force_disconnect = true;
	LOG_INFO(LOG_MOD_APP, "Network setup complete: network=%s",
	         net_connection_type_name(selected_network));
	return true;
}

int event_management_check_configuration(char* output_string, char* input_string) {
	bool result = false;
    const bool manual = input_string &&
        hps_cstr_compare(input_string, "{firstTimeStatus: true}") == 0;
    (void)output_string;
	//hps_datetime_t currentDateTime = { 0 };
	//terminal_getDateTime(&currentDateTime);
	////--------------------------------------------------------------------------------------------------------------------
	//terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
	//--------------------------------------------------------------------------------------------------------------------
	switch (terminal_is_provisioned()) {
	case false: {
		static bool s_auto_config_tried = false;
		if (manual || !s_auto_config_tried) {
			if (!event_management_has_saved_network()) {
				s_auto_config_tried = true;
				LOG_INFO(LOG_MOD_APP, "Terminal is unprovisioned; starting network setup");
				bool setup_ok = event_management_run_first_boot_connection_wizard();
                if (!setup_ok && wl_last_init_error() != 0 &&
                    ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("انتخاب دوباره شبکه؟", "Choose network again?"),
                                   TR("تایید برای انتخاب", "Enter to select"))) {
                    setup_ok = event_management_run_first_boot_connection_wizard();
                }
                if (!setup_ok) break;
			} else {
				if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI && pal_wifi_poll_saved_link() != SUCCESSFULL) {
					//LOG_INFO(LOG_MOD_APP, "break");
					break;
				}
				s_auto_config_tried = true;
				LOG_INFO(LOG_MOD_APP, "Terminal is unprovisioned; using saved network settings");
			}
            if (!terminal_connect_to_management(terminal_has_business_id()
                    ? TERMINAL_CONFIG_GET_KEYS_ONLY
                    : TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, false)) {
				LOG_INFO(LOG_MOD_APP, "Automatic setup stopped");
                beh_reset_idle();
                break;
			}
			terminal_config_configuration_server_set_next_date_time_to_schedule();
			terminal_config_configuration_server_set_need_to_connect_today(false);
			terminal_config_save_file();
			result = true;
		}
		break;
	}
	case true: {
		//--------------------------------------------------------------------------------------------------------------------
		/* Neither a zero timestamp nor a date change triggers onboarding. */
        if (!manual && !TERMINAL_PERIODIC_CONFIG_ENABLED) return -1;
        bool first_time_status = terminal_config_configuration_server_is_the_first_time();
		//LOG_INFO(LOG_MOD_APP, "first_time_status: %s", hps_bool_to_cstr(first_time_status));
		if (manual) {
            first_time_status = true;
			LOG_INFO(LOG_MOD_APP, "first_time_status: %s", hps_bool_to_cstr(first_time_status));
		}
		//--------------------------------------------------------------------------------------------------------------------
		hps_datetime_t current_date_time = { 0 };
		terminal_get_date_time(&current_date_time);
		//terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
		if ((result = terminal_config_configuration_server_is_it_time_to_connect(&current_date_time, first_time_status)) == true) {
			int ret;
            if (!manual && !terminal_management_auto_ready())
                return -1;
            ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
			LOG_INFO(LOG_MOD_EVENT, "Configuration result=%d source=%s", ret, manual ? "menu" : "schedule");
			terminal_config_save_file();
			terminal_save_management();
			//--------------------------------------------------------------------------------------------------------------------
			//terminal_saveManagement();
			//--------------------------------------------------------------------------------------------------------------------
			if (ret && terminal_config_get_sub_length_business_id() > 0) {

				ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
				LOG_DBG(LOG_MOD_EVENT, "Scheduled secondary configuration result=%d", ret);

				terminal_config_save_file();//V2.3.61
			}
			//=====================================================================================================================
			if (ret) {
				terminal_config_configuration_server_set_next_date_time_to_schedule();
				terminal_config_configuration_server_set_need_to_connect_today(false);
				if (TERMINAL_PERIODIC_CONFIG_ENABLED) ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, 
					TR("اتصال بعدی فردا است", "Next TMS connection tomorrow"),
					TR("زمان اتصال فردا", "TMS Has Been Set"));
			}
			//=====================================================================================================================
			terminal_config_save_file();
			//=====================================================================================================================
			if (ret) {
                pal_system_reboot();
            } else {
                if (!manual) beh_reset_idle();
                return -1;
            }
			//=====================================================================================================================
		}
		break;
	}
	}


	return result ? 0 : -1;
}
int event_management_check_application_download(char* output_string, char* input_string) {
	bool result_of_connecting_to_tms = false;
	if (g_tms_update_pending) {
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
	case KBD_SOFT_F1:break;
		//========================================================================================================
	case KBD_SOFT_F2:break;
		//========================================================================================================
	case KBD_SOFT_F3:break;
		//========================================================================================================
	case KBD_SOFT_F4:break;
		//========================================================================================================
	case KBD_ALPHA: {
		hps_datetime_t dateTime = { 0 };
		terminal_get_date_time(&dateTime);
		_n_alpha_sec = date_time_get_second(&dateTime);
	} break;
	//========================================================================================================
	case KBD_MENU:
	case KBD_FUNC: {
		menu_main_menu();
		magnetic_card_reader_try_read(NULL);
	} break;
	//========================================================================================================
	case KBD_CANCEL: {
		ui_show_about();
	} break;
	//========================================================================================================
	case KBD_CLEAR:{
		if (terminal_has_business_id() == false) {
			ui_show_terminal_has_no_config();
		}
		else {
		}
	}break;
	//========================================================================================================
	case KBD_UP:{
		switch (screen_is_color()) {
		case true:{
			if (menu_check_terminal_password(TR("نمایش تراکنش ها", "Show transactions"))) {
				report_trans_scroll();
			}
		}break;
		case false:
			break;
		}
	}break;
	case KBD_DOWN:{
		switch (screen_is_color()) {
		case true:
		{
			if (menu_check_terminal_password(TR("آخرین تراکنش", "Last transaction"))) {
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
		if (g_device_model == DEVICE_MODEL_D210_COLOR && terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
			wifi_is_established_network();
		}
	}
	break;
	//========================================================================================================
#ifdef _DEBUG_ME
	//case KBD_KEY8:
	//{
	//	printer_PrintBarCode("1234567890120500000000", 'L');
	//}
	//break;
#endif
	//========================================================================================================
	case KBD_KEY0:
	{
		if (terminal_is_provisioned()) {
			if (!net_preconnect(true)) {
				if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
					show_message_box(TR("اتصال برقرار نشد", "Could not connect"), NULL, MB_WARRNING, TOP, NULL);
					timer_start(&g_menu_timer);
					while (!(keyboard_get_key())) {
						if (timer_is_timed_out(&g_menu_timer)) {
							net_post_disconnect();
						}
						timer_create_delay(100);
						continue;
					}
					net_post_disconnect();
				}
				else if (terminal_config_get_connection_type() != CONNECTION_TYPE_WIFI) {
					ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("خط تلفن در دسترس نیست", "No telephone line") : TR("شبکه در دسترس نیست", "Network unavailable"));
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
	case KBD_KEY1:
	{
		if (menu_check_manager_dynamic_password(TR("چاپ تنظیمات ارتباط", "Print network settings"))) {
			merchant_print_cnn_settings();
		}
	}
	break;
	//========================================================================================================
	case KBD_KEY2:
	{
		if (menu_check_terminal_password(TR("نوع اتصال", "Connection type"))) {
			switch (g_device_model) {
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
	case KBD_KEY3:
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

		if (g_terminal_menu_status[7] == MENU_STATUS_SPECIAL_SERVICES_ACTIVE) {
		}
	}
	break;
	//========================================================================================================
	case KBD_KEY4:
	{
		if (menu_check_terminal_password(TR("گزارش ها", "Reports"))) {
			menu_transaction_show_reports_menu(NULL, 0u);
		}
	}
	break;
	//========================================================================================================
	case KBD_KEY5:
	{
		if (menu_check_terminal_password(TR("گزارش سرجمع کل", "Merchant Reporttotally Currentdate"))) {
			terminal_show_transaction_totally_current_date();
			//terminal_showTransactionTotally();
		}
	}
	break;
	//========================================================================================================
	case KBD_KEY6:
	{
		if (menu_check_manager_static_password()) {
            menu_terminal_config_change_business_id(NULL, 0u);
        }

	}
	break;
	//========================================================================================================
	case KBD_KEY7:
	{
#ifndef RELEASE
#endif
	}
	break;
	//========================================================================================================
	case KBD_KEY8:{
#ifndef RELEASE
		pal_system_reboot();
#endif
	} break;
	//========================================================================================================
	case KBD_KEY9:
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
	timer_start(&g_menu_timer);

	if (last_index == Index)
		return;
	last_index = Index;
	ui_show_idle_screen();
}

void beh_showmenu_card() {
	timer_start(&g_menu_timer);
	ui_show_menu_second();
}
int on_sleep_wifi(void) {
	return pal_wifi_resume();
}
