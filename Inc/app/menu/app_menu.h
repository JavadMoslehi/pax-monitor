#ifndef __MENU_H__
#define __MENU_H__
//====================================================================================================
#include "app/base/primitive_types.h"
#include "app/base/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "hal/ui/hal_display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "hal/storage/hal_storage.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "app/ui/app_ui.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "pal/net/pal_wifi.h"
#include "app/terminal/terminal.h"
#include "pal/net/pal_wireless.h"
#include "pal/ui/pal_bitmap.h"
#include "hal/net/hal_net.h"
#include "app/ui/utility.h"
#include "hal/card/hal_smart.h"
#include "app/startup/event_management.h"
#include "hal/device/hal_lcd.h"


//====================================================================================================
#define MENU_PRIVILEGE_OF_SALE_INDEX					0
#define MENU_PRIVILEGE_OF_BALANCE_INDEX					1
#define MENU_PRIVILEGE_OF_BILL_INDEX					2
#define MENU_PRIVILEGE_OF_CHARGE_INDEX					3
#define MENU_PRIVILEGE_OF_PURCHASE_WITH_ID_INDEX		4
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
void menu_display_main_menu_for_color_devices(void);
void menu_display_main_menu_for_mono_devices(void);
void menu_main_menu();
bool menu_apn_choose(void);
void menu_apn_set_apn(void);
menu_result menu_apn_set_apn_for_iran_kish(void *obj, size_t obj_size);
menu_result menu_customer_quick_purchase_normal();

/* Each callback borrows its own mutable object until menu destruction.
 * Use NULL, 0u for no data. No inheritance or copy. Keep the menu tree
 * on the UI thread and synchronize access to shared application data. */
Menu* menu_create_menu(const char* title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size);
Menu* menu_create_sub_menu(Menu* pMenu, const char* title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size);
Menu* menu_create_text(const char* utf8Title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size);
Menu* menu_add_sub_text(Menu* pMenu, const char* utf8Title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size);
Menu* menu_create_i18n(i18n_text_t title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size);
Menu* menu_add_sub_i18n(Menu* pMenu, i18n_text_t title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size);
const char* menu_get_rendered_title(const Menu* menu, char* outBuf, unsigned int outCap);
void menu_destroy_menu(Menu*);
void menu_destroy_sub_menu(Menu*);
menu_result menu_change_language(void *obj, size_t obj_size);
bool menu_check_terminal_password(const char *n_field);
bool get_terminal_password(void *obj, size_t obj_size);
bool menu_check_manager_dynamic_password(const char *n_field);
bool menu_check_manager_static_password(void);
bool get_manager_password(void *obj, size_t obj_size);

void menu_show_customer_menu_after_getting_card_track2(char* inputMagneticCardTrack2);
menu_result menu_show_customer_menu_before_getting_card_track2(void *obj, size_t obj_size);

menu_result menu_ConnectionType(void);
menu_result menu_customer_purchase_normal(void *obj, size_t obj_size);
menu_result menu_customer_purchaseSubsidy(void);
menu_result menu_customer_pay_bill(void *obj, size_t obj_size);
menu_result menu_customer_get_balance(void *obj, size_t obj_size);
menu_result menu_customer_show_menu(void *obj, size_t obj_size);
menu_result menu_terminal_setting_host_ip(void *obj, size_t obj_size);
menu_result menu_terminal_setting_boarcast_ip(void);
menu_result menu_terminal_setting_subnet_mask_ip(void);
menu_result menu_terminal_setting_host_port(void *obj, size_t obj_size);
menu_result menu_terminal_setting_local_ip(void);
menu_result menu_terminal_secondary_receipt(void);
menu_result menu_terminal_secondary_receiptwithfactor(void);
menu_result menu_terminal_show_info(void);
menu_result menu_merchant_format(void);
menu_result menu_terminal_receiptwith_date(void);

menu_result menu_customer_bakery_resetTurning();
menu_result menu_merchant_bakery_resetTurning();

menu_result menu_terminal_setting_wifi_ip(void *obj, size_t obj_size);
menu_result menu_terminal_setting_wifi_gat(void *obj, size_t obj_size);
menu_result menu_terminal_setting_wifi_mask(void *obj, size_t obj_size);

menu_result menu_customer_business_turning_reset_turning();

menu_result menu_merchant_set_confirmation_transaction_status(void *obj, size_t obj_size);
//=================================================================================================================================
menu_result menu_direct_charge_of_mci1000000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mci500000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mci200000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mci100000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mci50000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mci20000_rials(void);
menu_result menu_direct_charge_of_mci10000_rials(void);
//==================================================================================================
menu_result menu_direct_charge_of_mtn1000000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mtn500000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mtn200000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mtn100000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mtn50000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mtn20000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_mtn10000_rials(void *obj, size_t obj_size);
//==================================================================================================
menu_result menu_direct_charge_of_rightel1000000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_rightel500000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_rightel200000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_rightel100000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_rightel50000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_rightel20000_rials(void *obj, size_t obj_size);
menu_result menu_direct_charge_of_rightel10000_rials(void *obj, size_t obj_size);
//=================================================================================================================================
menu_result menu_normal_charge_of_mci1000000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_mci500000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_mci200000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_mci100000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_mci50000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_mci20000_rials(void);
menu_result menu_normal_charge_of_mci10000_rials(void);
//=================================================================================================================================
menu_result menu_normal_charge_of_mtn1000000_rials(void);
menu_result menu_normal_charge_of_mtn500000_rials(void);
menu_result menu_normal_charge_of_mtn200000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_mtn100000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_mtn50000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_mtn20000_rials(void);
menu_result menu_normal_charge_of_mtn10000_rials(void);
//=================================================================================================================================
menu_result menu_normal_charge_of_rightel500000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_rightel200000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_rightel100000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_rightel50000_rials(void *obj, size_t obj_size);
menu_result menu_normal_charge_of_rightel20000_rials(void);
menu_result menu_normal_charge_of_rightel10000_rials(void);
//=================================================================================================================================

menu_result menu_customer_purchase_with_id(void *obj, size_t obj_size);
menu_result menu_customer_normal_charge(simcard_operator topUpType, char* sz_amount);
//static menu_result menu_NotImplemented(void);
menu_result menu_customer_purchaseForNoorInstitue(void);

menu_result menu_customer_purchaseTermeCard(void);
menu_result menu_customer_get_balance_terme_card(void);


menu_result menu2_manager_merchant_tel(void);
menu_result menu2_manager_merchant_zip(void);
menu_result menu2_manager_merchant_name(void);
menu_result menu2_manager_merchant_address(void);
menu_result menu_support(void *obj, size_t obj_size);
menu_result menu2_manager_terminal_merchant_no(void);
menu_result menu2_manager_terminal_voucher_no(void);
menu_result menu2_manager_terminal_terminal_no(void);
//menu_result menu2_Manager_Merchant_Report_ByDate(void);
menu_result menu_transaction_get_report_by_trace_number(void *obj, size_t obj_size);
menu_result menu_transaction_get_report_by_reference_number(void *obj, size_t obj_size);
menu_result menu_transaction_get_report_last_transaction(void *obj, size_t obj_size);
menu_result menu2_manager_merchant_report_column(void *obj, size_t obj_size);
menu_result menu2_manager_merchant_report_column_ref(void *obj, size_t obj_size);
menu_result menu_transaction_get_report_by_number(void *obj, size_t obj_size);
menu_result menu_transaction_get_report_totally(void *obj, size_t obj_size);
menu_result menu2_manager_merchant_show_date_time_report(void *obj, size_t obj_size);
menu_result menu_transaction_get_report_totally_day(void *obj, size_t obj_size);
menu_result menu2_manager_merchant_report_totally(void *obj, size_t obj_size);
menu_result menu2_manager_merchant_transactions(void);
menu_result menu_keyboard_sound_status(void *obj, size_t obj_size);
menu_result menu_energy_saving_status(void *obj, size_t obj_size);
menu_result menu_merchant(void *obj, size_t obj_size);
bool menu_check_manager_private_password(void *obj, size_t obj_size);
menu_result menu_manager_change_password(void);
menu_result menu2_manager_choose_active_sim(void);

menu_result menu_transaction_show_reports_menu(void *obj, size_t obj_size);
menu_result menu2_manager_connection_type(void *obj, size_t obj_size);
menu_result menu2_manager_connection_type_short_key(void);
menu_result menu_shift_get_report_current_shift(void *obj, size_t obj_size);
menu_result menu_shift_get_reports(void *obj, size_t obj_size);

//menu_result menu_terminalConfig_changeBusinessId(void);
menu_result menu_terminal_config_change_business_id(void *obj, size_t obj_size);

void report_trans_scroll(void) ;

menu_result menu_qr_changeMobileNumber1(void) ;
menu_result menu_qr_changeMobileNumber2(void) ;
menu_result menu_qr_changeGeneratingFactorNumberStatus(void) ;
bool menu_fixed_amount(void);
bool menu_gas_movaze(void);
bool menu_gas_sale_type(void);
bool menu_gas_silandr(void);

menu_result menu_customer_jahadKala_sharingWithMultiBusinessId(void);

















menu_result menu_customer_bakery_getTurnToCustomer();
menu_result menu_customer_bakery_resetTurning();
menu_result menu_merchant_bakery_resetTurning();

menu_result menu_customer_business_turning_turn_to_customer();
menu_result menu_customer_business_turning_reset_turning();
menu_result menu_turning_business_reset_turning(void *obj, size_t obj_size);


menu_result menu_customer_kishLoverFirstMarket_inquieryForRegistering(void);
menu_result menu_customer_kishLoverFirstMarket_purchase(void);
menu_result menu_customer_kishLoverSecondMarket_purchase(void);


Menu* menu_create_legacy_cp1256(char* title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size);
Menu* menu_add_sub_legacy_cp1256(Menu* pMenu, char* title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size);

menu_result menu_supporter(void *obj, size_t obj_size);


menu_result menu_show_customer_direct_charge_type(char* i_amount);
menu_result menu_show_customer_direct_charge_normal_mci(void *obj, size_t obj_size);
menu_result menu_show_customer_direct_charge_normal_mtn(void *obj, size_t obj_size);
menu_result menu_show_customer_direct_charge_normal_rtl(void *obj, size_t obj_size);
menu_result menu_show_customer_direct_charge_wonderful(void *obj, size_t obj_size);
menu_result menu_show_customer_direct_charge_sensational(void *obj, size_t obj_size);
menu_result menu_show_battery_percentage(void *obj, size_t obj_size);



menu_result menu_change_system_date_time(void *obj, size_t obj_size);


menu_result menu_show_developer_version(void *obj, size_t obj_size);








#endif

