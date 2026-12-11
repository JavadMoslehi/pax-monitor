#include "hal/device/hal_hw_spec.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hal/device/hal_lcd.h"
#include "pal/pal_system.h"

//===============================================================================================================================================
//void setTerminalModel(TerminalHardwareSpecification* terminal, unsigned char information) {
//	switch (information) {
//	case TERMINAL_MODEL_D210:
//		terminal->model = TERMINAL_MODEL_D210;
//		break;
//
//	case TERMINAL_MODEL_S80:
//		terminal->model = TERMINAL_MODEL_S80;
//		break;
//
//	case TERMINAL_MODEL_S90:
//		terminal->model = TERMINAL_MODEL_S90;
//		break;
//
//	case TERMINAL_MODEL_S910:
//		terminal->model = TERMINAL_MODEL_S910;
//		break;
//
//	case TERMINAL_MODEL_S58:
//		terminal->model = TERMINAL_MODEL_S58;
//		break;
//
//	default:
//		terminal->model = TERMINAL_MODEL_UNKNOWN;
//		break;
//	}
//}
//
//void setTerminalLcdType(TerminalHardwareSpecification* terminal) {
//	unsigned char information[32] = { 0 };
//	ST_LCD_INFO s_lcdInfo;
//	memset(&s_lcdInfo, 0, sizeof(ST_LCD_INFO));
//	ReadVerInfo(information);
//	if (information[1] == 3) {
//		CLcdGetInfo(&s_lcdInfo);
//		if (s_lcdInfo.height > 65) {
//			terminal->lcdType.color = true;
//		}
//		else {
//			terminal->lcdType.mono = true;
//		}
//	}
//}
//
//void setTerminalSerialNumber(TerminalHardwareSpecification* terminal) {
//	unsigned char serialNumber[32 + 1];
//	memset(&serialNumber, 0, sizeof(serialNumber));
//	ReadSN(serialNumber);
//	strcpy(terminal->serialNumber, serialNumber);
//}
//
//void setPciSecureModule(TerminalHardwareSpecification* terminal, unsigned char pciSecureModule) {
//	terminal->hasPciSecureModule = pciSecureModule;
//}
//
//void setUsbhost(TerminalHardwareSpecification* terminal, unsigned char usbhost) {
//	terminal->hasUsbHost = usbhost;
//}
//
//TerminalHardwareSpecification* terminal_getTerminalInformation() {
//	TerminalHardwareSpecification* terminal = (TerminalHardwareSpecification *)malloc(sizeof(TerminalHardwareSpecification) * 1);
//	//==============================================================================================
//	unsigned char information[32] = { 0 };
//	memset(&information, 0, sizeof(information));
//	GetTermInfo(information);
//	//==============================================================================================
//	setTerminalModel(terminal, information[0]);
//	//==============================================================================================
//	setTerminalLcdType(terminal);
//	//==============================================================================================
//	setTerminalSerialNumber(terminal);
//	//==============================================================================================
//	setPciSecureModule(terminal, information[5]);
//	//==============================================================================================
//	setUsbhost(terminal, information[6]);
//	//==============================================================================================
//	return terminal;
//}

int deviceModel = 0;

static unsigned char hal_hw_spec_model(const uint8_t terminal_info[32]) {
    uint8_t version_info[32] = { 0 };
    bool color;

    switch (terminal_info[0]) {
    case TERMINAL_MODEL_D210:
        return DEVICE_MODEL_D210_COLOR;
    case TERMINAL_MODEL_S80:
    case TERMINAL_MODEL_S90:
    case TERMINAL_MODEL_S910:
    case TERMINAL_MODEL_S58:
        break;
    default:
        return DEVICE_MODEL_UNKNOWN;
    }

    (void)pal_system_read_ver_info(version_info);
    if (version_info[1] != 3u) {
        return DEVICE_MODEL_UNKNOWN;
    }
    color = lcd_is_color() != 0;
    switch (terminal_info[0]) {
    case TERMINAL_MODEL_S80:
        if (terminal_info[9] != 0u) {
            return color ? DEVICE_MODEL_S80_COLOR_GPRS : DEVICE_MODEL_S80_MONO_GPRS;
        }
        return color ? DEVICE_MODEL_S80_COLOR : DEVICE_MODEL_S80_MONO;
    case TERMINAL_MODEL_S90:
        return color ? DEVICE_MODEL_S90_COLOR : DEVICE_MODEL_S90_MONO;
    case TERMINAL_MODEL_S910:
        return color ? DEVICE_MODEL_S910_COLOR : DEVICE_MODEL_S910_MONO;
    case TERMINAL_MODEL_S58:
        return color ? DEVICE_MODEL_S58_COLOR : DEVICE_MODEL_S58_MONO;
    default:
        return DEVICE_MODEL_UNKNOWN;
    }
}

device thisDevice;

void hal_hw_spec_detect_device(void) {
    uint8_t terminal_info[32] = { 0 };

    (void)pal_system_get_term_info(terminal_info);
    thisDevice.has_contactless_reader = terminal_info[12] != 0u;
    thisDevice.has_contact_reader = terminal_info[15] != 0u;
    thisDevice.model = hal_hw_spec_model(terminal_info);
    deviceModel = thisDevice.model;
}
