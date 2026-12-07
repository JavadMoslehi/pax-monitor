#ifndef _BATTERY_H
#define _BATTERY_H
//=================================================================================================================================
#include "app/primitive_types.h"

//=================================================================================================================================
typedef enum {
	BATTERY_LEVEL_IS_LOW_BATTERY_AND_NEED_TO_RECHARGING = 0,
	BATTERY_LEVEL_IS_LESS_THAN_025_PERCENT = 1,
	BATTERY_LEVEL_IS_LESS_THAN_050_PERCENT = 2,
	BATTERY_LEVEL_IS_LESS_THAN_075_PERCENT = 3,
	BATTERY_LEVEL_IS_LESS_THAN_100_PERCENT = 4,
	BATTERY_LEVEL_IS_CHARGING_BY_EXTERNAL_RESOURCE = 5,
	BATTERY_LEVEL_IS_100_PERCENT_AND_IS_CHARGING_BY_EXTERNAL_RESOURCE = 6,
} BatteryLevel;
//=================================================================================================================================
int battery_get_level();
unsigned char battery_is_ready_for_transaction();
unsigned char battery_is_ready_for_printer();
//=================================================================================================================================
#endif // !_BATTERY_H



