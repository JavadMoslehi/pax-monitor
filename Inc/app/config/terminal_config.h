#ifndef _TERMINALCONFIG_H
#define _TERMINALCONFIG_H
#include "hps/string/hps_fixed_str.h"
//==================================================================================================
#include "app/base/primitive_types.h"
#define MAXIMUM_OF_DISCOUNT_NAME_LENGTH  24
#include "app/config/sharing.h"

#include "app/tx/transaction_types.h"
#include "hal/card/hal_smart.h"
#include "app/config/shift.h"
#include "hal/net/hal_net.h"
#include "hal/device/hal_hw_spec.h"


#include "app/merchant/business_id.h"


#include <stdarg.h>
//--------------------------------------------------------------------------------------------------
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
/* Volatile session settings: never serialize fault injection into a deployed terminal. */
enum terminal_debug_followup {
    TERMINAL_DEBUG_OFF = 0,
    TERMINAL_DEBUG_HOLD_0220,
    TERMINAL_DEBUG_DROP_0210
};
enum terminal_debug_followup terminal_config_debug_followup(void);
void terminal_config_set_debug_followup(enum terminal_debug_followup mode);
bool terminal_config_debug_hold_active(void);
void terminal_config_debug_begin(void);
enum terminal_debug_followup terminal_config_debug_current(void);
void terminal_config_debug_end(void);
#endif

/* Applies only to automatic refresh of already provisioned terminals. */
#ifndef TERMINAL_PERIODIC_CONFIG_ENABLED
#define TERMINAL_PERIODIC_CONFIG_ENABLED 0
#endif
#if TERMINAL_PERIODIC_CONFIG_ENABLED != 0 && TERMINAL_PERIODIC_CONFIG_ENABLED != 1
#error "TERMINAL_PERIODIC_CONFIG_ENABLED must be 0 or 1"
#endif
#define TERMINAL_CONFIG_GET_KEYS_ONLY 4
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
//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------
//=========================================================================================================================

#ifndef FILE_NAME_OF_LAST_TRANSACTION
#define FILE_NAME_OF_LAST_TRANSACTION           "LastTran"
#endif
#ifndef FILE_NAME_OF_MANAGEMENT_CENTER
#define FILE_NAME_OF_MANAGEMENT_CENTER          "MgmtCent"
#endif
#ifndef FILE_NAME_OF_SECONDARY_PRINT
#define FILE_NAME_OF_SECONDARY_PRINT            "SecPrint"
#endif
#ifndef FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS
#define FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS "TmpAllTr"
#endif
#ifndef FILE_NAME_OF_ISACO_LAST_TRANSACTION
#define FILE_NAME_OF_ISACO_LAST_TRANSACTION     "IsacoLst"
#endif
#ifndef FILE_NAME_OF_ALL_FUEL_TRANSACTION
#define FILE_NAME_OF_ALL_FUEL_TRANSACTION       "AllFuel"
#endif
#ifndef FILE_NAME_OF_QR_LAST_TRANSACTION
#define FILE_NAME_OF_QR_LAST_TRANSACTION        "QrLastTr"
#endif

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
#include "app/config/transaction_setting.h"

#include "app/config/gprs.h"
#include "app/config/hdlc.h"
#include "app/config/lan.h"
#include "app/config/wifi.h"

#include "app/config/net_setting.h"

#include "app/config/connection_config.h"
//=========================================================================================================================


#include "app/config/turning_ratings_setting.h"
#include "app/config/business_setting.h"
//=========================================================================================================================

#include "app/config/dynamic_password.h"
#include "app/config/support_setting.h"
//=========================================================================================================================


//=========================================================================================================================

#include "app/config/terminal_purchase_mode.h"

#include "app/config/terminal_options.h"

#include "app/config/terminal_config_type.h"



char* terminal_config_get_main_all_transactions_file_name();
char* terminal_config_get_sub_all_transactions_file_name(int index);
char* terminal_config_get_main_shift_file_name();
char* terminal_config_get_sub_shift_file_name(int index);
const char* terminal_config_get_merchant_adderss(const char* terminal_id_text);
const char* terminal_config_get_merchant_postal_code(const char* terminal_id_text);
const char* terminal_config_get_merchant_phone_number(const char* terminal_id_text);
const char* terminal_config_get_merchant_name(const char* terminal_id_text);
const char* terminal_config_get_merchant_id(const char* terminal_id_text);
const char* terminal_config_get_all_transactions_file_name(const char* terminal_id_text);
const char* terminal_config_get_merchant_shifts_file_name(const char* terminal_id_text);
terminal_shift_t* terminal_config_get_merchant_current_shift(const char* terminal_id_text);
extern unsigned char g_tms_update_pending;
hps_cstr_extern(g_management_dial_prefix, 11);
hps_cstr_extern(g_tms_telephone, 16);
hps_cstr_extern(g_tms_ip, 16);
extern unsigned short g_tms_port;
hps_cstr_extern(g_tms_username, 16);
hps_cstr_extern(g_tms_password, 16);

void terminal_get_management_endpoint(unsigned char connection,
                                      const char **host, unsigned short *port);
const char *terminal_get_management_telephone(void);
bool terminal_config_has_working_keys(void);
int terminal_config_management_stan(void);
bool terminal_config_install_working_keys(const char *mac, const char *pin, const char *data);
int terminal_config_next_stan(void);
bool terminal_config_save_stan(void);
bool terminal_config_save_network(void);
bool terminal_config_save_main_terminal_id(void);
bool terminalconfig_load_file(void);
bool terminal_config_save_file(void);

//=================================================================================================================================
int terminal_config_load_config(void);
//=================================================================================================================================
//=================================================================================================================================
void terminal_config_load_all_shifts(void);
//=================================================================================================================================
void terminal_config_set_special_tpdu_status(unsigned char special_tpdu_status);
unsigned char terminal_config_get_special_tpdu_status();
unsigned char terminal_config_get_customer_reciept_status();
void terminal_config_set_customer_reciept_status(unsigned char customerRecieptStatus);
unsigned char terminal_config_get_merchant_reciept_status();
void terminal_config_set_merchant_reciept_status(unsigned char merchant_reciept_status);
unsigned char terminal_config_get_bill_reciept_status();
void terminal_config_set_bill_reciept_status(unsigned char bill_reciept_status);
unsigned char terminal_config_get_paper_reciept_high_light_status();
void terminal_config_set_paper_reciept_high_light_status(unsigned char paper_reciept_high_light_status);
unsigned char terminal_config_get_shift_printing_status();
void terminal_config_set_shift_printing_status(unsigned char shift_printing_status);
unsigned char terminal_config_get_key_beep_status();
void terminal_config_set_key_beep_status(unsigned char key_beep_status);
unsigned char terminal_config_get_auto_change_connection_type_status();
void terminal_config_set_auto_change_connection_type_status(unsigned char auto_change_connection_type_status);
unsigned char terminal_config_get_connection_type();
void terminal_config_set_connection_type(unsigned char connection_type);
unsigned char terminal_config_get_ssl_status();
void terminal_config_set_ssl_status(unsigned char ssl_status);
void terminal_config_set_default_back_ground_color(unsigned int default_back_ground_color);
void terminal_config_set_default_fore_ground_color(unsigned int default_fore_ground_color);
unsigned int terminal_config_get_default_back_ground_color();
unsigned int terminal_config_get_default_fore_ground_color();
int terminal_config_set_pin_block_key(char* inputPinBlockKey);
int terminal_config_get_pin_block_key(char* outputPinBlockKey, int output_pin_block_key_total_length);
int terminal_config_set_mac_key(char* inputMacKey);
int terminal_config_get_mac_key(char* outputMacKey, int output_mac_key_total_length);
int terminal_config_set_data_key(char* inputDataKey);
int terminal_config_get_data_key(char* outputDataKey, int output_data_key_total_length);
int terminal_config_set_test_key(const char* inputTestKey);
int terminal_config_get_test_key(char* outputTestKey, int output_test_key_total_length);
//===============================================================================================================================================
//===============================================================================================================================================

//===============================================================================================================================================
void terminal_config_reset_main_terminal_id();
void terminal_config_reset_main_merchant_id();
void terminal_config_reset_main_merchant_name();
void terminal_config_reset_main_merchant_address();
void terminal_config_reset_main_merchant_phone_number();
void terminal_config_reset_main_merchant_postal_code();
void terminal_config_reset_main_business_id();
//===============================================================================================================================================
void terminal_config_reset_charge_terminal_id();
void terminal_config_reset_charge_merchant_id();
void terminal_config_reset_charge_merchant_name();
void terminal_config_reset_charge_merchant_address();
void terminal_config_reset_charge_merchant_phone_number();
void terminal_config_reset_charge_merchant_postal_code();
void terminal_config_reset_charge_business_id();
//===============================================================================================================================================
void terminal_config_reset_sub_terminal_id(int index);
void terminal_config_reset_sub_merchant_id(int index);
void terminal_config_reset_sub_merchant_name(int index);
void terminal_config_reset_sub_merchant_address(int index);
void terminal_config_reset_sub_merchant_phone_number(int index);
void terminal_config_reset_sub_merchant_postal_code(int index);
void terminal_config_reset_sub_business_id(int index);
void terminal_config_reset_all_sub_business_id();
//===============================================================================================================================================
char* terminal_config_get_main_terminal_id();
char* terminal_config_get_main_merchant_id();
char* terminal_config_get_main_merchant_name();
char* terminal_config_get_main_merchant_address();
char* terminal_config_get_main_merchant_phone_number();
char* terminal_config_get_main_merchant_postal_code();
//===============================================================================================================================================
void terminal_config_set_main_terminal_id(char* terminal_id);
void terminal_config_set_main_merchant_id(char* merchant_id);
void terminal_config_set_main_merchant_name(char* merchant_name);
void terminal_config_set_main_merchant_address(char* merchant_address);
void terminal_config_set_main_merchant_phone_number(char* merchant_phone_number);
void terminal_config_set_main_merchant_postal_code(char* merchant_postal_code);
//===============================================================================================================================================
char* terminal_config_get_charge_terminal_id();
char* terminal_config_get_charge_merchant_id();
char* terminal_config_get_charge_merchant_name();
char* terminal_config_get_charge_merchant_address();
char* terminal_config_get_charge_merchant_phone_number();
char* terminal_config_get_charge_merchant_postal_code();
//===============================================================================================================================================
void terminal_config_set_charge_terminal_id(char* terminal_id);
void terminal_config_set_charge_merchant_id(char* merchant_id);
void terminal_config_set_charge_merchant_name(char* merchant_name);
void terminal_config_set_charge_merchant_address(char* merchant_address);
void terminal_config_set_charge_merchant_phone_number(char* merchant_phone_number);
void terminal_config_set_charge_merchant_postal_code(char* merchant_postal_code);
//===============================================================================================================================================
int terminal_config_get_total_sub_length_business_id();
//===============================================================================================================================================
int terminal_config_get_sub_length_business_id();
char* terminal_config_get_sub_terminal_id(int index);
char* terminal_config_get_sub_merchant_id(int index);
char* terminal_config_get_sub_merchant_name(int index);
char* terminal_config_get_sub_merchant_address(int index);
char* terminal_config_get_sub_merchant_phone_number(int index);
char* terminal_config_get_sub_merchant_postal_code(int index);
//===============================================================================================================================================

//===============================================================================================================================================
void terminal_config_set_sub_length_business_id(int sub_length);
void terminal_config_set_sub_terminal_id(char* terminal_id, int index);
void terminal_config_set_sub_merchant_id(char* merchant_id, int index);
void terminal_config_set_sub_merchant_name(char* merchant_name, int index);
void terminal_config_set_sub_merchant_address(char* merchant_address, int index);
void terminal_config_set_sub_merchant_phone_number(char* merchant_phone_number, int index);
void terminal_config_set_sub_merchant_postal_code(char* merchant_postal_code, int index);
//===============================================================================================================================================
char* terminal_config_to_string_main_business_id(char* output_string);
char* terminal_config_to_string_charge_business_id(char* output_string);
char* terminal_config_to_string_sub_business_id(char* output_string, int index);
//===============================================================================================================================================
int terminal_config_get_current_main_and_sub_business_id(business_id_t outputBusinessId[], int* output_business_id_length);
//===============================================================================================================================================
void terminal_config_set_model(unsigned char model);
unsigned char terminal_config_get_model();
//===============================================================================================================================================
void terminal_config_set_printer_module(unsigned char printer_module);
unsigned char terminal_config_get_printer_module();
unsigned char terminal_config_has_printer_module();
//===============================================================================================================================================
void terminal_config_set_modem_module(unsigned char modem_module);
char* terminal_config_get_modem_module();
unsigned char terminal_config_has_modem_module();
void terminal_config_set_modem_highest_synchronization_baudrate(unsigned char modem_highest_synchronization_baudrate);
unsigned char terminal_config_get_modem_highest_synchronization_baudrate();
void terminal_config_set_modem_highest_asynchronization_baudrate(unsigned char modem_highest_asynchronization_baudrate);
unsigned char terminal_config_get_modem_highest_asynchronization_baudrate();
//===============================================================================================================================================
void terminal_config_set_pci_module(unsigned char pci_module);
unsigned char terminal_config_get_pci_module();
unsigned char terminal_config_has_pci_module();
//===============================================================================================================================================
void terminal_config_set_usb_host_interface(unsigned char usb_host_interface);
unsigned char terminal_config_get_usb_host_interface();
unsigned char terminal_config_has_usb_host_interface();
//===============================================================================================================================================
void terminal_config_set_usb_device_interface(unsigned char usb_device_interface);
unsigned char terminal_config_get_usb_device_interface();
//===============================================================================================================================================
void terminal_config_set_lan_module(unsigned char lan_module);
unsigned char terminal_config_get_lan_module();
unsigned char terminal_config_has_lan_module();
//===============================================================================================================================================
void terminal_config_set_gprs_module(unsigned char gprs_module);
unsigned char terminal_config_get_gprs_module();
unsigned char terminal_config_has_gprs_module();
//===============================================================================================================================================
void terminal_config_set_cdma_module(unsigned char cdma_module);
unsigned char terminal_config_get_cdma_module();
unsigned char terminal_config_has_cdma_module();
//===============================================================================================================================================
void terminal_config_set_wifi_module(unsigned char wifi_module);
unsigned char terminal_config_get_wifi_module();
unsigned char terminal_config_has_wifi_module();
//===============================================================================================================================================
void terminal_config_set_picc_reader_module(unsigned char picc_reader_module);
unsigned char terminal_config_get_picc_reader_module();
unsigned char terminal_config_has_picc_reader_module();
//===============================================================================================================================================
void terminal_config_set_chinese_font_library(unsigned char chinese_font_library);
unsigned char terminal_config_get_chinese_font_library();
unsigned char terminal_config_has_chinese_font_library();
//===============================================================================================================================================
void terminal_config_set_version_information_of_font_library(unsigned char version_information_of_font_library);
unsigned char terminal_config_get_version_information_of_font_library();
unsigned char terminal_config_has_version_information_of_font_library();
//===============================================================================================================================================
void terminal_config_set_icc_reader_module(unsigned char icc_reader_module);
unsigned char terminal_config_get_icc_reader_module();
unsigned char terminal_config_has_icc_reader_module();
//===============================================================================================================================================
void terminal_config_set_magnetic_reader_module(unsigned char magnetic_reader_module);
unsigned char terminal_config_get_magnetic_reader_module();
unsigned char terminal_config_has_magnetic_reader_module();
//===============================================================================================================================================
void terminal_config_set_tilt_sensor_module(unsigned char tilt_sensor_module);
unsigned char terminal_config_get_tilt_sensor_module();
unsigned char terminal_config_has_tilt_sensor_module();
//===============================================================================================================================================
void terminal_config_set_wcdma_module(unsigned char wcdma_module);
unsigned char terminal_config_get_wcdma_module();
unsigned char terminal_config_has_wcdma_module();
//===============================================================================================================================================
void terminal_config_set_touch_screen_module(unsigned char touch_screen_module);
unsigned char terminal_config_get_touch_screen_module();
unsigned char terminal_config_has_touch_screen_module();
unsigned char terminal_config_has_monitor_plus_screen_module();
//===============================================================================================================================================
void terminal_config_set_serial_number(char* serial_number);
char* terminal_config_get_serial_number();
//==============================================================================================================================================
void terminal_config_set_minimum_amount_for_print(char* minimum_amount_for_print);
void terminal_config_get_minimum_amount_for_print(char* minimum_amount);
bool terminal_config_print_has_condition(transaction_t* transaction);
//==============================================================================================================================================
void terminal_config_set_shift_status(bool shift_status);
bool terminal_config_get_shift_status();
//==============================================================================================================================================
void terminal_config_set_pos_id(char* pos_id);
char* terminal_config_get_pos_id(void);
void terminal_config_reset_pos_id(void);
//==============================================================================================================================================
const hps_datetime_t* terminal_config_get_local_date_time_to_connect_to_tms();
void terminal_config_set_local_date_time_to_connect_to_tms(const hps_datetime_t* const localDateTime);
bool terminal_config_get_today_downloading_status();
void terminal_config_set_today_downloading_status(bool today_downloading_status);
bool terminal_config_get_try_count();
void terminal_config_set_try_count(bool attempt_limit);
//==============================================================================================================================================
void terminal_config_configuration_server_set_last_connection_date_time(const hps_datetime_t* const lastConnectionDateTime);
const hps_datetime_t* terminal_config_configuration_server_get_last_connection_date_time();
void terminal_config_configuration_server_set_need_to_connect_today(bool need_to_connect_today);
bool terminal_config_configuration_server_get_need_to_connect_today();
void terminal_config_configuration_server_set_today_try_count(uint8_t today_try_count);
uint8_t terminal_config_configuration_server_get_today_try_count();
bool terminal_config_configuration_server_is_the_first_time();
hps_datetime_t* terminal_config_set_update_time_from_serial(hps_datetime_t* const scheduled_time, char* serial_number);
bool terminal_config_configuration_server_if_it_is_need_it_should_be_set_date_time();
bool terminal_config_configuration_server_is_it_time_to_connect(hps_datetime_t* current_date_time, bool first_time_status);
bool terminal_config_configuration_server_set_next_date_time_to_schedule();
//==============================================================================================================================================
void terminal_config_tms_server_set_last_connecting_date_time(hps_datetime_t* dateTime);
hps_datetime_t* terminal_config_tms_server_get_last_connecting_date_time();
void terminal_config_tms_server_set_today_try_count(uint8_t today_try_count);
uint8_t terminal_config_tms_server_get_today_try_count();




#endif


