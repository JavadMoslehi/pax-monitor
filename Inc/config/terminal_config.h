#ifndef _TERMINALCONFIG_H
#define _TERMINALCONFIG_H
//==================================================================================================
#include "app/primitive_types.h"
#define MAXIMUM_OF_DISCOUNT_NAME_LENGTH  24
typedef struct {
    unsigned short u_overall_discount;
    unsigned short u_mer_discount;
    unsigned short u_mer_dis_part[9];
    unsigned char  u_reserved[9];
    unsigned char  ub_w_sale_id;
    unsigned char  u_name[24 + 1];
    unsigned char  organization_code[8];
    unsigned char  u_service_code[8];
    unsigned char  u_seq_code[8];
    unsigned char  u_year_code[8];
    unsigned char  u_period_code[8];
    unsigned char  u_bank_code[8];
} sharing;

#include "app/transaction_types.h"
#include "hal/card/hal_smart.h"
#include "config/shift.h"
#include "pal/sdk/net.h"
#include "hal/device/hal_hw_spec.h"


#include "merchant/business_id.h"


#include <string.h>
#include <stdarg.h>
//--------------------------------------------------------------------------------------------------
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
#define PC_POS_CONNECTION_TYPE_IS_SERIAL		0x01//#define _MI2_ECRCONNECTION_TYPE_SERIAL		0x01
#define PC_POS_CONNECTION_TYPE_IS_WIFI		0x02//#define _MI2_ECRCONNECTION_TYPE_WIFI		0x02
#define PC_POS_CONNECTION_TYPE_IS_LAN		    0x03//#define _MI2_ECRCONNECTION_TYPE_LAN		    0x03
//--------------------------------------------------------------------------------------------------
#define _MI2_ECR_EXT_DEVICE_TYPE_PAND		0x01
#define _MI2_ECR_EXT_DEVICE_TYPE_SAMAN		0x02
#define _MI2_ECR_EXT_DEVICE_TYPE_KICCC		0x03
#define _MI2_ECR_EXT_DEVICE_TYPE_RAHAN		0x04	
#define _MI2_ECR_EXT_DEVICE_TYPE_CALC       0x05
//--------------------------------------------------------------------------------------------------
#define GPRS_ROUTE_NUM 11
#define WIFI_ROUTE_NUM 12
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
typedef struct {
	int current_trace_number;
	char pin_block_key[32 + 1];
	char mac_key[32 + 1];
	char data_key[32 + 1];
	char testKey[32 + 1];
	struct {
		char sale_and_balance[5];
		char bill_payment[5];
		char charge[5];
		char topup[5];
		char vas[5];
	} tpdu;
	unsigned char special_tpdu_status;
	unsigned char sending_confirmation_before_paper_recipt_status;
} transaction_setting;//is for terminalConfig

typedef struct {
	char apn[16 + 1];
	char host_ip[16 + 1];
	unsigned short host_port;
	unsigned short localPort;
	char reseved[30];
} Gprs;
typedef struct { 
	char telephone_number1[16 + 1];
	char telephone_number2[16 + 1];
	unsigned char nii[5];
	unsigned char tone_status;
	unsigned char baudrate;
	char reserved[27];
} Hdlc;
typedef struct {
	char host_ip[16 + 1];
	char local_ip[16 + 1];
	unsigned short host_port;
	char broadcast_ip_address[15 + 1];
	char sub_network_mask[15 + 1];
	unsigned short localPort;
} Lan;
typedef struct {
	char local_ip[16 + 1];
	unsigned short localPort;

	char ssid[32];
	char password[64];

	char subnet_mask[16 + 1];
	char gate_way[16 + 1];

	char dns1[16 + 1];
	char dns2[16 + 1];
	int encrypted_mode;
	int encrypted_index;
	int dhcp_flag;
	char reseved[30];
} Wifi;

typedef struct {
	unsigned char connectionType;
	unsigned char simcard_status;
	unsigned char auto_change_connection_type_status;
	unsigned char ssl_status;
	Gprs gprs;
	Hdlc hdlc;
	Lan lan;
	Wifi wifi;
} net_setting;

typedef struct connectionConfig
{
	char sale_and_balancetpdu[5 + 1];
	net_setting netSetting;
}connection_config;
//=========================================================================================================================


typedef struct {
	int status;
	int current_turn;
	int printing_turn_status;
} turning_ratings_setting;
typedef struct {
	turning_ratings_setting turningRatingsSetting;
} business_setting;
//=========================================================================================================================

typedef struct {
	unsigned char has_been_entered_wrong_by_user;
	char wrong_times_by_user;
	DateTime startingLockDateTime;
	DateTime endingLockDateTime;
} dynamic_password;
typedef struct {
	int static_password;
	dynamic_password dynamicPassword;
	//char secretPassword[5 + 1];
} support_setting;
//=========================================================================================================================


//=========================================================================================================================

typedef struct {
	//---------------------------------------------------------------------------------------------------------------------
	unsigned char multi_merchant_status;
	//---------------------------------------------------------------------------------------------------------------------
	
	////this can be replace with subLength and if subLength > 0 means multiMerchantStatus
	////is true and if subLength == 0 then multiMerchantStatus is false
	struct {
		//-----------------
		BusinessId main;
		//-----------------
		BusinessId sub[BUSINESS_ID_MAXIMUM_SUB_COUNT];
		int sub_length;
		//-----------------
		BusinessId charge;
		//-----------------
	} businessId;//this is for test
	
	//---------------------------------------------------------------------------------------------------------------------
	business_setting businessSetting;
	transaction_setting transactionSetting;
	net_setting netSetting;
	support_setting supportSetting;
	Qr qr;
	pinpad_setting pinpadSetting;
	//---------------------------------------------------------------------------------------------------------------------
	int merchant_password;
	//---------------------------------------------------------------------------------------------------------------------
	hardware_specification hardwareSpecification;
	//---------------------------------------------------------------------------------------------------------------------

	//externaldeviceSetting

	//TransactionSetting
	//MerchantSetting
	//HardwareSetting
	//SoftwareSetting

	//----------------------------------------------------------------------------------------------------------------



	//struct {
	//	struct {
	//		unsigned char beepStatus;
	//		unsigned char backlight;
	//	} keypad;
	//	struct {
	//		struct {
	//			unsigned char highLightStatus;
	//			unsigned char customer;
	//			unsigned char merchant;
	//		} demo;//is displaying reciept
	//		struct {
	//			unsigned char highLightStatus;
	//			unsigned char customer;
	//			unsigned char merchant;
	//		} paper;//is printing reciept
	//	} reciept;
	//} settings;

	//------------------------------------------------------------------------------------------------
	unsigned char menu_status[9 + 1];
	//menuStatus[0] is menu privilege for sale, 0 is active and 1 is deactive 
	//menuStatus[1] is menu privilege for Get Balance, 0 is active and 1 is deactive 
	//menuStatus[2] is menu privilege for Bill payment, 0 is active and 1 is deactive 
	//menuStatus[3] is menu privilege for Charge and topup, 0 is active and 1 is deactive 
	//menuStatus[4] is menu privilege for Sale with Id, 0 is active and 1 is deactive 
	//menuStatus[5] is menu privilege for Fuel, 0 is active and 1 is deactive 
	//menuStatus[6] is menu privilege for 
	//menuStatus[7] is menu privilege for Special services
	//menuStatus[8] is menu privilege for Tashim which is in PAx is vice versa, 0 is deactive and 1 is active
	//--------------------------------------------------------------------------------------------------------

	//--------------------------------------------------------------------------------------------------------
	char reserved[25];
	/*
	terminalConfig.reserved[0] = RFU and has not usage
	terminalConfig.reserved[1] = RFU and has not usage
	terminalConfig.reserved[2] = RFU and has not usage
	terminalConfig.reserved[3] = RFU and has not usage
	terminalConfig.reserved[4] = RFU and has not usage
	terminalConfig.reserved[5] = RFU and has not usage
	terminalConfig.reserved[6] = RFU and has not usage

	terminalConfig.reserved[7] = About charity
	terminalConfig.reserved[8] = About charity

	terminalConfig.reserved[9] = About Parmis
	terminalConfig.reserved[10] = About Iso

	terminalConfig.reserved[11] = About lcd

	terminalConfig.reserved[12] = terminalConfig.settingsOfPaperReciept.bill

	terminalConfig.reserved[13] = RFU and has not usage
	terminalConfig.reserved[14] = RFU and has not usage

	terminalConfig.reserved[15] = terminalConfig.settings.pinpad

	terminalConfig.reserved[16] = terminalConfig.settingsOfPaperReciept.merchant

	terminalConfig.reserved[17] = terminalConfig.saleFeature

	terminalConfig.reserved[18] = terminalConfig.settingsOfPaperReciept.customer

	terminalConfig.reserved[19] = terminalConfig.settings.pinpad.cardSwipe
	terminalConfig.reserved[20] = terminalConfig.settings.pinpad.getPin1ActiveSimultaneouslyOnPinPadAndPos

	terminalConfig.reserved[21] = app_Lang_t (0=LANG_FA, 1=LANG_EN, ...)
	terminalConfig.reserved[22] = RFU and has not usage
	terminalConfig.reserved[23] = RFU and has not usage
	terminalConfig.reserved[24] = RFU and has not usage
	*/

	//-----------------------------------------------------------------------------------------------------------------------------

	//-----------------------------------------------------------------------------------------------------------------------------


	//------------------------------------------------------------------------------------------------------------------
	unsigned char pc_pos_connection_type;
	unsigned char pc_pos_status;
	unsigned char external_device;
	unsigned short u_ecr_port;
	//-----------------------------------------------------------------------------------------------------------------------------
	unsigned char reciept_paper_high_light_status;
	unsigned char shift_printing_status;
	//-----------------------------------------------------------------------------------------------------------------------------
	unsigned char key_beep_status;

	unsigned char sleep_status;
	unsigned char two_line_status;
	unsigned char receipt_sign_status;
	//---------------------------------------------------------------------------------------------------------------------
	unsigned int default_back_ground_color;
	unsigned int default_fore_ground_color;
	//---------------------------------------------------------------------------------------------------------------------
	int receipt_sign_lines;
	char additional_data[150];
	char advertising_text[192];
	//---------------------------------------------------------------------------------------------------------------------
	char minimum_amount_for_print[12 + 1];
	bool shift_status;
	char pos_id[12 + 1];
	sharing sharings[5/*1 (for main) + BUSINESS_ID_MAXIMUM_SUB_COUNT*/];
	//--------------------------------------------------------------------------------------------------------------------
	DateTime localDateTimeToConnectToTms;
	bool today_downloading_status;
	uint8_t tryCount;
	//--------------------------------------------------------------------------------------------------------------------
	struct {
		DateTime lastConnectionDateTime;
		bool need_to_connect_today;
		uint8_t today_try_count;
		
	} configuration_server;
	//--------------------------------------------------------------------------------------------------------------------
	char config_update_date_time[12 + 1];
	struct {
		DateTime lastConnectingDateTime;
		uint8_t today_try_count;
	} tms_server;
	

} terminal_config;

terminal_config terminalConfig;


char* terminal_config_get_main_all_transactions_file_name();
char* terminal_config_get_sub_all_transactions_file_name(int index);
char* terminal_config_get_main_shift_file_name();
char* terminal_config_get_sub_shift_file_name(int index);
const char* terminal_config_get_merchant_adderss(const char* sz_terminal_id);
const char* terminal_config_get_merchant_postal_code(const char* sz_terminal_id);
const char* terminal_config_get_merchant_phone_number(const char* sz_terminal_id);
const char* terminal_config_get_merchant_name(const char* sz_terminal_id);
const char* terminal_config_get_merchant_id(const char* sz_terminal_id);
const char* terminal_config_get_all_transactions_file_name(const char* sz_terminal_id);
const char* terminal_config_get_merchant_shifts_file_name(const char* sz_terminal_id);
Shift* terminal_config_get_merchant_current_shift(const char* sz_terminal_id);
void terminal_config_set_gprs_connection(terminal_config* pMerInf, const char* szAPN, const char* szHostIP, unsigned short u_host_port, unsigned short u_local_port);
void terminal_config_set_wifi_connection(terminal_config* pMerInf, const char* szSSID, const char* szPASS, const char* sz_local_ip, unsigned short u_local_port, const char* szSubMask, const char* szGatway, const char* szDNS1, const char* szDNS2, unsigned short by_enc_mode, unsigned short by_enc_index, unsigned short by_dhcp_flag);
void terminal_config_set_lan_connection(terminal_config* pMerInf, const char* szHostIP, const char* sz_local_ip, unsigned short u_host_port, const char* szBroadcastIpAddress, const char* szSubNetworkMask);
void terminal_config_set_hdlc_connection(terminal_config* pMerInf, const char* szTelNumber1, const char* szTelNumber2, const unsigned char* byNii, unsigned char b_tone);
void terminal_config_reset(terminal_config* thisTerminalConfig);
void terminal_config_set_net_setting(terminal_config* pMerInf, unsigned char by_connection_type, ...);
bool terminalconfig_load_file(void);
bool terminal_config_save_file(void);

//=================================================================================================================================
int terminal_config_load_config();
//=================================================================================================================================
//=================================================================================================================================
void terminal_config_load_all_shifts();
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
void terminal_config_set_connection_type(unsigned char connectionType);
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
int terminal_config_set_test_key(char* inputTestKey);
int terminal_config_get_test_key(char* outputTestKey, int output_test_key_total_length);
//===============================================================================================================================================
void terminal_config_resume_current_pc_pos_status();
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
void terminal_config_set_main_terminal_id(char* terminalId);
void terminal_config_set_main_merchant_id(char* merchantId);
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
void terminal_config_set_charge_terminal_id(char* terminalId);
void terminal_config_set_charge_merchant_id(char* merchantId);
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
void terminal_config_set_sub_terminal_id(char* terminalId, int index);
void terminal_config_set_sub_merchant_id(char* merchantId, int index);
void terminal_config_set_sub_merchant_name(char* merchant_name, int index);
void terminal_config_set_sub_merchant_address(char* merchant_address, int index);
void terminal_config_set_sub_merchant_phone_number(char* merchant_phone_number, int index);
void terminal_config_set_sub_merchant_postal_code(char* merchant_postal_code, int index);
//===============================================================================================================================================
char* terminal_config_to_string_main_business_id(char* output_string);
char* terminal_config_to_string_charge_business_id(char* output_string);
char* terminal_config_to_string_sub_business_id(char* output_string, int index);
//===============================================================================================================================================
int terminal_config_get_current_main_and_sub_business_id(BusinessId outputBusinessId[], int* output_business_id_length);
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
void terminal_config_set_serial_number(char* serialNumber);
char* terminal_config_get_serial_number();
//==============================================================================================================================================
void terminal_config_set_minimum_amount_for_print(char* minimum_amount_for_print);
void terminal_config_get_minimum_amount_for_print(char* minimum_amount);
bool terminal_config_print_has_condition(Transaction* transaction);
//==============================================================================================================================================
void terminal_config_set_shift_status(bool shift_status);
bool terminal_config_get_shift_status();
//==============================================================================================================================================
void terminal_config_set_pos_id(char* pos_id);
char* terminal_config_get_pos_id(void);
void terminal_config_reset_pos_id(void);
//==============================================================================================================================================
const DateTime* terminal_config_get_local_date_time_to_connect_to_tms();
void terminal_config_set_local_date_time_to_connect_to_tms(const DateTime* const localDateTime);
bool terminal_config_get_today_downloading_status();
void terminal_config_set_today_downloading_status(bool today_downloading_status);
bool terminal_config_get_try_count();
void terminal_config_set_try_count(bool tryCount);
//==============================================================================================================================================
void terminal_config_configuration_server_set_last_connection_date_time(const DateTime* const lastConnectionDateTime);
const DateTime* terminal_config_configuration_server_get_last_connection_date_time();
void terminal_config_configuration_server_set_need_to_connect_today(bool need_to_connect_today);
bool terminal_config_configuration_server_get_need_to_connect_today();
void terminal_config_configuration_server_set_today_try_count(uint8_t today_try_count);
uint8_t terminal_config_configuration_server_get_today_try_count();
bool terminal_config_configuration_server_is_the_first_time();
DateTime* terminal_config_configuration_server_set_only_time_based_on_serial_number(DateTime* const thisLocalDateTime, uint8_t* serialNumber);
bool terminal_config_configuration_server_if_it_is_need_it_should_be_set_date_time();
bool terminal_config_configuration_server_is_it_time_to_connect(DateTime* currentDateTime, bool first_time_status); 
bool terminal_config_configuration_server_set_next_date_time_to_schedule();
//==============================================================================================================================================
void terminal_config_tms_server_set_last_connecting_date_time(DateTime* dateTime);
DateTime* terminal_config_tms_server_get_last_connecting_date_time();
void terminal_config_tms_server_set_today_try_count(uint8_t today_try_count);
uint8_t terminal_config_tms_server_get_today_try_count();



typedef struct management_center {
    char tpdu[5];
    char transaction_telephone[16];
    char transaction_ip[16 + 1];
    char transaction_port[5 + 1];
    char response[800];
    char tmp_min_amount[12 + 1];
    unsigned char update_status;
    char tms_telephone[16 + 1];
    char tms_ip[16 + 1];
    unsigned short tms_port;
    char tms_username[16 + 1];
    char tms_password[16 + 1];
    char month_day_hour_minute_string_of_last_connection[8 + 1];
    DateTime lastConnet;
    char management_code[12];
    char advertising_text[192];
} management_center;

extern management_center m_managementCenter;
extern char stxPCPOS[3];

#endif





