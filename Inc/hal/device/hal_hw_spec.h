#ifndef _HARWARESPECIFICATION_H
#define _HARWARESPECIFICATION_H

//===============================================================================================================================================

#include "hps/base/hps_common.h"
//#include <posapi.h>

//===============================================================================================================================================
#include "hal/device/terminal_model.h"

#include "hal/device/lcd_type.h"
//===============================================================================================================================================
#include "hal/device/hardware_specification.h"
//===============================================================================================================================================
#include "pal/device/pal_model.h"

bool hal_display_has_color(void);
bool hal_network_has_fixed_link(void);
bool hal_followup_requires_reconnect(void);
bool hal_followup_checks_power(void);

#include "hal/device/device.h"

extern device g_device;
extern int g_device_model;

void hal_hw_spec_detect_device(void);

#endif


