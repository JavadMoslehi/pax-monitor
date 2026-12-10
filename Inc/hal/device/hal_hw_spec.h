#ifndef _HARWARESPECIFICATION_H
#define _HARWARESPECIFICATION_H

//===============================================================================================================================================

#include "app/primitive_types.h"
//#include <posapi.h>

//===============================================================================================================================================
typedef enum {
	TERMINAL_MODEL_UNKNOWN = 0,
	TERMINAL_MODEL_D210 = 16,
	TERMINAL_MODEL_S910 = 26,
	TERMINAL_MODEL_S80 = 7,
	TERMINAL_MODEL_S90 = 10,
	TERMINAL_MODEL_S58 = 14,
} terminal_model;

typedef union {
	unsigned char mono;
	unsigned char color;
	unsigned char touch;
} lcd_type;
//===============================================================================================================================================
typedef struct {
	unsigned char model;

	unsigned char printer_module;

	unsigned char modem_module[32 +1];
	int modem_highest_synchronization_baudrate;
	int modem_highest_asynchronization_baudrate;

	unsigned char pci_module;

	unsigned char usb_host_interface;

	unsigned char usb_device_interface;

	unsigned char lan_module;

	unsigned char gprs_module;

	unsigned char cdma_module;

	unsigned char wifi_module;

	unsigned char picc_reader_module;

	unsigned char chinese_font_library;
	unsigned char version_information_of_font_library;
	unsigned char icc_reader_module;
	unsigned char magnetic_reader_module;
	unsigned char tilt_sensor_module;
	unsigned char wcdma_module;
	unsigned char touch_screen_module;
	//==========================================================================================================================================
	unsigned char serialNumber[32 + 1];
	//LcdType lcdType;
} hardware_specification;
//===============================================================================================================================================
void harware_specification_set_model(hardware_specification* thisHardwareSpecification, unsigned char model);
unsigned char harware_specification_get_model(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_printer_module(hardware_specification* thisHardwareSpecification, unsigned char printer_module);
unsigned char harware_specification_get_printer_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_modem_module(hardware_specification* thisHardwareSpecification, unsigned char modem_module);
char* harware_specification_get_modem_module(hardware_specification* thisHardwareSpecification);
void harware_specification_set_modem_highest_synchronization_baudrate(hardware_specification* thisHardwareSpecification, unsigned char modem_highest_synchronization_baudrate);
int harware_specification_get_modem_highest_synchronization_baudrate(hardware_specification* thisHardwareSpecification);
void harware_specification_set_modem_highest_asynchronization_baudrate(hardware_specification* thisHardwareSpecification, unsigned char modem_highest_asynchronization_baudrate);
int harware_specification_get_modem_highest_asynchronization_baudrate(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_pci_module(hardware_specification* thisHardwareSpecification, unsigned char pci_module);
unsigned char harware_specification_get_pci_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_usb_host_interface(hardware_specification* thisHardwareSpecification, unsigned char usb_host_interface);
unsigned char harware_specification_get_usb_host_interface(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_usb_device_interface(hardware_specification* thisHardwareSpecification, unsigned char usb_device_interface);
unsigned char harware_specification_get_usb_device_interface(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_lan_module(hardware_specification* thisHardwareSpecification, unsigned char lan_module);
unsigned char harware_specification_get_lan_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_gprs_module(hardware_specification* thisHardwareSpecification, unsigned char gprs_module);
unsigned char harware_specification_get_gprs_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_cdma_module(hardware_specification* thisHardwareSpecification, unsigned char cdma_module);
unsigned char harware_specification_get_cdma_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_wifi_module(hardware_specification* thisHardwareSpecification, unsigned char wifi_module);
unsigned char harware_specification_get_wifi_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_picc_reader_module(hardware_specification* thisHardwareSpecification, unsigned char picc_reader_module);
unsigned char harware_specification_get_picc_reader_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_chinese_font_library(hardware_specification* thisHardwareSpecification, unsigned char chinese_font_library);
unsigned char harware_specification_get_chinese_font_library(hardware_specification* thisHardwareSpecification);
void harware_specification_set_version_information_of_font_library(hardware_specification* thisHardwareSpecification, unsigned char version_information_of_font_library);
unsigned char harware_specification_get_version_information_of_font_library(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_icc_reader_module(hardware_specification* thisHardwareSpecification, unsigned char icc_reader_module);
unsigned char harware_specification_get_icc_reader_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_magnetic_reader_module(hardware_specification* thisHardwareSpecification, unsigned char magnetic_reader_module);
unsigned char harware_specification_get_magnetic_reader_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_tilt_sensor_module(hardware_specification* thisHardwareSpecification, unsigned char tilt_sensor_module);
unsigned char harware_specification_get_tilt_sensor_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_wcdma_module(hardware_specification* thisHardwareSpecification, unsigned char wcdma_module);
unsigned char harware_specification_get_wcdma_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_touch_screen_module(hardware_specification* thisHardwareSpecification, unsigned char touch_screen_module);
unsigned char harware_specification_get_touch_screen_module(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================
void harware_specification_set_serial_number(hardware_specification* thisHardwareSpecification, char* serialNumber);
char* harware_specification_get_serial_number(hardware_specification* thisHardwareSpecification);
//===============================================================================================================================================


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

typedef struct {
    unsigned char model;
    unsigned char has_contactless_reader;
    unsigned char has_contact_reader;
} device;

extern device thisDevice;
extern int deviceModel;

void hal_hw_spec_detect_device(void);

#endif


