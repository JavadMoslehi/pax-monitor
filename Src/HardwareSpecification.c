#include "../Inc/HardwareSpecification.h"

//===============================================================================================================================================
void harwareSpecification_setModel(HardwareSpecification* thisHardwareSpecification, unsigned char model) {
	thisHardwareSpecification->model = model;
}
unsigned char harwareSpecification_getModel(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->model;
}
//===============================================================================================================================================
void harwareSpecification_setPrinterModule(HardwareSpecification* thisHardwareSpecification, unsigned char printerModule) {
	thisHardwareSpecification->printerModule= printerModule;
}
unsigned char harwareSpecification_getPrinterModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->printerModule;
}
//===============================================================================================================================================
void harwareSpecification_setModemModule(HardwareSpecification* thisHardwareSpecification, unsigned char modemModule) {
	memset(thisHardwareSpecification->modemModule, 0, sizeof(modemModule));
	switch (modemModule) {
	case 0:
		break;
	case 0x01:
		strncpy(thisHardwareSpecification->modemModule, "TDK 73K222 1200 / 1200", sizeof(thisHardwareSpecification->modemModule));
		break;
	case 0x02:
		strncpy(thisHardwareSpecification->modemModule, "TDK 73K224 2400 / 2400", sizeof(thisHardwareSpecification->modemModule));
		break;
	case 0x10:
		strncpy(thisHardwareSpecification->modemModule, "Silicon 2414 14.4k / 2400", sizeof(thisHardwareSpecification->modemModule));
		break;
	case 0x20:
		strncpy(thisHardwareSpecification->modemModule, "conexant 81802 33.6k / 9600", sizeof(thisHardwareSpecification->modemModule));
		break;
	case 0x40:
		strncpy(thisHardwareSpecification->modemModule, "conexant 93001 - V92 56k / 9600", sizeof(thisHardwareSpecification->modemModule));
		break;
	case 0x41:
		strncpy(thisHardwareSpecification->modemModule, "conexant 93001 - V32B 14.4K / 9600", sizeof(thisHardwareSpecification->modemModule));
		break;
	case 0x80:
		strncpy(thisHardwareSpecification->modemModule, "Zilog combine Modem 14.4K / 2400", sizeof(thisHardwareSpecification->modemModule));
		break;
	}
}
char* harwareSpecification_getModemModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->modemModule;
}
void harwareSpecification_setModemHighestSynchronizationBaudrate(HardwareSpecification* thisHardwareSpecification, unsigned char modemHighestSynchronizationBaudrate) {
	switch (modemHighestSynchronizationBaudrate) 	{
	case 1:
		thisHardwareSpecification->modemHighestSynchronizationBaudrate = 1200;
		break;
	case 2:
		thisHardwareSpecification->modemHighestSynchronizationBaudrate = 2400;
		break;
	case 3:
		thisHardwareSpecification->modemHighestSynchronizationBaudrate = 9600;
		break;
	case 4:
		thisHardwareSpecification->modemHighestSynchronizationBaudrate = 14400;
		break;
	}
}
int harwareSpecification_getModemHighestSynchronizationBaudrate(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->modemHighestSynchronizationBaudrate;
}
void harwareSpecification_setModemHighestAsynchronizationBaudrate(HardwareSpecification* thisHardwareSpecification, unsigned char modemHighestAsynchronizationBaudrate) {
	switch (modemHighestAsynchronizationBaudrate) {
	case 1: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 1200; break;
	case 2: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 2400; break;
	case 3: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 4800; break;
	case 4: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 7200; break;
	case 5: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 9600; break;
	case 6: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 12000; break;
	case 7: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 14400; break;
	case 8: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 19200; break;
	case 9: thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 24000; break;
	case 10:thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 26400; break;
	case 11:thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 28800; break;
	case 12:thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 31200; break;
	case 13:thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 33600; break;
	case 14:thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 48000; break;
	case 15:thisHardwareSpecification->modemHighestAsynchronizationBaudrate = 56000; break;
	}
}
int harwareSpecification_getModemHighestAsynchronizationBaudrate(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->modemHighestAsynchronizationBaudrate;
}
//===============================================================================================================================================
void harwareSpecification_setPciModule(HardwareSpecification* thisHardwareSpecification, unsigned char pciModule) {
	 thisHardwareSpecification->pciModule = pciModule;
}
unsigned char harwareSpecification_getPciModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->pciModule;
}
//===============================================================================================================================================
void harwareSpecification_setUsbHostInterface(HardwareSpecification* thisHardwareSpecification, unsigned char usbHostInterface) {
	 thisHardwareSpecification->usbHostInterface = usbHostInterface;
}
unsigned char harwareSpecification_getUsbHostInterface(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->usbHostInterface;
}
//===============================================================================================================================================
void harwareSpecification_setUsbDeviceInterface(HardwareSpecification* thisHardwareSpecification, unsigned char usbDeviceInterface) {
	 thisHardwareSpecification->usbDeviceInterface = usbDeviceInterface;
}
unsigned char harwareSpecification_getUsbDeviceInterface(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->usbDeviceInterface;
}
//===============================================================================================================================================
void harwareSpecification_setLanModule(HardwareSpecification* thisHardwareSpecification, unsigned char lanModule) {
	 thisHardwareSpecification->lanModule = lanModule;
}
unsigned char harwareSpecification_getLanModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->lanModule;
}
//===============================================================================================================================================
void harwareSpecification_setGprsModule(HardwareSpecification* thisHardwareSpecification, unsigned char gprsModule) {
	 thisHardwareSpecification->gprsModule = gprsModule;
}
unsigned char harwareSpecification_getGprsModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->gprsModule;
}
//===============================================================================================================================================
void harwareSpecification_setCdmaModule(HardwareSpecification* thisHardwareSpecification, unsigned char cdmaModule) {
	 thisHardwareSpecification->cdmaModule = cdmaModule;
}
unsigned char harwareSpecification_getCdmaModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->cdmaModule;
}
//===============================================================================================================================================
void harwareSpecification_setWifiModule(HardwareSpecification* thisHardwareSpecification, unsigned char wifiModule) {
	 thisHardwareSpecification->wifiModule = wifiModule;
}
unsigned char harwareSpecification_getWifiModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->wifiModule;
}
//===============================================================================================================================================
void harwareSpecification_setPiccReaderModule(HardwareSpecification* thisHardwareSpecification, unsigned char piccReaderModule) {
	 thisHardwareSpecification->piccReaderModule = piccReaderModule;
}
unsigned char harwareSpecification_getPiccReaderModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->piccReaderModule;
}
//===============================================================================================================================================
void harwareSpecification_setChineseFontLibrary(HardwareSpecification* thisHardwareSpecification, unsigned char chineseFontLibrary) {
	 thisHardwareSpecification->chineseFontLibrary = chineseFontLibrary;
}
unsigned char harwareSpecification_getChineseFontLibrary(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->chineseFontLibrary;
}
void harwareSpecification_setVersionInformationOfFontLibrary(HardwareSpecification* thisHardwareSpecification, unsigned char versionInformationOfFontLibrary) {
	 thisHardwareSpecification->versionInformationOfFontLibrary = versionInformationOfFontLibrary;
}
unsigned char harwareSpecification_getVersionInformationOfFontLibrary(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->versionInformationOfFontLibrary;
}
//===============================================================================================================================================
void harwareSpecification_setIccReaderModule(HardwareSpecification* thisHardwareSpecification, unsigned char iccReaderModule) {
	 thisHardwareSpecification->iccReaderModule = iccReaderModule;
}
unsigned char harwareSpecification_getIccReaderModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->iccReaderModule;
}
//===============================================================================================================================================
void harwareSpecification_setMagneticReaderModule(HardwareSpecification* thisHardwareSpecification, unsigned char magneticReaderModule) {
	 thisHardwareSpecification->magneticReaderModule = magneticReaderModule;
}
unsigned char harwareSpecification_getMagneticReaderModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->magneticReaderModule;
}
//===============================================================================================================================================
void harwareSpecification_setTiltSensorModule(HardwareSpecification* thisHardwareSpecification, unsigned char tiltSensorModule) {
	 thisHardwareSpecification->tiltSensorModule = tiltSensorModule;
}
unsigned char harwareSpecification_getTiltSensorModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->tiltSensorModule;
}
//===============================================================================================================================================
void harwareSpecification_setWcdmaModule(HardwareSpecification* thisHardwareSpecification, unsigned char wcdmaModule) {
	 thisHardwareSpecification->wcdmaModule = wcdmaModule;
}
unsigned char harwareSpecification_getWcdmaModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->wcdmaModule;
}
//===============================================================================================================================================
void harwareSpecification_setTouchScreenModule(HardwareSpecification* thisHardwareSpecification, unsigned char touchScreenModule) {
	 thisHardwareSpecification->touchScreenModule = touchScreenModule;
}
unsigned char harwareSpecification_getTouchScreenModule(HardwareSpecification* thisHardwareSpecification) {
	return thisHardwareSpecification->touchScreenModule;
}
//===============================================================================================================================================
void harwareSpecification_setSerialNumber(HardwareSpecification* thisHardwareSpecification, char * serialNumber) {
	memset(thisHardwareSpecification->serialNumber, 0, sizeof(thisHardwareSpecification->serialNumber));
	strncpy(thisHardwareSpecification->serialNumber, serialNumber, sizeof(serialNumber) - 1);
}
char* harwareSpecification_getSerialNumber(HardwareSpecification* thisHardwareSpecification) {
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
