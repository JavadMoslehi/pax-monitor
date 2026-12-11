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
bool tms_is_hour_in_distance_of_getting_update_tms(const hps_datetime_t* const thisLocalDateTime) {
	hps_datetime_t currentDateTime = { 0 };
	terminal_get_date_time(&currentDateTime);
	return (7 <= thisLocalDateTime->hour && thisLocalDateTime->hour < 21);
 
	//return (
	//	currentDateTime.day == thisLocalDateTime->day
	//	&&
	//	7 <= thisLocalDateTime->hour && thisLocalDateTime->hour < 21
	//	)
	//	;
}
bool tms_is_it_time_to_connec_to_tms_for_downloading_1() {
	hps_datetime_t currentDateTime = { 0 };
	terminal_get_date_time(&currentDateTime);
	hps_datetime_t* localDateTimeToConnectToTms = terminal_config_get_local_date_time_to_connect_to_tms();
	//return (
	//	terminal_hasBusinessId()
	//	&&
	//	(dateTime_getDay(&currentDateTime) == dateTime_getDay(localDateTimeToConnectToTms))
	//	&&
	//	(dateTime_getHours(&currentDateTime) == dateTime_getHours(localDateTimeToConnectToTms)));
	return (
		terminal_has_business_id()
		&&
		(date_time_get_day(&currentDateTime) == date_time_get_day(localDateTimeToConnectToTms))
		&&
		(date_time_get_hours(&currentDateTime) == date_time_get_hours(localDateTimeToConnectToTms))
		&&
		(date_time_get_minutes(&currentDateTime) == date_time_get_minutes(localDateTimeToConnectToTms))
		);
}
void tms_change_hour_to7_am_to9_pm(hps_datetime_t* localDateTimeToConnectToTms) {
	if (!localDateTimeToConnectToTms || tms_is_hour_in_between7_am_to9_pm(localDateTimeToConnectToTms)) {
		return;
	}
	date_time_get_hours(localDateTimeToConnectToTms) > 21 ? date_time_set_hours(localDateTimeToConnectToTms, date_time_get_hours(localDateTimeToConnectToTms) - 14) : NULL;
	date_time_get_hours(localDateTimeToConnectToTms) < 7 ? date_time_set_hours(localDateTimeToConnectToTms, date_time_get_hours(localDateTimeToConnectToTms) + 14) : NULL;
}
bool tms_is_it_time_to_connec_to_tms_for_downloading() {
	hps_datetime_t currentDateTime = { 0 };
	terminal_get_date_time(&currentDateTime);
	hps_datetime_t* localDateTimeToConnectToTms = terminal_config_get_local_date_time_to_connect_to_tms();

	return (
		terminal_has_business_id()
		&&
		(date_time_get_day(&currentDateTime) == date_time_get_day(localDateTimeToConnectToTms))
		&&
		(date_time_get_hours(&currentDateTime) == date_time_get_hours(localDateTimeToConnectToTms))
		&&
		(date_time_get_minutes(&currentDateTime) == date_time_get_minutes(localDateTimeToConnectToTms))
		);
	

}
hps_datetime_t* tms_change_next_date_time_to_schedule_1(hps_datetime_t* const thisLocalDateTime, uint8_t* serialNumber, bool today_tms_status_remote_download) {
	if (!thisLocalDateTime || !serialNumber || (hps_cstr_length(serialNumber) == 0) || string_length(serialNumber) < 5 || !string_is_decimal(serialNumber + hps_cstr_length(serialNumber) - 5)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t _5_last_digits_of_serial_number[5 + 1];
	hps_cstr_copy_padded(_5_last_digits_of_serial_number, serialNumber + hps_cstr_length(serialNumber) - 5, 5);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hour_string[1 + 1] = { 0 };
	hps_cstr_copy_padded(hour_string, _5_last_digits_of_serial_number, sizeof(hour_string) - 1);
	uint8_t hour = hps_cstr_to_int(hour_string);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t minute_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(minute_string, _5_last_digits_of_serial_number + 1, sizeof(minute_string) - 1);
	uint8_t minute = hps_cstr_to_int(minute_string);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t second_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(second_string, _5_last_digits_of_serial_number + 1 + 2, sizeof(second_string) - 1);
	uint8_t second = hps_cstr_to_int(second_string);
	//---------------------------------------------------------------------------------------------------------------------------------------	
	date_time_set_hours(thisLocalDateTime, (date_time_get_hours(thisLocalDateTime) + hour + (today_tms_status_remote_download ? 0 : 8)) % 23);
	date_time_set_minutes(thisLocalDateTime, (date_time_get_minutes(thisLocalDateTime) + minute) % 59);
	date_time_set_second(thisLocalDateTime, (date_time_get_second(thisLocalDateTime) + second) % 59);
	//---------------------------------------------------------------------------------------------------------------------------------------
	int i = 0;
	while (!tms_is_hour_in_distance_of_getting_update_tms(thisLocalDateTime)) {
		date_time_set_hours(thisLocalDateTime, date_time_get_hours(thisLocalDateTime) + 1);
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	today_tms_status_remote_download ? date_time_set_day(thisLocalDateTime, date_time_get_day(thisLocalDateTime) + 1) : NULL;
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	return thisLocalDateTime;
}
bool tms_is_the_first_time() {
	hps_datetime_t dateTime1 = *terminal_config_get_local_date_time_to_connect_to_tms();
	hps_datetime_t dateTime2;
	hps_memset(&dateTime2, 0, sizeof(hps_datetime_t));
	return (hps_cmp_obj(dateTime1, dateTime2) == 0);
}
hps_datetime_t* tms_set_only_time_based_on_serial_number(hps_datetime_t* const thisLocalDateTime, uint8_t* serialNumber) {
	if (!thisLocalDateTime || string_is_empty(serialNumber) || string_length(serialNumber) < 5 || !string_is_decimal(serialNumber + hps_cstr_length(serialNumber) - 5)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t _5_last_digits_of_serial_number[5 + 1];
	hps_cstr_copy_padded(_5_last_digits_of_serial_number, serialNumber + hps_cstr_length(serialNumber) - 5, 5);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hour_string[1 + 1] = { 0 };
	hps_cstr_copy_padded(hour_string, _5_last_digits_of_serial_number, sizeof(hour_string) - 1);
	uint8_t hour = hps_cstr_to_int(hour_string);
	(0 <= hour && hour <= 7) ? hour += 12 : NULL;
	date_time_set_hours(thisLocalDateTime, hour);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t minute_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(minute_string, _5_last_digits_of_serial_number + 1, sizeof(minute_string) - 1);
	uint8_t minute = hps_cstr_to_int(minute_string);
	date_time_set_minutes(thisLocalDateTime, minute);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t second_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(second_string, _5_last_digits_of_serial_number + 1 + 2, sizeof(second_string) - 1);
	uint8_t second = hps_cstr_to_int(second_string);
	date_time_set_second(thisLocalDateTime, second);
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	return thisLocalDateTime;
}
void tms_if_it_is_need_it_should_be_set_date_time_to_connect_to_tms_1() {
	//if (tms_isTheFirstTime()) {
	//	hps_datetime_t localDateTimeToConnectToTms = { 0 };
	//	terminal_getDateTime(&localDateTimeToConnectToTms);
	//	terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
	//	terminalConfig_saveFile();
	//}

	if (tms_is_the_first_time()) {
		hps_datetime_t localDateTimeToConnectToTms = { 0 };
		terminal_get_date_time(&localDateTimeToConnectToTms);
		uint8_t serialNumber[32 + 1] = { 0 };
		pal_system_read_sn(serialNumber);
		tms_change_next_date_time_to_schedule(&localDateTimeToConnectToTms, serialNumber, false);
		terminal_config_set_local_date_time_to_connect_to_tms(&localDateTimeToConnectToTms);
		terminal_config_save_file();
	}
}
void tms_if_it_is_need_it_should_be_set_date_time_to_connect_to_tms() {
	//if (tms_isTheFirstTime()) {
	//	hps_datetime_t localDateTimeToConnectToTms = { 0 };
	//	terminal_getDateTime(&localDateTimeToConnectToTms);
	//	terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
	//	terminalConfig_saveFile();
	//}

	if (tms_is_the_first_time()) {
		hps_datetime_t localDateTimeToConnectToTms = { 0 };
		terminal_get_date_time(&localDateTimeToConnectToTms);
		uint8_t serialNumber[32 + 1] = { 0 };
		pal_system_read_sn(serialNumber);
		tms_set_only_time_based_on_serial_number(&localDateTimeToConnectToTms, serialNumber);
		terminal_config_set_local_date_time_to_connect_to_tms(&localDateTimeToConnectToTms);
		//terminalConfig_setTodayDownloadingStatus(true);
		//terminalConfig_setTryCount(3);
		terminal_config_save_file();
	}
}
hps_datetime_t* tms_change_next_date_time_to_schedule(hps_datetime_t* const thisLocalDateTime, uint8_t* serialNumber, bool today_tms_remote_download_status) {
	if (!thisLocalDateTime || !serialNumber || (hps_cstr_length(serialNumber) == 0) || string_length(serialNumber) < 5 || !string_is_decimal(serialNumber + hps_cstr_length(serialNumber) - 5)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t _5_last_digits_of_serial_number[5 + 1];
	hps_cstr_copy_padded(_5_last_digits_of_serial_number, serialNumber + hps_cstr_length(serialNumber) - 5, 5);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hour_string[1 + 1] = { 0 };
	hps_cstr_copy_padded(hour_string, _5_last_digits_of_serial_number, sizeof(hour_string) - 1);
	uint8_t hour = hps_cstr_to_int(hour_string);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t minute_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(minute_string, _5_last_digits_of_serial_number + 1, sizeof(minute_string) - 1);
	uint8_t minute = hps_cstr_to_int(minute_string);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t second_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(second_string, _5_last_digits_of_serial_number + 1 + 2, sizeof(second_string) - 1);
	uint8_t second = hps_cstr_to_int(second_string);
	//---------------------------------------------------------------------------------------------------------------------------------------	
	date_time_set_hours(thisLocalDateTime, (date_time_get_hours(thisLocalDateTime) + hour + (today_tms_remote_download_status ? 0 : 8)) % 23);
	date_time_set_minutes(thisLocalDateTime, (date_time_get_minutes(thisLocalDateTime) + minute) % 59);
	date_time_set_second(thisLocalDateTime, (date_time_get_second(thisLocalDateTime) + second) % 59);
	//---------------------------------------------------------------------------------------------------------------------------------------
	int i = 0;
	while (!tms_is_hour_in_distance_of_getting_update_tms(thisLocalDateTime)) {
		date_time_set_hours(thisLocalDateTime, date_time_get_hours(thisLocalDateTime) + 1);
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	today_tms_remote_download_status ? date_time_set_day(thisLocalDateTime, date_time_get_day(thisLocalDateTime) + 1) : NULL;
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	return thisLocalDateTime;
}
int32_t tms_download(void)
{
    pal_tms_request_t request;
    int result;
    screen_clear();
    request.connection_type = tms_communication_parameters_get_connection_type();
    request.mask = terminalConfig.netSetting.lan.sub_network_mask;
    request.local_ip = terminalConfig.netSetting.lan.local_ip;
    request.gateway = terminalConfig.netSetting.lan.broadcast_ip_address;
    request.apn = terminalConfig.netSetting.gprs.apn;
    request.ssid = terminalConfig.netSetting.wifi.ssid;
    request.wifi_password = terminalConfig.netSetting.wifi.password;
    request.server = m_managementCenter.tms_ip;
    request.port = m_managementCenter.tms_port;
    request.dial_prefix = m_managementCenter.management_code;
    request.telephone = m_managementCenter.tms_telephone;
    request.username = m_managementCenter.tms_username;
    request.password = m_managementCenter.tms_password;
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
		tms_if_it_is_need_it_should_be_set_date_time_to_connect_to_tms();
		//--------------------------------------------------------------------------------------------------------------------
		hps_datetime_t currentDateTime = { 0 };
		terminal_get_date_time(&currentDateTime);
		//--------------------------------------------------------------------------------------------------------------------
		if (tms_is_it_time_to_connec_to_tms_for_downloading(terminal_config_get_local_date_time_to_connect_to_tms())) {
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
