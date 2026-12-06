#ifndef _TERMINALCONFIG_H
#define _TERMINALCONFIG_H
//==================================================================================================
#include "app/primitive_types.h"
#define MAXIMUM_OF_DISCOUNT_NAME_LENGTH  24
typedef struct {
    unsigned short uOverallDiscount;
    unsigned short uMerDiscount;
    unsigned short uMerDisPart[9];
    unsigned char  uReserved[9];
    unsigned char  ubWSaleID;
    unsigned char  uName[24 + 1];
    unsigned char  organizationCode[8];
    unsigned char  uServiceCode[8];
    unsigned char  uSeqCode[8];
    unsigned char  uYearCode[8];
    unsigned char  uPeriodCode[8];
    unsigned char  uBankCode[8];
} Sharing;

#include "app/transaction_types.h"
#include "hal/card/hal_smart.h"
#include "config/shift.h"
#include "pal/pax/sdk/net.h"
#include "hal/device/hal_hw_spec.h"


#include "merchant/business_id.h"


#include <string.h>
#include <stdarg.h>
//--------------------------------------------------------------------------------------------------
#define TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID					0
#define TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID					1
#define TERMINAL_CONFIG_GET_CONFIG_SHARING										2
#define TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID							3
//--------------------------------------------------------------------------------------------------
#define CONNECTION_TYPE_GPRS					(unsigned char)0x01
#define CONNECTION_TYPE_HDLC					(unsigned char)0x02
#define CONNECTION_TYPE_LAN						(unsigned char)0x03
#define CONNECTION_TYPE_WIFI					(unsigned char)0x04
//--------------------------------------------------------------------------------------------------
#define PC_POS_CONNECTION_TYPE_IS_SERIAL		0x01//#define _MI2_ECRCONNECTION_TYPE_SERIAL		0x01
#define PC_POS_CONNECTION_TYPE_IS_WIFI		0x02//#define _MI2_ECRCONNECTION_TYPE_WIFI		0x02
#define PC_POS_CONNECTION_TYPE_IS_LAN		    0x03//#define _MI2_ECRCONNECTION_TYPE_LAN		    0x03
//--------------------------------------------------------------------------------------------------
#define _MI2_ECR_EXT_DEVICE_TYPE_PAND		0x01
#define _MI2_ECR_EXT_DEVICE_TYPE_SAMAN		0x02
#define _MI2_ECR_EXT_DEVICE_TYPE_KICCC		0x03
#define _MI2_ECR_EXT_DEVICE_TYPE_RAHAN		0x04	
#define _MI2_ECR_EXT_DEVICE_TYPE_CALC       0x05
//--------------------------------------------------------------------------------------------------
#define GPRS_ROUTE_NUM 11
#define WIFI_ROUTE_NUM 12
//-----------------------------------------------------------------------------------------------
//=========================================================================================================================
#define SERVER_IP_CSTR "185.14.163.42"
#define SERVER_PORT_CSTR "60332"
#define SERVER_PORT_U16 60332












//typedef struct {
//	char support[20 + 1];
//	char merchant[20 + 1];
//} Password;
//typedef struct {
//	Password password;
//} Menu;

//=========================================================================================================================
typedef struct {
	int currentTraceNumber;
	char pinBlockKey[32 + 1];
	char macKey[32 + 1];
	char dataKey[32 + 1];
	char testKey[32 + 1];
	struct {
		char saleAndBalance[5];
		char billPayment[5];
		char charge[5];
		char topup[5];
		char vas[5];
	} tpdu;
	unsigned char specialTpduStatus;
	unsigned char sendingConfirmationBeforePaperReciptStatus;
} TransactionSetting;//is for terminalConfig

typedef struct {
	char apn[16 + 1];
	char hostIP[16 + 1];
	unsigned short hostPort;
	unsigned short localPort;
	char reseved[30];
} Gprs;
typedef struct { 
	char telephoneNumber1[16 + 1];
	char telephoneNumber2[16 + 1];
	unsigned char nii[5];
	unsigned char toneStatus;
	unsigned char baudrate;
	char reserved[27];
} Hdlc;
typedef struct {
	char hostIP[16 + 1];
	char localIP[16 + 1];
	unsigned short hostPort;
	char broadcastIpAddress[15 + 1];
	char subNetworkMask[15 + 1];
	unsigned short localPort;
} Lan;
typedef struct {
	char localIP[16 + 1];
	unsigned short localPort;

	char ssid[32];
	char password[64];

	char subnetMask[16 + 1];
	char gateWay[16 + 1];

	char dns1[16 + 1];
	char dns2[16 + 1];
	int encryptedMode;
	int encryptedIndex;
	int dhcpFlag;
	char reseved[30];
} Wifi;

typedef struct {
	unsigned char connectionType;
	unsigned char simcardStatus;
	unsigned char autoChangeConnectionTypeStatus;
	unsigned char sslStatus;
	Gprs gprs;
	Hdlc hdlc;
	Lan lan;
	Wifi wifi;
} NetSetting;

typedef struct connectionConfig
{
	char saleAndBalancetpdu[5 + 1];
	NetSetting netSetting;
}ConnectionConfig;
//=========================================================================================================================


typedef struct {
	int status;
	int currentTurn;
	int printingTurnStatus;
} TurningRatingsSetting;
typedef struct {
	TurningRatingsSetting turningRatingsSetting;
} BusinessSetting;
//=========================================================================================================================

typedef struct {
	unsigned char hasBeenEnteredWrongByUser;
	char wrongTimesByUser;
	DateTime startingLockDateTime;
	DateTime endingLockDateTime;
} DynamicPassword;
typedef struct {
	int staticPassword;
	DynamicPassword dynamicPassword;
	//char secretPassword[5 + 1];
} SupportSetting;
//=========================================================================================================================


//=========================================================================================================================

typedef struct {
	//---------------------------------------------------------------------------------------------------------------------
	unsigned char multiMerchantStatus;
	//---------------------------------------------------------------------------------------------------------------------
	
	////this can be replace with subLength and if subLength > 0 means multiMerchantStatus
	////is true and if subLength == 0 then multiMerchantStatus is false
	struct {
		//-----------------
		BusinessId main;
		//-----------------
		BusinessId sub[BUSINESS_ID_MAXIMUM_SUB_COUNT];
		int subLength;
		//-----------------
		BusinessId charge;
		//-----------------
	} businessId;//this is for test
	
	//---------------------------------------------------------------------------------------------------------------------
	BusinessSetting businessSetting;
	TransactionSetting transactionSetting;
	NetSetting netSetting;
	SupportSetting supportSetting;
	Qr qr;
	PinpadSetting pinpadSetting;
	//---------------------------------------------------------------------------------------------------------------------
	int merchantPassword;
	//---------------------------------------------------------------------------------------------------------------------
	HardwareSpecification hardwareSpecification;
	//---------------------------------------------------------------------------------------------------------------------

	//externaldeviceSetting

	//TransactionSetting
	//MerchantSetting
	//HardwareSetting
	//SoftwareSetting

	//----------------------------------------------------------------------------------------------------------------



	//struct {
	//	struct {
	//		unsigned char beepStatus;
	//		unsigned char backlight;
	//	} keypad;
	//	struct {
	//		struct {
	//			unsigned char highLightStatus;
	//			unsigned char customer;
	//			unsigned char merchant;
	//		} demo;//is displaying reciept
	//		struct {
	//			unsigned char highLightStatus;
	//			unsigned char customer;
	//			unsigned char merchant;
	//		} paper;//is printing reciept
	//	} reciept;
	//} settings;

	//------------------------------------------------------------------------------------------------
	unsigned char menuStatus[9 + 1];
	//menuStatus[0] is menu privilege for sale, 0 is active and 1 is deactive 
	//menuStatus[1] is menu privilege for Get Balance, 0 is active and 1 is deactive 
	//menuStatus[2] is menu privilege for Bill payment, 0 is active and 1 is deactive 
	//menuStatus[3] is menu privilege for Charge and topup, 0 is active and 1 is deactive 
	//menuStatus[4] is menu privilege for Sale with Id, 0 is active and 1 is deactive 
	//menuStatus[5] is menu privilege for Fuel, 0 is active and 1 is deactive 
	//menuStatus[6] is menu privilege for 
	//menuStatus[7] is menu privilege for Special services
	//menuStatus[8] is menu privilege for Tashim which is in PAx is vice versa, 0 is deactive and 1 is active
	//--------------------------------------------------------------------------------------------------------

	//--------------------------------------------------------------------------------------------------------
	char reserved[25];
	/*
	terminalConfig.reserved[0] = RFU and has not usage
	terminalConfig.reserved[1] = RFU and has not usage
	terminalConfig.reserved[2] = RFU and has not usage
	terminalConfig.reserved[3] = RFU and has not usage
	terminalConfig.reserved[4] = RFU and has not usage
	terminalConfig.reserved[5] = RFU and has not usage
	terminalConfig.reserved[6] = RFU and has not usage

	terminalConfig.reserved[7] = About charity
	terminalConfig.reserved[8] = About charity

	terminalConfig.reserved[9] = About Parmis
	terminalConfig.reserved[10] = About Iso

	terminalConfig.reserved[11] = About lcd

	terminalConfig.reserved[12] = terminalConfig.settingsOfPaperReciept.bill

	terminalConfig.reserved[13] = RFU and has not usage
	terminalConfig.reserved[14] = RFU and has not usage

	terminalConfig.reserved[15] = terminalConfig.settings.pinpad

	terminalConfig.reserved[16] = terminalConfig.settingsOfPaperReciept.merchant

	terminalConfig.reserved[17] = terminalConfig.saleFeature

	terminalConfig.reserved[18] = terminalConfig.settingsOfPaperReciept.customer

	terminalConfig.reserved[19] = terminalConfig.settings.pinpad.cardSwipe
	terminalConfig.reserved[20] = terminalConfig.settings.pinpad.getPin1ActiveSimultaneouslyOnPinPadAndPos

	terminalConfig.reserved[21] = app_Lang_t (0=LANG_FA, 1=LANG_EN, ...)
	terminalConfig.reserved[22] = RFU and has not usage
	terminalConfig.reserved[23] = RFU and has not usage
	terminalConfig.reserved[24] = RFU and has not usage
	*/

	//-----------------------------------------------------------------------------------------------------------------------------

	//-----------------------------------------------------------------------------------------------------------------------------


	//------------------------------------------------------------------------------------------------------------------
	unsigned char pcPosConnectionType;
	unsigned char pcPosStatus;
	unsigned char externalDevice;
	unsigned short uECRPort;
	//-----------------------------------------------------------------------------------------------------------------------------
	unsigned char recieptPaperHighLightStatus;
	unsigned char shiftPrintingStatus;
	//-----------------------------------------------------------------------------------------------------------------------------
	unsigned char keyBeepStatus;

	unsigned char sleepStatus;
	unsigned char twoLineStatus;
	unsigned char receiptSignStatus;
	//---------------------------------------------------------------------------------------------------------------------
	unsigned int defaultBackGroundColor;
	unsigned int defaultForeGroundColor;
	//---------------------------------------------------------------------------------------------------------------------
	int ReceiptSignLines;
	char additionalData[150];
	char advertisingText[192];
	//---------------------------------------------------------------------------------------------------------------------
	char MinimumAmountForPrint[12 + 1];
	bool shiftStatus;
	char posId[12 + 1];
	Sharing sharings[5/*1 (for main) + BUSINESS_ID_MAXIMUM_SUB_COUNT*/];
	//--------------------------------------------------------------------------------------------------------------------
	DateTime localDateTimeToConnectToTms;
	bool todayDownloadingStatus;
	uint8_t tryCount;
	//--------------------------------------------------------------------------------------------------------------------
	struct {
		DateTime lastConnectionDateTime;
		bool needToConnectToday;
		uint8_t todayTryCount;
		
	} configurationServer;
	//--------------------------------------------------------------------------------------------------------------------
	char configUpdateDateTime[12 + 1];
	struct {
		DateTime lastConnectingDateTime;
		uint8_t todayTryCount;
	} tmsServer;
	

} TerminalConfig;

TerminalConfig terminalConfig;


char* terminalConfig_getMainAllTransactionsFileName();
char* terminalConfig_getSubAllTransactionsFileName(int index);
char* terminalConfig_getMainShiftFileName();
char* terminalConfig_getSubShiftFileName(int index);
const char* terminalConfig_getMerchantAdderss(const char* szTerminalID);
const char* terminalConfig_getMerchantPostalCode(const char* szTerminalID);
const char* terminalConfig_getMerchantPhoneNumber(const char* szTerminalID);
const char* terminalConfig_getMerchantName(const char* szTerminalID);
const char* terminalConfig_getMerchantId(const char* szTerminalID);
const char* terminalConfig_getAllTransactionsFileName(const char* szTerminalID);
const char* terminalConfig_getMerchantShiftsFileName(const char* szTerminalID);
Shift* terminalConfig_getMerchantCurrentShift(const char* szTerminalID);
void terminalConfig_setGprsConnection(TerminalConfig* pMerInf, const char* szAPN, const char* szHostIP, unsigned short uHostPort, unsigned short uLocalPort);
void terminalConfig_setWifiConnection(TerminalConfig* pMerInf, const char* szSSID, const char* szPASS, const char* szLocalIP, unsigned short uLocalPort, const char* szSubMask, const char* szGatway, const char* szDNS1, const char* szDNS2, unsigned short byEnc_Mode, unsigned short byEnc_Index, unsigned short byDHCP_Flag);
void terminalConfig_setLanConnection(TerminalConfig* pMerInf, const char* szHostIP, const char* szLocalIP, unsigned short uHostPort, const char* szBroadcastIpAddress, const char* szSubNetworkMask);
void terminalConfig_setHdlcConnection(TerminalConfig* pMerInf, const char* szTelNumber1, const char* szTelNumber2, const unsigned char* byNii, unsigned char bTone);
void terminalConfig_reset(TerminalConfig* thisTerminalConfig);
void terminalConfig_setNetSetting(TerminalConfig* pMerInf, unsigned char byConnectionType, ...);
bool terminalconfig_loadFile(void);
bool terminalConfig_saveFile(void);

//=================================================================================================================================
int terminalConfig_loadConfig();
//=================================================================================================================================
//=================================================================================================================================
void terminalConfig_loadAllShifts();
//=================================================================================================================================
void terminalConfig_setSpecialTpduStatus(unsigned char specialTpduStatus);
unsigned char terminalConfig_getSpecialTpduStatus();
unsigned char terminalConfig_getCustomerRecieptStatus();
void terminalConfig_setCustomerRecieptStatus(unsigned char customerRecieptStatus);
unsigned char terminalConfig_getMerchantRecieptStatus();
void terminalConfig_setMerchantRecieptStatus(unsigned char merchantRecieptStatus);
unsigned char terminalConfig_getBillRecieptStatus();
void terminalConfig_setBillRecieptStatus(unsigned char billRecieptStatus);
unsigned char terminalConfig_getPaperRecieptHighLightStatus();
void terminalConfig_setPaperRecieptHighLightStatus(unsigned char paperRecieptHighLightStatus);
unsigned char terminalConfig_getShiftPrintingStatus();
void terminalConfig_setShiftPrintingStatus(unsigned char shiftPrintingStatus);
unsigned char terminalConfig_getKeyBeepStatus();
void terminalConfig_setKeyBeepStatus(unsigned char keyBeepStatus);
unsigned char terminalConfig_getAutoChangeConnectionTypeStatus();
void terminalConfig_setAutoChangeConnectionTypeStatus(unsigned char autoChangeConnectionTypeStatus);
unsigned char terminalConfig_getConnectionType();
void terminalConfig_setConnectionType(unsigned char connectionType);
unsigned char terminalConfig_getSslStatus();
void terminalConfig_setSslStatus(unsigned char sslStatus);
void terminalConfig_setDefaultBackGroundColor(unsigned int defaultBackGroundColor);
void terminalConfig_setDefaultForeGroundColor(unsigned int defaultForeGroundColor);
unsigned int terminalConfig_getDefaultBackGroundColor();
unsigned int terminalConfig_getDefaultForeGroundColor();
int terminalConfig_setPinBlockKey(char* inputPinBlockKey);
int terminalConfig_getPinBlockKey(char* outputPinBlockKey, int outputPinBlockKeyTotalLength);
int terminalConfig_setMacKey(char* inputMacKey);
int terminalConfig_getMacKey(char* outputMacKey, int outputMacKeyTotalLength);
int terminalConfig_setDataKey(char* inputDataKey);
int terminalConfig_getDataKey(char* outputDataKey, int outputDataKeyTotalLength);
int terminalConfig_setTestKey(char* inputTestKey);
int terminalConfig_getTestKey(char* outputTestKey, int outputTestKeyTotalLength);
//===============================================================================================================================================
void terminalConfig_resumeCurrentPcPosStatus();
//===============================================================================================================================================

//===============================================================================================================================================
void terminalConfig_resetMainTerminalId();
void terminalConfig_resetMainMerchantId();
void terminalConfig_resetMainMerchantName();
void terminalConfig_resetMainMerchantAddress();
void terminalConfig_resetMainMerchantPhoneNumber();
void terminalConfig_resetMainMerchantPostalCode();
void terminalConfig_resetMainBusinessId();
//===============================================================================================================================================
void terminalConfig_resetChargeTerminalId();
void terminalConfig_resetChargeMerchantId();
void terminalConfig_resetChargeMerchantName();
void terminalConfig_resetChargeMerchantAddress();
void terminalConfig_resetChargeMerchantPhoneNumber();
void terminalConfig_resetChargeMerchantPostalCode();
void terminalConfig_resetChargeBusinessId();
//===============================================================================================================================================
void terminalConfig_resetSubTerminalId(int index);
void terminalConfig_resetSubMerchantId(int index);
void terminalConfig_resetSubMerchantName(int index);
void terminalConfig_resetSubMerchantAddress(int index);
void terminalConfig_resetSubMerchantPhoneNumber(int index);
void terminalConfig_resetSubMerchantPostalCode(int index);
void terminalConfig_resetSubBusinessId(int index);
void terminalConfig_resetAllSubBusinessId();
//===============================================================================================================================================
char* terminalConfig_getMainTerminalId();
char* terminalConfig_getMainMerchantId();
char* terminalConfig_getMainMerchantName();
char* terminalConfig_getMainMerchantAddress();
char* terminalConfig_getMainMerchantPhoneNumber();
char* terminalConfig_getMainMerchantPostalCode();
//===============================================================================================================================================
void terminalConfig_setMainTerminalId(char* terminalId);
void terminalConfig_setMainMerchantId(char* merchantId);
void terminalConfig_setMainMerchantName(char* merchantName);
void terminalConfig_setMainMerchantAddress(char* merchantAddress);
void terminalConfig_setMainMerchantPhoneNumber(char* merchantPhoneNumber);
void terminalConfig_setMainMerchantPostalCode(char* merchantPostalCode);
//===============================================================================================================================================
char* terminalConfig_getChargeTerminalId();
char* terminalConfig_getChargeMerchantId();
char* terminalConfig_getChargeMerchantName();
char* terminalConfig_getChargeMerchantAddress();
char* terminalConfig_getChargeMerchantPhoneNumber();
char* terminalConfig_getChargeMerchantPostalCode();
//===============================================================================================================================================
void terminalConfig_setChargeTerminalId(char* terminalId);
void terminalConfig_setChargeMerchantId(char* merchantId);
void terminalConfig_setChargeMerchantName(char* merchantName);
void terminalConfig_setChargeMerchantAddress(char* merchantAddress);
void terminalConfig_setChargeMerchantPhoneNumber(char* merchantPhoneNumber);
void terminalConfig_setChargeMerchantPostalCode(char* merchantPostalCode);
//===============================================================================================================================================
int terminalConfig_getTotalSubLengthBusinessId();
//===============================================================================================================================================
int terminalConfig_getSubLengthBusinessId();
char* terminalConfig_getSubTerminalId(int index);
char* terminalConfig_getSubMerchantId(int index);
char* terminalConfig_getSubMerchantName(int index);
char* terminalConfig_getSubMerchantAddress(int index);
char* terminalConfig_getSubMerchantPhoneNumber(int index);
char* terminalConfig_getSubMerchantPostalCode(int index);
//===============================================================================================================================================

//===============================================================================================================================================
void terminalConfig_setSubLengthBusinessId(int subLength);
void terminalConfig_setSubTerminalId(char* terminalId, int index);
void terminalConfig_setSubMerchantId(char* merchantId, int index);
void terminalConfig_setSubMerchantName(char* merchantName, int index);
void terminalConfig_setSubMerchantAddress(char* merchantAddress, int index);
void terminalConfig_setSubMerchantPhoneNumber(char* merchantPhoneNumber, int index);
void terminalConfig_setSubMerchantPostalCode(char* merchantPostalCode, int index);
//===============================================================================================================================================
char* terminalConfig_toStringMainBusinessId(char* outputString);
char* terminalConfig_toStringChargeBusinessId(char* outputString);
char* terminalConfig_toStringSubBusinessId(char* outputString, int index);
//===============================================================================================================================================
int terminalConfig_getCurrentMainAndSubBusinessId(BusinessId outputBusinessId[], int* outputBusinessIdLength);
//===============================================================================================================================================
void terminalConfig_setModel(unsigned char model);
unsigned char terminalConfig_getModel();
//===============================================================================================================================================
void terminalConfig_setPrinterModule(unsigned char printerModule);
unsigned char terminalConfig_getPrinterModule();
unsigned char terminalConfig_hasPrinterModule();
//===============================================================================================================================================
void terminalConfig_setModemModule(unsigned char modemModule);
char* terminalConfig_getModemModule();
unsigned char terminalConfig_hasModemModule();
void terminalConfig_setModemHighestSynchronizationBaudrate(unsigned char modemHighestSynchronizationBaudrate);
unsigned char terminalConfig_getModemHighestSynchronizationBaudrate();
void terminalConfig_setModemHighestAsynchronizationBaudrate(unsigned char modemHighestAsynchronizationBaudrate);
unsigned char terminalConfig_getModemHighestAsynchronizationBaudrate();
//===============================================================================================================================================
void terminalConfig_setPciModule(unsigned char pciModule);
unsigned char terminalConfig_getPciModule();
unsigned char terminalConfig_hasPciModule();
//===============================================================================================================================================
void terminalConfig_setUsbHostInterface(unsigned char usbHostInterface);
unsigned char terminalConfig_getUsbHostInterface();
unsigned char terminalConfig_hasUsbHostInterface();
//===============================================================================================================================================
void terminalConfig_setUsbDeviceInterface(unsigned char usbDeviceInterface);
unsigned char terminalConfig_getUsbDeviceInterface();
//===============================================================================================================================================
void terminalConfig_setLanModule(unsigned char lanModule);
unsigned char terminalConfig_getLanModule();
unsigned char terminalConfig_hasLanModule();
//===============================================================================================================================================
void terminalConfig_setGprsModule(unsigned char gprsModule);
unsigned char terminalConfig_getGprsModule();
unsigned char terminalConfig_hasGprsModule();
//===============================================================================================================================================
void terminalConfig_setCdmaModule(unsigned char cdmaModule);
unsigned char terminalConfig_getCdmaModule();
unsigned char terminalConfig_hasCdmaModule();
//===============================================================================================================================================
void terminalConfig_setWifiModule(unsigned char wifiModule);
unsigned char terminalConfig_getWifiModule();
unsigned char terminalConfig_hasWifiModule();
//===============================================================================================================================================
void terminalConfig_setPiccReaderModule(unsigned char piccReaderModule);
unsigned char terminalConfig_getPiccReaderModule();
unsigned char terminalConfig_hasPiccReaderModule();
//===============================================================================================================================================
void terminalConfig_setChineseFontLibrary(unsigned char chineseFontLibrary);
unsigned char terminalConfig_getChineseFontLibrary();
unsigned char terminalConfig_hasChineseFontLibrary();
//===============================================================================================================================================
void terminalConfig_setVersionInformationOfFontLibrary(unsigned char versionInformationOfFontLibrary);
unsigned char terminalConfig_getVersionInformationOfFontLibrary();
unsigned char terminalConfig_hasVersionInformationOfFontLibrary();
//===============================================================================================================================================
void terminalConfig_setIccReaderModule(unsigned char iccReaderModule);
unsigned char terminalConfig_getIccReaderModule();
unsigned char terminalConfig_hasIccReaderModule();
//===============================================================================================================================================
void terminalConfig_setMagneticReaderModule(unsigned char magneticReaderModule);
unsigned char terminalConfig_getMagneticReaderModule();
unsigned char terminalConfig_hasMagneticReaderModule();
//===============================================================================================================================================
void terminalConfig_setTiltSensorModule(unsigned char tiltSensorModule);
unsigned char terminalConfig_getTiltSensorModule();
unsigned char terminalConfig_hasTiltSensorModule();
//===============================================================================================================================================
void terminalConfig_setWcdmaModule(unsigned char wcdmaModule);
unsigned char terminalConfig_getWcdmaModule();
unsigned char terminalConfig_hasWcdmaModule();
//===============================================================================================================================================
void terminalConfig_setTouchScreenModule(unsigned char touchScreenModule);
unsigned char terminalConfig_getTouchScreenModule();
unsigned char terminalConfig_hasTouchScreenModule();
unsigned char terminalConfig_hasMonitorPlusScreenModule();
//===============================================================================================================================================
void terminalConfig_setSerialNumber(char* serialNumber);
char* terminalConfig_getSerialNumber();
//==============================================================================================================================================
void terminalConfig_setMinimumAmountForPrint(char* MinimumAmountForPrint);
void terminalConfig_getMinimumAmountForPrint(char* minimumAmount);
bool terminalConfig_printHasCondition(Transaction* transaction);
//==============================================================================================================================================
void terminalConfig_setShiftStatus(bool shiftStatus);
bool terminalConfig_getShiftStatus();
//==============================================================================================================================================
void terminalConfig_setPosId(char* posId);
char* terminalConfig_getPosId(void);
void terminalConfig_resetPosId(void);
//==============================================================================================================================================
const DateTime* terminalConfig_getLocalDateTimeToConnectToTms();
void terminalConfig_setLocalDateTimeToConnectToTms(const DateTime* const localDateTime);
bool terminalConfig_getTodayDownloadingStatus();
void terminalConfig_setTodayDownloadingStatus(bool todayDownloadingStatus);
bool terminalConfig_getTryCount();
void terminalConfig_setTryCount(bool tryCount);
//==============================================================================================================================================
void terminalConfig_configurationServer_setLastConnectionDateTime(const DateTime* const lastConnectionDateTime);
const DateTime* terminalConfig_configurationServer_getLastConnectionDateTime();
void terminalConfig_configurationServer_setNeedToConnectToday(bool needToConnectToday);
bool terminalConfig_configurationServer_getNeedToConnectToday();
void terminalConfig_configurationServer_setTodayTryCount(uint8_t todayTryCount);
uint8_t terminalConfig_configurationServer_getTodayTryCount();
bool terminalConfig_configurationServer_isTheFirstTime();
DateTime* terminalConfig_configurationServer_setOnlyTimeBasedOnSerialNumber(DateTime* const thisLocalDateTime, uint8_t* serialNumber);
bool terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
bool terminalConfig_configurationServer_isItTimeToConnect(DateTime* currentDateTime, bool firstTimeStatus); 
bool terminalConfig_configurationServer_setNextDateTimeToSchedule();
//==============================================================================================================================================
void terminalConfig_tmsServer_setLastConnectingDateTime(DateTime* dateTime);
DateTime* terminalConfig_tmsServer_getLastConnectingDateTime();
void terminalConfig_tmsServer_setTodayTryCount(uint8_t todayTryCount);
uint8_t terminalConfig_tmsServer_getTodayTryCount();



typedef struct ManagementCenter {
    char tpdu[5];
    char transactionTelephone[16];
    char transactionIp[16 + 1];
    char transactionPort[5 + 1];
    char response[800];
    char tmpMinAmount[12 + 1];
    unsigned char updateStatus;
    char tmsTelephone[16 + 1];
    char tmsIp[16 + 1];
    unsigned short tmsPort;
    char tmsUsername[16 + 1];
    char tmsPassword[16 + 1];
    char monthDayHourMinuteStringOfLastConnection[8 + 1];
    DateTime lastConnet;
    char managementCode[12];
    char advertisingText[192];
} ManagementCenter;

extern ManagementCenter m_managementCenter;
extern char stxPCPOS[3];

#endif





