#ifndef __MENU_H__
#define __MENU_H__
//====================================================================================================
#include "PrimitiveTypes.h"
#include "../Inc/Common.h"
#include "../Inc/FontManagement.h"
#include "../Inc/Wifi.h"
#include "../Inc/Terminal.h"
#include "../Inc/wl.h"
#include "../Inc/Bitmap.h"
#include "arabic_farsi_api.h"
#include "../Inc/net.h"
#include "../Inc/Utility.h"
#include "../Inc/Smart.h"
#include "../Inc/EventManagement.h"
#include "../Inc/Lcd.h"
#include "../Inc/Project.h"


//====================================================================================================
#define MENU_PRIVILEGE_OF_SALE_INDEX					0
#define MENU_PRIVILEGE_OF_BALANCE_INDEX					1
#define MENU_PRIVILEGE_OF_BILL_INDEX					2
#define MENU_PRIVILEGE_OF_CHARGE_INDEX					3
#define MENU_PRIVILEGE_OF_PURCHASE_WITH_ID_INDEX		4
#define MENU_PRIVILEGE_OF_FUEL_INDEX					5
#define MENU_PRIVILEGE_OF_PCPOS_INDEX					6
#define MENU_PRIVILEGE_OF_SPECIAL_PROJECTS_INDEX		7
#define MENU_PRIVILEGE_OF_SHARING_INDEX					8



//All menu will be active with 0 and will be deactive with 1
//Unless tashim menu which will be active with 1 and will be deactive with 0
#define MENU_STATUS_SALE_ACTIVE						0
#define MENU_STATUS_SALE_DEACTIVE					1
#define MENU_STATUS_BALANCE_ACTIVE					0
#define MENU_STATUS_BALANCE_DEACTIVE				1
#define MENU_STATUS_BILL_PAYMENT_ACTIVE				0
#define MENU_STATUS_BILL_PAYMENT_DEACTIVE			1
#define MENU_STATUS_CHARGE_ACTIVE					0
#define MENU_STATUS_CHARGE_DEACTIVE					1
//#define MENU_STATUS_SALE_WITH_ID_ACTIVE				0
#define MENU_STATUS_PURCHASE_WITH_ID_ACTIVE				0
#define MENU_STATUS_SALE_WITH_ID_DEACTIVE			1
#define MENU_STATUS_FUEL_ACTIVE						0
#define MENU_STATUS_FUEL_DEACTIVE					1
#define MENU_STATUS_SPECIAL_SERVICES_ACTIVE			0
#define MENU_STATUS_SPECIAL_SERVICES_DEACTIVE		1
#define MENU_STATUS_NOOR_INSTITUTE_ACTIVE			0
#define MENU_STATUS_NOOR_INSTITUTE_DEACTIVE			1
//Tshim is vice versa
#define MENU_STATUS_SHARING_ACTIVE					1//Tshim is vice versa
#define MENU_STATUS_SHARING_DEACTIVE				0//Tshim is vice versa
//====================================================================================================
#define MINIMUM_AMOUNT_TO_PRINT  50000//250000
#define SHOULD_PRINT_ABOVE 2000000
//================================================================================================
void menu_displayMainMenuForColorDevices(void);
void menu_displayMainMenuForMonoDevices(void);
void menu_MainMenu();
void menu_apn_setApn(void);
menu_result menu_apn_setApnForIranKish(void);
menu_result menu_customer_quickPurchaseNormal();

Menu* menu_createMenu(int title, menu_action_fn_t action, menu_guard_fn_t guard);
Menu* menu_createSubMenu(Menu* pMenu,int title, menu_action_fn_t action, menu_guard_fn_t guard);
Menu* menu_createText(const char* utf8Title, menu_action_fn_t action, menu_guard_fn_t guard);
Menu* menu_addSubText(Menu* pMenu, const char* utf8Title, menu_action_fn_t action, menu_guard_fn_t guard);
Menu* menu_createI18n(i18n_text_t title, menu_action_fn_t action, menu_guard_fn_t guard);
Menu* menu_addSubI18n(Menu* pMenu, i18n_text_t title, menu_action_fn_t action, menu_guard_fn_t guard);
const char* menu_getRenderedTitle(const Menu* menu, char* outBuf, unsigned int outCap);
void menu_destroyMenu(Menu*);
void menu_destroySubMenu(Menu*);
menu_result menu_changeLanguage(void);
bool menu_CheckTerminalPassword(int nField);
bool getTerminalPassword();
bool menu_CheckManagerDynamicPassword(int nField);
bool menu_CheckManagerStaticPassword(char* nField);
bool getManagerPassword();

void menu_showCustomerMenuAfterGettingCardTrack2(char* inputMagneticCardTrack2);
menu_result menu_showCustomerMenuBeforeGettingCardTrack2(void);

menu_result menu_ConnectionType(void);
menu_result menu_customer_purchaseFuel(void);
menu_result menu_customer_purchaseFuelTryAgain(void);
menu_result menu_customer_purchaseNormal(void);
menu_result menu_customer_purchaseSubsidy(void);
menu_result menu_customer_purchaseParmiss(void);
menu_result menu_customer_payBill(void);
menu_result menu_customer_getBalance(void);
menu_result menu_customer_showMenu(void);
menu_result menu_TerminalSettingHostIP(void);
menu_result menu_TerminalSettingBoarcastIP(void);
menu_result menu_TerminalSettingSubnetMaskIP(void);
menu_result menu_TerminalSettingHostPort(void);
menu_result menu_TerminalSettingLocalIP(void);
menu_result menu_TerminalSecondaryReceipt(void);
menu_result menu_TerminalSecondaryReceiptwithfactor(void);
menu_result menu_TerminalShowInfo(void);
menu_result menu_Merchant_Format(void);
menu_result menu_TerminalReceiptwithDate(void);
menu_result menu_customer_isaco_getLastPurchaseTransaction(void);
menu_result menu_customer_isaco_getPurchaseInquiery(void);
menu_result menu_customer_isaco_purchase(void);

menu_result menu_customer_bakery_resetTurning();
menu_result menu_merchant_bakery_resetTurning();

menu_result menu_TerminalSettingWifiIP(void);
menu_result menu_TerminalSettingWifiGat(void);
menu_result menu_TerminalSettingWifiMask(void);

menu_result menu_customer_businessTurning_resetTurning();

menu_result menu_merchant_setConfirmationTransactionStatus(void);
//=================================================================================================================================
menu_result  menu_directChargeOfMci1000000Rials(void);
menu_result  menu_directChargeOfMci500000Rials(void);
menu_result menu_directChargeOfMci200000Rials(void);
menu_result menu_directChargeOfMci100000Rials(void);
menu_result menu_directChargeOfMci50000Rials(void);
menu_result menu_directChargeOfMci20000Rials(void);
menu_result menu_directChargeOfMci10000Rials(void);
//==================================================================================================
menu_result  menu_directChargeOfMtn1000000Rials(void);
menu_result  menu_directChargeOfMtn500000Rials(void);
menu_result menu_directChargeOfMtn200000Rials(void);
menu_result menu_directChargeOfMtn100000Rials(void);
menu_result menu_directChargeOfMtn50000Rials(void);
menu_result menu_directChargeOfMtn20000Rials(void);
menu_result menu_directChargeOfMtn10000Rials(void);
//==================================================================================================
menu_result  menu_directChargeOfRightel1000000Rials(void);
menu_result  menu_directChargeOfRightel500000Rials(void);
menu_result menu_directChargeOfRightel200000Rials(void);
menu_result menu_directChargeOfRightel100000Rials(void);
menu_result menu_directChargeOfRightel50000Rials(void);
menu_result menu_directChargeOfRightel20000Rials(void);
menu_result menu_directChargeOfRightel10000Rials(void);
//=================================================================================================================================
menu_result menu_normalChargeOfMci1000000Rials(void);
menu_result menu_normalChargeOfMci500000Rials(void);
menu_result menu_normalChargeOfMci200000Rials(void);
menu_result menu_normalChargeOfMci100000Rials(void);
menu_result menu_normalChargeOfMci50000Rials(void);
menu_result menu_normalChargeOfMci20000Rials(void);
menu_result menu_normalChargeOfMci10000Rials(void);
//=================================================================================================================================
menu_result menu_normalChargeOfMtn1000000Rials(void);
menu_result menu_normalChargeOfMtn500000Rials(void);
menu_result menu_normalChargeOfMtn200000Rials(void);
menu_result menu_normalChargeOfMtn100000Rials(void);
menu_result menu_normalChargeOfMtn50000Rials(void);
menu_result menu_normalChargeOfMtn20000Rials(void);
menu_result menu_normalChargeOfMtn10000Rials(void);
//=================================================================================================================================
menu_result menu_normalChargeOfRightel500000Rials(void);
menu_result menu_normalChargeOfRightel200000Rials(void);
menu_result menu_normalChargeOfRightel100000Rials(void);
menu_result menu_normalChargeOfRightel50000Rials(void);
menu_result menu_normalChargeOfRightel20000Rials(void);
menu_result menu_normalChargeOfRightel10000Rials(void);
//=================================================================================================================================

menu_result menu_customer_purchaseWithId(void);
menu_result menu_customer_normalCharge(Operator topUpType, char* szAmount);
//static menu_result menu_NotImplemented(void);
menu_result menu_customer_purchaseForNoorInstitue(void);

menu_result menu_customer_purchaseTermeCard(void);
menu_result menu_customer_getBalanceTermeCard(void);

menu_result menu_fuel_purchaseGas(void);
menu_result menu_fuel_purchaseOil(void);
menu_result menu_fuel_getBalanceOil(void);
menu_result menu_fuel_inquieryOil(void);

menu_result menu2_Manager_Merchant_Tel(void);
menu_result menu2_Manager_Merchant_Zip(void);
menu_result menu2_Manager_Merchant_Name(void);
menu_result menu2_Manager_Merchant_Address(void);
menu_result menu_support(void);
menu_result menu2_Manager_Terminal_MerchantNo(void);
menu_result menu2_Manager_Terminal_VoucherNo(void);
menu_result menu2_Manager_Terminal_TerminalNo(void);
//menu_result menu2_Manager_Merchant_Report_ByDate(void);
menu_result menu_transaction_getReportByTraceNumber(void);
menu_result menu_transaction_getReportByReferenceNumber(void);
menu_result menu_transaction_getReportLastTransaction(void);
menu_result menu2_Manager_Merchant_Report_Column(void);
menu_result menu2_Manager_Merchant_Report_Column_ref(void);
menu_result menu_transaction_getReportByNumber(void);
menu_result menu_transaction_getReportTotally(void);
menu_result menu2_Manager_Merchant_Show_DateTimeReport(void);
menu_result menu_transaction_getReportTotallyDay(void);
menu_result menu2_Manager_Merchant_Report_Totally(void);
menu_result menu2_Manager_Merchant_Transactions(void);
menu_result menu_keyboard_soundStatus(void);
menu_result menu_energy_savingStatus(void);
menu_result menu_merchant(void);
bool menu_CheckManagerPrivatePassword(void);
menu_result menu_Manager_ChangePassword(void);
menu_result menu2_Manager_ChooseActiveSIM(void);

menu_result menu_transaction_showReportsMenu(void);
menu_result menu2_Manager_connectionType(void);
menu_result menu2_Manager_connectionType_ShortKey(void);
menu_result menu_shift_getReportCurrentShift(void);
menu_result menu_shift_getReports(void);

menu_result menu2_Manager_ecr_connectionType(void);
//menu_result menu_terminalConfig_changeBusinessId(void);
int menu_terminalConfig_changeBusinessId(void);

void Report_Trans_Scroll(void) ;
menu_result menu_QRFOrColorDevices(void) ;
menu_result menu_QR_Generate(void) ;
menu_result menu_QR_Inquery_Last(void) ;
menu_result menu_QR_Inquery_10Last(void) ;

menu_result menu_qr_changeMobileNumber1(void) ;
menu_result menu_qr_changeMobileNumber2(void) ;
menu_result menu_qr_changeGeneratingFactorNumberStatus(void) ;
bool menu_QRForMonoDevices(void);
void menu_QR();
bool menu_fixedAmount(void);
bool menu_gas_Movaze(void);
bool menu_gas_SaleType(void);
bool menu_gas_Silandr(void);

menu_result menu_customer_jahadKala_sharingWithMultiBusinessId(void);

menu_result menu_customer_doNormalSharing1(void);
menu_result menu_customer_doNormalSharing2(void);
menu_result menu_customer_doNormalSharing3(void);
menu_result menu_customer_doNormalSharing4(void);
menu_result menu_customer_doNormalSharing5(void);
menu_result menu_customer_doNoorInstituteTashim1(void);
menu_result menu_customer_doNoorInstituteTashim2(void);
menu_result menu_customer_doNoorInstituteTashim3(void);
menu_result menu_customer_doNoorInstituteTashim4(void);
menu_result menu_customer_doNoorInstituteTashim5(void);




menu_result menu_customer_isaco_purchase(void);












menu_result menu_customer_bakery_getTurnToCustomer();
menu_result menu_customer_bakery_resetTurning();
menu_result menu_merchant_bakery_resetTurning();

menu_result menu_customer_businessTurning_turnToCustomer();
menu_result menu_customer_businessTurning_resetTurning();
menu_result menu_turningBusiness_resetTurning();
menu_result menu_fuel_changeNozzleNumber(void);


menu_result menu_customer_kishLoverFirstMarket_inquieryForRegistering(void);
menu_result menu_customer_kishLoverFirstMarket_purchase(void);
menu_result menu_customer_kishLoverSecondMarket_purchase(void);


Menu* menu_createLegacyCp1256(char* title, menu_action_fn_t action, menu_guard_fn_t guard);
Menu* menu_addSubLegacyCp1256(Menu* pMenu, char* title, menu_action_fn_t action, menu_guard_fn_t guard);

menu_result menu_test(void);
menu_result menu_supporter(void);

bool font_specialDeviceModel();

menu_result menu_ShowCustomer_DirectCharge_Type(char* i_Amount);
menu_result menu_ShowCustomer_DirectCharge_Normal_Mci(void);
menu_result menu_ShowCustomer_DirectCharge_Normal_Mtn(void);
menu_result menu_ShowCustomer_DirectCharge_Normal_Rtl(void);
menu_result menu_ShowCustomer_DirectCharge_Wonderful(void);
menu_result menu_ShowCustomer_DirectCharge_Sensational(void);
menu_result menu_showBatteryPercentage(void);



menu_result menu_changeSystemDateTime(void);


menu_result menu_showDeveloperVersion(void);








#endif

