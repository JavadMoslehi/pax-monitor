#ifndef _TERMINAL_H__//#ifndef __MERCHANT_H__
#define _TERMINAL_H__
//====================================================================================================
#include "../Inc/CommonTypes.h"
#include "../Inc/Common.h"
#include "../Inc/UI.h"
#include <arabic_farsi_api.h>
#include "../Inc/Wifi.h"
#include "../Inc/Utility.h"
#include "../Inc/net.h"
#include "../Inc/EventManagement.h"
#include "../Inc/FontManagement.h"
#include "../Inc/Wifi.h"
#include "../Inc/Iso8583Message.h"
#include "../Inc/Lcd.h"
#include "../Inc/FileManagement.h"


//====================================================================================================
#define _PCPOS_ERR_TIMEOUT				-7 
#define _PCPOS_ERR_NO_CONNECTION		-10
//====================================================================================================
//bool terminalconfig_loadFile(void);
//bool terminalConfig_saveFile(void);


void merchant_Format(void);
void merchant_ChangeHostIP(void);
void merchant_ChangeBroadcastIpAddress(void);
void merchant_ChangeSubNetworkMask(void);
void merchant_DeleteReversal(void);
void merchant_ChangeHostPort(void);
void merchant_ChangeLocalIP(void);
void merchant_Refound(void);
void merchant_ShowTerminalInfo(void);
void merchant_SaveSecondaryReceipt( Transaction*);
bool merchant_SaveAllTransaction( Transaction* lpTran);
bool merchant_PrintSecondaryReceipt(void);
void merchant_CheckTerminal(void);
bool terminal_checkIsThereAnyTransactionForSending(void);
bool merchant_CheckFileCount(void);
bool terminal_sendTheRemainingTransaction(bool bChangeConnection);
bool merchant_detectIsDuplicateFuelTransactionByTrraceNumber(Transaction* inputTransaction);

char* pv_readParam3(char* inputString, int index, char* outputString, char sepratorCharacter);


bool pv_CheckTransaction(Transaction* strTran , DateTime* dtGreg , int factorNum);
bool pv_CheckTransactionByFactor( Transaction* strTran , int factorNum);
void terminal_showTransactionTotally_CurrentDate(void);
void merchant_ChangeManagerPassword(void);
void terminal_showTransactionbyDate(void);
void terminal_showDateTimeTransaction(void);
void terminal_showTransactionsbyNumber(void);
void merchant_ShowLastTransaction(void);
void terminal_showTransactionTotally(void);
void terminal_showTransactionsAll(bool bJustPrint);
void terminal_showTransactionbyTrace(void);
void terminal_showTransactionbyReference(void);
int terminal_checkTransactionbySaleID(char* szSaleID);
void terminal_showTransactionLast(void);
void merchant_ShowTransactionColumn(unsigned char bByRef);
bool merchant_searchTransaction(FileManagement* fs, Transaction* tran, DateTime* sDate, DateTime* eDate);
bool pv_merchant_ReceiveTransaction(FileManagement* fs, Transaction* tran, DateTime* sDate, DateTime* eDate);
void merchant_ShowTransactionByFactorNumber(void);
void merchant_InitializeTranInfo( Transaction*);
bool pv_FindTransaction(int nFactorNumber, DateTime* dtDate, Transaction* result);
bool pv_FindTransactionByFactorNumber(int nFactorNumber, Transaction* result);
int pv_FindTransactionRefound(int nFactorNumber, DateTime* dtDate, Transaction* result);

bool terminal_connectToTmsAndDownloadingAndInstalling(void);
bool terminal_updateAllFuelTransaction(Transaction* inputTransaction);

void project_bakery_saveFile(void);

bool terminal_hasBusinessId();



void terminal_changeMerchantTel(void);
void terminal_changeMerchantZip(void);
void terminal_changeMerchantNumber(void);
void merchant_ChangeVouchMerchantNumber(void);
void merchant_ChangeVoucherNumber(void);
void merchant_ChangeTerminalNumber(void);
void merchant_ChangeMerchantName(void);
void merchant_ChangeMerchantAddress(void);
void terminal_changeConnectionAPN(void);
void merchant_ChangeConnectionLocalPort(void);
void merchant_ChangeConnectionSSL(void);
void merchant_ChangeKeyboardBeep(void);
void merchant_ChangeTwoLine(void);
void terminal_changeSleep(void);
void terminal_autoChangeConnection(void);
//void merchant_ChangePreviousShift(void);
bool ui_ChangePrintCurrentShift(void);
void merchant_ChangeActiveSIM(void);

void merchant_ChangeShowTransaction(int index);
void merchant_ChangeShift(void);
void merchant_ResetCurrentShiftReport(void);
bool terminal_connectToTms(void);
void merchant_ChangeReceiptSignLines(int ids) ;

int merchant_ChangeConnectionType(int ids);
void merchant_ChangeECR_ConnectionType(int ids);
void merchant_ChangeECR_EXT_Device(int ids);
void merchant_Change_OilType(int ids); 

void merchant_ChangeLanHostIP(void);
void merchant_ChangeLanPortNo(void);
void merchant_ChangeLanLocalPortNo(void); 
void merchant_ChangeLanDHCP(void);
void merchant_ChangeLanLocalIP(void);
void merchant_ChangeLanGateway(void);
void merchant_ChangeLanSubnetMask(void);

void merchant_ChangeWifiDHCP(void);
void merchant_ChangeWifiIP(void); 
void merchant_ChangeWifiMask(void);
void merchant_ChangeWifiGat(void);
void merchant_WifiSearch(void);
void merchant_WifiOff(void);
void merchant_WifiOn(void);

void terminal_terminalConfig_changeHdlcTel1(void);
void terminal_terminalConfig_changeHdlcTel2(void);
void merchant_ChangeHdlcNii(void);
void merchant_ChangeHdlcTone(void);

//bool terminal_connectToManagement(unsigned char, bool);
int terminal_connectToManagement(unsigned char, bool);

bool merchant_doManagement_Adv(unsigned char updateStatus);
bool merchant_doManagement_checkTerminalChange(bool* pbMerchantChanged, bool* pbTerminalChanged);
bool merchant_doManagement(bool*, bool);
bool terminal_loadManagement(void);
void terminal_saveManagement(void);

void merchant_ResetAppAll(void);
int terminal_showTransactionSummary(int nNumber, DateTime* sDate, DateTime* eDate, DateTime* sTime, DateTime* eTime, bool bOnlySale, const char* szTerminalID, short nShift);
int terminal_shifts_showTransactionSummary(int nNumber, DateTime* sDate, DateTime* eDate, DateTime* sTime, DateTime* eTime, bool bOnlySale, const char* szTerminalID);
int merchant_ShowLastTransactionSummary( Transaction* pTranInfo);
void merchant_Print_Cnn_Settings(void);
bool terminal_getSharingConfig(void);
bool terminal_connectToGetMultiMerchantConfig(void);




bool project_sharing_loadFile(void);
bool project_fixedAmount_loadFile(void);
bool project_mahanPurchaseWithId_loadFile(void);
bool project_sobhanPurchaseWithId_loadFile();
bool project_isaco_loadFile(void);
bool project_purchaseWithId_loadFile(void);
void project_sharing_saveFile(void);
bool project_charity_loadFile(void);
//bool merchant_UpdateNikookariFile(void);
void project_charity_saveFile(void);
void project_fixedAmount_saveFile(void);
void project_noorInstitute_saveFile(void);
bool project_noorInstitute_loadFile(void);
bool project_bakery_loadFile(void);









void merchant_ShowShiftsbyDate(void); 
void merchant_ShowShiftsbyNumber(int flag, const char* szTerminal, const char* szMerchant);
bool merchant_LoadCurrentShift(const char*);
bool merchant_LoadCurrentShift_v2(const char*);
void merchant_ShowShiftsAll(void); 
void merchant_ShowCurrentShift(void);
bool merchant_LoadShift(const char* szTerminalID, int nShift,  Shift* pShift);
bool merchant_SaveCurrentShift(const char* szTerminalID);
bool merchant_ResetCurrentShift(const char* szTerminalID);
bool merchant_AddNewShift(const char* szTerminalID);
void merchant_AddTrans2Shift(const  Transaction* pTrans);
void terminal_shifts_reset(bool bWrnng, const char* szTerminalID);
void terminal_shifts_resetShiftsReports(bool bTransaction);
int merchant_ResetPass(int flag_type);
int merchant_ChangePass(int flag_Type);
int pv_merchant_ReceiveTransaction2(FileManagement* fs,  Transaction* tran, DateTime* sDate, DateTime* eDate) ;

void terminal_confirmationOfFinancial_send(Transaction* pTranInfo);



unsigned char terminal_isSuccessfulSendingRemainTransaction();

bool merchant_detectIsDuplicateTransactionByReferenceNumber(Transaction* inputTransaction);

int merchant_ShowLastTransactionSummaryAndGetConfirm(Transaction* pTranInfo);

bool terminal_saveAllFuelTransaction(Transaction* transaction);
bool terminal_showAllFuelTransactionsAndGetOne(Transaction *outputTrnsaction);




//-----------------------------------------------------------------------------------------------------------------------------------------------
unsigned char toBCD(unsigned char c);
void terminal_getDateTime(DateTime* outputDateTime);
void terminal_setDateTime(DateTime* inputDateTime);
//-----------------------------------------------------------------------------------------------------------------------------------------------

int terminal_piccDetector();
Transaction* terminal_getLastTransactionFromFileByTerminalId(Transaction* outputTransaction, char* inputTerminalId);

bool terminal_checkShift();
char* pv_readParam2(char* p, char* buffer);
char* pv_readParam4(char* inputString, int index, char* outputString, char* separatorString);
#endif

