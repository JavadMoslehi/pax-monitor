#ifndef __MENU_H__
#define __MENU_H__
//====================================================================================================
#include "../Inc/CommonTypes.h"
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
MenuFunction menu_apn_setApnForIranKish(void);
MenuFunction menu_customer_quickPurchaseNormal();

Menu* menu_createMenu(int title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void));
Menu* menu_createSubMenu(Menu* pMenu,int title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void));
Menu* menu_createText(const char* utf8Title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void));
Menu* menu_addSubText(Menu* pMenu, const char* utf8Title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void));
Menu* menu_createI18n(i18n_text_t title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void));
Menu* menu_addSubI18n(Menu* pMenu, i18n_text_t title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void));
const char* menu_getRenderedTitle(const Menu* menu, char* outBuf, unsigned int outCap);
void menu_destroyMenu(Menu*);
void menu_destroySubMenu(Menu*);
MenuFunction menu_changeLanguage(void);
bool menu_CheckTerminalPassword(int nField);
bool getTerminalPassword();
bool menu_CheckManagerDynamicPassword(int nField);
bool menu_CheckManagerStaticPassword(char* nField);
bool getManagerPassword();

void menu_showCustomerMenuAfterGettingCardTrack2(char* inputMagneticCardTrack2);
MenuFunction menu_showCustomerMenuBeforeGettingCardTrack2(void);

MenuFunction menu_ConnectionType(void);
MenuFunction menu_customer_purchaseFuel(void);
MenuFunction menu_customer_purchaseFuelTryAgain(void);
MenuFunction menu_customer_purchaseNormal(void);
MenuFunction menu_customer_purchaseSubsidy(void);
MenuFunction menu_customer_purchaseParmiss(void);
MenuFunction menu_customer_payBill(void);
MenuFunction menu_customer_getBalance(void);
MenuFunction menu_customer_showMenu(void);
MenuFunction menu_TerminalSettingHostIP(void);
MenuFunction menu_TerminalSettingBoarcastIP(void);
MenuFunction menu_TerminalSettingSubnetMaskIP(void);
MenuFunction menu_TerminalSettingHostPort(void);
MenuFunction menu_TerminalSettingLocalIP(void);
MenuFunction menu_TerminalSecondaryReceipt(void);
MenuFunction menu_TerminalSecondaryReceiptwithfactor(void);
MenuFunction menu_TerminalShowInfo(void);
MenuFunction menu_Merchant_Format(void);
MenuFunction menu_TerminalReceiptwithDate(void);
MenuFunction menu_customer_isaco_getLastPurchaseTransaction(void);
MenuFunction menu_customer_isaco_getPurchaseInquiery(void);
MenuFunction menu_customer_isaco_purchase(void);

MenuFunction menu_customer_bakery_resetTurning();
MenuFunction menu_merchant_bakery_resetTurning();

MenuFunction menu_TerminalSettingWifiIP(void);
MenuFunction menu_TerminalSettingWifiGat(void);
MenuFunction menu_TerminalSettingWifiMask(void);

MenuFunction menu_customer_businessTurning_resetTurning();

MenuFunction menu_merchant_setConfirmationTransactionStatus(void);
//=================================================================================================================================
MenuFunction  menu_directChargeOfMci1000000Rials(void);
MenuFunction  menu_directChargeOfMci500000Rials(void);
MenuFunction menu_directChargeOfMci200000Rials(void);
MenuFunction menu_directChargeOfMci100000Rials(void);
MenuFunction menu_directChargeOfMci50000Rials(void);
MenuFunction menu_directChargeOfMci20000Rials(void);
MenuFunction menu_directChargeOfMci10000Rials(void);
//==================================================================================================
MenuFunction  menu_directChargeOfMtn1000000Rials(void);
MenuFunction  menu_directChargeOfMtn500000Rials(void);
MenuFunction menu_directChargeOfMtn200000Rials(void);
MenuFunction menu_directChargeOfMtn100000Rials(void);
MenuFunction menu_directChargeOfMtn50000Rials(void);
MenuFunction menu_directChargeOfMtn20000Rials(void);
MenuFunction menu_directChargeOfMtn10000Rials(void);
//==================================================================================================
MenuFunction  menu_directChargeOfRightel1000000Rials(void);
MenuFunction  menu_directChargeOfRightel500000Rials(void);
MenuFunction menu_directChargeOfRightel200000Rials(void);
MenuFunction menu_directChargeOfRightel100000Rials(void);
MenuFunction menu_directChargeOfRightel50000Rials(void);
MenuFunction menu_directChargeOfRightel20000Rials(void);
MenuFunction menu_directChargeOfRightel10000Rials(void);
//=================================================================================================================================
MenuFunction menu_normalChargeOfMci1000000Rials(void);
MenuFunction menu_normalChargeOfMci500000Rials(void);
MenuFunction menu_normalChargeOfMci200000Rials(void);
MenuFunction menu_normalChargeOfMci100000Rials(void);
MenuFunction menu_normalChargeOfMci50000Rials(void);
MenuFunction menu_normalChargeOfMci20000Rials(void);
MenuFunction menu_normalChargeOfMci10000Rials(void);
//=================================================================================================================================
MenuFunction menu_normalChargeOfMtn1000000Rials(void);
MenuFunction menu_normalChargeOfMtn500000Rials(void);
MenuFunction menu_normalChargeOfMtn200000Rials(void);
MenuFunction menu_normalChargeOfMtn100000Rials(void);
MenuFunction menu_normalChargeOfMtn50000Rials(void);
MenuFunction menu_normalChargeOfMtn20000Rials(void);
MenuFunction menu_normalChargeOfMtn10000Rials(void);
//=================================================================================================================================
MenuFunction menu_normalChargeOfRightel500000Rials(void);
MenuFunction menu_normalChargeOfRightel200000Rials(void);
MenuFunction menu_normalChargeOfRightel100000Rials(void);
MenuFunction menu_normalChargeOfRightel50000Rials(void);
MenuFunction menu_normalChargeOfRightel20000Rials(void);
MenuFunction menu_normalChargeOfRightel10000Rials(void);
//=================================================================================================================================

MenuFunction menu_customer_purchaseWithId(void);
MenuFunction menu_customer_normalCharge(Operator topUpType, char* szAmount);
//static MenuFunction menu_NotImplemented(void);
MenuFunction menu_customer_purchaseForNoorInstitue(void);

MenuFunction menu_customer_purchaseTermeCard(void);
MenuFunction menu_customer_getBalanceTermeCard(void);

MenuFunction menu_fuel_purchaseGas(void);
MenuFunction menu_fuel_purchaseOil(void);
MenuFunction menu_fuel_getBalanceOil(void);
MenuFunction menu_fuel_inquieryOil(void);

MenuFunction menu2_Manager_Merchant_Tel(void);
MenuFunction menu2_Manager_Merchant_Zip(void);
MenuFunction menu2_Manager_Merchant_Name(void);
MenuFunction menu2_Manager_Merchant_Address(void);
MenuFunction menu_support(void);
MenuFunction menu2_Manager_Terminal_MerchantNo(void);
MenuFunction menu2_Manager_Terminal_VoucherNo(void);
MenuFunction menu2_Manager_Terminal_TerminalNo(void);
//MenuFunction menu2_Manager_Merchant_Report_ByDate(void);
MenuFunction menu_transaction_getReportByTraceNumber(void);
MenuFunction menu_transaction_getReportByReferenceNumber(void);
MenuFunction menu_transaction_getReportLastTransaction(void);
MenuFunction menu2_Manager_Merchant_Report_Column(void);
MenuFunction menu2_Manager_Merchant_Report_Column_ref(void);
MenuFunction menu_transaction_getReportByNumber(void);
MenuFunction menu_transaction_getReportTotally(void);
MenuFunction menu2_Manager_Merchant_Show_DateTimeReport(void);
MenuFunction menu_transaction_getReportTotallyDay(void);
MenuFunction menu2_Manager_Merchant_Report_Totally(void);
MenuFunction menu2_Manager_Merchant_Transactions(void);
MenuFunction menu_keyboard_soundStatus(void);
MenuFunction menu_energy_savingStatus(void);
MenuFunction menu_merchant(void);
bool menu_CheckManagerPrivatePassword(void);
MenuFunction menu_Manager_ChangePassword(void);
MenuFunction menu2_Manager_ChooseActiveSIM(void);

MenuFunction menu_transaction_showReportsMenu(void);
MenuFunction menu2_Manager_connectionType(void);
MenuFunction menu2_Manager_connectionType_ShortKey(void);
MenuFunction menu_shift_getReportCurrentShift(void);
MenuFunction menu_shift_getReports(void);

MenuFunction menu2_Manager_ecr_connectionType(void);
//MenuFunction menu_terminalConfig_changeBusinessId(void);
int menu_terminalConfig_changeBusinessId(void);

void Report_Trans_Scroll(void) ;
MenuFunction menu_QRFOrColorDevices(void) ;
MenuFunction menu_QR_Generate(void) ;
MenuFunction menu_QR_Inquery_Last(void) ;
MenuFunction menu_QR_Inquery_10Last(void) ;

MenuFunction menu_qr_changeMobileNumber1(void) ;
MenuFunction menu_qr_changeMobileNumber2(void) ;
MenuFunction menu_qr_changeGeneratingFactorNumberStatus(void) ;
bool menu_QRForMonoDevices(void);
void menu_QR();
bool menu_fixedAmount(void);
bool menu_gas_Movaze(void);
bool menu_gas_SaleType(void);
bool menu_gas_Silandr(void);

MenuFunction menu_customer_jahadKala_sharingWithMultiBusinessId(void);

MenuFunction menu_customer_doNormalSharing1(void);
MenuFunction menu_customer_doNormalSharing2(void);
MenuFunction menu_customer_doNormalSharing3(void);
MenuFunction menu_customer_doNormalSharing4(void);
MenuFunction menu_customer_doNormalSharing5(void);
MenuFunction menu_customer_doNoorInstituteTashim1(void);
MenuFunction menu_customer_doNoorInstituteTashim2(void);
MenuFunction menu_customer_doNoorInstituteTashim3(void);
MenuFunction menu_customer_doNoorInstituteTashim4(void);
MenuFunction menu_customer_doNoorInstituteTashim5(void);




MenuFunction menu_customer_isaco_purchase(void);












MenuFunction menu_customer_bakery_getTurnToCustomer();
MenuFunction menu_customer_bakery_resetTurning();
MenuFunction menu_merchant_bakery_resetTurning();

MenuFunction menu_customer_businessTurning_turnToCustomer();
MenuFunction menu_customer_businessTurning_resetTurning();
MenuFunction menu_turningBusiness_resetTurning();
MenuFunction menu_fuel_changeNozzleNumber(void);


MenuFunction menu_customer_kishLoverFirstMarket_inquieryForRegistering(void);
MenuFunction menu_customer_kishLoverFirstMarket_purchase(void);
MenuFunction menu_customer_kishLoverSecondMarket_purchase(void);


Menu* menu_createMenuByMoslehi(char* title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void));
Menu* menu_createSubMenuByMoslehi(Menu* pMenu, char* title, MenuFunction(*Method)(void), bool(*subMenuEntrancePermitToFunction)(void));

MenuFunction menu_test(void);
MenuFunction menu_supporter(void);

bool font_specialDeviceModel();

MenuFunction menu_ShowCustomer_DirectCharge_Type(char* i_Amount);
MenuFunction menu_ShowCustomer_DirectCharge_Normal_Mci(void);
MenuFunction menu_ShowCustomer_DirectCharge_Normal_Mtn(void);
MenuFunction menu_ShowCustomer_DirectCharge_Normal_Rtl(void);
MenuFunction menu_ShowCustomer_DirectCharge_Wonderful(void);
MenuFunction menu_ShowCustomer_DirectCharge_Sensational(void);
MenuFunction menu_showBatteryPercentage(void);



MenuFunction menu_changeSystemDateTime(void);


MenuFunction menu_showDeveloperVersion(void);








#endif

