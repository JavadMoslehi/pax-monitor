#include "hal/device/hal_hw_spec.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hal/device/hal_lcd.h"
#include "pal/pal_system.h"

//===============================================================================================================================================
void harware_specification_set_model(hardware_specification* thisHardwareSpecification, unsigned char model) {
	thisHardwareSpecification->model = model;
}
unsigned char harware_specification_get_model(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->model;
}
//===============================================================================================================================================
void harware_specification_set_printer_module(hardware_specification* thisHardwareSpecification, unsigned char printer_module) {
	thisHardwareSpecification->printer_module= printer_module;
}
unsigned char harware_specification_get_printer_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->printer_module;
}
//===============================================================================================================================================
void harware_specification_set_modem_module(hardware_specification* thisHardwareSpecification, unsigned char modem_module) {
	hps_memset(thisHardwareSpecification->modem_module, 0, sizeof(modem_module));
	switch (modem_module) {
	case 0:
		break;
	case 0x01:
		hps_cstr_copy_padded(thisHardwareSpecification->modem_module, "TDK 73K222 1200 / 1200", sizeof(thisHardwareSpecification->modem_module));
		break;
	case 0x02:
		hps_cstr_copy_padded(thisHardwareSpecification->modem_module, "TDK 73K224 2400 / 2400", sizeof(thisHardwareSpecification->modem_module));
		break;
	case 0x10:
		hps_cstr_copy_padded(thisHardwareSpecification->modem_module, "Silicon 2414 14.4k / 2400", sizeof(thisHardwareSpecification->modem_module));
		break;
	case 0x20:
		hps_cstr_copy_padded(thisHardwareSpecification->modem_module, "conexant 81802 33.6k / 9600", sizeof(thisHardwareSpecification->modem_module));
		break;
	case 0x40:
		hps_cstr_copy_padded(thisHardwareSpecification->modem_module, "conexant 93001 - V92 56k / 9600", sizeof(thisHardwareSpecification->modem_module));
		break;
	case 0x41:
		hps_cstr_copy_padded(thisHardwareSpecification->modem_module, "conexant 93001 - V32B 14.4K / 9600", sizeof(thisHardwareSpecification->modem_module));
		break;
	case 0x80:
		hps_cstr_copy_padded(thisHardwareSpecification->modem_module, "Zilog combine Modem 14.4K / 2400", sizeof(thisHardwareSpecification->modem_module));
		break;
	}
}
char* harware_specification_get_modem_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->modem_module;
}
void harware_specification_set_modem_highest_synchronization_baudrate(hardware_specification* thisHardwareSpecification, unsigned char modem_highest_synchronization_baudrate) {
	switch (modem_highest_synchronization_baudrate) 	{
	case 1:
		thisHardwareSpecification->modem_highest_synchronization_baudrate = 1200;
		break;
	case 2:
		thisHardwareSpecification->modem_highest_synchronization_baudrate = 2400;
		break;
	case 3:
		thisHardwareSpecification->modem_highest_synchronization_baudrate = 9600;
		break;
	case 4:
		thisHardwareSpecification->modem_highest_synchronization_baudrate = 14400;
		break;
	}
}
int harware_specification_get_modem_highest_synchronization_baudrate(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->modem_highest_synchronization_baudrate;
}
void harware_specification_set_modem_highest_asynchronization_baudrate(hardware_specification* thisHardwareSpecification, unsigned char modem_highest_asynchronization_baudrate) {
	switch (modem_highest_asynchronization_baudrate) {
	case 1: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 1200; break;
	case 2: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 2400; break;
	case 3: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 4800; break;
	case 4: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 7200; break;
	case 5: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 9600; break;
	case 6: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 12000; break;
	case 7: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 14400; break;
	case 8: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 19200; break;
	case 9: thisHardwareSpecification->modem_highest_asynchronization_baudrate = 24000; break;
	case 10:thisHardwareSpecification->modem_highest_asynchronization_baudrate = 26400; break;
	case 11:thisHardwareSpecification->modem_highest_asynchronization_baudrate = 28800; break;
	case 12:thisHardwareSpecification->modem_highest_asynchronization_baudrate = 31200; break;
	case 13:thisHardwareSpecification->modem_highest_asynchronization_baudrate = 33600; break;
	case 14:thisHardwareSpecification->modem_highest_asynchronization_baudrate = 48000; break;
	case 15:thisHardwareSpecification->modem_highest_asynchronization_baudrate = 56000; break;
	}
}
int harware_specification_get_modem_highest_asynchronization_baudrate(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->modem_highest_asynchronization_baudrate;
}
//===============================================================================================================================================
void harware_specification_set_pci_module(hardware_specification* thisHardwareSpecification, unsigned char pci_module) {
	 thisHardwareSpecification->pci_module = pci_module;
}
unsigned char harware_specification_get_pci_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->pci_module;
}
//===============================================================================================================================================
void harware_specification_set_usb_host_interface(hardware_specification* thisHardwareSpecification, unsigned char usb_host_interface) {
	 thisHardwareSpecification->usb_host_interface = usb_host_interface;
}
unsigned char harware_specification_get_usb_host_interface(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->usb_host_interface;
}
//===============================================================================================================================================
void harware_specification_set_usb_device_interface(hardware_specification* thisHardwareSpecification, unsigned char usb_device_interface) {
	 thisHardwareSpecification->usb_device_interface = usb_device_interface;
}
unsigned char harware_specification_get_usb_device_interface(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->usb_device_interface;
}
//===============================================================================================================================================
void harware_specification_set_lan_module(hardware_specification* thisHardwareSpecification, unsigned char lan_module) {
	 thisHardwareSpecification->lan_module = lan_module;
}
unsigned char harware_specification_get_lan_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->lan_module;
}
//===============================================================================================================================================
void harware_specification_set_gprs_module(hardware_specification* thisHardwareSpecification, unsigned char gprs_module) {
	 thisHardwareSpecification->gprs_module = gprs_module;
}
unsigned char harware_specification_get_gprs_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->gprs_module;
}
//===============================================================================================================================================
void harware_specification_set_cdma_module(hardware_specification* thisHardwareSpecification, unsigned char cdma_module) {
	 thisHardwareSpecification->cdma_module = cdma_module;
}
unsigned char harware_specification_get_cdma_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->cdma_module;
}
//===============================================================================================================================================
void harware_specification_set_wifi_module(hardware_specification* thisHardwareSpecification, unsigned char wifi_module) {
	 thisHardwareSpecification->wifi_module = wifi_module;
}
unsigned char harware_specification_get_wifi_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->wifi_module;
}
//===============================================================================================================================================
void harware_specification_set_picc_reader_module(hardware_specification* thisHardwareSpecification, unsigned char picc_reader_module) {
	 thisHardwareSpecification->picc_reader_module = picc_reader_module;
}
unsigned char harware_specification_get_picc_reader_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->picc_reader_module;
}
//===============================================================================================================================================
void harware_specification_set_chinese_font_library(hardware_specification* thisHardwareSpecification, unsigned char chinese_font_library) {
	 thisHardwareSpecification->chinese_font_library = chinese_font_library;
}
unsigned char harware_specification_get_chinese_font_library(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->chinese_font_library;
}
void harware_specification_set_version_information_of_font_library(hardware_specification* thisHardwareSpecification, unsigned char version_information_of_font_library) {
	 thisHardwareSpecification->version_information_of_font_library = version_information_of_font_library;
}
unsigned char harware_specification_get_version_information_of_font_library(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->version_information_of_font_library;
}
//===============================================================================================================================================
void harware_specification_set_icc_reader_module(hardware_specification* thisHardwareSpecification, unsigned char icc_reader_module) {
	 thisHardwareSpecification->icc_reader_module = icc_reader_module;
}
unsigned char harware_specification_get_icc_reader_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->icc_reader_module;
}
//===============================================================================================================================================
void harware_specification_set_magnetic_reader_module(hardware_specification* thisHardwareSpecification, unsigned char magnetic_reader_module) {
	 thisHardwareSpecification->magnetic_reader_module = magnetic_reader_module;
}
unsigned char harware_specification_get_magnetic_reader_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->magnetic_reader_module;
}
//===============================================================================================================================================
void harware_specification_set_tilt_sensor_module(hardware_specification* thisHardwareSpecification, unsigned char tilt_sensor_module) {
	 thisHardwareSpecification->tilt_sensor_module = tilt_sensor_module;
}
unsigned char harware_specification_get_tilt_sensor_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->tilt_sensor_module;
}
//===============================================================================================================================================
void harware_specification_set_wcdma_module(hardware_specification* thisHardwareSpecification, unsigned char wcdma_module) {
	 thisHardwareSpecification->wcdma_module = wcdma_module;
}
unsigned char harware_specification_get_wcdma_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->wcdma_module;
}
//===============================================================================================================================================
void harware_specification_set_touch_screen_module(hardware_specification* thisHardwareSpecification, unsigned char touch_screen_module) {
	 thisHardwareSpecification->touch_screen_module = touch_screen_module;
}
unsigned char harware_specification_get_touch_screen_module(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->touch_screen_module;
}
//===============================================================================================================================================
void harware_specification_set_serial_number(hardware_specification* thisHardwareSpecification, char * serialNumber) {
	hps_memset(thisHardwareSpecification->serialNumber, 0, sizeof(thisHardwareSpecification->serialNumber));
	hps_cstr_copy_padded(thisHardwareSpecification->serialNumber, serialNumber, sizeof(serialNumber) - 1);
}
char* harware_specification_get_serial_number(hardware_specification* thisHardwareSpecification) {
	return thisHardwareSpecification->serialNumber;
}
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
