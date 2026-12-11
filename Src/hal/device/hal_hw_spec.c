#include "hal/device/hal_hw_spec.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hal/device/hal_lcd.h"
#include "pal/monitor/pal_system.h"

//===============================================================================================================================================
int deviceModel = 0;


device thisDevice;

void hal_hw_spec_detect_device(void) {
    pal_terminal_capabilities_t capabilities;
    pal_system_get_capabilities(&capabilities);
    thisDevice.has_contactless_reader = capabilities.has_contactless;
    thisDevice.has_contact_reader = capabilities.has_contact;
    thisDevice.model = pal_system_get_model();
    deviceModel = thisDevice.model;
}
