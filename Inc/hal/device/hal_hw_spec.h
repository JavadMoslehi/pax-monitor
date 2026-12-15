#ifndef _HARWARESPECIFICATION_H
#define _HARWARESPECIFICATION_H

//===============================================================================================================================================

#include "app/base/primitive_types.h"
//#include <posapi.h>

//===============================================================================================================================================
#include "hal/device/terminal_model.h"

#include "hal/device/lcd_type.h"
//===============================================================================================================================================
#include "hal/device/hardware_specification.h"
//===============================================================================================================================================
#define DEVICE_MODEL_D210_COLOR     1
#define DEVICE_MODEL_S910_COLOR     2
#define DEVICE_MODEL_S910_MONO      3
#define DEVICE_MODEL_S80_COLOR      4
#define DEVICE_MODEL_S80_MONO       5
#define DEVICE_MODEL_S90_MONO       6
#define DEVICE_MODEL_S90_COLOR      7
#define DEVICE_MODEL_S58_MONO       8
#define DEVICE_MODEL_S58_COLOR      9
#define DEVICE_MODEL_UNKNOWN        10
#define DEVICE_MODEL_S80_COLOR_GPRS 11
#define DEVICE_MODEL_S80_MONO_GPRS  12

#include "hal/device/device.h"

extern device g_device;
extern int g_device_model;

void hal_hw_spec_detect_device(void);

#endif


