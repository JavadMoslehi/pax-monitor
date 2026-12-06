#ifndef _TERMINAL_H__//#ifndef __MERCHANT_H__
#define _TERMINAL_H__
//====================================================================================================
#include "app/primitive_types.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/pax/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/pax/sdk/FileManagement.h"
#include "hps/hps_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/pax/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/pax/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "pal/pax/sdk/UI.h"
#include "pal/pax/sdk/arabic_farsi_api.h"
#include "pal/pax/sdk/Wifi.h"
#include "app/utility.h"
#include "pal/pax/sdk/net.h"
#include "app/event_management.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "pal/pax/sdk/Wifi.h"
#include "protocol/iso8583_message.h"
#include "hal/device/hal_lcd.h"
#include "pal/pax/sdk/FileManagement.h"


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
void merchant_ChangeReceiptSignLines(int lines);

int merchant_ChangeConnectionType(int connType);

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
bool terminal_connectToGetMultiMerchantConfig(void);




//bool merchant_UpdateNikookariFile(void);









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

extern char reportTerminalID[9];
extern char reportMerchantID[16];
extern DateTime reportStartDate;
extern DateTime reportEndDate;
extern DateTime reportStartTime;
extern DateTime reportEndTime;

#endif

