#ifndef _CUSTOMER_H_
#define _CUSTOMER_H_

#include "../Inc/CommonTypes.h"
#include"../Inc/TerminalConfig.h"









#define GAS_MOVAZE_MAX 10
#define GAS_SILANDR_MAX 10

typedef enum {
	PICC_NOT_OK,
	PICC_OK,
	PICC_NOT_EXIST,
	PICC_CANCELED,
}piccTest;

typedef struct connectionConfig
{
	char saleAndBalancetpdu[5 + 1];
	NetSetting netSetting;
}ConnectionConfig;

typedef enum {
	CUSTOMER_OK,
	CUSTOMER_NOK,
	CUSTOMER_FAIL
} CustomerResult;


typedef struct {
	char name[70];
	char  id[3];
} GAS_MOVAZE_ITEM;

typedef struct {
	int count;
	GAS_MOVAZE_ITEM items[GAS_MOVAZE_MAX];
} GAS_MOVAZE;

typedef struct {
	int oilType;
	int oil_Litr;
} OIL_INQUIRY;

typedef struct {
	char  kg[3];
	char  id[3];
	char  amount[13];
} GAS_SILANDR_ITEM;

typedef struct {
	int count;
	GAS_SILANDR_ITEM items[GAS_SILANDR_MAX];
} GAS_SILANDR;









////-------------------------------------------------------------------------------------------------------------
//typedef struct {
//	struct {
//		char track2[38];
//		char plainTextPin1[4 + 1];
//		char cipherTextPin1[16 + 1];
//	} magneticCard;
//	
//
//} Customer;
//Customer customer;
////-------------------------------------------------------------------------------------------------------------
char customer_magneticCard_track2[38];
char customer_magneticCard_plainedTextPin1[4 + 1];
char customer_magneticCard_cipheredTextPin1[16 + 1];
//-------------------------------------------------------------------------------------------------------------
void cust_CustomerReset(void);
bool cust_GetPin(bool bSec, char* amt);
bool cust_CheckPrinterPaper(void);
void customer_initializeTransaction(Transaction* transaction, char isoMessageType);
bool customer_checkTransactionResult(Transaction* transaction);


CustomerResult customer_fuel_purchase(bool bWID, bool bPcPos);
CustomerResult customer_fuel_tryPurchaseAgain(bool bWID, bool bPcPos);
CustomerResult cust_isaco_getLastPurchaseTransaction(bool pcPos);
CustomerResult cust_isaco_getPurchaseInquiery(bool pcPos);

int customer_tapKahrobaOrSwipeMagneticCard(Transaction* outputTransaction, char* outputTrack2);

CustomerResult cust_isacoInquiry( Transaction* pti);
CustomerResult cust_isacoFinancial(bool pcPos);
CustomerResult cust_GasPurchase(int);
CustomerResult cust_OilPurchase(int);
CustomerResult customer_oil_getBalance(int);
CustomerResult customer_oil_inquiery(int);
CustomerResult cust_Purchase_Parmiss(bool bPcPos);
CustomerResult customer_purchase(bool bWID, bool bPcPos);
CustomerResult customer_subsidy_purchase(bool bWID, bool bPcPos);
CustomerResult customer_account_getBalance(void);
CustomerResult customer_normalCharge(Operator, unsigned long amount);
CustomerResult customer_directCharge(TopupType type, char * i_Amount, char * i_nMobileNo, Operator i_OperatorType);
CustomerResult customer_bill_pay(bool bPcPos);
CustomerResult cust_Tashim(void);
CustomerResult cust_Nikookari(void);
CustomerResult customer_bill_inquiry( Transaction* pti);
int cust_ChangeAutoConnectionType(int bFlagConnect, int TryCount);
CustomerResult cust_QR_Generate(bool bPcPos);
CustomerResult cust_QR_Inquiry_Last_10Last(char Inquiry_Last_10Last);
bool QR_LoadLastInquiry(struct TRANSACTION_QR_LAST_FILE* qr_tr);
void QR_LastInquiry_F48_Parse_And_Print(char *_F48, char Inquiry_Last_10Last, char *_InvoiceNumber);
int read_delimilator(char* begin, char* out, char delimitor, int skip);
bool parse_Oil_Estelam_F48(char* data);
bool _ShowTransactionSummary_OnUpDownKey(int nNumber, const char* szTerminalID);
MenuFunction menu_RepTransScroll_Sale(const char* szTerminalID);
MenuFunction menu_RepTransScroll_Charge(const char* szTerminalID);
MenuFunction menu_RepTransScroll_Bill(const char* szTerminalID);
MenuFunction menu_RepTransScroll_All(const char* szTerminalID);
void menu_RepTransScroll(char _Transkind, int _TransCount, const char* szTerminalID);
void _PrintDetailsOnScreen( Transaction* tran_info, char *_szTempTitle, int _TransCount, int _Counter);
int _GetNextPosition(int _CurPosition, char _TransKind);
int _GetPriorPosition(int _CurPosition, char _TransKind);
void _Print_RepScrollTransDetails( Transaction *tran_info);

void parse_Gas_Movaze(char* data, int len, GAS_MOVAZE* out);
void parse_Gas_Silandr(char* data, int len, GAS_SILANDR* out);
CustomerResult customer_noorInstitue_purchase(bool bWID, bool bPcPos);

CustomerResult customer_fuelStation_inquiry10LastTransaction();

CustomerResult customer_bakery_printCurrentTurnForCustomer();
CustomerResult customer_turning_printCurrentTurnForCustomer();
unsigned char pinpadCommunication_isPinpadExists();

bool cust_isThisCardTrack2ForNoorInstitute(char* inputTrack2);
bool cust_CheckShiftLimit(const char* szTerminalID);

void customer_fuelStation_inquiry10LastTranaction_parseFieldF48(char *_F48, char *nozzleNumber);

CustomerResult customer_jahadKala_purchase(bool bWID, bool bPcPos);

CustomerResult customer_termeCard_purchase(bool bWID, bool bPcPos);
CustomerResult customer_termeCard_getBalance(void);
CustomerResult customer_contactLessTransaction();
CustomerResult customer_kishLoverFirstMarket_registerCard(bool bWID, bool bPcPos);
CustomerResult customer_kishLoverFirstMarket_purchase(bool bWID, bool bPcPos);
CustomerResult customer_kishLoverSecondMarket_purchase(bool bWID, bool bPcPos);
//----------------------------------------------------------------------------------------------
//added
CustomerResult testUnit_purchase(bool bWID, bool bPcPos);

ConnectionConfig getConnectionConfig();
void setConnectionConfig(ConnectionConfig netSetting);

void setSaleAndBalanceTpdu(char* tpdu);
char* getSaleAndBalanceTpdu();

ConnectionConfig getTestUnitconnectionConfig();
CustomerResult customer_doSharing(void);
//===============================================================================================
CustomerResult customer_bill_pay_1(bool pcPos);
#endif


