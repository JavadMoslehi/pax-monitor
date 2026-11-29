#ifndef _COMMON_TYPES_H
#define _COMMON_TYPES_H
//=============================================================================
#include <stdbool.h>
#include "../Inc/DateTime.h"
#include "../Inc/Timer.h"
#include "../Inc/Battery.h"
#include "../Inc/RgbColor.h"
#include "../Inc/BusinessId.h"
#include <hps/hps_fixed_str.h>
#include "Language.h"
//=============================================================================

#define CONVERT_BCD_TO_INTEGER(binaryCodeDigit) ((((binaryCodeDigit)>>4) & 0xf)*10 + ((binaryCodeDigit) & 0xf))
//=============================================================================
#define SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING								0
#define SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING							1
#define SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_OFF									0
#define SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON									1
#define SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED							2
#define SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON_AND_AUTOPRINTING					3
#define SETTINGS_OF_PAPER_RECIEPT_BILL_IS_OFF										0
#define SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON										1
#define SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF									0
#define SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON									1
#define SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE						0
#define SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE							2
#define SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE							0
#define SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE								1
#define SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS	0
#define SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS		1
#define SETTING_OF_QR_GENERATION_RECIEPT_KIND_AUTOMATIC								1
#define SETTING_OF_QR_GENERATION_RECIEPT_KIND_MANUAL								2

//#define PRINTER_IS_Success												0x00
//#define PRINTER_IS_BUSY													0x01
//#define PRINTER_HAS_NOT_PAPER											0x02
//#define PRINTER_FORMAT_OF_DATA_PACKET_HAS_ERROR							0x03
//#define PRINTER_HAS_PROBLEM												0x04
//#define PRINTER_IS_OVER_HEATING											0x08
//#define PRINTER_VOLTAGE_IS_TOO_LOW										0x09
//#define PRINTER_IS_UNFINISHED											0xF0
//#define PRINTER_HAS_NOT_FONT											0xFC
//#define PRINTER_PACKAGE_IS_TOO_LONG										0xFE


#define MAXIMUM_OF_DISCOUNT_NAME_LENGTH	24



#define ALGORITHM_TYPE_IS_NOT_EXIST		0
#define ALGORITHM_TYPE_IS_EXIST			1

#define ALGORITHM_TYPE_FOR_SOBHAN		7
#define ALGORITHM_TYPE_FOR_MAHAN		6
#define ALGORITHM_TYPE_FOR_PAYMENT_SERVICE	10





#define MAXIMUM_NUMBER_OF_MERCHANT_ID				15
#define MAXIMUM_NUMBER_OF_TERMINAL_ID				8
#define MAXIMUM_NUMBER_OF_REFERENCE_NUMBER			12
#define MAXIMUM_NUMBER_OF_AMOUNT					12
#define MAXIMUM_NUMBER_OF_BIIL_ID					18
#define MAXIMUM_NUMBER_OF_PAY_ID					18
#define MAXIMUM_NUMBER_OF_MOBILE_NUMBER				11
#define MAXIMUM_NUMBER_OF_NORMAL_CHARGE_CODE		16
#define MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE		19
#define MAXIMUM_NUMBER_OF_SALE_ID					19
//#define atol(x) common_atol(x)

//==================================================================
//==================================================================
#ifdef NULL
#undef NULL
#endif

#ifndef NULL
#define NULL            (0)
#endif
//==================================================================

/* ASCII defines */
#ifndef NUL
#define NUL       0x00        /* Null character */
#endif // NUL
#ifndef SOH
#define SOH       0x01        /* Start of header */
#endif // SOH
#ifndef STX
#define STX       0x02        /* Start of text */
#endif // STX
#ifndef ETX
#define ETX       0x03        /* End of text */
#endif // ETX
#ifndef EOT
#define EOT       0x04        /* End of transmission */
#endif // EOT
#ifndef ENQ
#define ENQ       0x05        /* Inquiry */
#endif // ENQ
#ifndef ACK
#define ACK       0x06        /* Acknowledge */
#endif // ACK
#ifndef BEL
#define BEL       0x07        /* Bell */
#endif // BEL
#ifndef BS
#define BS        0x08        /* Back space */
#endif // BS
#ifndef _HT
#define _HT        0x09        /* Horizontal tab */
#endif // HT
#ifndef LF
#define LF        0x0A        /* Line feed */
#endif // LF
#ifndef VT
#define VT        0x0B        /* Vertical tabulation */
#endif // VT
#ifndef FF
#define FF        0x0C        /* Form feed */
#endif // FF
#ifndef CR
#define CR        0x0D        /* Carriage return */
#endif // CR
#ifndef SO
#define SO        0x0E        /* Shift out */
#endif // SO
#ifndef SI
#define SI        0x0F        /* Shift in */
#endif // SI
#ifndef DLE
#define DLE       0x10        /* Data link escape */
#endif // DLE
#ifndef DC1
#define DC1       0x11        /* Device control 1 */
#endif // DC1
#ifndef DC2
#define DC2       0x12        /* Device control 2 */
#endif // DC2
#ifndef DC3
#define DC3       0x13        /* Device control 3 */
#endif // DC3
#ifndef DC4
#define DC4       0x14        /* Device control 4 */
#endif // DC4
#ifndef NAK
#define NAK       0x15        /* Negative acknowledge */
#endif // NAK
#ifndef SYN
#define SYN       0x16        /* Synchronus idle */
#endif // SYN
#ifndef ETB
#define ETB       0x17        /* End of block */
#endif // ETB
#ifndef CAN
#define CAN       0X18        /* Cancel */
#endif // CAN
#ifndef EM
#define EM        0X19        /* End of medium */
#endif // EM
#ifndef SUB
#define SUB       0X1A        /* Substitute */
#endif // SUB
#ifndef ESC
#define ESC       0x1B        /* Escape */
#endif // ESC
#ifndef FS
#define FS        0X1C        /* File seperator */
#endif // FS
#ifndef GS
#define GS        0X1D        /* Group seperator */
#endif // GS
#ifndef RS
#define RS        0X1E        /* Record seperator */
#endif // RS
#ifndef US
#define US        0X1F        /* Unit seperator */
#endif // US


#define KBD_KEY0		48		//(48)
#define KBD_KEY1		49		//(49)
#define KBD_KEY2		50		//(50)
#define KBD_KEY3		51		//(51)
#define KBD_KEY4		52		//(52)
#define KBD_KEY5		53		//(53)
#define KBD_KEY6		54		//(54)
#define KBD_KEY7		55		//(55)
#define KBD_KEY8		56		//(56)
#define KBD_KEY9		57		//(57)
#define KBD_KEY00		0		// NADARIM :)))))) 
#define KBD_ENTER		13		//(58)
#define KBD_CANCEL		27		//(59) 
#define KBD_CLEAR		8		//(61)	//KEYBACKSPACE
#define KBD_DOWN		6		//(64)
#define KBD_UP			5		//(65)
#define KBD_MENU		20		//(66)
#define KBD_FUNC		21
#define KBD_ALPHA		7

#define KBD_BACKWARD	KBD_UP
#define KBD_FORWARD		KBD_DOWN





//====================================================================================================
typedef char int8_t;
typedef unsigned char uint8_t;

typedef short int16_t;
typedef unsigned short uint16_t;

typedef int int32_t;
typedef unsigned int uint32_t;

typedef long long int64_t;
typedef unsigned long long uint64_t;


//====================================================================================================
typedef enum menu_function_result_e {
	MF_EXIT,
	MF_EXIT_ALL
} menu_function_result_t;
typedef menu_function_result_t MenuFunction;



#define MENU_TITLE_LENGTH								40
#define MENU_MAXIMUM_NUMBER_OF_SUB_MENU					16

typedef menu_function_result_t(*menu_routine_fn_t)(void);
typedef bool(*menu_routine_validation_fn_t)(void);

typedef struct Menu {
	//----------------------------------------------------------------
	i18n_text_t i18nTitle;
	bool hasI18nTitle;
	hps_cstr_field(title, MENU_TITLE_LENGTH);
	//----------------------------------------------------------------
	struct Menu* subMenu[MENU_MAXIMUM_NUMBER_OF_SUB_MENU];
	int subMenuLength;
	//----------------------------------------------------------------
	menu_routine_fn_t subMenuFunction;
	menu_routine_validation_fn_t subMenuEntrancePermitToFunction;
	//----------------------------------------------------------------
	int subMenuSelectedIndex;
	int subMenuTopIndex;
	//----------------------------------------------------------------
} Menu;

//=============================================================================================================



typedef struct {
	unsigned short uOverallDiscount;//overallDiscount
	unsigned short uMerDiscount;
	unsigned short uMerDisPart[9];//discountOfMerchant
	unsigned char uReserved[9];
	unsigned char ubWSaleID;//saleWithIdStatus
	unsigned char uName[/*32*/24 + 1];//merchantName
	unsigned char organizationCode[8];
	unsigned char uServiceCode[8];
	unsigned char uSeqCode[8];
	unsigned char uYearCode[8];
	unsigned char uPeriodCode[8];
	unsigned char uBankCode[8];
} Sharing;
//Sharing discounts[5/*1 (for main) + BUSINESS_ID_MAXIMUM_SUB_COUNT*/];//sharing[5/*1 (for main) + BUSINESS_ID_MAXIMUM_SUB_COUNT*/];
//Sharing terminalConfig.sharings[5/*1 (for main) + BUSINESS_ID_MAXIMUM_SUB_COUNT*/];//sharing[5/*1 (for main) + BUSINESS_ID_MAXIMUM_SUB_COUNT*/];


typedef struct {
	unsigned char uName[32];
	unsigned char cCharity;
	char reserved[3];
	struct {
		unsigned char uName[31 + 1];
		char szMerchantID[15 + 1];
		char szTerminalID[8 + 1];
		char szDefAmount[12 + 1];
		char reserved[2];
	} c[10];
} ProjectOfCharity;
ProjectOfCharity projectOfCharity[5];

typedef struct {
	unsigned short count;
	char amount[5][12 + 1];
} ProjectOfFixedAmounts;
ProjectOfFixedAmounts projectOfFixedAmounts;

typedef struct {
	int status;
	unsigned int count;
	int value;
} ProjectOfSobhanSaleId;
ProjectOfSobhanSaleId projectOfSobhanSaleId;

typedef struct {
	int status;
	char saleId[50 + 1];
} ProjectOfMahanSaleId;
ProjectOfMahanSaleId projectOfMahanSaleId;

typedef struct {
	int status;
	int type;
	//char data[100 + 1];
} ProjectOfSpecialServicesIsaco;
ProjectOfSpecialServicesIsaco projectOfSpecialServicesIsaco;

typedef struct {
	int status;
	int type;
	char data[100 + 1];
} ProjectOfPurchaseWithId;
ProjectOfPurchaseWithId projectOfPurchaseWithId;

typedef struct {
	int status;
	int type;
	int numberOfBins;
	char data[/*6*/ 8 /*sizeof card bin*/ + 1][50];
} ProjectOfNoorInstitute;
ProjectOfNoorInstitute projectOfNoorInstitute;

typedef struct {
	int status;
	int type;
	int turnStatus;
	int currentTurn;
	int printingTurnStatus;
} ProjectOfBakery;
ProjectOfBakery projectOfBakery;

typedef struct {
	int status;
	int type;
	unsigned char nozzleNumber[16 + 1];
} ProjectOfFuel;
ProjectOfFuel projectOfFuel;

typedef struct {
	int status;
	char lengthOfId;
} ProjectOfPurchaseWtihConstantLengthId;
ProjectOfPurchaseWtihConstantLengthId projectOfPurchaseWtihConstantLengthId;


typedef struct {
	unsigned char status;
	//unsigned char type;
}ProjectOfTermeCard;
ProjectOfTermeCard projectOfTermeCard;

typedef struct {
	int status;
	int type;
	char data[100 + 1];
} ProjectOfPaymentService;
ProjectOfPaymentService projectOfPaymentService;




typedef enum {
	CHARITY_TYPE_NONE = 0,
	CHARITY_TYPE_EMDAD = 1,
	CHARITY_TYPE_UNICEF = 2
} CharityType;
CharityType charityType;
//=========================================================================================================================


//=========================================================================================================================



//=========================================================================================================================
typedef struct {
	char terminalId[8 + 1];
	char amount[12 + 1];
	char traceNumber[6 + 1];
	char referenceNumber[12 + 1];
	char pan[16 + 1];
	char dateTime[14 + 1];
	char paymentType[1 + 1];
} QrRecords;
//=========================================================================================================================
typedef struct {
	char terminalId[8 + 1];
	char amount[12 + 1];
	char traceNumber[6 + 1];
	char referenceNumber[12 + 1];
	char pan[16 + 1];
	char dateTime[14 + 1];
	char paymentType[1 + 1];
} FuelStationRecord;
//=========================================================================================================================
typedef enum {
	OPERATOR_INVALID,
	OPERATOR_MTN,
	OPERATOR_MCI,
	OPERATOR_RTL,
	OPERATOR_UNKHOWN
} Operator;
//=========================================================================================================================

typedef enum {
	TOPUP_TYPE_NORMAL,
	TOPUP_TYPE_WONDERFUL,
	TOPUP_TYPE_SENSATIONAL,
} TopupType;
//=========================================================================================================================
typedef enum  {
	PRINT_TYPE_HEADER = 1,
	PRINT_TYPE_REMNENT = 2,
	PRINT_TYPE_FULL = 3,
} PrintType;
//=========================================================================================================================
typedef enum {
	SERVICE_TYPE_CHARGE,
	SERVICE_TYPE_BILL_PAYMENT,
} ServiceType;
//=========================================================================================================================

//=========================================================================================================================
typedef struct {
	char mobileNumber1[11 + 1];
	char mobileNumber2[11 + 1];
	unsigned char generationReceiptKind;//0x01=Auto    0x02=Manual
} Qr;
//=============================================================================================================
typedef struct {
	Timer timer;
} PinpadSetting;













typedef struct {
	//==============================================================================================
	char cIsoMsgType;//transactionType
	int messageTypeId;
	int processCode;
	//==============================================================================================	
	char merchantId[MAXIMUM_NUMBER_OF_MERCHANT_ID + 1];
	char terminalId[MAXIMUM_NUMBER_OF_TERMINAL_ID + 1];
	//==============================================================================================
	char amount[MAXIMUM_NUMBER_OF_AMOUNT + 1];
	char balance[MAXIMUM_NUMBER_OF_AMOUNT + 1];
	//==============================================================================================
	unsigned long creditBalance;
	unsigned long creditCeilSale;
	//==============================================================================================
	int traceNumber;	
	char referenceNumber[MAXIMUM_NUMBER_OF_REFERENCE_NUMBER + 1];
	//==============================================================================================
	DateTime gregorianDateTime;
	DateTime solarDateTime;
	//==============================================================================================	
	struct {
		uint8_t bin[6 + 1];
		//uint8_t _4LastDigitsOfCardNumber[4 + 1];
		uint8_t last4DigitsOfPan[4 + 1];
		uint8_t randomNumber[8 + 1];
		uint8_t applicationLable[16 + 1];
		uint8_t applicationId[30 + 1];
		uint8_t applicationCryptogram[30 + 1];
		bool pinRequirement;
	} kahroba;
	//==============================================================================================
	char track2[40];
	char encryptedPin1[16 + 1];
	//==============================================================================================
	int actionCode;
	int communicationError;
	//==============================================================================================
	Operator OperatorType;
	ServiceType ServiceType;
	PrintType nPrintType;
	//CharityType charityType;
	bool bSecondaryPrint;
	char szPeymentCount[3];
	//==============================================================================================

	//==============================================================================================
	char chargeCode[MAXIMUM_NUMBER_OF_NORMAL_CHARGE_CODE + 1];
	char serialCode[MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE + 1];
	//==============================================================================================
	char saleId[MAXIMUM_NUMBER_OF_SALE_ID + 1];
	//==============================================================================================
	char billId[MAXIMUM_NUMBER_OF_BIIL_ID + 1];
	char payId[MAXIMUM_NUMBER_OF_PAY_ID + 1];
	//==============================================================================================
	char szAutIdRes[6 + 1];
	bool bIsReversal;
	//================================================================================================
	char FactorNo[7 + 1];
	char CustomerId[8 + 1];
	char UserId[8 + 1];
	char reserved[14 + 1];
	short nShift;
	//================================================================================================
	// MultiMerchant
	char field46[128];
	//================================================================================================
	char field07[20];
	char field48[1024];
	char field55[1024];
	char field56[255 + 1];
	char field63[1024];
	//================================================================================================
	struct {
		char factorNumber[8 + 1];
		char serviceCode[8 + 1];
	} isaco;
	//================================================================================================
	bool testStatus;
	int piccStatus;
	char posId[12 + 1];
 } Transaction;

//====================================================
typedef struct {
	char QR_MobileNumber1[MAXIMUM_NUMBER_OF_MOBILE_NUMBER + 1];
	char QR_MobileNumber2[MAXIMUM_NUMBER_OF_MOBILE_NUMBER + 1];
	char QR_InvoiceNumber[16 + 1];
	char _F48[1024];
	char _F61[256];
} Transaction_QR_Info;


Transaction_QR_Info *Tran_QR_Info;
//====================================================
typedef struct {
	char nozzleNumber[16 + 1];
	char field48[1024];
} FuelStation;
FuelStation *fuelStation;
//===========================================================================
typedef struct {
	int status;
	int currentTurn;
	int printingTurnStatus;
} TurningRatings;
//====================================================
typedef struct TRANSACTION_OIL_INFO {
	int oilType;
	char nOil[12 + 1];
	char szOilRrn[12 + 1];
	char _F48[1024];
} TRANSACTION_OIL_INFO;
TRANSACTION_OIL_INFO* Tran_Oil_Info;
//====================================================
typedef struct TRANSACTION_GAS_INFO {
	int oilType;
	char nOil[12 + 1];
	char szOilRrn[12 + 1];
	int  nGasSaleType;
	int  nGas_Movaze_Id;
	int  nGasSlandrId;
	int  nGasSlandrKG;
	char  nGasSlandrAmount[13];
} TRANSACTION_GAS_INFO;
TRANSACTION_GAS_INFO* Tran_Gas_Info;
//=========================================================================================================================
struct TRANSACTION_QR_LAST_FILE {
	char InvoiceNumber[16 + 1] ;
};
//=========================================================================================================================
typedef enum {
	LAN,
	PPP,
	GPRS
} ConnectionType;




enum TEXT_ALIGNMENT {
    ALIGN_LEFT,
    ALIGN_CENTER,
    ALIGN_RIGHT
};

struct UI_PAGE {
    char szLine[3][20];
    enum TEXT_ALIGNMENT m_LineAlignment[3];
};

struct TransactionDetail {
    int ProcessCode;
    int Count;
	unsigned long nAmount;
};

#define _DEF_IP			"217.218.94.203"
#define _DEF_PO			17777
#define _DEF_APN		"KICCC"
#define _DEF_TERMINALID	"03005709"
#define _DEF_VOUCHERID	"03005706"
#define _DEF_MERCH_ID	"222490000460"


typedef struct {
	char shiftCode[3+1];
	short shiftNumber;
	DateTime startGregorianDateTime;
	DateTime endGregorianDateTime;
	int numberOfTotalTransactions;
	int numberOfPurchaseTransactions;
	int numberOfChargeTransactions;
	int numberOfBillTransactions;
	int numberOfFuelTransactions;
	char amountOfPurchaseTransactions[12 + 1];
	char amountOfChargeTransactions[12 + 1];
	char amountOfBillTransactions[12 + 1];
	char amountOfFuelTransactions[12 + 1];
} Shift;
Shift mainShift;
Shift subShift[BUSINESS_ID_MAXIMUM_SUB_COUNT];


#define	_MAXRTRYCNT_					3


unsigned char hasDevicePiccReader;

int isRecievedDataFromNetworkForIsoIsacoVerify;

#endif
