#include "../Inc/Battery.h"

int powerManagement_setSleepMode(const char*const inputString) {
	if (!inputString) {
		return SysSleep((unsigned char*)inputString);
	}
	if ((strcmp(inputString, "00") == 0)
		||
		(strcmp(inputString, "01") == 0)
		||
		(strcmp(inputString, "10") == 0)
		||
		(strcmp(inputString, "11") == 0)) {
		return SysSleep((unsigned char*)inputString);
	}
	return -5;
}
int battery_getLevel() {
	return BatteryCheck();
}
unsigned char battery_isReadyForTransaction() {
	return (BatteryCheck() > 1 ? true : false);
}
unsigned char battery_isReadyForPrinter() {
	return (BatteryCheck() > 2 ? true : false);
}
