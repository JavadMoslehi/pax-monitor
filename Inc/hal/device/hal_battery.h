#ifndef _BATTERY_H
#define _BATTERY_H

#include "hps/enum/traits.h"
//=================================================================================================================================
#include "app/base/primitive_types.h"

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

#define BATTERY_LEVEL_ITEMS(item_) \
    item_(BATTERY_LEVEL_IS_LOW_BATTERY_AND_NEED_TO_RECHARGING, "BATTERY_LEVEL_IS_LOW_BATTERY_AND_NEED_TO_RECHARGING") \
    item_(BATTERY_LEVEL_IS_LESS_THAN_025_PERCENT, "BATTERY_LEVEL_IS_LESS_THAN_025_PERCENT") \
    item_(BATTERY_LEVEL_IS_LESS_THAN_050_PERCENT, "BATTERY_LEVEL_IS_LESS_THAN_050_PERCENT") \
    item_(BATTERY_LEVEL_IS_LESS_THAN_075_PERCENT, "BATTERY_LEVEL_IS_LESS_THAN_075_PERCENT") \
    item_(BATTERY_LEVEL_IS_LESS_THAN_100_PERCENT, "BATTERY_LEVEL_IS_LESS_THAN_100_PERCENT") \
    item_(BATTERY_LEVEL_IS_CHARGING_BY_EXTERNAL_RESOURCE, "BATTERY_LEVEL_IS_CHARGING_BY_EXTERNAL_RESOURCE") \
    item_(BATTERY_LEVEL_IS_100_PERCENT_AND_IS_CHARGING_BY_EXTERNAL_RESOURCE, "BATTERY_LEVEL_IS_100_PERCENT_AND_IS_CHARGING_BY_EXTERNAL_RESOURCE")

#ifdef __cplusplus
extern "C" {
#endif
HPS_ENUM_DECLARE(BatteryLevel, battery_level, BATTERY_LEVEL_ITEMS);
#ifdef __cplusplus
}
#endif

//=================================================================================================================================
int battery_get_level();
unsigned char battery_is_ready_for_transaction();
unsigned char battery_is_ready_for_printer();
//=================================================================================================================================
#endif // !_BATTERY_H



