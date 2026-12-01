#ifndef __COMMON_H__
#define __COMMON_H__

#include <posapi.h>
#include <stdlib.h>

#include "PrimitiveTypes.h"
#include "DateTime.h"
#include "Timer.h"
#include "Battery.h"
#include "RgbColor.h"
#include "BusinessId.h"
#include "ProjectTypes.h"
#include "TransactionTypes.h"
#include "MenuTypes.h"
#include "Keyboard.h"
#include "Printer.h"
#include "Smart.h"
#include "PiccReader.h"
#include "Shift.h"
#include "../Inc/Keyboard.h"
#include "../Inc/Display.h"
//#include "../Inc/Serial.h"
#include "../Inc/MagneticCardReader.h"
//#include "../Inc/Ssa.h"
#include "../Inc/Printer.h"
#include "../Inc/FileManagement.h"
#include "../Inc/Bitmap.h"

#include "lan.h"
#include "ppp.h"

#include "../Inc/Timer.h"
#include "../Inc/Menu.h"
#include "../Inc/Customer.h"
#include "../Inc/StringResource.h"
#include "../Inc/UI.h"
#include "../Inc/Messaging.h"
#include "../Inc/Transaction.h"
#include "../Inc/Reciept.h"
#include "../Inc/Terminal.h"
#include "../Inc/Comm.h"
#include "../Inc/DES.h"
#include "../Inc/Iso8583bin.h"
//#include "../Inc/BaseInfo.h"
#include "../Inc/Iso8583Message.h"
//#include "../Inc//wl.h"
#include "../Inc/TerminalConfig.h"
#include <ctype.h>  //for uppercase
#include "../Inc/BarcodePrint.h"


#include "../Inc/CommunicationPort.h"

#include"../Inc/Version.h"



unsigned long m_hMainHandle;

#define FILE_NAME_OF_SECONDARY_PRINT				"SECONDP"
#define FILE_NAME_OF_LAST_TRANSACTION				"LTRAN"
#define FILE_NAME_OF_QR_LAST_TRANSACTION			"QRLastTrans"
#define FILE_NAME_OF_ISACO_LAST_TRANSACTION			"ISACOLTRAN"
//-----------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------
#define FILE_NAME_OF_ALL_FUEL_TRANSACTION			"AllFuelLTrans"
#define FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS		"ALLTRANTEMP"
//-----------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------
#define FILE_NAME_OF_MANAGEMENT_CENTER				"MANAGE"
//-----------------------------------------------------------------------------------------------------------------------------------------------
#define TRANSACTION_TYPES							2
#define MAX_FILE_COUNT								8000
#define MAX_SHIFTS									13
#define TIMEOUTTIME									5 SECONDS


#define ALIGN_TO_RIGHT								AR_ALIGN_RIGHT
#define ALIGN_TO_CENTER								AR_ALIGN_CENTER
#define ALIGN_TO_LEFT								AR_ALIGN_LEFT

//#define _MAX_TRANSACTIONS							20














#ifdef _DEBUG_ME
#define DEBUG(x)															\
{																			\
	char ____________________szTemp[5];										\
	screen_clear();															\
	displayShowTextL(0, 0, __FILE__);										\
	sprintf(____________________szTemp, "%d", __LINE__);					\
	displayShowTextL(1, 0, ____________________szTemp);						\
	displayShowTextL(2, 0, (x));											\
	keyboard_waitForPressingKey();											\
}

#define DEBUGDWORD(x)														\
{																			\
	char ______________szTemp[10];											\
	sprintf(______________szTemp,"%d",(int)(x));							\
	DEBUG(______________szTemp);											\
}

#define DEBUGHEX(x)															\
{																			\
	char ______________szTemp[10];											\
	sprintf(______________szTemp,"%02x",x);									\
	DEBUG(______________szTemp);											\
}

#else
	#define DEBUG(x)		(x)
	#define DEBUGDWORD(x)	(x)
	#define DEBUGHEX(x)		(x)
#endif

#ifdef _DEBUG_ON_RS232
#define DEBUG_RS232(_str)													\
{																			\
	PortSends(COM_USB, _str, strlen(_str));									\
}
#define DEBUG_int_RS232(_intval)											\
{																			\
	char _tmp111[10] = {0};													\
	sprintf(_tmp111,"%d",(int)(_intval));									\
	PortSends(COM_USB, _tmp111, strlen(_tmp111));							\
}
#define DEBUG_hex_RS232(_val)												\
{																			\
	char _tmp111[10] = {0};													\
	sprintf(_tmp111," %02x",_val);											\
	PortSends(COM_USB, _tmp111, strlen(_tmp111));							\
}

#define DEBUG_INTEGER_RS232(description, inputInteger)						\
{																			\
	char stringOfInteger[30] = {0};											\
	sprintf(stringOfInteger,"%s%d\n", description, (int)(inputInteger));	\
	PortSends(COM_USB, stringOfInteger, strlen(stringOfInteger));			\
}
#define DEBUG_STRING_RS232(description, inputString)						\
{																			\
	char string[100] = { 0 };												\
	sprintf(string, "%s%s\n", description, inputString);					\
	PortSends(COM_USB, string, strlen(string));								\
}
#define DEBUG_INTEGER_ARRAY_ELEMENT(description1, inputIntegerIndex, description2, inputIntegerValue)				\
{																													\
	char stringOfInteger[100] = {0};																				\
	sprintf(stringOfInteger,"%s%d%s%d\n", description1, (int)(inputIntegerIndex), description2, inputIntegerValue);	\
	PortSends(COM_USB, stringOfInteger, strlen(stringOfInteger));													\
}
#define DEBUG_OPEN_PORT(channel, parameters)				\
{															\
	PortOpen(COM_USB, "9600,8,n,1");						\
}
#else
	#define DEBUG_RS232(_str)			(_str)
	#define DEBUG_int_RS232(_intval)	(_intval)
	#define DEBUG_hex_RS232(_val)		(_val)
#endif




#define OILTYPE_UNKNOWN							0	
#define OILTYPE_GASOLINE						1	//benzin
#define OILTYPE_FAMWHITEOIL						2	//nftsefidkhanevar
#define OILTYPE_GASOIL							3	//nftgas
#define OILTYPE_FUELOIL							4	//nftkoore
#define OILTYPE_WHITEOIL						6	//nftsefid
#define OILTYPE_FAMLIQGAS						7	//gasmayekhanevar
#define OILTYPE_LIQGAS							8	//gasmaye
#define	OIL_TYPE_NON_SUBSIDIZED_LIQUEFIED_GAS	11  //gase maye gheyre yaranei
#define	OIL_TYPE_AUTOMATIVE_LIQUID_GAS			12  //gase maye khodroyi

#define OIL_SALE_TYPE_SILADR					1
#define OIL_SALE_TYPE_BULK						2


#define WATER_BILLS_ID		    '1'  //water
#define ELECT_BILLS_ID		    '2'  //electricity
#define GAS_BILLS_ID		    '3'  //gas
#define PHONE_BILLS_ID		    '4'  //phone
#define MOBILE_BILLS_ID		    '5'  //mobile
#define SHAHR_BILLS_ID		    '6'  //shaherdari
#define Fine_BILLS_ID		    '9'  //fine



int GetNameOilTran(int Type);

char reportTerminalID[9];
char reportMerchantID[16];

DateTime reportStartDate;//reportFromDate
DateTime reportEndDate;//reportToDate
DateTime reportStartTime;//reportFromTime
DateTime reportEndTime;//reportToTime

void common_trimLeft(char* szText, char trimchar);
void common_ConvertAmount2String(unsigned long, char*);






void common_ConvertString2Amount(char*, unsigned long*);
void common_GetBillAmount(char* bufferAmount, char* Amount);
void common_MakeTextCenterAlign(char*, int);
void common_MakeTextRightAlign(char*, int);
void common_EncryptPin( Transaction*);
int common_HexToInt(char);
char common_IntToHex(int);
void common_HexStringToBinary(char* input, char* output, int inputlength);
void common_ExtractCardNumber(char* track2, char* cardno);
void common_extractEmvCardNumber(char* track2, char* cardno);
void common_ExtractExpireDate(char* track2, char* expiredate);
void common_FormatTrack2Data(char* track2, char* output);
void common_PadLeft(char* szData, int nLength, char cPad);
int common_GetOrgCode(char* bufferID);
void common_ThousandsGroup(char* szInput, char* szOutput);
int common_GetResValue(int nProcessCode);
/*BUGGY*/char* common_RevStr(const char* pStr, char* buffer);

char* commonConvertAsciiStringToItsEquivalentHexString(char* inputAsciiString);



char* common_SubString(char *destinationString, const char *sourceString, int begginingIndex, int length);



bool m_AutoChangeConnection;
bool m_ForceDisconnect;


bool common_CheckBillID(char* Bbuffer);
bool common_CheckAmountBill(char* Bbuffer);
bool common_CheckBillAmount(char* bufferID, char* bufferAmount);

bool common_CheckBillID_new(char* Bbuffer);
bool common_CheckBillAmount_new(char* bufferID, char* bufferAmount);



long int common_atol(char*);

char stxPCPOS[3];
int netSock;
int newSocket;
void Hexstring_to_Hex(char* hexString, char* hex);



void common_AddAmounts(const char* amt1, const char* amt2, char* output);


typedef struct ManagementCenter {
	char tpdu[5];

	char transactionTelephone[16];
	char transactionIp[16 + 1];
	char transactionPort[5+1];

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
ManagementCenter m_managementCenter;

#define DEVICE_MODEL_D210_COLOR		1
#define DEVICE_MODEL_S910_COLOR		2
#define DEVICE_MODEL_S910_MONO		3//This pos is like S90MONO but maximum transactio is 16 kb(1/4 * 64)
#define DEVICE_MODEL_S80_COLOR		4
#define DEVICE_MODEL_S80_MONO		5
#define DEVICE_MODEL_S90_MONO		6
#define DEVICE_MODEL_S90_COLOR		7
#define DEVICE_MODEL_S58_MONO		8
#define DEVICE_MODEL_S58_COLOR		9
#define DEVICE_MODEL_UNKNOWN		10
#define DEVICE_MODEL_S80_COLOR_GPRS	11
#define DEVICE_MODEL_S80_MONO_GPRS	12
//=================================================================================================
#define NULL_VALUE_OF_STRING		""
#define NULL_VALUE_OF_INTEGER		0
#define NULL_VALUE_OF_DOUBLE		0.0
#define NULL_VALUE_OF_CHARACTER		'\0'
#define NULL_POINTER				(void *)0
#define NULL_POINTER_OF_VOID		(void *)0
#define NULL_POINTER_OF_CHARACTER	(char *)0
#define NULL_POINTER_OF_SHORT_INT	(short *)0
#define NULL_POINTER_OF_INTEGER		(int *)0
#define NULL_POINTER_OF_LONG_INT	(long *)0
#define NULL_POINTER_OF_FLOAT		(float *)0
#define NULL_POINTER_OF_DOUBLE		(double *)0
//=================================================================================================

extern int deviceModel;

extern bool g_simCard;

extern int prePrintFlag;

extern unsigned char nMerchantIndex;
//=========================================================================================================================


extern int _CharityIndex;
extern int _CharityParentIndex;
extern int _discountIndex;
extern int _nOriginalAmount;
extern int _nMerchantAmt;

extern char fixedAmount[12 + 1];
extern bool fixedOtherAmount;

extern bool g_Gas;
extern bool g_Silandr;
extern int  g_nGasSaleType;


#define  SWORD  signed short
#define  DWORD  unsigned long
#define  WORD   unsigned short
#define  BYTE   unsigned char

#define ERROR_CODE_START			0
#define SUCCESSFULL					ERROR_CODE_START + 0 // operation successful for the request 
#define FAIL						ERROR_CODE_START - 1 // operation fail for the request
#define ERR_GEN_CONFLICT			ERROR_CODE_START + 1  // channel in use
#define ERR_GEN_RESOURCE_PB			ERROR_CODE_START + 2  // system resource problem
#define ERR_GEN_UKNOWN_CHANNEL		ERROR_CODE_START + 3  // unknown device channel
#define ERR_GEN_NOT_AVAILABLE		ERROR_CODE_START - 4  // this device is unavailable
#define ERR_GEN_ERR_SPOOLER			ERROR_CODE_START + 5  // Spooler disable
#define ERR_GEN_INVALID_FULL		ERROR_CODE_START + 6  // there is too many open requests for the device 
#define ERR_GEN_PERIPHERAL			ERROR_CODE_START + 7  // wrong value for type
#define ERR_GEN_FONT_DEFAULT		ERROR_CODE_START + 8  // no default font given by HMI peripheral
#define ERR_GEN_INVALID_HANDLE		ERROR_CODE_START + 9  // invalid device handle
#define ERR_GEN_NOT_OPEN			ERROR_CODE_START + 10 // no channel was opened on the Device
#define ERR_GEN_PARAM				ERROR_CODE_START + 11 // error in the value given
#define ERR_GEN_BUSY				ERROR_CODE_START + 12 // if an asynchronous request was started before the call to this function
#define ERR_GEN_UNAVAILABLE			ERROR_CODE_START + 13
#define ERR_GEN_INTERNAL			ERROR_CODE_START + 14
#define ERR_GEN_INVALID_PARAMETER	ERROR_CODE_START + 15  // there is too many open requests for the device 
#define ERR_GEN_INPUT_PARAM_NULL	ERROR_CODE_START + 16  // Input parameter Is Null
#define ERR_GEN_NOT_OK				ERROR_CODE_START + 17  
#define ERR_GEN_TIMEOUT				ERROR_CODE_START + 18  // timeout in operation
#define ERR_GEN_CANCEL_BY_USER		ERROR_CODE_START + 19  // operation canceled by user
#define ERR_GEN_FILE_NOT_FOUND		ERROR_CODE_START + 20  // operation canceled by user


int common_GenerateRandomNumber(int floor, int ceil, DateTime transactionDateTime);
bool common_CheckNationalCode(const char* p);
void _StrRev(char *_InStr, char *_OutStr);

char* string_splitStringByCharacterAndIndex(char* outputString, char* inputString, int index, char sepratorCharacter);
void common_AddAmounts_Report(const char* amt1, const char* amt2, char* output);
#endif


