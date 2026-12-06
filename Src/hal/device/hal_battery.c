#include "hal/device/hal_battery.h"
#include "pal/pal_system.h"

int powerManagement_setSleepMode(const char*const inputString) {
	if (!inputString) {
		return pal_system_sleep((unsigned char*)inputString);
	}
	if ((strcmp(inputString, "00") == 0)
		||
		(strcmp(inputString, "01") == 0)
		||
		(strcmp(inputString, "10") == 0)
		||
		(strcmp(inputString, "11") == 0)) {
		return pal_system_sleep((unsigned char*)inputString);
	}
	return -5;
}
int battery_getLevel() {
	return pal_system_battery_level();
}
unsigned char battery_isReadyForTransaction() {
	return (pal_system_battery_level() > 1 ? true : false);
}
unsigned char battery_isReadyForPrinter() {
	return (pal_system_battery_level() > 2 ? true : false);
}
