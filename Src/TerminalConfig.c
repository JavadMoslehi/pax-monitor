#include "../Inc/TerminalConfig.h"
//=========================================================================================================================
#include "../Inc/Common.h"
//=========================================================================================================================
#define TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfMain"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub0"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub1"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub2"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub3"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub4"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub5"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub6"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub7"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub8"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub9"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub10"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub11"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub12"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub13"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub14"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub15"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub16"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub17"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub18"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub19"
//===============================================================================================================================================
#define TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_SHIFT					"ShiftOfMain"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_SHIFT				"ShiftOfSub0"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_SHIFT				"ShiftOfSub1"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_SHIFT				"ShiftOfSub2"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_SHIFT				"ShiftOfSub3"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_SHIFT				"ShiftOfSub4"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_SHIFT				"ShiftOfSub5"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_SHIFT				"ShiftOfSub6"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_SHIFT				"ShiftOfSub7"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_SHIFT				"ShiftOfSub8"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_SHIFT				"ShiftOfSub9"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_SHIFT				"ShiftOfSub10"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_SHIFT				"ShiftOfSub11"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_SHIFT				"ShiftOfSub12"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_SHIFT				"ShiftOfSub13"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_SHIFT				"ShiftOfSub14"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_SHIFT				"ShiftOfSub15"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_SHIFT				"ShiftOfSub16"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_SHIFT				"ShiftOfSub17"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_SHIFT				"ShiftOfSub18"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_SHIFT				"ShiftOfSub19"
//===============================================================================================================================================
char* terminalConfig_getMainAllTransactionsFileName() {//const char* const terminalConfig_getAllTransactionsFileNameOfMainBusinessId() {
	return TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS;
}
char* terminalConfig_getSubAllTransactionsFileName(int index) {//const char* const terminalConfig_getAllTransactionsFileNameOfSubBusinessId(int index) {
	if (index < 0) {
		return NULL;
	}
	switch (index) {
	case 0:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 1:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 2:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 3:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 4:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 5:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 6:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 7:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 8:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 9:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 10: return TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 11: return TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 12: return TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 13: return TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 14: return TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 15: return TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 16: return TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 17: return TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 18: return TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 19: return TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_ALL_TRANSACTIONS;
	default:
		break;
	}
	return NULL;
}
//===============================================================================================================================================
char* terminalConfig_getMainShiftFileName() {
	return TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_SHIFT;
}
char* terminalConfig_getSubShiftFileName(int index) {
	if (index < 0)
		return NULL;
	switch (index) {
	case 0:return TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_SHIFT;
	case 1:return TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_SHIFT;
	case 2:return TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_SHIFT;
	case 3:return TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_SHIFT;
	case 4:return TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_SHIFT;
	case 5:return TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_SHIFT;
	case 6:return TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_SHIFT;
	case 7:return TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_SHIFT;
	case 8:return TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_SHIFT;
	case 9:return TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_SHIFT;
	case 10:return TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_SHIFT;
	case 11:return TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_SHIFT;
	case 12:return TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_SHIFT;
	case 13:return TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_SHIFT;
	case 14:return TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_SHIFT;
	case 15:return TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_SHIFT;
	case 16:return TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_SHIFT;
	case 17:return TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_SHIFT;
	case 18:return TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_SHIFT;
	case 19:return TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_SHIFT;
	default:
		break;
	}
	return NULL;
}
//===============================================================================================================================================
const char* terminalConfig_getMerchantAdderss(const char* szTerminalID) {
	if (strcmp(terminalConfig_getMainTerminalId(), szTerminalID) == 0 || strcmp(terminalConfig_getChargeTerminalId(), szTerminalID) == 0)
		return terminalConfig_getMainMerchantAddress();
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		if (strcmp(terminalConfig_getSubTerminalId(i), szTerminalID) == 0) {
			return terminalConfig_getSubMerchantAddress(i);
		}
	}
	return (char*) NULL;	
}
const char* terminalConfig_getMerchantPostalCode(const char* szTerminalID) {
	if (strcmp(terminalConfig_getMainTerminalId(), szTerminalID) == 0 || strcmp(terminalConfig_getChargeTerminalId(), szTerminalID) == 0)
		return terminalConfig_getMainMerchantPostalCode();
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		if (strcmp(terminalConfig_getSubTerminalId(i), szTerminalID) == 0) {
			return terminalConfig_getSubMerchantPostalCode(i);
		}
	}
	return (char*)NULL;
}
const char* terminalConfig_getMerchantPhoneNumber(const char* szTerminalID) {
	if (strcmp(terminalConfig_getMainTerminalId(), szTerminalID) == 0 || strcmp(terminalConfig_getChargeTerminalId(), szTerminalID) == 0) {
		return terminalConfig_getMainMerchantPhoneNumber(); 
	}
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		if (strcmp(terminalConfig_getSubTerminalId(i), szTerminalID) == 0) {
			return terminalConfig_getSubMerchantPhoneNumber(i);
		}
	}
	return (char*)NULL;
}
const char* terminalConfig_getMerchantName(const char* szTerminalID) {
	if ((strcmp(terminalConfig_getMainTerminalId(), szTerminalID) == 0)
		||
		(strcmp(terminalConfig_getChargeTerminalId(), szTerminalID) == 0)) {
		return terminalConfig_getMainMerchantName();
	}
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		if (strcmp(terminalConfig_getSubTerminalId(i), szTerminalID) == 0) {
			return terminalConfig_getSubMerchantName(i);
		}
	}
	return (char*)NULL;
}
const char* terminalConfig_getMerchantId(const char* terminalId) {
	if (strcmp(terminalConfig_getMainTerminalId(), terminalId) == 0)
		return terminalConfig_getMainMerchantId();
	if (strcmp(terminalConfig_getChargeTerminalId(), terminalId) == 0)
		return terminalConfig_getChargeMerchantId();
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
			return terminalConfig_getSubMerchantId(i);
	}
}
	return (char*)NULL;
}
const char* terminalConfig_getAllTransactionsFileName(const char* terminalId) {
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalId: %s", terminalId);
	if (
		(strcmp(terminalId, terminalConfig_getMainTerminalId()) == 0)
		||
		(strcmp(terminalId, terminalConfig_getChargeTerminalId()) == 0)
		) {
		debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "%s", terminalConfig_getMainAllTransactionsFileName());
		return terminalConfig_getMainAllTransactionsFileName();
	}
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {

		if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
			debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "%s", terminalConfig_getSubAllTransactionsFileName(i));
			return terminalConfig_getSubAllTransactionsFileName(i);
		}
	}
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	return (char*)NULL;
}
const char* terminalConfig_getMerchantShiftsFileName(const char* szTerminalID) {
	if (strcmp(terminalConfig_getMainTerminalId(), szTerminalID) == 0
		||
		strcmp(terminalConfig_getChargeTerminalId(), szTerminalID) == 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "%s", terminalConfig_getMainShiftFileName());
		return terminalConfig_getMainShiftFileName();
	}

	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		if (strcmp(terminalConfig_getSubTerminalId(i), szTerminalID) == 0) {
			debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "%s", terminalConfig_getSubShiftFileName(i));
			return terminalConfig_getSubShiftFileName(i);
		}
	}
	return (char*)NULL;
}
Shift* terminalConfig_getMerchantCurrentShift(const char* szTerminalID) {//terminalConfig_getShift
	if (*szTerminalID == '\0') {
		return (Shift*)NULL;
	}
	if ((strcmp(terminalConfig_getMainTerminalId(), szTerminalID) == 0) || (strcmp(terminalConfig_getChargeTerminalId(), szTerminalID) == 0)) {
		return &mainShift;
	}

	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		if (strcmp(terminalConfig_getSubTerminalId(i), szTerminalID) == 0) {
			return &subShift[i];
		}
	}
	return (Shift*)NULL;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
void terminalConfig_setGprsConnection(TerminalConfig* pMerInf, const char* szAPN, const char* szHostIP, unsigned short uHostPort, unsigned short uLocalPort) {

	pMerInf->netSetting.connectionType = CONNECTION_TYPE_GPRS;
	strcpy(pMerInf->netSetting.gprs.apn, szAPN);
	strcpy(pMerInf->netSetting.gprs.hostIP, szHostIP);
	pMerInf->netSetting.gprs.hostPort = uHostPort;
	pMerInf->netSetting.gprs.localPort = uLocalPort;
}
void terminalConfig_setWifiConnection(TerminalConfig* pMerInf, const char* szSSID, const char* szPASS, const char* szLocalIP, unsigned short uLocalPort, const char* szSubMask, const char* szGatway, const char* szDNS1, const char* szDNS2, unsigned short byEnc_Mode, unsigned short byEnc_Index, unsigned short byDHCP_Flag) {
	pMerInf->netSetting.connectionType = CONNECTION_TYPE_WIFI;
	strcpy(pMerInf->netSetting.wifi.ssid, szSSID);
	strcpy(pMerInf->netSetting.wifi.ssid, szPASS);
	strcpy(pMerInf->netSetting.wifi.ssid, szLocalIP);
	pMerInf->netSetting.wifi.localPort = uLocalPort;
	strcpy(pMerInf->netSetting.wifi.subnetMask, szSubMask);
	strcpy(pMerInf->netSetting.wifi.gateWay, szGatway);
	strcpy(pMerInf->netSetting.wifi.dns1, szDNS1);
	strcpy(pMerInf->netSetting.wifi.dns2, szDNS2);
	pMerInf->netSetting.wifi.encryptedMode = byEnc_Mode;
	pMerInf->netSetting.wifi.encryptedIndex = byEnc_Index;
	pMerInf->netSetting.wifi.dhcpFlag = byDHCP_Flag;
}
void terminalConfig_setLanConnection(TerminalConfig* pMerInf, const char* szHostIP, const char* szLocalIP, unsigned short uHostPort, const char* szBroadcastIpAddress, const char* szSubNetworkMask) {
	pMerInf->netSetting.connectionType = CONNECTION_TYPE_LAN;
	strcpy(pMerInf->netSetting.lan.hostIP, szHostIP);
	strcpy(pMerInf->netSetting.lan.localIP, szLocalIP);
	pMerInf->netSetting.lan.hostPort = uHostPort;
	strcpy(pMerInf->netSetting.lan.broadcastIpAddress, szBroadcastIpAddress);
	strcpy(pMerInf->netSetting.lan.subNetworkMask, szSubNetworkMask);
}

void terminalConfig_setHdlcConnection(TerminalConfig* pMerInf, const char* szTelNumber1, const char* szTelNumber2, const unsigned char* byNii, unsigned char bTone) {
	pMerInf->netSetting.connectionType = CONNECTION_TYPE_HDLC;
	strcpy(pMerInf->netSetting.hdlc.telephoneNumber1, szTelNumber1);
	strcpy(pMerInf->netSetting.hdlc.telephoneNumber2, szTelNumber2);
	memcpy(pMerInf->netSetting.hdlc.nii, byNii, 5);
	pMerInf->netSetting.hdlc.toneStatus = bTone;
}

void terminalConfig_reset(TerminalConfig* thisTerminalConfig) {
	memset(thisTerminalConfig, 0, sizeof(*thisTerminalConfig));
}

void terminalConfig_setNetSetting(TerminalConfig* pMerInf, unsigned char byConnectionType, ...) {
	va_list vl;
	va_start(vl, byConnectionType);

	switch (byConnectionType) {
	case CONNECTION_TYPE_GPRS:
	{
		char* szAPN = va_arg(vl, char*);
		char* szHostIP = va_arg(vl, char*);
		unsigned short uHostPort = va_arg(vl, unsigned short);
		unsigned short uLocalPort = va_arg(vl, unsigned short);
		terminalConfig_setGprsConnection(pMerInf, szAPN, szHostIP, uHostPort, uLocalPort);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		char* szHostIP = va_arg(vl, char*);
		char* szLocalIP = va_arg(vl, char*);
		unsigned short uHostPort = va_arg(vl, unsigned short);
		char* szBroadcastIpAddress = va_arg(vl, char*);
		char* szSubNetworkMask = va_arg(vl, char*);
		terminalConfig_setLanConnection(pMerInf, szHostIP, szLocalIP, uHostPort, szBroadcastIpAddress, szSubNetworkMask);
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		char* szTelNumber1 = va_arg(vl, char*);
		char* szTelNumber2 = va_arg(vl, char*);
		unsigned char* byNii = va_arg(vl, unsigned char*);
		unsigned char bTone = va_arg(vl, unsigned char);
		terminalConfig_setHdlcConnection(pMerInf, szTelNumber1, szTelNumber2, byNii, bTone);
	}
	break;
	case CONNECTION_TYPE_WIFI:
	{
		char* szSSID = va_arg(vl, char*);
		char* szPASS = va_arg(vl, char*);
		char* szLocalIP = va_arg(vl, char*);
		unsigned short uLocalPort = va_arg(vl, unsigned short);
		char* szSubMask = va_arg(vl, char*);
		char* szGatway = va_arg(vl, char*);
		char* szDNS1 = va_arg(vl, char*);
		char* szDNS2 = va_arg(vl, char*);
		unsigned char byEnc_Mode = va_arg(vl, unsigned char);
		unsigned char byEnc_Index = va_arg(vl, unsigned char);
		unsigned char byDHCP_Flag = va_arg(vl, unsigned char);
		terminalConfig_setWifiConnection(pMerInf, szSSID, szPASS, szLocalIP, uLocalPort, szSubMask, szGatway, szDNS1, szDNS2, byEnc_Mode, byEnc_Index, byDHCP_Flag);
	}
	break;
	}

	va_end(vl);
}






//=================================================================================================================================
bool terminalconfig_loadFile(void) {
	bool bRet = false;
	FileManagement* fs;
	char fileName[64];
	char szSN[32];
	int len;

	memset(szSN, 0, 32);
	ReadSN((unsigned char*)szSN);
	len = strlen(szSN);
	memset(fileName, 0, 64);
	if (len < 12) {
		int i;
		fileName[0] = 'M';
		for (i = 1; i < 12 - len; i++)
			fileName[i] = '0';
		strcpy(fileName + i, szSN);
	}
	else {
		fileName[0] = 'M';
		strcpy(fileName + 1, szSN + (len - 11));
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, "fileName: %s", fileName);
	if (fs = fileManagement_openFile(fileName)) {
		if (fileManagement_readFromFile(fs, &terminalConfig, sizeof(terminalConfig)) == sizeof(terminalConfig)) {
			bRet = true;
		}
		fileManagement_closeFile(fs);
	}
	return bRet;
}


bool terminalConfig_saveFile(void) {

	bool bRet = false;
	FileManagement* fileManagement;
	char fileName[64];
	char szSN[32];
	int len;

	memset(szSN, 0, 32);
	ReadSN((unsigned char*)szSN);
	len = strlen(szSN);
	memset(fileName, 0, 64);
	if (len < 12) {
		int i;
		fileName[0] = 'M';
		for (i = 1; i < 12 - len; i++) {
			fileName[i] = '0';
		}
		strcpy(fileName + i, szSN);
	}
	else {
		fileName[0] = 'M';
		strcpy(fileName + 1, szSN + (len - 11));
	}
	if (!(fileManagement = fileManagement_openFile(fileName))) {
		if (!(fileManagement = fileManagement_createFile(fileName))) {
		}
	}
	if (fileManagement) {
		if ((bRet = fileManagement_writeInFile(fileManagement, &terminalConfig, sizeof(terminalConfig))) > 0) {
			//if it is need do sth
		}
		fileManagement_closeFile(fileManagement);
	}
	return bRet;
}
//=================================================================================================================================
bool terminalConfig_initialize() {
	unsigned char terminalInformation[32] = { 0 };
	memset(&terminalInformation, 0, sizeof(terminalInformation));
	GetTermInfo(terminalInformation);
	//=========================================================================================================================
	if (terminalInformation[12] != 0) {
		//thisDevice.hasContactlessReader = true;
	}
	else {
		//thisDevice.hasContactlessReader = false;
	}
	//=========================================================================================================================
	if (terminalInformation[15] != 0) {
		//thisDevice.hasContactReader = true;
	}
	else {
		//thisDevice.hasContactReader = false;
	}
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	char i;
	for (i = 0; i < sizeof(terminalInformation); i++) {
		communicationPort_usb_integerArray_sendElementAsDecimal("terminalInformation[", i, "]: ", terminalInformation[i], ", ");
	}
#endif
	//=========================================================================================================================
	switch (terminalInformation[0]) {
	case 16:
	{
		deviceModel = DEVICE_MODEL_D210_COLOR;		
	}
	break;

	case 7:
	{
		ReadVerInfo(terminalInformation);
		if (terminalInformation[1] == 3) {

			switch (lcd_isColor()) {
			case true:
				deviceModel = DEVICE_MODEL_S80_COLOR;
				break;
			case false:
				deviceModel = DEVICE_MODEL_S80_MONO;
				break;
			}
		}
	}
	break;

	case 10:
	{

		ReadVerInfo(terminalInformation);
		if (terminalInformation[1] == 3) {
			switch (lcd_isColor()) {
			case true:
				deviceModel = DEVICE_MODEL_S90_COLOR;
				break;
			case false:
				deviceModel = DEVICE_MODEL_S90_MONO;
				break;
			}
		}
	}
	break;

	case 26:
	{
		

		ReadVerInfo(terminalInformation);
		if (terminalInformation[1] == 3) {
			switch (lcd_isColor()) {
			case true:
				deviceModel = DEVICE_MODEL_S910_COLOR;
				break;
			case false:
				deviceModel = DEVICE_MODEL_S910_MONO;
				break;
			}
		}
	}
	break;

	case 14:
	{
		
		ReadVerInfo(terminalInformation);
		if (terminalInformation[1] == 3) {
			switch (lcd_isColor()) {
			case true:
				deviceModel = DEVICE_MODEL_S58_COLOR;
				break;
			case false:
				deviceModel = DEVICE_MODEL_S58_MONO;
				break;
			}
		}
	}
	break;

	default:
	{
		deviceModel = DEVICE_MODEL_UNKNOWN;
	}
	break;
	}
	//=========================================================================================================================
	fontManagement_arabic_initialize();
	screen_arabicFont_initialize();
	printer_arabicFont_initialize();
	//=========================================================================================================================
	if (deviceModel == DEVICE_MODEL_UNKNOWN ) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_UMKHOWN_DEVICE);
		return 0;
	}
	return 1;
	//=========================================================================================================================
}
int terminalConfig_loadConfig() {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
	communicationPort_usb_string_send("terminalConfig_loadConfig() 1", "", "");
#endif
	char minimumAmountToPrint[12 + 1] = { 0 };

	memset(&terminalConfig, 0, sizeof(terminalConfig));
	if (!terminalconfig_loadFile()) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
		communicationPort_usb_string_send("terminalConfig_loadConfig() 2", "", "");
#endif
		sprintf(minimumAmountToPrint, "%d", MINIMUM_AMOUNT_TO_PRINT);

		terminalConfig_setDefaultForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_DARK_BLUE));
		terminalConfig_setDefaultBackGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));

		// bool bRes;
		switch (deviceModel) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);
			break;

		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S58_MONO:
			terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF);
			break;
		}


		terminalConfig_setKeyBeepStatus(false);
		terminalConfig.sleepStatus = true;
		terminalConfig.twoLineStatus = false;
		terminalConfig.receiptSignStatus = false;
		terminalConfig.ReceiptSignLines = 12;
		terminalConfig_setAutoChangeConnectionTypeStatus(false);
		terminalConfig.merchantPassword = 0;
		terminalConfig.qr.generationReceiptKind = SETTING_OF_QR_GENERATION_RECIEPT_KIND_MANUAL;

		terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
		//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
		terminalConfig_setMinimumAmountForPrint(minimumAmountToPrint);
		terminalConfig_setShiftStatus(false);
		//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
		//terminalConfig.printStatusForLargerThan50000Rials = true;


		//terminalConfig.settingsOfPaperReciept.customer = SETTINGS_OF_PAPER_RECIEPT_IS_PRINTING;
		terminalConfig.reserved[9] = 0x00;
		terminalConfig.reserved[8] = 0x00;
		terminalConfig.reserved[7] = 0x00;
		//v2.2.30-PF990624
		terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
		terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;//0x01;
		terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;

		switch (deviceModel) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			terminalConfig.reserved[11] = 0;
			break;
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S58_MONO:
			terminalConfig.reserved[11] = 1;
			break;
		}


		//Bootup Default PCPOS Settings
		//DEBUG("Bootup");
		terminalConfig.pcPosConnectionType = PC_POS_CONNECTION_TYPE_IS_SERIAL;
		terminalConfig.uECRPort = COM_USB;
		terminalConfig.pcPosStatus = false;
		terminalConfig.externalDevice = _MI2_ECR_EXT_DEVICE_TYPE_KICCC;
		strcpy(Attr, "115200,8,n,1");
		strcpy(stxPCPOS, "02");
		terminalConfig_saveFile();
		//=========================================================================================================================
		switch (deviceModel) {
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		{
			terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
			terminalConfig_setSslStatus(false);
			terminalConfig.netSetting.hdlc.baudrate = 0;
			//DEBUGDWORD(terminalConfig.hdlc.baudrate);
			strcpy(m_managementCenter.managementCode, "0");

			net_cleanup();
			net_init();
		}
		break;
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
		{
			communicationPort_usb_string_send("terminalConfig_loadConfig() 2", "", "");
			terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
			terminalConfig_setSslStatus(false);
			menu_apn_setApn();
			if (*terminalConfig.netSetting.gprs.apn == '\0') {
				menu_apn_setApnForIranKish();
			}
			//terminal_changeConnectionAPN();
			communicationPort_usb_string_send("terminalConfig_loadConfig() 2.1", "", "");
		}
		break;
		}
		strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
		terminalConfig_setSslStatus(false);
		//=========================================================================================================================

		//terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID , true);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
		communicationPort_usb_string_send("terminalConfig_loadConfig() 3", "", "");
#endif

		//if (*terminalConfig.businessId.main.merchant.id == '\0') {
		if (terminalConfig_getMainMerchantId()== NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
			communicationPort_usb_string_send("terminalConfig_loadConfig() 4", "", "");
#endif
			terminalConfig.supportSetting.staticPassword = 1356;
			terminalConfig.merchantPassword = 0;
			terminalConfig_setKeyBeepStatus(false);
			terminalConfig.twoLineStatus = false;
			terminalConfig.receiptSignStatus = false;
			terminalConfig.ReceiptSignLines = 12;
			terminalConfig.sleepStatus = true;
			terminalConfig_setAutoChangeConnectionTypeStatus(false);
			terminalConfig_setShiftPrintingStatus(false);
			strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
			terminalConfig_setSslStatus(false);
			terminalConfig.pcPosStatus = false;
			terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
			terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
			terminalConfig_setMinimumAmountForPrint(minimumAmountToPrint);
			terminalConfig_setShiftStatus(false);
			//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			terminalConfig.qr.generationReceiptKind = SETTING_OF_QR_GENERATION_RECIEPT_KIND_AUTOMATIC;
			strcpy(terminalConfig.netSetting.gprs.apn, "KICCC");
			strcpy(terminalConfig.netSetting.gprs.hostIP, SERVER_IP_CSTR);
			terminalConfig.netSetting.gprs.hostPort = SERVER_PORT_U16;
			strcpy(terminalConfig.netSetting.lan.hostIP, SERVER_IP_CSTR);
			terminalConfig.netSetting.lan.hostPort = SERVER_PORT_U16;
			terminalConfig_saveFile();
		}
		else {
			if (terminalConfig.menuStatus[8] == 1) {
				ManagementCenter m = m_managementCenter;//V2.3.61
				terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();//V2.3.61

				//terminalConfig.menuStatus[8] = 0;

#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
				communicationPort_usb_string_send("terminalConfig_loadConfig() 5", "", "");
#endif
			}
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
		communicationPort_usb_string_send("terminalConfig_loadConfig() 6", "", "");
#endif
	}
	else {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
		communicationPort_usb_string_send("terminalConfig_loadConfig() 7", "", "");
#endif
		terminal_loadManagement();
	}
	//===========================================================================================================================================
	terminalConfig_setTestKey("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
	if (strlen(terminalConfig.transactionSetting.pinBlockKey) == 0) {
		terminalConfig_setPinBlockKey("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
	}
	if (strlen(terminalConfig.transactionSetting.macKey) == 0) {
		terminalConfig_setMacKey("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
	}
	if (strlen(terminalConfig.transactionSetting.dataKey) == 0) {
		terminalConfig_setDataKey("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
	}
	if (strlen(terminalConfig.netSetting.gprs.hostIP) == 0) {
		strcpy(terminalConfig.netSetting.gprs.hostIP, SERVER_IP_CSTR);
		terminalConfig.netSetting.gprs.hostPort = SERVER_PORT_U16;
	}
	if (strlen(terminalConfig.netSetting.lan.hostIP) == 0) {
		strcpy(terminalConfig.netSetting.lan.hostIP, SERVER_IP_CSTR);
		terminalConfig.netSetting.lan.hostPort = SERVER_PORT_U16;
	}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
	communicationPort_usb_string_send("terminalConfig_loadConfig() 8", "", "");
#endif
	//===========================================================================================================================================
	return 0;
}
//=================================================================================================================================
bool terminalConfig_loadAllProjects() {
	project_sharing_loadFile();
	project_charity_loadFile();
	project_fixedAmount_loadFile();
	project_sobhanPurchaseWithId_loadFile();
	project_mahanPurchaseWithId_loadFile();
	project_isaco_loadFile();
	project_purchaseWithId_loadFile();
	project_noorInstitute_loadFile();
	project_bakery_loadFile();
	project_fuel_loadFile();
	project_purchaseWithConstantLengthId_loadFile();
	project_termeCard_loadFile();
	project_paymentService_loadFile();
	project_subsidy_loadFile();
	project_jahadKala_loadFile();
	project_kishLoverFirstMarket_loadFile();
	project_kishLoverSecondMarket_loadFile();

	//merchant_LoadCurrentShift();

	return true;
}
void terminalConfig_deleteAllProjects() {
	//project_sharing_delete();
	//project_charity_delete();
	project_fixedAmount_delete();
	project_mahanPurchaseWithId_delete();
	project_sobhanPurchaseWithId_delete();
	project_isaco_delete();
	project_fuel_delete();
	project_purchaseWithId_delete();
	project_noorInstitute_delete();
	project_bakery_delete();
	project_purchaseWithConstantLengthId_delete();
	project_termeCard_delete();
	project_paymentService_delete();
	project_subsidy_delete();
	project_jahadKala_delete();
	project_kishLoverFirstMarket_delete();
	project_kishLoverSecondMarket_delete();

	//project_purchaseWithId_delete();
	//project_isaco_delete();
	//project_sobhanPurchaseWithId_delete();
	//project_mahanPurchaseWithId_delete();
	//project_noorInstitute_delete();
	//project_fuel_delete();
	//project_bakery_delete();
	//project_fixedAmount_delete();
	////project_sharing_delete();
	////project_charity_delete();
	//project_purchaseWithConstantLengthId_delete();
	//project_termeCard_delete();
	//project_paymentService_delete();
}
//=================================================================================================================================
void terminalConfig_loadAllShifts() {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
	communicationPort_usb_string_send("terminalConfig_loadAllShifts() 1", "", "");
#endif
	int i;
	{
		memset(&mainShift, 0, sizeof(mainShift));

		for (i = 0; i < terminalConfig_getTotalSubLengthBusinessId(); i++) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
			communicationPort_usb_string_send("terminalConfig_loadAllShifts() 2", "", "");
#endif
			memset(&subShift[i], 0, sizeof(subShift[i]));
		}
	}
	{
		Shift* pShift;
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
		communicationPort_usb_string_send("terminalConfig_loadAllShifts() 3", "", "");
#endif
		pShift = terminalConfig_getMerchantCurrentShift(terminalConfig_getMainTerminalId());
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
		communicationPort_usb_string_send("terminalConfig_loadAllShifts() 4", "", "");
#endif
		if (pShift && (fexist((char*)terminalConfig_getMerchantShiftsFileName(terminalConfig_getMainTerminalId())) != -1)) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
			communicationPort_usb_string_send("terminalConfig_loadAllShifts() 5", "", "");
#endif
			merchant_LoadCurrentShift_v2(terminalConfig_getMainTerminalId());
		}

		for (i = 0; i < terminalConfig_getSubLengthBusinessId()/*terminalConfig_getTotalSubLengthBusinessId()*/; i++) {
			pShift = terminalConfig_getMerchantCurrentShift(terminalConfig_getSubTerminalId(i));
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
			communicationPort_usb_string_send("terminalConfig_loadAllShifts() 6", "", "");
#endif
			if (pShift && (fexist((char*)terminalConfig_getMerchantShiftsFileName(terminalConfig_getSubTerminalId(i))) != -1)) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
				communicationPort_usb_string_send("terminalConfig_loadAllShifts() 7", "", "");
#endif
				merchant_LoadCurrentShift_v2(terminalConfig_getSubTerminalId(i));
			}
		}
	}
}
//=================================================================================================================================

typedef struct {
	struct {
		unsigned char status;
		unsigned char printStatusForLargerThan50000RialsStatus;
	} customer;
	
	unsigned char merchant;
	unsigned char bill;
	
} RecieptSetting;
void terminalConfig_setSpecialTpduStatus(unsigned char specialTpduStatus) {
	terminalConfig.transactionSetting.specialTpduStatus = specialTpduStatus;
}
unsigned char terminalConfig_getSpecialTpduStatus() {
	return terminalConfig.transactionSetting.specialTpduStatus;
}
unsigned char terminalConfig_getCustomerRecieptStatus() {
	return terminalConfig.reserved[18];
}
void terminalConfig_setCustomerRecieptStatus(unsigned char customerRecieptStatus) {
	terminalConfig.reserved[18] = customerRecieptStatus;
}

unsigned char terminalConfig_getMerchantRecieptStatus() {
	return terminalConfig.reserved[16];
}
void terminalConfig_setMerchantRecieptStatus(unsigned char merchantRecieptStatus) {
	terminalConfig.reserved[16] = merchantRecieptStatus;
}

unsigned char terminalConfig_getBillRecieptStatus() {
	return terminalConfig.reserved[12];
}
void terminalConfig_setBillRecieptStatus(unsigned char billRecieptStatus) {
	terminalConfig.reserved[12] = billRecieptStatus;
}

unsigned char terminalConfig_getPaperRecieptHighLightStatus() {
	return terminalConfig.recieptPaperHighLightStatus;
}
void terminalConfig_setPaperRecieptHighLightStatus(unsigned char paperRecieptHighLightStatus) {
	 terminalConfig.recieptPaperHighLightStatus = paperRecieptHighLightStatus;
}

unsigned char terminalConfig_getShiftPrintingStatus() {
	return terminalConfig.shiftPrintingStatus;
}
void terminalConfig_setShiftPrintingStatus(unsigned char shiftPrintingStatus) {
	terminalConfig.shiftPrintingStatus = shiftPrintingStatus;
}

unsigned char terminalConfig_getKeyBeepStatus() {
	return terminalConfig.keyBeepStatus;
}
void terminalConfig_setKeyBeepStatus(unsigned char keyBeepStatus) {
	terminalConfig.keyBeepStatus = keyBeepStatus;
}

unsigned char terminalConfig_getAutoChangeConnectionTypeStatus() {
	return terminalConfig.netSetting.autoChangeConnectionTypeStatus;
}
void terminalConfig_setAutoChangeConnectionTypeStatus(unsigned char autoChangeConnectionTypeStatus) {
	terminalConfig.netSetting.autoChangeConnectionTypeStatus = autoChangeConnectionTypeStatus;
}

unsigned char terminalConfig_getConnectionType() {
	return terminalConfig.netSetting.connectionType;
}
void terminalConfig_setConnectionType(unsigned char connectionType) {
	terminalConfig.netSetting.connectionType = connectionType;
}

unsigned char terminalConfig_getSslStatus() {
	return terminalConfig.netSetting.sslStatus;
}
void terminalConfig_setSslStatus(unsigned char sslStatus) {
	terminalConfig.netSetting.sslStatus = sslStatus;
}


int terminalConfig_setPinBlockKey(char* inputPinBlockKey) {
	if (inputPinBlockKey == NULL) {
		return -1;
	}
	strcpy(terminalConfig.transactionSetting.pinBlockKey, inputPinBlockKey);
	//string_copy(terminalConfig.transactionSetting.pinBlockKey, ARRAY_LENGTH(terminalConfig.transactionSetting.pinBlockKey), inputPinBlockKey);
	return 0;
}
int terminalConfig_getPinBlockKey(char* outputPinBlockKey, int outputPinBlockKeyTotalLength) {
	if (outputPinBlockKey == NULL) {
		return -1;
	}
	if (string_length(terminalConfig.transactionSetting.pinBlockKey) > outputPinBlockKeyTotalLength - 1) {
		return -2;
	}
	string_copy(outputPinBlockKey, outputPinBlockKeyTotalLength, terminalConfig.transactionSetting.pinBlockKey);
	return 0;
}


int terminalConfig_setMacKey(char* inputMacKey) {
	if (inputMacKey == NULL) {
		return -1;
	}
	strcpy(terminalConfig.transactionSetting.macKey, inputMacKey);
	//string_copy(terminalConfig.transactionSetting.macKey, ARRAY_LENGTH(terminalConfig.transactionSetting.macKey), inputMacKey);
	return 0;
}
int terminalConfig_getMacKey(char* outputMacKey, int outputMacKeyTotalLength) {
	if (outputMacKey == NULL) {
		return -1;
	}
	if (string_length(terminalConfig.transactionSetting.macKey) > outputMacKeyTotalLength - 1) {
		return -2;
	}
	string_copy(outputMacKey, outputMacKeyTotalLength, terminalConfig.transactionSetting.macKey);
	return 0;
}
int terminalConfig_setDataKey(char* inputDataKey) {
	if (inputDataKey == NULL) return -1;
	strncpy(terminalConfig.transactionSetting.dataKey, inputDataKey, 32);
	terminalConfig.transactionSetting.dataKey[32] = '\0';
	return 0;
}
int terminalConfig_getDataKey(char* outputDataKey, int outputDataKeyTotalLength) {
	if (outputDataKey == NULL) return -1;
	if (string_length(terminalConfig.transactionSetting.dataKey) > outputDataKeyTotalLength - 1) return -2;
	string_copy(outputDataKey, outputDataKeyTotalLength, terminalConfig.transactionSetting.dataKey);
	return 0;
}
int terminalConfig_setTestKey(char* inputTestKey) {
	if (inputTestKey == NULL) return -1;
	strncpy(terminalConfig.transactionSetting.testKey, inputTestKey, 32);
	terminalConfig.transactionSetting.testKey[32] = '\0';
	return 0;
}
int terminalConfig_getTestKey(char* outputTestKey, int outputTestKeyTotalLength) {
	if (outputTestKey == NULL) return -1;
	if (string_length(terminalConfig.transactionSetting.testKey) > outputTestKeyTotalLength - 1) return -2;
	string_copy(outputTestKey, outputTestKeyTotalLength, terminalConfig.transactionSetting.testKey);
	return 0;
}
void terminalConfig_setDefaultBackGroundColor(unsigned int defaultBackGroundColor) {
	terminalConfig.defaultBackGroundColor = defaultBackGroundColor;
}
void terminalConfig_setDefaultForeGroundColor(unsigned int defaultForeGroundColor) {
	terminalConfig.defaultForeGroundColor = defaultForeGroundColor;
}
unsigned int terminalConfig_getDefaultBackGroundColor() {
	return terminalConfig.defaultBackGroundColor;
}
unsigned int terminalConfig_getDefaultForeGroundColor() {
	return terminalConfig.defaultForeGroundColor;
}
//===============================================================================================================================================
void terminalConfig_resumeCurrentPcPosStatus() {
	// Resume Current PCPOS status
	switch (terminalConfig.pcPosConnectionType) {
	case PC_POS_CONNECTION_TYPE_IS_SERIAL:
		if (ecr_OpenSerial((char)terminalConfig.uECRPort) == SUCCESSFULL) {
			ecr_ConfigurateSerialPort((char)terminalConfig.uECRPort);
		}
		break;

	case PC_POS_CONNECTION_TYPE_IS_LAN:
		if (ecr_LanInit() != SUCCESSFULL) {
			//DEBUG("Lan PCPOS Start Error");
		}
		break;
	}
}
//===============================================================================================================================================
void terminalConfig_resetMainTerminalId() {
	businessId_resetTerminalId(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantId() {
	businessId_resetMerchantId(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantName() {
	businessId_resetMerchantName(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantAddress() {
	businessId_resetMerchantAddress(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantPhoneNumber() {
	businessId_resetMerchantPhoneNumber(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantPostalCode() {
	businessId_resetMerchantPostalCode(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainBusinessId() {
	terminalConfig_resetMainTerminalId();
	terminalConfig_resetMainMerchantId();
	terminalConfig_resetMainMerchantName();
	terminalConfig_resetMainMerchantAddress();
	terminalConfig_resetMainMerchantPhoneNumber();
	terminalConfig_resetMainMerchantPostalCode();
}
//===============================================================================================================================================
void terminalConfig_resetChargeTerminalId() {
	businessId_resetTerminalId(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantId() {
	businessId_resetMerchantId(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantName() {
	businessId_resetMerchantName(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantAddress() {
	businessId_resetMerchantAddress(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantPhoneNumber() {
	businessId_resetMerchantPhoneNumber(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantPostalCode() {
	businessId_resetMerchantPostalCode(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeBusinessId() {
	terminalConfig_resetChargeTerminalId();
	terminalConfig_resetChargeMerchantId();
	terminalConfig_resetChargeMerchantName();
	terminalConfig_resetChargeMerchantAddress();
	terminalConfig_resetChargeMerchantPhoneNumber();
	terminalConfig_resetChargeMerchantPostalCode();
}
//===============================================================================================================================================
void terminalConfig_resetSubTerminalId(int index) {
	businessId_resetTerminalId(&terminalConfig.businessId.sub[index]);
}
void terminalConfig_resetSubMerchantId(int index) {
	businessId_resetMerchantId(&terminalConfig.businessId.sub[index]);
}
void terminalConfig_resetSubMerchantName(int index) {
	businessId_resetMerchantName(&terminalConfig.businessId.sub[index]);
}
void terminalConfig_resetSubMerchantAddress(int index) {
	businessId_resetMerchantAddress(&terminalConfig.businessId.sub[index]);
}
void terminalConfig_resetSubMerchantPhoneNumber(int index) {
	businessId_resetMerchantPhoneNumber(&terminalConfig.businessId.sub[index]);
}
void terminalConfig_resetSubMerchantPostalCode(int index) {
	businessId_resetMerchantPostalCode(&terminalConfig.businessId.sub[index]);
}
void terminalConfig_resetSubBusinessId(int index) {
	terminalConfig_resetSubTerminalId(index);
	terminalConfig_resetSubMerchantId(index);
	terminalConfig_resetSubMerchantName(index);
	terminalConfig_resetSubMerchantAddress(index);
	terminalConfig_resetSubMerchantPhoneNumber(index);
	terminalConfig_resetSubMerchantPostalCode(index);
}
void terminalConfig_resetAllSubBusinessId() {
	int i;
	for (i = 0; i < terminalConfig_getTotalSubLengthBusinessId(); i++) {
		terminalConfig_resetSubBusinessId(i);
	}
}
//===============================================================================================================================================
char* terminalConfig_getMainTerminalId() {
	return businessId_getTerminalId(&terminalConfig.businessId.main);
}
char* terminalConfig_getMainMerchantId() {
	return businessId_getMerchantId(&terminalConfig.businessId.main);
}
char* terminalConfig_getMainMerchantName() {
	return businessId_getMerchantName(&terminalConfig.businessId.main);
}
char* terminalConfig_getMainMerchantAddress() {
	return businessId_getMerchantAddress(&terminalConfig.businessId.main);
}
char* terminalConfig_getMainMerchantPhoneNumber() {
	return businessId_getMerchantPhoneNumber(&terminalConfig.businessId.main);
}
char* terminalConfig_getMainMerchantPostalCode() {
	return businessId_getMerchantPostalCode(&terminalConfig.businessId.main);
}
//===============================================================================================================================================
void terminalConfig_setMainTerminalId(char* terminalId) {
	businessId_setTerminalId(&terminalConfig.businessId.main, terminalId);
}
void terminalConfig_setMainMerchantId(char* merchantId) {
	businessId_setMerchantId(&terminalConfig.businessId.main, merchantId);
}
void terminalConfig_setMainMerchantName(char* merchantName) {
	businessId_setMerchantName(&terminalConfig.businessId.main, merchantName);
}
void terminalConfig_setMainMerchantAddress(char* merchantAddress) {
	businessId_setMerchantAddress(&terminalConfig.businessId.main, merchantAddress);
}
void terminalConfig_setMainMerchantPhoneNumber(char* merchantPhoneNumber) {
	 businessId_setMerchantPhoneNumber(&terminalConfig.businessId.main,merchantPhoneNumber);
}
void terminalConfig_setMainMerchantPostalCode(char* merchantPostalCode) {
	businessId_setMerchantPostalCode(&terminalConfig.businessId.main, merchantPostalCode);
}
//===============================================================================================================================================
char* terminalConfig_getChargeTerminalId() {
	return businessId_getTerminalId(&terminalConfig.businessId.charge);
}
char* terminalConfig_getChargeMerchantId() {
	return businessId_getMerchantId(&terminalConfig.businessId.charge);
}
char* terminalConfig_getChargeMerchantName() {
	return businessId_getMerchantName(&terminalConfig.businessId.charge);
}
char* terminalConfig_getChargeMerchantAddress() {
	return businessId_getMerchantAddress(&terminalConfig.businessId.charge);
}
char* terminalConfig_getChargeMerchantPhoneNumber() {
	return businessId_getMerchantPhoneNumber(&terminalConfig.businessId.charge);
}
char* terminalConfig_getChargeMerchantPostalCode() {
	return businessId_getMerchantPostalCode(&terminalConfig.businessId.charge);
}
//===============================================================================================================================================
void terminalConfig_setChargeTerminalId(char* terminalId) {
	businessId_setTerminalId(&terminalConfig.businessId.charge, terminalId);
}
void terminalConfig_setChargeMerchantId(char* merchantId) {
	businessId_setMerchantId(&terminalConfig.businessId.charge, merchantId);
}
void terminalConfig_setChargeMerchantName(char* merchantName) {
	businessId_setMerchantName(&terminalConfig.businessId.charge, merchantName);
}
void terminalConfig_setChargeMerchantAddress(char* merchantAddress) {
	businessId_setMerchantAddress(&terminalConfig.businessId.charge, merchantAddress);
}
void terminalConfig_setChargeMerchantPhoneNumber(char* merchantPhoneNumber) {
	businessId_setMerchantPhoneNumber(&terminalConfig.businessId.charge, merchantPhoneNumber);
}
void terminalConfig_setChargeMerchantPostalCode(char* merchantPostalCode) {
	 businessId_setMerchantPostalCode(&terminalConfig.businessId.charge, merchantPostalCode);
}
//===============================================================================================================================================
int terminalConfig_getTotalSubLengthBusinessId() {
	return (int)ARRAY_LENGTH(terminalConfig.businessId.sub);
}
//===============================================================================================================================================
int terminalConfig_getSubLengthBusinessId() {
	return terminalConfig.businessId.subLength;
}
char* terminalConfig_getSubTerminalId(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminalConfig_getSubLengthBusinessId() <= 0)
		return (char*)NULL;
	if (index > (terminalConfig_getSubLengthBusinessId() - 1))
		return (char*)NULL;
	return businessId_getTerminalId(&terminalConfig.businessId.sub[index]);
}
char* terminalConfig_getSubMerchantId(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminalConfig_getSubLengthBusinessId() <= 0)
		return (char*)NULL;
	if (index > (terminalConfig_getSubLengthBusinessId() - 1))
		return (char*)NULL;
	return businessId_getMerchantId(&terminalConfig.businessId.sub[index]);
}
char* terminalConfig_getSubMerchantName(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminalConfig_getSubLengthBusinessId() <= 0)
		return (char*)NULL;
	if (index > (terminalConfig_getSubLengthBusinessId() - 1))
		return (char*)NULL;
	return businessId_getMerchantName(&terminalConfig.businessId.sub[index]);
}
char* terminalConfig_getSubMerchantAddress(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminalConfig_getSubLengthBusinessId() <= 0)
		return (char*)NULL;
	if (index > (terminalConfig_getSubLengthBusinessId() - 1))
		return (char*)NULL;
	return businessId_getMerchantAddress(&terminalConfig.businessId.sub[index]);
}
char* terminalConfig_getSubMerchantPhoneNumber(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminalConfig_getSubLengthBusinessId() <= 0)
		return (char*)NULL;
	if (index > (terminalConfig_getSubLengthBusinessId() - 1))
		return (char*)NULL;
	return businessId_getMerchantPhoneNumber(&terminalConfig.businessId.sub[index]);
}
char* terminalConfig_getSubMerchantPostalCode(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminalConfig_getSubLengthBusinessId() <= 0)
		return (char*)NULL;
	if (index > (terminalConfig_getSubLengthBusinessId() - 1))
		return (char*)NULL;
	return businessId_getMerchantPostalCode(&terminalConfig.businessId.sub[index]);
}
//===============================================================================================================================================
void terminalConfig_setSubLengthBusinessId(int subLength) {
	terminalConfig.businessId.subLength = subLength;
}
void terminalConfig_setSubTerminalId(char* terminalId, int index) {
	if (!terminalId)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	businessId_setTerminalId(&terminalConfig.businessId.sub[index], terminalId);
}
void terminalConfig_setSubMerchantId(char* merchantId,int index) {
	if (!merchantId)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 businessId_setMerchantId(&terminalConfig.businessId.sub[index], merchantId);
}
void terminalConfig_setSubMerchantName(char* merchantName, int index) {
	if (!merchantName)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 businessId_setMerchantName(&terminalConfig.businessId.sub[index], merchantName);
}
void terminalConfig_setSubMerchantAddress(char* merchantAddress,int index) {
	if (!merchantAddress)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 businessId_setMerchantAddress(&terminalConfig.businessId.sub[index],merchantAddress);
}
void terminalConfig_setSubMerchantPhoneNumber(char* merchantPhoneNumber, int index) {
	if (!merchantPhoneNumber)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 businessId_setMerchantPhoneNumber(&terminalConfig.businessId.sub[index], merchantPhoneNumber);
}
void terminalConfig_setSubMerchantPostalCode(char* merchantPostalCode, int index) {
	if (!merchantPostalCode)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 businessId_setMerchantPostalCode(&terminalConfig.businessId.sub[index], merchantPostalCode);
}
//===============================================================================================================================================
char* terminalConfig_toStringMainBusinessId(char* outputString) {
	return businessId_toString(&terminalConfig.businessId.main, outputString);
}
char* terminalConfig_toStringChargeBusinessId(char* outputString) {
	return businessId_toString(&terminalConfig.businessId.charge, outputString);
}
char* terminalConfig_toStringSubBusinessId(char* outputString, int index) {
	return businessId_toString(&terminalConfig.businessId.sub[index], outputString);
}
//===============================================================================================================================================
int terminalConfig_getCurrentMainAndSubBusinessId(BusinessId outputBusinessId[], int *outputBusinessIdLength) {
	bool finishedBusinessIdStatus = false;
	int i = 0;
	for (i = 0; i < (1 /*Main*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT); i++) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_int_sendAsDecimal("i: ", i, "");
#endif
		switch (i) {
		case 0:
		{
			if (terminalConfig_getMainTerminalId()) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("terminalConfig_getMainTerminalId(): ", terminalConfig_getMainTerminalId(), "");
				communicationPort_usb_string_send("terminalConfig_getMainMerchantId(): ", terminalConfig_getMainMerchantId(), "");
#endif
				businessId_setTerminalId(&outputBusinessId[i], terminalConfig_getMainTerminalId());
				businessId_setMerchantId(&outputBusinessId[i], terminalConfig_getMainMerchantId());
				businessId_setMerchantName(&outputBusinessId[i], terminalConfig_getMainMerchantName());
				businessId_setMerchantAddress(&outputBusinessId[i], terminalConfig_getMainMerchantAddress());
				businessId_setMerchantPhoneNumber(&outputBusinessId[i], terminalConfig_getMainMerchantPhoneNumber());
				businessId_setMerchantPostalCode(&outputBusinessId[i], terminalConfig_getMainMerchantPostalCode());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_stringArray_sendElement("businessId_getTerminalId(", i, "): ", businessId_getTerminalId(&outputBusinessId[i]), "");
				communicationPort_usb_stringArray_sendElement("businessId_getMerchantId(", i, "): ", businessId_getMerchantId(&outputBusinessId[i]), "");
#endif
			}
			else {
				finishedBusinessIdStatus = true;
			}
		}
		break;
		default:
		{
			if (terminalConfig_getSubTerminalId(i - 1)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_stringArray_sendElement("terminalConfig_getSubTerminalId(", i - 1, "): ", terminalConfig_getSubTerminalId(i - 1), "");
				communicationPort_usb_stringArray_sendElement("terminalConfig_getSubMerchantId(", i - 1, "): ", terminalConfig_getSubMerchantId(i - 1), "");
#endif
				businessId_setTerminalId(&outputBusinessId[i], terminalConfig_getSubTerminalId(i - 1));
				businessId_setMerchantId(&outputBusinessId[i], terminalConfig_getSubMerchantId(i - 1));
				businessId_setMerchantName(&outputBusinessId[i], terminalConfig_getSubMerchantName(i - 1));
				businessId_setMerchantAddress(&outputBusinessId[i], terminalConfig_getSubMerchantAddress(i - 1));
				businessId_setMerchantPhoneNumber(&outputBusinessId[i], terminalConfig_getSubMerchantPhoneNumber(i - 1));
				businessId_setMerchantPostalCode(&outputBusinessId[i], terminalConfig_getSubMerchantPostalCode(i - 1));
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_stringArray_sendElement("businessId_getTerminalId(", i, "): ", businessId_getTerminalId(&outputBusinessId[i]), "");
				communicationPort_usb_stringArray_sendElement("businessId_getMerchantId(", i, "): ", businessId_getMerchantId(&outputBusinessId[i]), "");
#endif
			}
			else {
				finishedBusinessIdStatus = true;
			}
		}
		break;
		}

#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("-------------------------------------------------------------------", "", "");
#endif
		if (finishedBusinessIdStatus == true) {
			break;
		}
	}
	*outputBusinessIdLength = i;
	return i;
}
//===============================================================================================================================================
void terminalConfig_setModel(unsigned char model) {
	harwareSpecification_setModel(&terminalConfig.hardwareSpecification, model);
}
unsigned char terminalConfig_getModel() {
	return harwareSpecification_getModel(&terminalConfig.hardwareSpecification);
}
//===============================================================================================================================================
void terminalConfig_setPrinterModule(unsigned char printerModule) {
	harwareSpecification_setPrinterModule(&terminalConfig.hardwareSpecification, printerModule);
}
unsigned char terminalConfig_getPrinterModule() {
	return harwareSpecification_getPrinterModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasPrinterModule() {
	return (harwareSpecification_getPrinterModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setModemModule(unsigned char modemModule) {
	harwareSpecification_setModemModule(&terminalConfig.hardwareSpecification, modemModule);
}
char* terminalConfig_getModemModule() {
	return harwareSpecification_getModemModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasModemModule() {
	return (harwareSpecification_getModemModule(&terminalConfig.hardwareSpecification) != NULL);
}
void terminalConfig_setModemHighestSynchronizationBaudrate(unsigned char modemHighestSynchronizationBaudrate) {
	harwareSpecification_setModemHighestSynchronizationBaudrate(&terminalConfig.hardwareSpecification, modemHighestSynchronizationBaudrate);
}
unsigned char terminalConfig_getModemHighestSynchronizationBaudrate() {
	return harwareSpecification_getModemHighestSynchronizationBaudrate(&terminalConfig.hardwareSpecification);
}
void terminalConfig_setModemHighestAsynchronizationBaudrate(unsigned char modemHighestAsynchronizationBaudrate) {
	harwareSpecification_setModemHighestAsynchronizationBaudrate(&terminalConfig.hardwareSpecification, modemHighestAsynchronizationBaudrate);
}
unsigned char terminalConfig_getModemHighestAsynchronizationBaudrate() {
	return harwareSpecification_getModemHighestAsynchronizationBaudrate(&terminalConfig.hardwareSpecification);
}
//===============================================================================================================================================
void terminalConfig_setPciModule(unsigned char pciModule) {
	harwareSpecification_setPciModule(&terminalConfig.hardwareSpecification, pciModule);
}
unsigned char terminalConfig_getPciModule() {
	return harwareSpecification_getPciModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasPciModule() {
	return (harwareSpecification_getPciModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setUsbHostInterface(unsigned char usbHostInterface) {
	harwareSpecification_setUsbHostInterface(&terminalConfig.hardwareSpecification, usbHostInterface);
}
unsigned char terminalConfig_getUsbHostInterface() {
	return harwareSpecification_getUsbHostInterface(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasUsbHostInterface() {
	return (harwareSpecification_getUsbHostInterface(&terminalConfig.hardwareSpecification)!=0);
}
//===============================================================================================================================================
void terminalConfig_setUsbDeviceInterface(unsigned char usbDeviceInterface) {
	harwareSpecification_setUsbDeviceInterface(&terminalConfig.hardwareSpecification, usbDeviceInterface);
}
unsigned char terminalConfig_getUsbDeviceInterface() {
	return harwareSpecification_getUsbDeviceInterface(&terminalConfig.hardwareSpecification);
}
//===============================================================================================================================================
void terminalConfig_setLanModule(unsigned char lanModule) {
	harwareSpecification_setLanModule(&terminalConfig.hardwareSpecification, lanModule);
}
unsigned char terminalConfig_getLanModule() {
	return harwareSpecification_getLanModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasLanModule() {
	return (harwareSpecification_getLanModule(&terminalConfig.hardwareSpecification)!=0);
}
//===============================================================================================================================================
void terminalConfig_setGprsModule(unsigned char gprsModule) {
	harwareSpecification_setGprsModule(&terminalConfig.hardwareSpecification, gprsModule);
}
unsigned char terminalConfig_getGprsModule() {
	return harwareSpecification_getGprsModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasGprsModule() {
	return (harwareSpecification_getGprsModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setCdmaModule(unsigned char cdmaModule) {
	harwareSpecification_setCdmaModule(&terminalConfig.hardwareSpecification, cdmaModule);
}
unsigned char terminalConfig_getCdmaModule() {
	return harwareSpecification_getCdmaModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasCdmaModule() {
	return (harwareSpecification_getCdmaModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setWifiModule(unsigned char wifiModule) {
	harwareSpecification_setWifiModule(&terminalConfig.hardwareSpecification, wifiModule);
}
unsigned char terminalConfig_getWifiModule() {
	return harwareSpecification_getWifiModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasWifiModule() {
	return (harwareSpecification_getWifiModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setPiccReaderModule(unsigned char piccReaderModule) {
	harwareSpecification_setPiccReaderModule(&terminalConfig.hardwareSpecification, piccReaderModule);
}
unsigned char terminalConfig_getPiccReaderModule() {
	return harwareSpecification_getPiccReaderModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasPiccReaderModule() {
	return (harwareSpecification_getPiccReaderModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setChineseFontLibrary(unsigned char chineseFontLibrary) {
	harwareSpecification_setChineseFontLibrary(&terminalConfig.hardwareSpecification, chineseFontLibrary);
}
unsigned char terminalConfig_getChineseFontLibrary() {
	return harwareSpecification_getChineseFontLibrary(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasChineseFontLibrary() {
	return (harwareSpecification_getChineseFontLibrary(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setVersionInformationOfFontLibrary(unsigned char versionInformationOfFontLibrary) {
	harwareSpecification_setVersionInformationOfFontLibrary(&terminalConfig.hardwareSpecification, versionInformationOfFontLibrary);
}
unsigned char terminalConfig_getVersionInformationOfFontLibrary() {
	return harwareSpecification_getVersionInformationOfFontLibrary(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasVersionInformationOfFontLibrary() {
	return (harwareSpecification_getVersionInformationOfFontLibrary(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setIccReaderModule(unsigned char iccReaderModule) {
	harwareSpecification_setIccReaderModule(&terminalConfig.hardwareSpecification, iccReaderModule);
}
unsigned char terminalConfig_getIccReaderModule() {
	return harwareSpecification_getIccReaderModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasIccReaderModule() {
	return (harwareSpecification_getIccReaderModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setMagneticReaderModule(unsigned char magneticReaderModule) {
	harwareSpecification_setMagneticReaderModule(&terminalConfig.hardwareSpecification, magneticReaderModule);
}
unsigned char terminalConfig_getMagneticReaderModule() {
	return harwareSpecification_getMagneticReaderModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasMagneticReaderModule() {
	return (harwareSpecification_getMagneticReaderModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setTiltSensorModule(unsigned char tiltSensorModule) {
	harwareSpecification_setTiltSensorModule(&terminalConfig.hardwareSpecification, tiltSensorModule);
}
unsigned char terminalConfig_getTiltSensorModule() {
	return harwareSpecification_getTiltSensorModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasTiltSensorModule() {
	return (harwareSpecification_getTiltSensorModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setWcdmaModule(unsigned char wcdmaModule) {
	harwareSpecification_setWcdmaModule(&terminalConfig.hardwareSpecification, wcdmaModule);
}
unsigned char terminalConfig_getWcdmaModule() {
	return harwareSpecification_getWcdmaModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasWcdmaModule() {
	return (harwareSpecification_getWcdmaModule(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminalConfig_setTouchScreenModule(unsigned char touchScreenModule) {
	harwareSpecification_setTouchScreenModule(&terminalConfig.hardwareSpecification, touchScreenModule);
}
unsigned char terminalConfig_getTouchScreenModule() {
	return harwareSpecification_getTouchScreenModule(&terminalConfig.hardwareSpecification);
}
unsigned char terminalConfig_hasTouchScreenModule() {
	return (harwareSpecification_getTouchScreenModule(&terminalConfig.hardwareSpecification) & /*0b00000001*/0x01);
}
unsigned char terminalConfig_hasMonitorPlusScreenModule() {
	return (harwareSpecification_getTouchScreenModule(&terminalConfig.hardwareSpecification) & /*0b00000010*/0x02);
}
//===============================================================================================================================================
void terminalConfig_setSerialNumber(char* serialNumber) {
	harwareSpecification_setSerialNumber(&terminalConfig.hardwareSpecification, serialNumber);
}
 char* terminalConfig_getSerialNumber() {
	return harwareSpecification_getSerialNumber(&terminalConfig.hardwareSpecification);
}
//===============================================================================================================================================






//===============================================================================================================================================
void terminalConfig_initializeHardwareSpecification() {

}

//===============================================================================================================================================

void terminalConfig_setMinimumAmountForPrint(char* MinimumAmountForPrint) {
	if (MinimumAmountForPrint == NULL) {
		return;
	}
	strcpy(terminalConfig.MinimumAmountForPrint, MinimumAmountForPrint);
}
void terminalConfig_getMinimumAmountForPrint(char* minimumAmount) {
	if (!terminalConfig.MinimumAmountForPrint) {
		return;
	}
	strcpy(minimumAmount, terminalConfig.MinimumAmountForPrint);
}


bool terminalConfig_printHasCondition(Transaction* transaction) {
	//chech wheater the transaction has condition to print or not
	bool result = false;
	switch (transaction->cIsoMsgType) {
	case isoSale:
	case isoSubsidy:
	case isoSalewID:
	case isoTermeCardFinancial:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
	case isoFuelFinancial:
	case isoIsacoFinancial:
	case isoParmissSale:
	{
		uint64_t transactionAmount = string_convertStringAsDecimalBaseToUnsignedLongLong(transaction->amount);
		char minimumAmount[12 + 1] = { 0 };
		terminalConfig_getMinimumAmountForPrint(minimumAmount);
		if (transactionAmount >= string_convertStringAsDecimalBaseToUnsignedLongLong(minimumAmount)) {
			result = true;
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	break;
	case isoEmvFinancial:
		result = true;
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;
	default:
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %s", string_boolalpha(result));
	return result;
}


//===============================================================================================================================================

void terminalConfig_setShiftStatus(bool shiftStatus) {
	terminalConfig.shiftStatus = shiftStatus;
}
bool terminalConfig_getShiftStatus() {
	return terminalConfig.shiftStatus;
}
void terminalConfig_setPosId(char* posId) {
	if (!posId) {
		return;
	}
	strcpy(terminalConfig.posId, posId);
}
char* terminalConfig_getPosId(void) {
	if (!terminalConfig.posId)
		return (char*)NULL;
	return terminalConfig.posId;
}
void terminalConfig_resetPosId(void) {
	memset(terminalConfig.posId, 0, sizeof(terminalConfig.posId));
}



const DateTime* const terminalConfig_getLocalDateTimeToConnectToTms() {
	return &terminalConfig.localDateTimeToConnectToTms;
}
void terminalConfig_setLocalDateTimeToConnectToTms(const DateTime* const localDateTime) {
	if (!localDateTime)return;
	memcpy(&terminalConfig.localDateTimeToConnectToTms, localDateTime, sizeof(DateTime));
}
bool terminalConfig_getTodayDownloadingStatus() {
	return terminalConfig.todayDownloadingStatus;
}
void terminalConfig_setTodayDownloadingStatus(bool todayDownloadingStatus) {
	terminalConfig.todayDownloadingStatus = todayDownloadingStatus;
}
bool terminalConfig_getTryCount() {
	return terminalConfig.tryCount;
}
void terminalConfig_setTryCount(bool tryCount) {
	terminalConfig.tryCount = tryCount;
}


//==========================================================================================================================
void terminalConfig_configurationServer_setLastConnectionDateTime(const DateTime* const lastConnectionDateTime) {
	lastConnectionDateTime ?
		memcpy(&terminalConfig.configurationServer.lastConnectionDateTime, lastConnectionDateTime, sizeof(DateTime))
		:
		NULL;
}
const DateTime* const terminalConfig_configurationServer_getLastConnectionDateTime() {
	return &terminalConfig.configurationServer.lastConnectionDateTime;
}
void terminalConfig_configurationServer_setNeedToConnectToday(bool needToConnectToday) {
	terminalConfig.configurationServer.needToConnectToday = needToConnectToday;
}
bool terminalConfig_configurationServer_getNeedToConnectToday() {
	return terminalConfig.configurationServer.needToConnectToday;
}
void terminalConfig_configurationServer_setTodayTryCount(uint8_t todayTryCount) {
	terminalConfig.configurationServer.todayTryCount = todayTryCount;
}
uint8_t terminalConfig_configurationServer_getTodayTryCount() {
	return terminalConfig.configurationServer.todayTryCount;
}
bool terminalConfig_configurationServer_isTheFirstTime() {
	DateTime dateTime1 = (*terminalConfig_configurationServer_getLastConnectionDateTime());
	DateTime dateTime2 = {0};
	memset(&dateTime2, 0, sizeof(DateTime));
	bool result =(memcmp(&dateTime1, &dateTime2, sizeof(DateTime)) == 0);
	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__,NULL, "result: %s", string_boolalpha(result));
	return result;
}
DateTime* const terminalConfig_configurationServer_setOnlyTimeBasedOnSerialNumber_1(DateTime* const thisLocalDateTime, uint8_t* serialNumber) {
	if (!thisLocalDateTime || string_isEmpty(serialNumber) || string_length(serialNumber) < 5 || !string_isDecimal(serialNumber + strlen(serialNumber) - 5)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t _5LastDigitsOfSerialNumber[5 + 1];
	strncpy(_5LastDigitsOfSerialNumber, serialNumber + strlen(serialNumber) - 5, 5);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hourString[1 + 1] = { 0 };
	strncpy(hourString, _5LastDigitsOfSerialNumber, sizeof(hourString) - 1);
	uint8_t hour = atoi(hourString);
	(0 <= hour && hour <= 7) ? hour += 12 : NULL;
	dateTime_setHours(thisLocalDateTime, hour);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t minuteString[2 + 1] = { 0 };
	strncpy(minuteString, _5LastDigitsOfSerialNumber + 1, sizeof(minuteString) - 1);
	uint8_t minute = atoi(minuteString);
	dateTime_setMinutes(thisLocalDateTime, minute);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t secondString[2 + 1] = { 0 };
	strncpy(secondString, _5LastDigitsOfSerialNumber + 1 + 2, sizeof(secondString) - 1);
	uint8_t second = atoi(secondString);
	dateTime_setSecond(thisLocalDateTime, second);
	//---------------------------------------------------------------------------------------------------------------------------------------
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "result thisLocalDateTime: ", thisLocalDateTime);
	//---------------------------------------------------------------------------------------------------------------------------------------
	return thisLocalDateTime;
}
DateTime* const terminalConfig_configurationServer_setOnlyTimeBasedOnSerialNumber(DateTime* const thisLocalDateTime, uint8_t* serialNumber) {
	if (!thisLocalDateTime || !string_hasContent(serialNumber) ||
		string_length(serialNumber) < 6 ||
		!string_isDecimal(serialNumber + strlen(serialNumber) - 6)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//===============================================================================================================================
	dateTime_debug(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, thisLocalDateTime);
	//===============================================================================================================================
	uint8_t _6LastDigitsOfSerialNumber[6 + 1] = { 0 };
	strncpy(_6LastDigitsOfSerialNumber, serialNumber + strlen(serialNumber) - 6,		6);
	//===============================================================================================================================
	uint8_t hourString[2 + 1] = { 0 };
	strncpy(hourString, _6LastDigitsOfSerialNumber, sizeof(hourString) - 1);
	uint8_t hour = atoi(hourString);
	//===============================================================================================================================
	uint8_t minuteString[2 + 1] = { 0 };
	strncpy(minuteString, _6LastDigitsOfSerialNumber + 2,		sizeof(minuteString) - 1);
	uint8_t minute = atoi(minuteString);
	//===============================================================================================================================
	uint8_t secondString[2 + 1] = { 0 };
	strncpy(secondString, _6LastDigitsOfSerialNumber + 2 + 2,		sizeof(secondString) - 1);
	uint8_t second = atoi(secondString);
	//===============================================================================================================================
	if (0 <= second && second < 60) {
		second = (second % 60) + 0;
		minute += 0;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (60 <= second && second <= 99) {
		second = (second % 60);
		minute += 1;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	//===============================================================================================================================
	if (0 <= minute && minute < 60) {
		minute = (minute % 60);
		hour += 0;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (60 <= minute && minute <= 99) {
		minute = (minute % 60);
		hour += 1;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	//===============================================================================================================================
	if (0 <= hour && hour <= 23) {
		hour = (hour % 24);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (24 <= hour && hour <= 47) {
		hour = (hour % 24);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (48 <= hour && hour <= 71) {
		hour = (hour % 24);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (72 <= hour && hour <= 95) {
		hour = (hour % 24);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (96 <= hour && hour <= 99) {
		hour = (hour % 24);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	//===============================================================================================================================
	if (0 <= hour && hour < 8) {
		hour += 8;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (8 <= hour && hour < 16) {
		// do nothing
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (16 <= hour && hour < 24) {
		hour -= 8;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	//===============================================================================================================================
	dateTime_setHours(thisLocalDateTime, hour);
	dateTime_setMinutes(thisLocalDateTime, minute);
	dateTime_setSecond(thisLocalDateTime, second);
	//===============================================================================================================================
	dateTime_debug(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, thisLocalDateTime);

	//===============================================================================================================================

	return thisLocalDateTime;
}
bool terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime_1() {
	bool result = false;
	if (terminalConfig_configurationServer_isTheFirstTime()) {
		result = true;
		DateTime dt = { 0 };
		terminal_getDateTime(&dt);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__,__func__,__LINE__, "dt: ", &dt);
		uint8_t serialNumber[32 + 1] = { 0 };
		ReadSN(serialNumber);
		terminalConfig_configurationServer_setOnlyTimeBasedOnSerialNumber(&dt, serialNumber);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "dt: ", &dt);
		terminalConfig_configurationServer_setLastConnectionDateTime(&dt);
		//terminalConfig_setTodayDownloadingStatus(true);
		//terminalConfig_setTryCount(3);
		terminalConfig_saveFile();
	}
	return result;
}
bool terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime() {
	bool result = false;
	if (terminalConfig_configurationServer_isTheFirstTime() || (!terminal_hasBusinessId())) {
		result = true;
		DateTime currentDateTime = { 0 };
		terminal_getDateTime(&currentDateTime);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &currentDateTime);
		uint8_t serialNumber[32 + 1] = { 0 };
		ReadSN(serialNumber);
		terminalConfig_configurationServer_setOnlyTimeBasedOnSerialNumber(&currentDateTime, serialNumber);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &currentDateTime);
		terminalConfig_configurationServer_setLastConnectionDateTime(&currentDateTime);
		//terminalConfig_setTodayDownloadingStatus(true);
		//terminalConfig_setTryCount(3);
		terminalConfig_saveFile();
	}
	return result;
}

bool terminalConfig_configurationServer_setNextDateTimeToSchedule() {
	DateTime nextDateTime = { 0 };
	terminal_getDateTime(&nextDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "nextDateTime: ", &nextDateTime);
	uint8_t serialNumber[32 + 1] = { 0 };
	ReadSN(serialNumber);
	terminalConfig_configurationServer_setOnlyTimeBasedOnSerialNumber(&nextDateTime, serialNumber);
	terminalConfig_configurationServer_setLastConnectionDateTime(&nextDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "nextDateTime: ", &nextDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "terminalConfig_configurationServer_getLastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
	//terminalConfig_setTodayDownloadingStatus(true);
	//terminalConfig_setTryCount(3);
	terminalConfig_saveFile();
}
bool terminalConfig_configurationServer_isItTimeToConnect(DateTime* currentDateTime, bool firstTimeStatus) {
	//debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "firstTimeStatus: %s", string_boolalpha(firstTimeStatus));
	//bool result = (
	//	//terminal_hasBusinessId()
	//	//&&
	//	(firstTimeStatus
	//		?
	//		true
	//		:
	//		(memcmp(currentDateTime, terminalConfig_configurationServer_getLastConnectionDateTime(), sizeof(DateTime)) > 0))
	//	);
	//debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %s", string_boolalpha(result));
	//return result;

	bool result = false;
	debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "firstTimeStatus: %s", string_boolalpha(firstTimeStatus));
	if (firstTimeStatus) {
		result = true;
		debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %s", string_boolalpha(result));
	}
	else {
		uint8_t currentDateTimeString[14 + 1] = { 0 };
		dateTime_toStringInFormatYyyyMmDdHhMmSs(currentDateTime, currentDateTimeString, ARRAY_LENGTH(currentDateTimeString));
		debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "currentDateTimeString: %s", currentDateTimeString);
		uint8_t lastDateTimeString[14 + 1] = { 0 };
		dateTime_toStringInFormatYyyyMmDdHhMmSs(terminalConfig_configurationServer_getLastConnectionDateTime(), lastDateTimeString, ARRAY_LENGTH(lastDateTimeString));
		debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "lastDateTimeString: %s", lastDateTimeString);

		bool timeResult = (strcmp(currentDateTimeString + 4 + 2, lastDateTimeString + 4 + 2) > 0);
		debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "timeResult: %s", string_boolalpha(timeResult));

		//check day
		if (strncmp(currentDateTimeString + 4 + 2, lastDateTimeString + 4 + 2, 2) > 0) {
			terminalConfig_configurationServer_setNeedToConnectToday(true);
			debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
		bool needToConnectTodayResult = terminalConfig_configurationServer_getNeedToConnectToday();
		debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "needToConnectTodayResult: %s", string_boolalpha(needToConnectTodayResult));
		result = timeResult && needToConnectTodayResult;
		//result = timeResult;
		debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %s", string_boolalpha(result));
	}
	return result;
}

//==========================================================================================================================

void terminalConfig_tmsServer_setLastConnectingDateTime(DateTime* dateTime) {
	(dateTime != NULL) ? memcpy(&terminalConfig.tmsServer.lastConnectingDateTime, dateTime, sizeof(DateTime)) : NULL;
}
DateTime* terminalConfig_tmsServer_getLastConnectingDateTime() {
	return &terminalConfig.tmsServer.lastConnectingDateTime;
}
void terminalConfig_tmsServer_setTodayTryCount(uint8_t todayTryCount) {
	(todayTryCount >= 0) ? (terminalConfig.tmsServer.todayTryCount = todayTryCount) : NULL;
}
uint8_t terminalConfig_tmsServer_getTodayTryCount() {
	return terminalConfig.tmsServer.todayTryCount;
}
