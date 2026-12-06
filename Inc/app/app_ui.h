#ifndef __UI_H__
#define __UI_H__

#include "app/menu_types.h"
#include "app/transaction_types.h"


enum TEXT_ALIGNMENT {
    ALIGN_LEFT,
    ALIGN_CENTER,
    ALIGN_RIGHT
};

struct UI_PAGE {
    char szLine[3][20];
    enum TEXT_ALIGNMENT m_LineAlignment[3];
};

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "pal/pax/sdk/arabic_farsi_api.h"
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
#include "pal/pax/sdk/ssl.h"
#include "pal/pax/sdk/Wifi.h"
#include "app/customer.h"
#include "app/utility.h"
#include "pal/pax/sdk/net.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"

bool ui_showTransactionErrorWithTimeout(Transaction* thisTransaction, bool printStatus, uint16_t timeout);
bool ui_showCommunicationErrorWithTimeout(int errorNumber, bool printStatus, uint32_t timout);
bool ui_getConfirmFromUser(unsigned short timeOut);
bool ui_confirmResetingTurning();
bool ui_PinpadSimulPassword(void);
bool ui_PinpadCardSwipe(void);
bool ui_ChangeGetPinRemotely(void);
bool ui_businessSetting_turningRatings_enable(void);
bool ui_ChangeRecieptPaperHighlight(void);
bool ui_displayString(int idsString);

bool ui_changeConfirmationTransactionStatus(void);
menu_result ui_ShowMenu(Menu* p);
bool ui_GetManagerPinForDynamicPassword(char* szPin, int nField);
bool pv_GetPinPrompt(char* szPin, const char* szLine1, const char* szLine2, char* amt);
bool pv_GetPinPrompt_ShowBox(char* szPin, const char* szField, const char* szLine1, const char* szLine2);
bool pv_GetDynamicPasswordFromUser(char* szPin, int nField, int nLine1, int nLine2);
bool ui_GetPin(char* szPin, bool bSec, char* amt);
bool ui_GetTerminalPin(char* szPin, int nField);
bool ui_GetManagerPin(char* szPin, int nField);
bool ui_GetSHiftUserPin(char* szPin);
bool ui_GetPrivatePin(char* szPin);
bool ui_GetNewPin(char* szPin);
bool ui_GetNewPin_Admin(char* szPin , int step);
bool ui_RegetNewPin(char* szPin);
bool ui_ShowSwipeMagnet(void);
bool ui_ShowOutOfPaperRetry(void);
bool ui_GetVolum(char* , int type);
bool ui_GetAmount(char* , bool isMarket);
bool ui_GetAmountBonus(char* pAmount);
bool ui_GetPeymentCount(char* szPeymentCount);
bool ui_GetMerchantHostIP(void);
bool ui_GetMerchantWifiIP(void);
bool ui_GetMerchantWifiMask(void);
bool ui_GetMerchantWifiGat(void);
bool ui_GetMerchantBroadcastIpIP(void);
bool ui_GetMerchantSubNetworkMask(void);
bool ui_GetMerchantHostPort(void);
bool ui_support_getTestIp(char *ipBuf, size_t ipCap);
bool ui_support_getTestPort(unsigned short *outPort);
void ui_support_runPingTest(const char *ip);
void ui_support_runTcpTest(const char *ip, unsigned short port);
bool ui_GetMerchantLocalIP(void);
bool ui_DisplayNumberWithoutEditable(char* buffer, int nMaxLength, int nLine, bool bGetDot, bool bGroupNumber, bool bNoFirstZero, bool bNotEmpty);
bool ui_GetNumber(char* buffer,int nMaxLength,int nLine, int bGetDot, bool bGroupNumber, bool bNoFirstZero, bool bNotEmpty);
bool ui_GetNumber_New(char* buffer,int nMaxLength,int nLine, bool bGetDot, bool bGroupNumber, bool bNoFirstZero, bool bNotEmpty);
bool ui_GetNumber_Range(char *buffer, size_t minLen, size_t maxLen, int nLine, bool bGetDot, bool bGroupNumber, bool bNoFirstZero);
bool ui_GetAlpha_Range(char *buffer, size_t minLen, size_t maxLen, int nLine, bool alnum, bool uppercase);
bool ui_GetBillID(char* buffer);
void ui_showTryAfter15Minutes();
bool ui_GetBillAmount(char* bufferID, char* bufferAmount);
bool ui_ShowBillDetails(char* bufferID, char* bufferAmount);
void ui_ShowDoingTransaction(void);
void ui_ShowDoingVerify(void);
void ui_ShowReversalNotDone(void);
void ui_TransactionNotFound(void);
void ui_ShowTransactionError(int nError);
bool ui_PrintCustomerReceipt(void);
void ui_ShowPickYourReceiptUp(void);
void ui_ShowTerminalInfo(void);
void ui_ShowServiceInactive(void);
void ui_ShowAmount(unsigned long amountpass, int lineNum);
void ui_ShowTextWithAlignment(int nLine,enum TEXT_ALIGNMENT alignment,char* szText);
void ui_ShowPage(struct UI_PAGE* lpPages,int nCount);
void ui_ShowSecondaryReceiptError(void);
void ui_ShowTransactionNotFound(void);
void ui_ShowWaitforInformation(void); 
void ui_ProcessInformationWasSuccessfull(void);
void ui_ProcessInformationWasNotSuccessfull(void);
bool ui_ShowCommunicationError(int nError, int bPrint);
int ui_GetFactorNumber(void);
void ui_ShowReversalSuccessful(void);
void ui_ShowVerifySuccessful(void);
void ui_ShowVerifyNotDone(void);
void ui_ShowInvalidPin(void);
void ui_ShowPayID(void);
bool ui_GetShamsiDate(DateTime* dtGreg,int szline1,int szline2);
bool ui_GetDate_1(char* buffer,int nLine);
bool ui_GetDate1(char* buffer, int nLine, int flag);
bool ui_GetDate(char* buffer, int nLine, int flag, int* timeTypeOutput);
bool ui_GetShamsiTime(DateTime* dtGreg,int szline1,int szline2);
bool ui_GetTime_1(char* buffer,int nLine,int szline2);
bool ui_GetTime(char* buffer, int nLine, int Line2, int timeType);
void ui_ShowReceivingData(void);
void ui_ShowSendingData(void);
void ui_ShowConnecting(void);
void ui_showMenuSecond(void);
void ui_ShowSettlementSuccess(void);
void ui_ShowPasswordChanged(void);
void ui_ShowPasswordDoesNotMatch(void);
void ui_ShowRefoundFailed(void);
void ui_ShowRefoundSuccess(void);
void ui_showMaxFileCount(void);
bool ui_isSettlement(void);
char ui_ShowMenuReversal(void);
void ui_ShowDialing(void);
void ui_BillInqFailed(int iCode);
bool ui_ShowTransactionError2(Transaction* Trans, int bPrint);
void ui_ShowTransactionSuccessfull();
bool ui_getNationalCode(char* outputNationalCodeString);
bool ui_GetSaleID(char* buffer);
int ui_GetNumberofReport(bool);
bool ui_GetTraceNumberforRep(char* buffer);
bool ui_GetRerefenceNumberforRep(char* buffer);
bool ui_GetRerefenceNumber(int nField, char* buffer);
int ui_GetNumberofCharges(void);
int ui_GetNumberofShiftUser(void);
int ui_GetIdofShiftUser(int txt,char* o_Data);
Operator ui_GetMobileNo(char * o_MobileNo);
bool ui_GetFactorNo(char* buffer);
bool ui_GetUserId(char* buffer);
bool ui_GetCustomerId(char* buffer);

//bool ui_confirmResetingBakeryTurning(int titleId);
bool ui_confirmResetingBakeryTurning();
void ui_ShowTransactionUnSuccessfull();

void ui_ThisDeviceDoesNotSupport();
bool ui_ChangeClaculatorStatus(void);
void ui_showTerminalHasNoConfig();
void ui_showApproximateSmartCardOrMobile(void);

char ui_ShowNotImplemented(void);
bool ui_ChangeMerchantTelNumber(void);
bool ui_merchantInformation_changeZip(void);
bool ui_ChangeMerchantName(void);
bool ui_ChangeMerchantAddress(void);
bool ui_ChangeMerchantNumber(void);
bool ui_ChangeVouchMerchantNumber(void);
bool ui_ChangeTerminalNumber(void);
bool ui_ChangeVoucherNumber(void);
bool ui_ChangeConnectionAPN(void);
bool ui_EnteWifiPass(char *); 
bool ui_ChangeConnectionLocalPort(void);
bool ui_ChangeConnectionWifiLocalPort(void);
bool ui_ChangeConnectionSSL(void);
bool ui_ChangeKeyboardBeep(void);
bool ui_ChangeTwoLine(void);
bool ui_ChangeReceiptSign(void);
bool ui_ChangeSleep(void);
bool ui_AutoChangeConnection(void);
bool ui_ChangePreviousShift(void);
bool ui_GetText(char* buffer, int nMaxLength, int nLine, int bShiftOn);
bool ui_GetTextFarsi(char* buffer, int nMaxLength, int nLine);

bool ui_ShowBalance(const  Transaction* lpTran);
bool ui_ChangeShowTransaction(int id, int index);
void ui_ShowAbout();
bool ui_ShowChangeActiveSIM();
void ui_ShowNoSimCard();

#define DIALOG_OK_CANCEL		0
#define DIALOG_SHOW_NO_SLEEP	1
#define DIALOG_SHOW_SLEEP		2
#define DIALOG_SHOW_ANY_KEY		3
#define DIALOG_CANCEL_OK		4
#define DIALOG_PLS_WAIT		    5

bool ui_ShowDialog(int nDlgType, const char* szLine0, const char* szLine1, const char* szLine2, const char* szLine3, const char* szLine4);
bool uiShowDialog(int nDlgType, int nArgs, ...);
bool ui_netSetting_hdlc_changeTelNumber(int index);
bool ui_netSetting_hdlc_changeNii();
bool ui_netSetting_hdlc_changeTone();
bool ui_netSetting_lan_changeDhcp(void);
bool ui_netSetting_lan_changeHostIp(void);
bool ui_netSetting_lan_changePortNumber(void);
bool ui_netSetting_lan_changeLocalPortNumber(void);
bool ui_netSetting_lan_changeLocalIp(void);
bool ui_netSetting_lan_changeGatewayIp(void);
bool ui_netSetting_lan_changeSubnetMaskIp(void);
bool ui_netSetting_wifi_changeDhcp(void);
bool ui_GetManagementCode(void);
bool ui_Confirm(const char* amt);
int ui_ConfirmAmount(const char* amt);
int ui_ConfirmAmount2(const char* amt);
bool ui_ConfirmID(int txt , const char* id);
void ui_ShowSpaceSeparated(const char* sText1, const char* sText2, char* pout);
bool ui_netSetting_hdlc_changeBaudrate(void);
bool ui_changeAutoMerchantReceipt(void);
bool ui_changeCustomerReceipt(void);
bool ui_ChangeBillSecReceipte(void);
int ui_GetNumberofShift(char *);
bool ui_getMerchantIdAndTerminalIdFromUser(char* szTerminalID, char* szMerchantID, char bPass);




bool ui_kishLoverSecondMarket_doYouWantToUseFromYourCredit(const char* amt);

bool ui_GetAmountEditable(char* pAmount, bool isMarket);
bool ui_SelectShiftStatus();
void ui_showShiftNotActive();
void ui_showTerminalHasNoShift();
bool ui_showBatteryPercentage();
bool ui_setSystemDateTime();
bool ui_showDeveloperVersion();
bool ui_showDefaultDateTime(char* dateTime, DateTime* dt);





#endif

