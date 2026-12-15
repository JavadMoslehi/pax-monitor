#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_wifi.h"
#include "app/protocol/tms_comm_params.h"
#include "app/protocol/tms.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/monitor/pal_system.h"




//typedef enum {
//	COMMUNICATION_MODE_SERIAL = 0,
//	COMMUNICATION_MODE_MODEM = 1,
//	COMMUNICATION_MODE_LAN = 2,
//	COMMUNICATION_MODE_GPRS = 3,
//	COMMUNICATION_MODE_CDMA = 4,
//	COMMUNICATION_MODE_PPP = 5,
//	COMMUNICATION_MODE_WIFI = 6,
//} CommunicationMode;

bool tms_is_hour_in_between7_am_to9_pm(const hps_datetime_t*const thisDateTime) {
	return(7 <= date_time_get_hours(thisDateTime) && date_time_get_hours(thisDateTime) <= 21);
}
bool tms_is_in_update_window(const hps_datetime_t* const scheduled_time) {
	hps_datetime_t current_date_time = { 0 };
	terminal_get_date_time(&current_date_time);
	return (7 <= scheduled_time->hour && scheduled_time->hour < 21);
 
	//return (
	//	currentDateTime.day == thisLocalDateTime->day
	//	&&
	//	7 <= thisLocalDateTime->hour && thisLocalDateTime->hour < 21
	//	)
	//	;
}
bool tms_is_it_time_to_connec_to_tms_for_downloading_1() {
	hps_datetime_t current_date_time = { 0 };
	terminal_get_date_time(&current_date_time);
	hps_datetime_t* scheduled_download_time = terminal_config_get_local_date_time_to_connect_to_tms();
	//return (
	//	terminal_hasBusinessId()
	//	&&
	//	(dateTime_getDay(&currentDateTime) == dateTime_getDay(localDateTimeToConnectToTms))
	//	&&
	//	(dateTime_getHours(&currentDateTime) == dateTime_getHours(localDateTimeToConnectToTms)));
	return (
		terminal_has_business_id()
		&&
		(date_time_get_day(&current_date_time) == date_time_get_day(scheduled_download_time))
		&&
		(date_time_get_hours(&current_date_time) == date_time_get_hours(scheduled_download_time))
		&&
		(date_time_get_minutes(&current_date_time) == date_time_get_minutes(scheduled_download_time))
		);
}
void tms_change_hour_to7_am_to9_pm(hps_datetime_t* scheduled_download_time) {
	if (!scheduled_download_time || tms_is_hour_in_between7_am_to9_pm(scheduled_download_time)) {
		return;
	}
	date_time_get_hours(scheduled_download_time) > 21 ? date_time_set_hours(scheduled_download_time, date_time_get_hours(scheduled_download_time) - 14) : NULL;
	date_time_get_hours(scheduled_download_time) < 7 ? date_time_set_hours(scheduled_download_time, date_time_get_hours(scheduled_download_time) + 14) : NULL;
}
bool tms_is_download_due() {
	hps_datetime_t current_date_time = { 0 };
	terminal_get_date_time(&current_date_time);
	hps_datetime_t* scheduled_download_time = terminal_config_get_local_date_time_to_connect_to_tms();

	return (
		terminal_has_business_id()
		&&
		(date_time_get_day(&current_date_time) == date_time_get_day(scheduled_download_time))
		&&
		(date_time_get_hours(&current_date_time) == date_time_get_hours(scheduled_download_time))
		&&
		(date_time_get_minutes(&current_date_time) == date_time_get_minutes(scheduled_download_time))
		);
	

}
bool tms_is_the_first_time() {
	hps_datetime_t dateTime1 = *terminal_config_get_local_date_time_to_connect_to_tms();
	hps_datetime_t dateTime2;
	hps_memset(&dateTime2, 0, sizeof(hps_datetime_t));
	return (hps_cmp_obj(dateTime1, dateTime2) == 0);
}
static void tms_decode_serial_time(const uint8_t *serial, uint8_t *hour,
                                   uint8_t *minute, uint8_t *second)
{
    /* Callers already validate the five decimal suffix digits. */
    const uint8_t *suffix = serial + hps_cstr_length(serial) - 5u;
    *hour = (uint8_t)(suffix[0] - '0');
    *minute = (uint8_t)((suffix[1] - '0') * 10 + suffix[2] - '0');
    *second = (uint8_t)((suffix[3] - '0') * 10 + suffix[4] - '0');
}

hps_datetime_t* tms_set_time_from_serial(hps_datetime_t* const scheduled_time, uint8_t* serial_number) {
	if (!scheduled_time || string_is_empty(serial_number) || string_length(serial_number) < 5 || !string_is_decimal(serial_number + hps_cstr_length(serial_number) - 5)) {
		return !scheduled_time ? NULL : scheduled_time;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hour, minute, second;
    tms_decode_serial_time(serial_number, &hour, &minute, &second);
    if (hour <= 7u) hour += 12u;
    date_time_set_hours(scheduled_time, hour);
    date_time_set_minutes(scheduled_time, minute);
	date_time_set_second(scheduled_time, second);
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	return scheduled_time;
}
void tms_if_it_is_need_it_should_be_set_date_time_to_connect_to_tms_1() {
	//if (tms_isTheFirstTime()) {
	//	hps_datetime_t localDateTimeToConnectToTms = { 0 };
	//	terminal_getDateTime(&localDateTimeToConnectToTms);
	//	terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
	//	terminalConfig_saveFile();
	//}

	if (tms_is_the_first_time()) {
		hps_datetime_t scheduled_download_time = { 0 };
		terminal_get_date_time(&scheduled_download_time);
		hps_cstr_bytes_field(serial_number, uint8_t, 32) = { 0 };
		pal_system_read_sn(serial_number);
		tms_schedule_next_download(&scheduled_download_time, serial_number, false);
		terminal_config_set_local_date_time_to_connect_to_tms(&scheduled_download_time);
		terminal_config_save_file();
	}
}
void tms_schedule_if_needed() {
	//if (tms_isTheFirstTime()) {
	//	hps_datetime_t localDateTimeToConnectToTms = { 0 };
	//	terminal_getDateTime(&localDateTimeToConnectToTms);
	//	terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
	//	terminalConfig_saveFile();
	//}

	if (tms_is_the_first_time()) {
		hps_datetime_t scheduled_download_time = { 0 };
		terminal_get_date_time(&scheduled_download_time);
		hps_cstr_bytes_field(serial_number, uint8_t, 32) = { 0 };
		pal_system_read_sn(serial_number);
		tms_set_time_from_serial(&scheduled_download_time, serial_number);
		terminal_config_set_local_date_time_to_connect_to_tms(&scheduled_download_time);
		//terminalConfig_setTodayDownloadingStatus(true);
		//terminalConfig_setTryCount(3);
		terminal_config_save_file();
	}
}
hps_datetime_t* tms_schedule_next_download(hps_datetime_t* const scheduled_time, uint8_t* serial_number, bool today_tms_remote_download_status) {
	if (!scheduled_time || !serial_number || (hps_cstr_length(serial_number) == 0) || string_length(serial_number) < 5 || !string_is_decimal(serial_number + hps_cstr_length(serial_number) - 5)) {
		return !scheduled_time ? NULL : scheduled_time;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hour, minute, second;
    tms_decode_serial_time(serial_number, &hour, &minute, &second);
	//---------------------------------------------------------------------------------------------------------------------------------------	
	date_time_set_hours(scheduled_time, (date_time_get_hours(scheduled_time) + hour + (today_tms_remote_download_status ? 0 : 8)) % 23);
	date_time_set_minutes(scheduled_time, (date_time_get_minutes(scheduled_time) + minute) % 59);
	date_time_set_second(scheduled_time, (date_time_get_second(scheduled_time) + second) % 59);
	//---------------------------------------------------------------------------------------------------------------------------------------
	int i = 0;
	while (!tms_is_in_update_window(scheduled_time)) {
		date_time_set_hours(scheduled_time, date_time_get_hours(scheduled_time) + 1);
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	today_tms_remote_download_status ? date_time_set_day(scheduled_time, date_time_get_day(scheduled_time) + 1) : NULL;
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	return scheduled_time;
}
int32_t tms_download(void)
{
    pal_tms_request_t request;
    wifi_connection_config_t wifi;
    int result;
    screen_clear();
    request.connection_type = tms_communication_parameters_get_connection_type();
    request.mask = g_terminal_network_settings.lan.sub_network_mask;
    request.local_ip = g_terminal_network_settings.lan.local_ip;
    request.gateway = g_terminal_network_settings.lan.broadcast_ip_address;
    request.apn = g_terminal_network_settings.gprs.apn;
    wifi_get_wifi_connection_config(&wifi);
    request.ssid = wifi.ssid;
    request.wifi_password = wifi.password;
    request.server = g_tms_ip;
    request.port = g_tms_port;
    request.dial_prefix = g_management_dial_prefix;
    request.telephone = g_tms_telephone;
    request.username = g_tms_username;
    request.password = g_tms_password;
    result = pal_tms_download(&request);
    LOG_DBG(LOG_MOD_TMS, "TMS download result=%d", result);
    return result;
}

int tms_remote_download(void)
{
    return tms_download();
}


int tms_connect(bool test_status) {
	//--------------------------------------------------------------------------------------------------------------------
	if (!terminal_has_business_id()) {
		LOG_DBG(LOG_MOD_TMS, "terminal has no business id");
		test_status ? ui_show_terminal_has_no_config() : NULL;
		return -1;
	}
	//--------------------------------------------------------------------------------------------------------------------
	bool result;
	switch (test_status)	{
	case true:
		result = terminal_connect_to_tms_and_downloading_and_installing();
		break;
	case false:
		tms_schedule_if_needed();
		//--------------------------------------------------------------------------------------------------------------------
		hps_datetime_t current_date_time = { 0 };
		terminal_get_date_time(&current_date_time);
		//--------------------------------------------------------------------------------------------------------------------
		if (tms_is_download_due(terminal_config_get_local_date_time_to_connect_to_tms())) {
			result = terminal_connect_to_tms_and_downloading_and_installing();
			hps_datetime_t local = (*terminal_config_get_local_date_time_to_connect_to_tms());
			date_time_set_day(&local, date_time_get_day(&local) + 1);
			terminal_config_set_local_date_time_to_connect_to_tms(&local);
			terminal_config_save_file();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("اتصال بعدی فردا است", "Next TMS connection tomorrow"), TR("زمان اتصال فردا", "TMS Has Been Set"));
		}
		break;
	}
	//--------------------------------------------------------------------------------------------------------------------
	return (result ? 0 : -1);
}
