#include "hal/device/hal_random.h"
#include "hal/device/hal_hw_spec.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hal/device/hal_lcd.h"
#include "pal/device/pal_system.h"

//===============================================================================================================================================
int g_device_model = 0;


device g_device;

void hal_hw_spec_detect_device(void) {
    pal_terminal_capabilities_t capabilities = pal_system_get_capabilities(NULL);
    g_device.has_contactless_reader = capabilities.has_contactless;
    g_device.has_contact_reader = capabilities.has_contact;
    g_device.model = pal_system_get_model();
    g_device_model = g_device.model;
}

uint32_t hal_random_u32(void)
{
    return pal_system_random_u32();
}
