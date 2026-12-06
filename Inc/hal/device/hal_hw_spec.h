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
} TerminalModel;

typedef union {
	unsigned char mono;
	unsigned char color;
	unsigned char touch;
} LcdType;
//===============================================================================================================================================
typedef struct {
	unsigned char model;

	unsigned char printerModule;

	unsigned char modemModule[32 +1];
	int modemHighestSynchronizationBaudrate;
	int modemHighestAsynchronizationBaudrate;

	unsigned char pciModule;

	unsigned char usbHostInterface;

	unsigned char usbDeviceInterface;

	unsigned char lanModule;

	unsigned char gprsModule;

	unsigned char cdmaModule;

	unsigned char wifiModule;

	unsigned char piccReaderModule;

	unsigned char chineseFontLibrary;
	unsigned char versionInformationOfFontLibrary;
	unsigned char iccReaderModule;
	unsigned char magneticReaderModule;
	unsigned char tiltSensorModule;
	unsigned char wcdmaModule;
	unsigned char touchScreenModule;
	//==========================================================================================================================================
	unsigned char serialNumber[32 + 1];
	//LcdType lcdType;
} HardwareSpecification;
//===============================================================================================================================================
void harwareSpecification_setModel(HardwareSpecification* thisHardwareSpecification, unsigned char model);
unsigned char harwareSpecification_getModel(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setPrinterModule(HardwareSpecification* thisHardwareSpecification, unsigned char printerModule);
unsigned char harwareSpecification_getPrinterModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setModemModule(HardwareSpecification* thisHardwareSpecification, unsigned char modemModule);
char* harwareSpecification_getModemModule(HardwareSpecification* thisHardwareSpecification);
void harwareSpecification_setModemHighestSynchronizationBaudrate(HardwareSpecification* thisHardwareSpecification, unsigned char modemHighestSynchronizationBaudrate);
int harwareSpecification_getModemHighestSynchronizationBaudrate(HardwareSpecification* thisHardwareSpecification);
void harwareSpecification_setModemHighestAsynchronizationBaudrate(HardwareSpecification* thisHardwareSpecification, unsigned char modemHighestAsynchronizationBaudrate);
int harwareSpecification_getModemHighestAsynchronizationBaudrate(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setPciModule(HardwareSpecification* thisHardwareSpecification, unsigned char pciModule);
unsigned char harwareSpecification_getPciModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setUsbHostInterface(HardwareSpecification* thisHardwareSpecification, unsigned char usbHostInterface);
unsigned char harwareSpecification_getUsbHostInterface(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setUsbDeviceInterface(HardwareSpecification* thisHardwareSpecification, unsigned char usbDeviceInterface);
unsigned char harwareSpecification_getUsbDeviceInterface(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setLanModule(HardwareSpecification* thisHardwareSpecification, unsigned char lanModule);
unsigned char harwareSpecification_getLanModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setGprsModule(HardwareSpecification* thisHardwareSpecification, unsigned char gprsModule);
unsigned char harwareSpecification_getGprsModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setCdmaModule(HardwareSpecification* thisHardwareSpecification, unsigned char cdmaModule);
unsigned char harwareSpecification_getCdmaModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setWifiModule(HardwareSpecification* thisHardwareSpecification, unsigned char wifiModule);
unsigned char harwareSpecification_getWifiModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setPiccReaderModule(HardwareSpecification* thisHardwareSpecification, unsigned char piccReaderModule);
unsigned char harwareSpecification_getPiccReaderModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setChineseFontLibrary(HardwareSpecification* thisHardwareSpecification, unsigned char chineseFontLibrary);
unsigned char harwareSpecification_getChineseFontLibrary(HardwareSpecification* thisHardwareSpecification);
void harwareSpecification_setVersionInformationOfFontLibrary(HardwareSpecification* thisHardwareSpecification, unsigned char versionInformationOfFontLibrary);
unsigned char harwareSpecification_getVersionInformationOfFontLibrary(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setIccReaderModule(HardwareSpecification* thisHardwareSpecification, unsigned char iccReaderModule);
unsigned char harwareSpecification_getIccReaderModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setMagneticReaderModule(HardwareSpecification* thisHardwareSpecification, unsigned char magneticReaderModule);
unsigned char harwareSpecification_getMagneticReaderModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setTiltSensorModule(HardwareSpecification* thisHardwareSpecification, unsigned char tiltSensorModule);
unsigned char harwareSpecification_getTiltSensorModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setWcdmaModule(HardwareSpecification* thisHardwareSpecification, unsigned char wcdmaModule);
unsigned char harwareSpecification_getWcdmaModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setTouchScreenModule(HardwareSpecification* thisHardwareSpecification, unsigned char touchScreenModule);
unsigned char harwareSpecification_getTouchScreenModule(HardwareSpecification* thisHardwareSpecification);
//===============================================================================================================================================
void harwareSpecification_setSerialNumber(HardwareSpecification* thisHardwareSpecification, char* serialNumber);
char* harwareSpecification_getSerialNumber(HardwareSpecification* thisHardwareSpecification);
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

extern int deviceModel;

#endif


