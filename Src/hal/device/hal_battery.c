#include "hal/device/hal_battery.h"
#include "hps/string/cstr.h"
#include "pal/monitor/pal_system.h"

int power_management_set_sleep_mode(const char*const input_string) {
	if (!input_string) {
		return pal_system_sleep((unsigned char*)input_string);
	}
	if ((hps_cstr_compare(input_string, "00") == 0)
		||
		(hps_cstr_compare(input_string, "01") == 0)
		||
		(hps_cstr_compare(input_string, "10") == 0)
		||
		(hps_cstr_compare(input_string, "11") == 0)) {
		return pal_system_sleep((unsigned char*)input_string);
	}
	return -5;
}
int battery_get_level() {
	return pal_system_battery_level();
}
unsigned char battery_is_ready_for_transaction() {
	return (pal_system_battery_level() > 1 ? true : false);
}
unsigned char battery_is_ready_for_printer() {
	return (pal_system_battery_level() > 2 ? true : false);
}
