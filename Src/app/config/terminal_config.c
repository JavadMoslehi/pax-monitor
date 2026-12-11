#include "app/config/terminal_config.h"
#include "pal/pal_system.h"
#include "hps/memory/hps_memory.h"
//=========================================================================================================================
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "app/protocol/messaging.h"
#include "app/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"

terminal_config terminalConfig;

Shift mainShift;
Shift subShift[BUSINESS_ID_MAXIMUM_SUB_COUNT];
//=========================================================================================================================
#define TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfMain"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub0"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub1"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub2"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub3"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub4"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub5"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub6"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub7"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub8"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_ALL_TRANSACTIONS		"AllTranOfSub9"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub10"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub11"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub12"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub13"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub14"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub15"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub16"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub17"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub18"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_ALL_TRANSACTIONS	"AllTranOfSub19"
//===============================================================================================================================================
#define TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_SHIFT					"ShiftOfMain"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_SHIFT				"ShiftOfSub0"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_SHIFT				"ShiftOfSub1"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_SHIFT				"ShiftOfSub2"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_SHIFT				"ShiftOfSub3"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_SHIFT				"ShiftOfSub4"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_SHIFT				"ShiftOfSub5"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_SHIFT				"ShiftOfSub6"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_SHIFT				"ShiftOfSub7"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_SHIFT				"ShiftOfSub8"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_SHIFT				"ShiftOfSub9"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_SHIFT				"ShiftOfSub10"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_SHIFT				"ShiftOfSub11"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_SHIFT				"ShiftOfSub12"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_SHIFT				"ShiftOfSub13"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_SHIFT				"ShiftOfSub14"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_SHIFT				"ShiftOfSub15"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_SHIFT				"ShiftOfSub16"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_SHIFT				"ShiftOfSub17"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_SHIFT				"ShiftOfSub18"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_SHIFT				"ShiftOfSub19"
//===============================================================================================================================================
char* terminal_config_get_main_all_transactions_file_name() {//const char* terminalConfig_getAllTransactionsFileNameOfMainBusinessId() {
	return TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS;
}
char* terminal_config_get_sub_all_transactions_file_name(int index) {//const char* terminalConfig_getAllTransactionsFileNameOfSubBusinessId(int index) {
	if (index < 0) {
		return NULL;
	}
	switch (index) {
	case 0:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 1:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 2:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 3:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 4:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 5:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 6:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 7:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 8:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 9:  return TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 10: return TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 11: return TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 12: return TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 13: return TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 14: return TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 15: return TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 16: return TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 17: return TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 18: return TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_ALL_TRANSACTIONS;
	case 19: return TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_ALL_TRANSACTIONS;
	default:
		break;
	}
	return NULL;
}
//===============================================================================================================================================
char* terminal_config_get_main_shift_file_name() {
	return TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_SHIFT;
}
char* terminal_config_get_sub_shift_file_name(int index) {
	if (index < 0)
		return NULL;
	switch (index) {
	case 0:return TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_SHIFT;
	case 1:return TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_SHIFT;
	case 2:return TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_SHIFT;
	case 3:return TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_SHIFT;
	case 4:return TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_SHIFT;
	case 5:return TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_SHIFT;
	case 6:return TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_SHIFT;
	case 7:return TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_SHIFT;
	case 8:return TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_SHIFT;
	case 9:return TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_SHIFT;
	case 10:return TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_SHIFT;
	case 11:return TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_SHIFT;
	case 12:return TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_SHIFT;
	case 13:return TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_SHIFT;
	case 14:return TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_SHIFT;
	case 15:return TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_SHIFT;
	case 16:return TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_SHIFT;
	case 17:return TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_SHIFT;
	case 18:return TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_SHIFT;
	case 19:return TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_SHIFT;
	default:
		break;
	}
	return NULL;
}
//===============================================================================================================================================
const char* terminal_config_get_merchant_adderss(const char* sz_terminal_id) {
	if (hps_cstr_compare(terminal_config_get_main_terminal_id(), sz_terminal_id) == 0 || hps_cstr_compare(terminal_config_get_charge_terminal_id(), sz_terminal_id) == 0)
		return terminal_config_get_main_merchant_address();
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (hps_cstr_compare(terminal_config_get_sub_terminal_id(i), sz_terminal_id) == 0) {
			return terminal_config_get_sub_merchant_address(i);
		}
	}
	return (char*) NULL;	
}
const char* terminal_config_get_merchant_postal_code(const char* sz_terminal_id) {
	if (hps_cstr_compare(terminal_config_get_main_terminal_id(), sz_terminal_id) == 0 || hps_cstr_compare(terminal_config_get_charge_terminal_id(), sz_terminal_id) == 0)
		return terminal_config_get_main_merchant_postal_code();
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (hps_cstr_compare(terminal_config_get_sub_terminal_id(i), sz_terminal_id) == 0) {
			return terminal_config_get_sub_merchant_postal_code(i);
		}
	}
	return (char*)NULL;
}
const char* terminal_config_get_merchant_phone_number(const char* sz_terminal_id) {
	if (hps_cstr_compare(terminal_config_get_main_terminal_id(), sz_terminal_id) == 0 || hps_cstr_compare(terminal_config_get_charge_terminal_id(), sz_terminal_id) == 0) {
		return terminal_config_get_main_merchant_phone_number(); 
	}
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (hps_cstr_compare(terminal_config_get_sub_terminal_id(i), sz_terminal_id) == 0) {
			return terminal_config_get_sub_merchant_phone_number(i);
		}
	}
	return (char*)NULL;
}
const char* terminal_config_get_merchant_name(const char* sz_terminal_id) {
	if ((hps_cstr_compare(terminal_config_get_main_terminal_id(), sz_terminal_id) == 0)
		||
		(hps_cstr_compare(terminal_config_get_charge_terminal_id(), sz_terminal_id) == 0)) {
		return terminal_config_get_main_merchant_name();
	}
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (hps_cstr_compare(terminal_config_get_sub_terminal_id(i), sz_terminal_id) == 0) {
			return terminal_config_get_sub_merchant_name(i);
		}
	}
	return (char*)NULL;
}
const char* terminal_config_get_merchant_id(const char* terminalId) {
	if (hps_cstr_compare(terminal_config_get_main_terminal_id(), terminalId) == 0)
		return terminal_config_get_main_merchant_id();
	if (hps_cstr_compare(terminal_config_get_charge_terminal_id(), terminalId) == 0)
		return terminal_config_get_charge_merchant_id();
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (hps_cstr_compare(terminal_config_get_sub_terminal_id(i), terminalId) == 0) {
			return terminal_config_get_sub_merchant_id(i);
	}
}
	return (char*)NULL;
}
const char* terminal_config_get_all_transactions_file_name(const char* terminalId) {
	LOG_DBG(LOG_MOD_FILE, "terminalId: %s", terminalId);
	if (
		(hps_cstr_compare(terminalId, terminal_config_get_main_terminal_id()) == 0)
		||
		(hps_cstr_compare(terminalId, terminal_config_get_charge_terminal_id()) == 0)
		) {
		LOG_DBG(LOG_MOD_FILE, "%s", terminal_config_get_main_all_transactions_file_name());
		return terminal_config_get_main_all_transactions_file_name();
	}
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {

		if (hps_cstr_compare(terminal_config_get_sub_terminal_id(i), terminalId) == 0) {
			LOG_DBG(LOG_MOD_FILE, "%s", terminal_config_get_sub_all_transactions_file_name(i));
			return terminal_config_get_sub_all_transactions_file_name(i);
		}
	}
	LOG_MARK(LOG_MOD_FILE);
	return (char*)NULL;
}
const char* terminal_config_get_merchant_shifts_file_name(const char* sz_terminal_id) {
	if (hps_cstr_compare(terminal_config_get_main_terminal_id(), sz_terminal_id) == 0
		||
		hps_cstr_compare(terminal_config_get_charge_terminal_id(), sz_terminal_id) == 0) {
		LOG_DBG(LOG_MOD_FILE, "%s", terminal_config_get_main_shift_file_name());
		return terminal_config_get_main_shift_file_name();
	}

	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (hps_cstr_compare(terminal_config_get_sub_terminal_id(i), sz_terminal_id) == 0) {
			LOG_DBG(LOG_MOD_FILE, "%s", terminal_config_get_sub_shift_file_name(i));
			return terminal_config_get_sub_shift_file_name(i);
		}
	}
	return (char*)NULL;
}
Shift* terminal_config_get_merchant_current_shift(const char* sz_terminal_id) {//terminalConfig_getShift
	if (*sz_terminal_id == '\0') {
		return (Shift*)NULL;
	}

	if ((hps_cstr_compare(terminal_config_get_main_terminal_id(), sz_terminal_id) == 0) || (hps_cstr_compare(terminal_config_get_charge_terminal_id(), sz_terminal_id) == 0)) {
		return &mainShift;
	}

	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (hps_cstr_compare(terminal_config_get_sub_terminal_id(i), sz_terminal_id) == 0) {
			return &subShift[i];
		}
	}
	return (Shift*)NULL;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
void terminal_config_set_gprs_connection(terminal_config* pMerInf, const char* szAPN, const char* szHostIP, unsigned short u_host_port, unsigned short u_local_port) {

	pMerInf->netSetting.connectionType = CONNECTION_TYPE_GPRS;
	hps_cstr_copy_unbounded(pMerInf->netSetting.gprs.apn, szAPN);
	hps_cstr_copy_unbounded(pMerInf->netSetting.gprs.host_ip, szHostIP);
	pMerInf->netSetting.gprs.host_port = u_host_port;
	pMerInf->netSetting.gprs.localPort = u_local_port;
}
void terminal_config_set_wifi_connection(terminal_config* pMerInf, const char* szSSID, const char* szPASS, const char* sz_local_ip, unsigned short u_local_port, const char* szSubMask, const char* szGatway, const char* szDNS1, const char* szDNS2, unsigned short by_enc_mode, unsigned short by_enc_index, unsigned short by_dhcp_flag) {
	pMerInf->netSetting.connectionType = CONNECTION_TYPE_WIFI;
	hps_cstr_copy_unbounded(pMerInf->netSetting.wifi.ssid, szSSID);
	hps_cstr_copy_unbounded(pMerInf->netSetting.wifi.ssid, szPASS);
	hps_cstr_copy_unbounded(pMerInf->netSetting.wifi.ssid, sz_local_ip);
	pMerInf->netSetting.wifi.localPort = u_local_port;
	hps_cstr_copy_unbounded(pMerInf->netSetting.wifi.subnet_mask, szSubMask);
	hps_cstr_copy_unbounded(pMerInf->netSetting.wifi.gate_way, szGatway);
	hps_cstr_copy_unbounded(pMerInf->netSetting.wifi.dns1, szDNS1);
	hps_cstr_copy_unbounded(pMerInf->netSetting.wifi.dns2, szDNS2);
	pMerInf->netSetting.wifi.encrypted_mode = by_enc_mode;
	pMerInf->netSetting.wifi.encrypted_index = by_enc_index;
	pMerInf->netSetting.wifi.dhcp_flag = by_dhcp_flag;
}
void terminal_config_set_lan_connection(terminal_config* pMerInf, const char* szHostIP, const char* sz_local_ip, unsigned short u_host_port, const char* szBroadcastIpAddress, const char* szSubNetworkMask) {
	pMerInf->netSetting.connectionType = CONNECTION_TYPE_LAN;
	hps_cstr_copy_unbounded(pMerInf->netSetting.lan.host_ip, szHostIP);
	hps_cstr_copy_unbounded(pMerInf->netSetting.lan.local_ip, sz_local_ip);
	pMerInf->netSetting.lan.host_port = u_host_port;
	hps_cstr_copy_unbounded(pMerInf->netSetting.lan.broadcast_ip_address, szBroadcastIpAddress);
	hps_cstr_copy_unbounded(pMerInf->netSetting.lan.sub_network_mask, szSubNetworkMask);
}

void terminal_config_set_hdlc_connection(terminal_config* pMerInf, const char* szTelNumber1, const char* szTelNumber2, const unsigned char* byNii, unsigned char b_tone) {
	pMerInf->netSetting.connectionType = CONNECTION_TYPE_HDLC;
	hps_cstr_copy_unbounded(pMerInf->netSetting.hdlc.telephone_number1, szTelNumber1);
	hps_cstr_copy_unbounded(pMerInf->netSetting.hdlc.telephone_number2, szTelNumber2);
	hps_memcpy(pMerInf->netSetting.hdlc.nii, byNii, 5);
	pMerInf->netSetting.hdlc.tone_status = b_tone;
}

void terminal_config_reset(terminal_config* thisTerminalConfig) {
	hps_zero_obj(*thisTerminalConfig);
}

void terminal_config_set_net_setting(terminal_config* pMerInf, unsigned char by_connection_type, ...) {
	va_list vl;
	va_start(vl, by_connection_type);

	switch (by_connection_type) {
	case CONNECTION_TYPE_GPRS:
	{
		char* szAPN = va_arg(vl, char*);
		char* szHostIP = va_arg(vl, char*);
		unsigned short u_host_port = va_arg(vl, unsigned short);
		unsigned short u_local_port = va_arg(vl, unsigned short);
		terminal_config_set_gprs_connection(pMerInf, szAPN, szHostIP, u_host_port, u_local_port);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		char* szHostIP = va_arg(vl, char*);
		char* sz_local_ip = va_arg(vl, char*);
		unsigned short u_host_port = va_arg(vl, unsigned short);
		char* szBroadcastIpAddress = va_arg(vl, char*);
		char* szSubNetworkMask = va_arg(vl, char*);
		terminal_config_set_lan_connection(pMerInf, szHostIP, sz_local_ip, u_host_port, szBroadcastIpAddress, szSubNetworkMask);
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		char* szTelNumber1 = va_arg(vl, char*);
		char* szTelNumber2 = va_arg(vl, char*);
		unsigned char* byNii = va_arg(vl, unsigned char*);
		unsigned char b_tone = va_arg(vl, unsigned char);
		terminal_config_set_hdlc_connection(pMerInf, szTelNumber1, szTelNumber2, byNii, b_tone);
	}
	break;
	case CONNECTION_TYPE_WIFI:
	{
		char* szSSID = va_arg(vl, char*);
		char* szPASS = va_arg(vl, char*);
		char* sz_local_ip = va_arg(vl, char*);
		unsigned short u_local_port = va_arg(vl, unsigned short);
		char* szSubMask = va_arg(vl, char*);
		char* szGatway = va_arg(vl, char*);
		char* szDNS1 = va_arg(vl, char*);
		char* szDNS2 = va_arg(vl, char*);
		unsigned char by_enc_mode = va_arg(vl, unsigned char);
		unsigned char by_enc_index = va_arg(vl, unsigned char);
		unsigned char by_dhcp_flag = va_arg(vl, unsigned char);
		terminal_config_set_wifi_connection(pMerInf, szSSID, szPASS, sz_local_ip, u_local_port, szSubMask, szGatway, szDNS1, szDNS2, by_enc_mode, by_enc_index, by_dhcp_flag);
	}
	break;
	}

	va_end(vl);
}






//=================================================================================================================================
/* Keep the original raw file layout for deployed terminals and older firmware.
 * This type describes disk bytes only. Terminal code uses terminal_options_t. */
typedef struct {
    unsigned char multi_merchant_status;
    struct {
        BusinessId main;
        BusinessId sub[BUSINESS_ID_MAXIMUM_SUB_COUNT];
        int sub_length;
        BusinessId charge;
    } businessId;
    business_setting businessSetting;
    transaction_setting transactionSetting;
    net_setting netSetting;
    support_setting supportSetting;
    Qr qr;
    pinpad_setting pinpadSetting;
    int merchant_password;
    hardware_specification hardwareSpecification;
    unsigned char menu_status[9 + 1];
    uint8_t option_bytes[25];
    unsigned char pc_pos_connection_type;
    unsigned char pc_pos_status;
    unsigned char external_device;
    unsigned short u_ecr_port;
    unsigned char reciept_paper_high_light_status;
    unsigned char shift_printing_status;
    unsigned char key_beep_status;
    unsigned char sleep_status;
    unsigned char two_line_status;
    unsigned char receipt_sign_status;
    unsigned int default_back_ground_color;
    unsigned int default_fore_ground_color;
    int receipt_sign_lines;
    char additional_data[150];
    char advertising_text[192];
    char minimum_amount_for_print[12 + 1];
    bool shift_status;
    char pos_id[12 + 1];
    sharing sharings[5];
    DateTime localDateTimeToConnectToTms;
    bool today_downloading_status;
    uint8_t tryCount;
    struct {
        DateTime lastConnectionDateTime;
        bool need_to_connect_today;
        uint8_t today_try_count;
    } configuration_server;
    char config_update_date_time[12 + 1];
    struct {
        DateTime lastConnectingDateTime;
        uint8_t today_try_count;
    } tms_server;
} terminal_config_disk_t;

enum {
    TERMINAL_DISK_SALE_ID_AS_NATIONAL_ID = 10,
    TERMINAL_DISK_COMPACT_DISPLAY = 11,
    TERMINAL_DISK_BILL_RECEIPT = 12,
    TERMINAL_DISK_PIN_ENTRY_MODE = 15,
    TERMINAL_DISK_MERCHANT_RECEIPT = 16,
    TERMINAL_DISK_PURCHASE_MODE = 17,
    TERMINAL_DISK_CUSTOMER_RECEIPT = 18,
    TERMINAL_DISK_PINPAD_CARD_READER = 19,
    TERMINAL_DISK_PIN_ENTRY_ON_BOTH = 20,
    TERMINAL_DISK_LANGUAGE = 21
};

/* Configuration I/O is synchronous. Keep the record off the PAX stack. */
static terminal_config_disk_t terminal_disk_record;

/* The ARM compiler can align the runtime options beyond the legacy byte slot.
 * Copy matching fields by name so the record does not depend on runtime padding. */
#define TERMINAL_CONFIG_COPY_FIELDS(COPY_CONFIG_FIELD) \
    COPY_CONFIG_FIELD(multi_merchant_status); \
    COPY_CONFIG_FIELD(businessId); \
    COPY_CONFIG_FIELD(businessSetting); \
    COPY_CONFIG_FIELD(transactionSetting); \
    COPY_CONFIG_FIELD(netSetting); \
    COPY_CONFIG_FIELD(supportSetting); \
    COPY_CONFIG_FIELD(qr); \
    COPY_CONFIG_FIELD(pinpadSetting); \
    COPY_CONFIG_FIELD(merchant_password); \
    COPY_CONFIG_FIELD(hardwareSpecification); \
    COPY_CONFIG_FIELD(menu_status); \
    COPY_CONFIG_FIELD(pc_pos_connection_type); \
    COPY_CONFIG_FIELD(pc_pos_status); \
    COPY_CONFIG_FIELD(external_device); \
    COPY_CONFIG_FIELD(u_ecr_port); \
    COPY_CONFIG_FIELD(reciept_paper_high_light_status); \
    COPY_CONFIG_FIELD(shift_printing_status); \
    COPY_CONFIG_FIELD(key_beep_status); \
    COPY_CONFIG_FIELD(sleep_status); \
    COPY_CONFIG_FIELD(two_line_status); \
    COPY_CONFIG_FIELD(receipt_sign_status); \
    COPY_CONFIG_FIELD(default_back_ground_color); \
    COPY_CONFIG_FIELD(default_fore_ground_color); \
    COPY_CONFIG_FIELD(receipt_sign_lines); \
    COPY_CONFIG_FIELD(additional_data); \
    COPY_CONFIG_FIELD(advertising_text); \
    COPY_CONFIG_FIELD(minimum_amount_for_print); \
    COPY_CONFIG_FIELD(shift_status); \
    COPY_CONFIG_FIELD(pos_id); \
    COPY_CONFIG_FIELD(sharings); \
    COPY_CONFIG_FIELD(localDateTimeToConnectToTms); \
    COPY_CONFIG_FIELD(today_downloading_status); \
    COPY_CONFIG_FIELD(tryCount); \
    COPY_CONFIG_FIELD(configuration_server); \
    COPY_CONFIG_FIELD(config_update_date_time); \
    COPY_CONFIG_FIELD(tms_server);

#define CHECK_FIELD_SIZE(name) \
    HPS_STATIC_ASSERT(terminal_config_disk_field_size_##name, \
                      sizeof(((terminal_config *)0)->name) == \
                      sizeof(((terminal_config_disk_t *)0)->name))
TERMINAL_CONFIG_COPY_FIELDS(CHECK_FIELD_SIZE)
#undef CHECK_FIELD_SIZE

#define TERMINAL_CONFIG_COPY_OPTIONS(COPY_CONFIG_OPTION) \
    COPY_CONFIG_OPTION(sales.purchase_id_is_national_id, TERMINAL_DISK_SALE_ID_AS_NATIONAL_ID); \
    COPY_CONFIG_OPTION(display.compact_mode, TERMINAL_DISK_COMPACT_DISPLAY); \
    COPY_CONFIG_OPTION(receipts.bill_mode, TERMINAL_DISK_BILL_RECEIPT); \
    COPY_CONFIG_OPTION(pinpad.pin_entry_mode, TERMINAL_DISK_PIN_ENTRY_MODE); \
    COPY_CONFIG_OPTION(receipts.merchant_mode, TERMINAL_DISK_MERCHANT_RECEIPT); \
    COPY_CONFIG_OPTION(sales.purchase_mode, TERMINAL_DISK_PURCHASE_MODE); \
    COPY_CONFIG_OPTION(receipts.customer_mode, TERMINAL_DISK_CUSTOMER_RECEIPT); \
    COPY_CONFIG_OPTION(pinpad.magstripe_enabled, TERMINAL_DISK_PINPAD_CARD_READER); \
    COPY_CONFIG_OPTION(pinpad.pin_entry_on_both_devices, TERMINAL_DISK_PIN_ENTRY_ON_BOTH); \
    COPY_CONFIG_OPTION(display.language, TERMINAL_DISK_LANGUAGE);

static void terminal_config_decode_disk(terminal_config *config, const terminal_config_disk_t *disk)
{
#define COPY_FIELD(name) hps_copy_obj(config->name, disk->name)
    TERMINAL_CONFIG_COPY_FIELDS(COPY_FIELD);
#undef COPY_FIELD
#define COPY_OPTION(member, slot) config->options.member = disk->option_bytes[slot]
    TERMINAL_CONFIG_COPY_OPTIONS(COPY_OPTION);
#undef COPY_OPTION
}

static void terminal_config_encode_disk(terminal_config_disk_t *disk, const terminal_config *config)
{
    hps_zero_obj(*disk);
#define COPY_FIELD(name) hps_copy_obj(disk->name, config->name)
    TERMINAL_CONFIG_COPY_FIELDS(COPY_FIELD);
#undef COPY_FIELD
#define COPY_OPTION(member, slot) disk->option_bytes[slot] = config->options.member
    TERMINAL_CONFIG_COPY_OPTIONS(COPY_OPTION);
#undef COPY_OPTION
}

#undef TERMINAL_CONFIG_COPY_FIELDS
#undef TERMINAL_CONFIG_COPY_OPTIONS

static void terminal_config_file_name(char name[13])
{
    char serial[32] = { 0 };
    size_t suffix_length;
    size_t serial_length;

    pal_system_read_sn((unsigned char *)serial);
    serial[sizeof(serial) - 1u] = '\0';
    serial_length = hps_cstr_length(serial);
    suffix_length = serial_length < 11u ? serial_length : 11u;

    name[0] = 'M';
    hps_memset(name + 1, '0', 11u - suffix_length);
    hps_memcpy(name + 12u - suffix_length, serial + serial_length - suffix_length, suffix_length);
    name[12] = '\0';
}

bool terminalconfig_load_file(void)
{
    char name[13];
    file_management *file;
    int bytes_read;
    const int expected = (int)sizeof(terminal_disk_record);

    terminal_config_file_name(name);
    file = file_management_open_file(name);
    if (!file)
        return false;

    bytes_read = file_management_read_from_file(file, &terminal_disk_record, expected);
    if (bytes_read == expected) {
        terminal_config_decode_disk(&terminalConfig, &terminal_disk_record);
    } else {
        LOG_WARN(LOG_MOD_CONFIG, "Stored configuration read failed: bytes_read=%d expected_bytes=%d",
                 bytes_read, expected);
    }
    hps_secure_zero(&terminal_disk_record, sizeof(terminal_disk_record));
    file_management_close_file(file);
    return bytes_read == expected;
}

bool terminal_config_save_file(void)
{
    char name[13];
    file_management *file;
    int bytes_written;
    const int expected = (int)sizeof(terminal_disk_record);

    terminal_config_file_name(name);
    file = file_management_open_file(name);
    if (!file)
        file = file_management_create_file(name);
    if (!file)
        return false;

    terminal_config_encode_disk(&terminal_disk_record, &terminalConfig);
    bytes_written = file_management_write_in_file(file, &terminal_disk_record, expected);
    hps_secure_zero(&terminal_disk_record, sizeof(terminal_disk_record));
    file_management_close_file(file);
    if (bytes_written != expected) {
        LOG_WARN(LOG_MOD_CONFIG, "Stored configuration write failed: bytes_written=%d expected_bytes=%d",
                 bytes_written, expected);
    }
    return bytes_written == expected;
}
//=================================================================================================================================
bool terminal_config_initialize() {
	unsigned char terminal_information[32] = { 0 };
	hps_zero_obj(terminal_information);
	pal_system_get_term_info(terminal_information);
	//=========================================================================================================================
	if (terminal_information[12] != 0) {
		//thisDevice.hasContactlessReader = true;
	}
	else {
		//thisDevice.hasContactlessReader = false;
	}
	//=========================================================================================================================
	if (terminal_information[15] != 0) {
		//thisDevice.hasContactReader = true;
	}
	else {
		//thisDevice.hasContactReader = false;
	}
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	char i;
	for (i = 0; i < sizeof(terminal_information); i++) {
		LOG_DBG(LOG_MOD_CONFIG, "terminalInformation[%d]: %d, ", (int)(i), (int)(terminal_information[i]));
	}
#endif
	//=========================================================================================================================
	switch (terminal_information[0]) {
	case 16:
	{
		deviceModel = DEVICE_MODEL_D210_COLOR;		
	}
	break;

	case 7:
	{
		pal_system_read_ver_info(terminal_information);
		if (terminal_information[1] == 3) {

			switch (lcd_is_color()) {
			case true:
				deviceModel = DEVICE_MODEL_S80_COLOR;
				break;
			case false:
				deviceModel = DEVICE_MODEL_S80_MONO;
				break;
			}
		}
	}
	break;

	case 10:
	{

		pal_system_read_ver_info(terminal_information);
		if (terminal_information[1] == 3) {
			switch (lcd_is_color()) {
			case true:
				deviceModel = DEVICE_MODEL_S90_COLOR;
				break;
			case false:
				deviceModel = DEVICE_MODEL_S90_MONO;
				break;
			}
		}
	}
	break;

	case 26:
	{
		

		pal_system_read_ver_info(terminal_information);
		if (terminal_information[1] == 3) {
			switch (lcd_is_color()) {
			case true:
				deviceModel = DEVICE_MODEL_S910_COLOR;
				break;
			case false:
				deviceModel = DEVICE_MODEL_S910_MONO;
				break;
			}
		}
	}
	break;

	case 14:
	{
		
		pal_system_read_ver_info(terminal_information);
		if (terminal_information[1] == 3) {
			switch (lcd_is_color()) {
			case true:
				deviceModel = DEVICE_MODEL_S58_COLOR;
				break;
			case false:
				deviceModel = DEVICE_MODEL_S58_MONO;
				break;
			}
		}
	}
	break;

	default:
	{
		deviceModel = DEVICE_MODEL_UNKNOWN;
	}
	break;
	}
	//=========================================================================================================================
	(void)font_init();
	screen_arabic_font_initialize();
	printer_arabic_font_initialize();
	//=========================================================================================================================
	if (deviceModel == DEVICE_MODEL_UNKNOWN ) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("دستگاه ناشناخته", "Unknown terminal"));
		return 0;
	}
	return 1;
	//=========================================================================================================================
}
int terminal_config_load_config() {
	char minimum_amount_to_print[12 + 1] = { 0 };

	hps_zero_obj(terminalConfig);
	if (!terminalconfig_load_file()) {
		LOG_INFO(LOG_MOD_CONFIG, "Stored terminal configuration unavailable; loading defaults");
		hps_cstr_format(minimum_amount_to_print, sizeof(minimum_amount_to_print), "%d", MINIMUM_AMOUNT_TO_PRINT);

		terminal_config_set_default_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_DARK_BLUE));
		terminal_config_set_default_back_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_WHITE));

		// bool bRes;
		switch (deviceModel) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			terminal_config_set_paper_reciept_high_light_status(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);
			break;

		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S58_MONO:
			terminal_config_set_paper_reciept_high_light_status(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF);
			break;
		}


		terminal_config_set_key_beep_status(false);
		terminalConfig.sleep_status = true;
		terminalConfig.two_line_status = false;
		terminalConfig.receipt_sign_status = false;
		terminalConfig.receipt_sign_lines = 12;
		terminal_config_set_auto_change_connection_type_status(false);
		terminalConfig.merchant_password = 0;

		terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
		terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
		//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
		terminal_config_set_minimum_amount_for_print(minimum_amount_to_print);
		terminal_config_set_shift_status(false);
		//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
		//terminalConfig.printStatusForLargerThan50000Rials = true;


		//terminalConfig.settingsOfPaperReciept.customer = SETTINGS_OF_PAPER_RECIEPT_IS_PRINTING;
		//v2.2.30-PF990624
		terminalConfig.options.pinpad.pin_entry_mode = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
		terminalConfig.options.pinpad.magstripe_enabled = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;//0x01;
		terminalConfig.options.pinpad.pin_entry_on_both_devices = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;

		switch (deviceModel) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			terminalConfig.options.display.compact_mode = 0;
			break;
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S58_MONO:
			terminalConfig.options.display.compact_mode = 1;
			break;
		}


		//Bootup Default PCPOS Settings
		//DEBUG("Bootup");
		terminalConfig.pc_pos_connection_type = PC_POS_CONNECTION_TYPE_IS_SERIAL;
		terminalConfig.u_ecr_port = COM_USB;
		terminalConfig.pc_pos_status = false;
		terminalConfig.external_device = _MI2_ECR_EXT_DEVICE_TYPE_KICCC;
		hps_cstr_copy_unbounded(stxPCPOS, "02");
		terminal_config_save_file();
		//=========================================================================================================================
		switch (deviceModel) {
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		{
			terminal_config_set_connection_type(CONNECTION_TYPE_LAN);
			terminal_config_set_ssl_status(false);
			terminalConfig.netSetting.hdlc.baudrate = 0;
			//DEBUGDWORD(terminalConfig.hdlc.baudrate);
			hps_cstr_copy_unbounded(m_managementCenter.management_code, "0");

		}
		break;
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
		{
			terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
			terminal_config_set_ssl_status(false);
			hps_cstr_copy_unbounded(terminalConfig.netSetting.gprs.apn, "KICCC");
			terminalConfig.netSetting.wifi.dhcp_flag = DHCP_IP;
		}
		break;
		}
		hps_cstr_copy_unbounded(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255");
		terminal_config_set_ssl_status(false);
		//=========================================================================================================================

		//terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID , true);
		//if (*terminalConfig.businessId.main.merchant.id == '\0') {
		if (terminal_config_get_main_merchant_id()== NULL) {
			terminalConfig.supportSetting.static_password = 1356;
			terminalConfig.merchant_password = 0;
			terminal_config_set_key_beep_status(false);
			terminalConfig.two_line_status = false;
			terminalConfig.receipt_sign_status = false;
			terminalConfig.receipt_sign_lines = 12;
			terminalConfig.sleep_status = true;
			terminal_config_set_auto_change_connection_type_status(false);
			terminal_config_set_shift_printing_status(false);
			hps_cstr_copy_unbounded(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255");
			terminal_config_set_ssl_status(false);
			terminalConfig.pc_pos_status = false;
			terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
			terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
			terminal_config_set_minimum_amount_for_print(minimum_amount_to_print);
			terminal_config_set_shift_status(false);
			//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			hps_cstr_copy_unbounded(terminalConfig.netSetting.gprs.apn, "KICCC");
			hps_cstr_copy_unbounded(terminalConfig.netSetting.gprs.host_ip, SERVER_IP_CSTR);
			terminalConfig.netSetting.gprs.host_port = SERVER_PORT_U16;
			hps_cstr_copy_unbounded(terminalConfig.netSetting.lan.host_ip, SERVER_IP_CSTR);
			terminalConfig.netSetting.lan.host_port = SERVER_PORT_U16;
			terminal_config_save_file();
		}
		else {
			if (terminalConfig.menu_status[8] == 1) {
				management_center m = m_managementCenter;//V2.3.61
				terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminal_config_save_file();//V2.3.61

				//terminalConfig.menuStatus[8] = 0;

			}
		}
	}
	else {
		LOG_INFO(LOG_MOD_CONFIG, "Stored terminal configuration loaded");
		terminal_load_management();
	}
	//===========================================================================================================================================
	terminal_config_set_test_key("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
	if (hps_cstr_length(terminalConfig.transactionSetting.pin_block_key) == 0) {
		terminal_config_set_pin_block_key("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
	}
	if (hps_cstr_length(terminalConfig.transactionSetting.mac_key) == 0) {
		terminal_config_set_mac_key("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
	}
	if (hps_cstr_length(terminalConfig.transactionSetting.data_key) == 0) {
		terminal_config_set_data_key("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
	}
	if (hps_cstr_length(terminalConfig.netSetting.gprs.host_ip) == 0) {
		hps_cstr_copy_unbounded(terminalConfig.netSetting.gprs.host_ip, SERVER_IP_CSTR);
		terminalConfig.netSetting.gprs.host_port = SERVER_PORT_U16;
	}
	if (hps_cstr_length(terminalConfig.netSetting.lan.host_ip) == 0) {
		hps_cstr_copy_unbounded(terminalConfig.netSetting.lan.host_ip, SERVER_IP_CSTR);
		terminalConfig.netSetting.lan.host_port = SERVER_PORT_U16;
	}
	lang_set((app_lang_t)terminalConfig.options.display.language);
	//===========================================================================================================================================
	return 0;
}
//=================================================================================================================================
//=================================================================================================================================
void terminal_config_load_all_shifts() {

	int i;
	bool main_loaded = false;
	unsigned sub_loaded = 0;
	(void)main_loaded;
	{
		hps_zero_obj(mainShift);

		for (i = 0; i < terminal_config_get_total_sub_length_business_id(); i++) {
			hps_zero_obj(subShift[i]);
		}
	}
	{
		Shift* pShift;
		pShift = terminal_config_get_merchant_current_shift(terminal_config_get_main_terminal_id());
		if (pShift && (fexist((char*)terminal_config_get_merchant_shifts_file_name(terminal_config_get_main_terminal_id())) != -1)) {
			main_loaded = merchant_load_current_shift_v2(terminal_config_get_main_terminal_id());
		}

		for (i = 0; i < terminal_config_get_sub_length_business_id()/*terminalConfig_getTotalSubLengthBusinessId()*/; i++) {
			pShift = terminal_config_get_merchant_current_shift(terminal_config_get_sub_terminal_id(i));
			if (pShift && (fexist((char*)terminal_config_get_merchant_shifts_file_name(terminal_config_get_sub_terminal_id(i))) != -1)) {
				if (merchant_load_current_shift_v2(terminal_config_get_sub_terminal_id(i))) {
					++sub_loaded;
				}
			}
		}
	}
	LOG_DBG(LOG_MOD_CONFIG, "Shift load complete: main_loaded=%d sub_loaded=%u sub_configured=%d",
	        (int)main_loaded, sub_loaded, (int)terminal_config_get_sub_length_business_id());
}
//=================================================================================================================================

void terminal_config_set_special_tpdu_status(unsigned char special_tpdu_status) {
	terminalConfig.transactionSetting.special_tpdu_status = special_tpdu_status;
}
unsigned char terminal_config_get_special_tpdu_status() {
	return terminalConfig.transactionSetting.special_tpdu_status;
}
unsigned char terminal_config_get_customer_reciept_status() {
	return terminalConfig.options.receipts.customer_mode;
}
void terminal_config_set_customer_reciept_status(unsigned char customerRecieptStatus) {
	terminalConfig.options.receipts.customer_mode = customerRecieptStatus;
}

unsigned char terminal_config_get_merchant_reciept_status() {
	return terminalConfig.options.receipts.merchant_mode;
}
void terminal_config_set_merchant_reciept_status(unsigned char merchant_reciept_status) {
	terminalConfig.options.receipts.merchant_mode = merchant_reciept_status;
}

unsigned char terminal_config_get_bill_reciept_status() {
	return terminalConfig.options.receipts.bill_mode;
}
void terminal_config_set_bill_reciept_status(unsigned char bill_reciept_status) {
	terminalConfig.options.receipts.bill_mode = bill_reciept_status;
}

unsigned char terminal_config_get_paper_reciept_high_light_status() {
	return terminalConfig.reciept_paper_high_light_status;
}
void terminal_config_set_paper_reciept_high_light_status(unsigned char paper_reciept_high_light_status) {
	 terminalConfig.reciept_paper_high_light_status = paper_reciept_high_light_status;
}

unsigned char terminal_config_get_shift_printing_status() {
	return terminalConfig.shift_printing_status;
}
void terminal_config_set_shift_printing_status(unsigned char shift_printing_status) {
	terminalConfig.shift_printing_status = shift_printing_status;
}

unsigned char terminal_config_get_key_beep_status() {
	return terminalConfig.key_beep_status;
}
void terminal_config_set_key_beep_status(unsigned char key_beep_status) {
	terminalConfig.key_beep_status = key_beep_status;
}

unsigned char terminal_config_get_auto_change_connection_type_status() {
	return terminalConfig.netSetting.auto_change_connection_type_status;
}
void terminal_config_set_auto_change_connection_type_status(unsigned char auto_change_connection_type_status) {
	terminalConfig.netSetting.auto_change_connection_type_status = auto_change_connection_type_status;
}

unsigned char terminal_config_get_connection_type() {
	return terminalConfig.netSetting.connectionType;
}
void terminal_config_set_connection_type(unsigned char connectionType) {
	terminalConfig.netSetting.connectionType = connectionType;
}

unsigned char terminal_config_get_ssl_status() {
	return terminalConfig.netSetting.ssl_status;
}
void terminal_config_set_ssl_status(unsigned char ssl_status) {
	terminalConfig.netSetting.ssl_status = ssl_status;
}


int terminal_config_set_pin_block_key(char* inputPinBlockKey) {
	if (inputPinBlockKey == NULL) {
		return -1;
	}
	hps_cstr_copy_unbounded(terminalConfig.transactionSetting.pin_block_key, inputPinBlockKey);
	//string_copy(terminalConfig.transactionSetting.pinBlockKey, ARRAY_LENGTH(terminalConfig.transactionSetting.pinBlockKey), inputPinBlockKey);
	return 0;
}
int terminal_config_get_pin_block_key(char* outputPinBlockKey, int output_pin_block_key_total_length) {
	if (outputPinBlockKey == NULL) {
		return -1;
	}
	if (string_length(terminalConfig.transactionSetting.pin_block_key) > output_pin_block_key_total_length - 1) {
		return -2;
	}
	string_copy(outputPinBlockKey, output_pin_block_key_total_length, terminalConfig.transactionSetting.pin_block_key);
	return 0;
}


int terminal_config_set_mac_key(char* inputMacKey) {
	if (inputMacKey == NULL) {
		return -1;
	}
	hps_cstr_copy_unbounded(terminalConfig.transactionSetting.mac_key, inputMacKey);
	//string_copy(terminalConfig.transactionSetting.macKey, ARRAY_LENGTH(terminalConfig.transactionSetting.macKey), inputMacKey);
	return 0;
}
int terminal_config_get_mac_key(char* outputMacKey, int output_mac_key_total_length) {
	if (outputMacKey == NULL) {
		return -1;
	}
	if (string_length(terminalConfig.transactionSetting.mac_key) > output_mac_key_total_length - 1) {
		return -2;
	}
	string_copy(outputMacKey, output_mac_key_total_length, terminalConfig.transactionSetting.mac_key);
	return 0;
}
int terminal_config_set_data_key(char* inputDataKey) {
	if (inputDataKey == NULL) return -1;
	hps_cstr_copy_padded(terminalConfig.transactionSetting.data_key, inputDataKey, 32);
	terminalConfig.transactionSetting.data_key[32] = '\0';
	return 0;
}
int terminal_config_get_data_key(char* outputDataKey, int output_data_key_total_length) {
	if (outputDataKey == NULL) return -1;
	if (string_length(terminalConfig.transactionSetting.data_key) > output_data_key_total_length - 1) return -2;
	string_copy(outputDataKey, output_data_key_total_length, terminalConfig.transactionSetting.data_key);
	return 0;
}
int terminal_config_set_test_key(char* inputTestKey) {
	if (inputTestKey == NULL) return -1;
	hps_cstr_copy_padded(terminalConfig.transactionSetting.testKey, inputTestKey, 32);
	terminalConfig.transactionSetting.testKey[32] = '\0';
	return 0;
}
int terminal_config_get_test_key(char* outputTestKey, int output_test_key_total_length) {
	if (outputTestKey == NULL) return -1;
	if (string_length(terminalConfig.transactionSetting.testKey) > output_test_key_total_length - 1) return -2;
	string_copy(outputTestKey, output_test_key_total_length, terminalConfig.transactionSetting.testKey);
	return 0;
}
void terminal_config_set_default_back_ground_color(unsigned int default_back_ground_color) {
	terminalConfig.default_back_ground_color = default_back_ground_color;
}
void terminal_config_set_default_fore_ground_color(unsigned int default_fore_ground_color) {
	terminalConfig.default_fore_ground_color = default_fore_ground_color;
}
unsigned int terminal_config_get_default_back_ground_color() {
	return terminalConfig.default_back_ground_color;
}
unsigned int terminal_config_get_default_fore_ground_color() {
	return terminalConfig.default_fore_ground_color;
}
//===============================================================================================================================================
void terminal_config_resume_current_pc_pos_status(void) {}
//===============================================================================================================================================
void terminal_config_reset_main_terminal_id() {
	business_id_reset_terminal_id(&terminalConfig.businessId.main);
}
void terminal_config_reset_main_merchant_id() {
	business_id_reset_merchant_id(&terminalConfig.businessId.main);
}
void terminal_config_reset_main_merchant_name() {
	business_id_reset_merchant_name(&terminalConfig.businessId.main);
}
void terminal_config_reset_main_merchant_address() {
	business_id_reset_merchant_address(&terminalConfig.businessId.main);
}
void terminal_config_reset_main_merchant_phone_number() {
	business_id_reset_merchant_phone_number(&terminalConfig.businessId.main);
}
void terminal_config_reset_main_merchant_postal_code() {
	business_id_reset_merchant_postal_code(&terminalConfig.businessId.main);
}
void terminal_config_reset_main_business_id() {
	terminal_config_reset_main_terminal_id();
	terminal_config_reset_main_merchant_id();
	terminal_config_reset_main_merchant_name();
	terminal_config_reset_main_merchant_address();
	terminal_config_reset_main_merchant_phone_number();
	terminal_config_reset_main_merchant_postal_code();
}
//===============================================================================================================================================
void terminal_config_reset_charge_terminal_id() {
	business_id_reset_terminal_id(&terminalConfig.businessId.charge);
}
void terminal_config_reset_charge_merchant_id() {
	business_id_reset_merchant_id(&terminalConfig.businessId.charge);
}
void terminal_config_reset_charge_merchant_name() {
	business_id_reset_merchant_name(&terminalConfig.businessId.charge);
}
void terminal_config_reset_charge_merchant_address() {
	business_id_reset_merchant_address(&terminalConfig.businessId.charge);
}
void terminal_config_reset_charge_merchant_phone_number() {
	business_id_reset_merchant_phone_number(&terminalConfig.businessId.charge);
}
void terminal_config_reset_charge_merchant_postal_code() {
	business_id_reset_merchant_postal_code(&terminalConfig.businessId.charge);
}
void terminal_config_reset_charge_business_id() {
	terminal_config_reset_charge_terminal_id();
	terminal_config_reset_charge_merchant_id();
	terminal_config_reset_charge_merchant_name();
	terminal_config_reset_charge_merchant_address();
	terminal_config_reset_charge_merchant_phone_number();
	terminal_config_reset_charge_merchant_postal_code();
}
//===============================================================================================================================================
void terminal_config_reset_sub_terminal_id(int index) {
	business_id_reset_terminal_id(&terminalConfig.businessId.sub[index]);
}
void terminal_config_reset_sub_merchant_id(int index) {
	business_id_reset_merchant_id(&terminalConfig.businessId.sub[index]);
}
void terminal_config_reset_sub_merchant_name(int index) {
	business_id_reset_merchant_name(&terminalConfig.businessId.sub[index]);
}
void terminal_config_reset_sub_merchant_address(int index) {
	business_id_reset_merchant_address(&terminalConfig.businessId.sub[index]);
}
void terminal_config_reset_sub_merchant_phone_number(int index) {
	business_id_reset_merchant_phone_number(&terminalConfig.businessId.sub[index]);
}
void terminal_config_reset_sub_merchant_postal_code(int index) {
	business_id_reset_merchant_postal_code(&terminalConfig.businessId.sub[index]);
}
void terminal_config_reset_sub_business_id(int index) {
	terminal_config_reset_sub_terminal_id(index);
	terminal_config_reset_sub_merchant_id(index);
	terminal_config_reset_sub_merchant_name(index);
	terminal_config_reset_sub_merchant_address(index);
	terminal_config_reset_sub_merchant_phone_number(index);
	terminal_config_reset_sub_merchant_postal_code(index);
}
void terminal_config_reset_all_sub_business_id() {
	int i;
	for (i = 0; i < terminal_config_get_total_sub_length_business_id(); i++) {
		terminal_config_reset_sub_business_id(i);
	}
}
//===============================================================================================================================================
char* terminal_config_get_main_terminal_id() {
	return business_id_get_terminal_id(&terminalConfig.businessId.main);
}
char* terminal_config_get_main_merchant_id() {
	return business_id_get_merchant_id(&terminalConfig.businessId.main);
}
char* terminal_config_get_main_merchant_name() {
	return business_id_get_merchant_name(&terminalConfig.businessId.main);
}
char* terminal_config_get_main_merchant_address() {
	return business_id_get_merchant_address(&terminalConfig.businessId.main);
}
char* terminal_config_get_main_merchant_phone_number() {
	return business_id_get_merchant_phone_number(&terminalConfig.businessId.main);
}
char* terminal_config_get_main_merchant_postal_code() {
	return business_id_get_merchant_postal_code(&terminalConfig.businessId.main);
}
//===============================================================================================================================================
void terminal_config_set_main_terminal_id(char* terminalId) {
	business_id_set_terminal_id(&terminalConfig.businessId.main, terminalId);
}
void terminal_config_set_main_merchant_id(char* merchantId) {
	business_id_set_merchant_id(&terminalConfig.businessId.main, merchantId);
}
void terminal_config_set_main_merchant_name(char* merchant_name) {
	business_id_set_merchant_name(&terminalConfig.businessId.main, merchant_name);
}
void terminal_config_set_main_merchant_address(char* merchant_address) {
	business_id_set_merchant_address(&terminalConfig.businessId.main, merchant_address);
}
void terminal_config_set_main_merchant_phone_number(char* merchant_phone_number) {
	 business_id_set_merchant_phone_number(&terminalConfig.businessId.main,merchant_phone_number);
}
void terminal_config_set_main_merchant_postal_code(char* merchant_postal_code) {
	business_id_set_merchant_postal_code(&terminalConfig.businessId.main, merchant_postal_code);
}
//===============================================================================================================================================
char* terminal_config_get_charge_terminal_id() {
	return business_id_get_terminal_id(&terminalConfig.businessId.charge);
}
char* terminal_config_get_charge_merchant_id() {
	return business_id_get_merchant_id(&terminalConfig.businessId.charge);
}
char* terminal_config_get_charge_merchant_name() {
	return business_id_get_merchant_name(&terminalConfig.businessId.charge);
}
char* terminal_config_get_charge_merchant_address() {
	return business_id_get_merchant_address(&terminalConfig.businessId.charge);
}
char* terminal_config_get_charge_merchant_phone_number() {
	return business_id_get_merchant_phone_number(&terminalConfig.businessId.charge);
}
char* terminal_config_get_charge_merchant_postal_code() {
	return business_id_get_merchant_postal_code(&terminalConfig.businessId.charge);
}
//===============================================================================================================================================
void terminal_config_set_charge_terminal_id(char* terminalId) {
	business_id_set_terminal_id(&terminalConfig.businessId.charge, terminalId);
}
void terminal_config_set_charge_merchant_id(char* merchantId) {
	business_id_set_merchant_id(&terminalConfig.businessId.charge, merchantId);
}
void terminal_config_set_charge_merchant_name(char* merchant_name) {
	business_id_set_merchant_name(&terminalConfig.businessId.charge, merchant_name);
}
void terminal_config_set_charge_merchant_address(char* merchant_address) {
	business_id_set_merchant_address(&terminalConfig.businessId.charge, merchant_address);
}
void terminal_config_set_charge_merchant_phone_number(char* merchant_phone_number) {
	business_id_set_merchant_phone_number(&terminalConfig.businessId.charge, merchant_phone_number);
}
void terminal_config_set_charge_merchant_postal_code(char* merchant_postal_code) {
	 business_id_set_merchant_postal_code(&terminalConfig.businessId.charge, merchant_postal_code);
}
//===============================================================================================================================================
int terminal_config_get_total_sub_length_business_id() {
	return (int)ARRAY_LENGTH(terminalConfig.businessId.sub);
}
//===============================================================================================================================================
int terminal_config_get_sub_length_business_id() {
	return terminalConfig.businessId.sub_length;
}
char* terminal_config_get_sub_terminal_id(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_terminal_id(&terminalConfig.businessId.sub[index]);
}
char* terminal_config_get_sub_merchant_id(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_id(&terminalConfig.businessId.sub[index]);
}
char* terminal_config_get_sub_merchant_name(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_name(&terminalConfig.businessId.sub[index]);
}
char* terminal_config_get_sub_merchant_address(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_address(&terminalConfig.businessId.sub[index]);
}
char* terminal_config_get_sub_merchant_phone_number(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_phone_number(&terminalConfig.businessId.sub[index]);
}
char* terminal_config_get_sub_merchant_postal_code(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_postal_code(&terminalConfig.businessId.sub[index]);
}
//===============================================================================================================================================
void terminal_config_set_sub_length_business_id(int sub_length) {
	terminalConfig.businessId.sub_length = sub_length;
}
void terminal_config_set_sub_terminal_id(char* terminalId, int index) {
	if (!terminalId)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	business_id_set_terminal_id(&terminalConfig.businessId.sub[index], terminalId);
}
void terminal_config_set_sub_merchant_id(char* merchantId,int index) {
	if (!merchantId)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_id(&terminalConfig.businessId.sub[index], merchantId);
}
void terminal_config_set_sub_merchant_name(char* merchant_name, int index) {
	if (!merchant_name)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_name(&terminalConfig.businessId.sub[index], merchant_name);
}
void terminal_config_set_sub_merchant_address(char* merchant_address,int index) {
	if (!merchant_address)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_address(&terminalConfig.businessId.sub[index],merchant_address);
}
void terminal_config_set_sub_merchant_phone_number(char* merchant_phone_number, int index) {
	if (!merchant_phone_number)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_phone_number(&terminalConfig.businessId.sub[index], merchant_phone_number);
}
void terminal_config_set_sub_merchant_postal_code(char* merchant_postal_code, int index) {
	if (!merchant_postal_code)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_postal_code(&terminalConfig.businessId.sub[index], merchant_postal_code);
}
//===============================================================================================================================================
char* terminal_config_to_string_main_business_id(char* output_string) {
	return business_id_to_string(&terminalConfig.businessId.main, output_string);
}
char* terminal_config_to_string_charge_business_id(char* output_string) {
	return business_id_to_string(&terminalConfig.businessId.charge, output_string);
}
char* terminal_config_to_string_sub_business_id(char* output_string, int index) {
	return business_id_to_string(&terminalConfig.businessId.sub[index], output_string);
}
//===============================================================================================================================================
int terminal_config_get_current_main_and_sub_business_id(BusinessId outputBusinessId[], int *output_business_id_length) {
	bool finished_business_id_status = false;
	int i = 0;
	for (i = 0; i < (1 /*Main*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT); i++) {
		LOG_DBG(LOG_MOD_CONFIG, "i: %d", (int)(i));
		switch (i) {
		case 0:
		{
			if (terminal_config_get_main_terminal_id()) {
				LOG_DBG(LOG_MOD_CONFIG, "terminalConfig_getMainTerminalId(): %s", (const char*)(terminal_config_get_main_terminal_id()));
				LOG_DBG(LOG_MOD_CONFIG, "terminalConfig_getMainMerchantId(): %s", (const char*)(terminal_config_get_main_merchant_id()));
				business_id_set_terminal_id(&outputBusinessId[i], terminal_config_get_main_terminal_id());
				business_id_set_merchant_id(&outputBusinessId[i], terminal_config_get_main_merchant_id());
				business_id_set_merchant_name(&outputBusinessId[i], terminal_config_get_main_merchant_name());
				business_id_set_merchant_address(&outputBusinessId[i], terminal_config_get_main_merchant_address());
				business_id_set_merchant_phone_number(&outputBusinessId[i], terminal_config_get_main_merchant_phone_number());
				business_id_set_merchant_postal_code(&outputBusinessId[i], terminal_config_get_main_merchant_postal_code());
				LOG_DBG(LOG_MOD_CONFIG, "businessId_getTerminalId(%d): %s", (int)(i), (const char*)(business_id_get_terminal_id(&outputBusinessId[i])));
				LOG_DBG(LOG_MOD_CONFIG, "businessId_getMerchantId(%d): %s", (int)(i), (const char*)(business_id_get_merchant_id(&outputBusinessId[i])));
			}
			else {
				finished_business_id_status = true;
			}
		}
		break;
		default:
		{
			if (terminal_config_get_sub_terminal_id(i - 1)) {
				LOG_DBG(LOG_MOD_CONFIG, "terminalConfig_getSubTerminalId(%d): %s", (int)(i - 1), (const char*)(terminal_config_get_sub_terminal_id(i - 1)));
				LOG_DBG(LOG_MOD_CONFIG, "terminalConfig_getSubMerchantId(%d): %s", (int)(i - 1), (const char*)(terminal_config_get_sub_merchant_id(i - 1)));
				business_id_set_terminal_id(&outputBusinessId[i], terminal_config_get_sub_terminal_id(i - 1));
				business_id_set_merchant_id(&outputBusinessId[i], terminal_config_get_sub_merchant_id(i - 1));
				business_id_set_merchant_name(&outputBusinessId[i], terminal_config_get_sub_merchant_name(i - 1));
				business_id_set_merchant_address(&outputBusinessId[i], terminal_config_get_sub_merchant_address(i - 1));
				business_id_set_merchant_phone_number(&outputBusinessId[i], terminal_config_get_sub_merchant_phone_number(i - 1));
				business_id_set_merchant_postal_code(&outputBusinessId[i], terminal_config_get_sub_merchant_postal_code(i - 1));
				LOG_DBG(LOG_MOD_CONFIG, "businessId_getTerminalId(%d): %s", (int)(i), (const char*)(business_id_get_terminal_id(&outputBusinessId[i])));
				LOG_DBG(LOG_MOD_CONFIG, "businessId_getMerchantId(%d): %s", (int)(i), (const char*)(business_id_get_merchant_id(&outputBusinessId[i])));
			}
			else {
				finished_business_id_status = true;
			}
		}
		break;
		}

		LOG_DBG(LOG_MOD_CONFIG, "-------------------------------------------------------------------");
		if (finished_business_id_status == true) {
			break;
		}
	}
	*output_business_id_length = i;
	return i;
}
//===============================================================================================================================================
void terminal_config_set_model(unsigned char model) {
	harware_specification_set_model(&terminalConfig.hardwareSpecification, model);
}
unsigned char terminal_config_get_model() {
	return harware_specification_get_model(&terminalConfig.hardwareSpecification);
}
//===============================================================================================================================================
void terminal_config_set_printer_module(unsigned char printer_module) {
	harware_specification_set_printer_module(&terminalConfig.hardwareSpecification, printer_module);
}
unsigned char terminal_config_get_printer_module() {
	return harware_specification_get_printer_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_printer_module() {
	return (harware_specification_get_printer_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_modem_module(unsigned char modem_module) {
	harware_specification_set_modem_module(&terminalConfig.hardwareSpecification, modem_module);
}
char* terminal_config_get_modem_module() {
	return harware_specification_get_modem_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_modem_module() {
	return (harware_specification_get_modem_module(&terminalConfig.hardwareSpecification) != NULL);
}
void terminal_config_set_modem_highest_synchronization_baudrate(unsigned char modem_highest_synchronization_baudrate) {
	harware_specification_set_modem_highest_synchronization_baudrate(&terminalConfig.hardwareSpecification, modem_highest_synchronization_baudrate);
}
unsigned char terminal_config_get_modem_highest_synchronization_baudrate() {
	return harware_specification_get_modem_highest_synchronization_baudrate(&terminalConfig.hardwareSpecification);
}
void terminal_config_set_modem_highest_asynchronization_baudrate(unsigned char modem_highest_asynchronization_baudrate) {
	harware_specification_set_modem_highest_asynchronization_baudrate(&terminalConfig.hardwareSpecification, modem_highest_asynchronization_baudrate);
}
unsigned char terminal_config_get_modem_highest_asynchronization_baudrate() {
	return harware_specification_get_modem_highest_asynchronization_baudrate(&terminalConfig.hardwareSpecification);
}
//===============================================================================================================================================
void terminal_config_set_pci_module(unsigned char pci_module) {
	harware_specification_set_pci_module(&terminalConfig.hardwareSpecification, pci_module);
}
unsigned char terminal_config_get_pci_module() {
	return harware_specification_get_pci_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_pci_module() {
	return (harware_specification_get_pci_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_usb_host_interface(unsigned char usb_host_interface) {
	harware_specification_set_usb_host_interface(&terminalConfig.hardwareSpecification, usb_host_interface);
}
unsigned char terminal_config_get_usb_host_interface() {
	return harware_specification_get_usb_host_interface(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_usb_host_interface() {
	return (harware_specification_get_usb_host_interface(&terminalConfig.hardwareSpecification)!=0);
}
//===============================================================================================================================================
void terminal_config_set_usb_device_interface(unsigned char usb_device_interface) {
	harware_specification_set_usb_device_interface(&terminalConfig.hardwareSpecification, usb_device_interface);
}
unsigned char terminal_config_get_usb_device_interface() {
	return harware_specification_get_usb_device_interface(&terminalConfig.hardwareSpecification);
}
//===============================================================================================================================================
void terminal_config_set_lan_module(unsigned char lan_module) {
	harware_specification_set_lan_module(&terminalConfig.hardwareSpecification, lan_module);
}
unsigned char terminal_config_get_lan_module() {
	return harware_specification_get_lan_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_lan_module() {
	return (harware_specification_get_lan_module(&terminalConfig.hardwareSpecification)!=0);
}
//===============================================================================================================================================
void terminal_config_set_gprs_module(unsigned char gprs_module) {
	harware_specification_set_gprs_module(&terminalConfig.hardwareSpecification, gprs_module);
}
unsigned char terminal_config_get_gprs_module() {
	return harware_specification_get_gprs_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_gprs_module() {
	return (harware_specification_get_gprs_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_cdma_module(unsigned char cdma_module) {
	harware_specification_set_cdma_module(&terminalConfig.hardwareSpecification, cdma_module);
}
unsigned char terminal_config_get_cdma_module() {
	return harware_specification_get_cdma_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_cdma_module() {
	return (harware_specification_get_cdma_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_wifi_module(unsigned char wifi_module) {
	harware_specification_set_wifi_module(&terminalConfig.hardwareSpecification, wifi_module);
}
unsigned char terminal_config_get_wifi_module() {
	return harware_specification_get_wifi_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_wifi_module() {
	return (harware_specification_get_wifi_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_picc_reader_module(unsigned char picc_reader_module) {
	harware_specification_set_picc_reader_module(&terminalConfig.hardwareSpecification, picc_reader_module);
}
unsigned char terminal_config_get_picc_reader_module() {
	return harware_specification_get_picc_reader_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_picc_reader_module() {
	return (harware_specification_get_picc_reader_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_chinese_font_library(unsigned char chinese_font_library) {
	harware_specification_set_chinese_font_library(&terminalConfig.hardwareSpecification, chinese_font_library);
}
unsigned char terminal_config_get_chinese_font_library() {
	return harware_specification_get_chinese_font_library(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_chinese_font_library() {
	return (harware_specification_get_chinese_font_library(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_version_information_of_font_library(unsigned char version_information_of_font_library) {
	harware_specification_set_version_information_of_font_library(&terminalConfig.hardwareSpecification, version_information_of_font_library);
}
unsigned char terminal_config_get_version_information_of_font_library() {
	return harware_specification_get_version_information_of_font_library(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_version_information_of_font_library() {
	return (harware_specification_get_version_information_of_font_library(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_icc_reader_module(unsigned char icc_reader_module) {
	harware_specification_set_icc_reader_module(&terminalConfig.hardwareSpecification, icc_reader_module);
}
unsigned char terminal_config_get_icc_reader_module() {
	return harware_specification_get_icc_reader_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_icc_reader_module() {
	return (harware_specification_get_icc_reader_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_magnetic_reader_module(unsigned char magnetic_reader_module) {
	harware_specification_set_magnetic_reader_module(&terminalConfig.hardwareSpecification, magnetic_reader_module);
}
unsigned char terminal_config_get_magnetic_reader_module() {
	return harware_specification_get_magnetic_reader_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_magnetic_reader_module() {
	return (harware_specification_get_magnetic_reader_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_tilt_sensor_module(unsigned char tilt_sensor_module) {
	harware_specification_set_tilt_sensor_module(&terminalConfig.hardwareSpecification, tilt_sensor_module);
}
unsigned char terminal_config_get_tilt_sensor_module() {
	return harware_specification_get_tilt_sensor_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_tilt_sensor_module() {
	return (harware_specification_get_tilt_sensor_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_wcdma_module(unsigned char wcdma_module) {
	harware_specification_set_wcdma_module(&terminalConfig.hardwareSpecification, wcdma_module);
}
unsigned char terminal_config_get_wcdma_module() {
	return harware_specification_get_wcdma_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_wcdma_module() {
	return (harware_specification_get_wcdma_module(&terminalConfig.hardwareSpecification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_touch_screen_module(unsigned char touch_screen_module) {
	harware_specification_set_touch_screen_module(&terminalConfig.hardwareSpecification, touch_screen_module);
}
unsigned char terminal_config_get_touch_screen_module() {
	return harware_specification_get_touch_screen_module(&terminalConfig.hardwareSpecification);
}
unsigned char terminal_config_has_touch_screen_module() {
	return (harware_specification_get_touch_screen_module(&terminalConfig.hardwareSpecification) & /*0b00000001*/0x01);
}
unsigned char terminal_config_has_monitor_plus_screen_module() {
	return (harware_specification_get_touch_screen_module(&terminalConfig.hardwareSpecification) & /*0b00000010*/0x02);
}
//===============================================================================================================================================
void terminal_config_set_serial_number(char* serialNumber) {
	harware_specification_set_serial_number(&terminalConfig.hardwareSpecification, serialNumber);
}
 char* terminal_config_get_serial_number() {
	return harware_specification_get_serial_number(&terminalConfig.hardwareSpecification);
}
//===============================================================================================================================================






//===============================================================================================================================================
void terminal_config_initialize_hardware_specification() {

}

//===============================================================================================================================================

void terminal_config_set_minimum_amount_for_print(char* minimum_amount_for_print) {
	if (minimum_amount_for_print == NULL) {
		return;
	}
	hps_cstr_copy_unbounded(terminalConfig.minimum_amount_for_print, minimum_amount_for_print);
}
void terminal_config_get_minimum_amount_for_print(char* minimum_amount) {
	if (!terminalConfig.minimum_amount_for_print) {
		return;
	}
	hps_cstr_copy_unbounded(minimum_amount, terminalConfig.minimum_amount_for_print);
}


bool terminal_config_print_has_condition(Transaction* transaction) {
	//chech wheater the transaction has condition to print or not
	bool result = false;
	switch (transaction->c_iso_msg_type) {
	case isoSale:
	case isoSalewID:{
		uint64_t transaction_amount = string_convert_string_as_decimal_base_to_unsigned_long_long(transaction->amount);
		char minimum_amount[12 + 1] = { 0 };
		terminal_config_get_minimum_amount_for_print(minimum_amount);
		if (transaction_amount >= string_convert_string_as_decimal_base_to_unsigned_long_long(minimum_amount)) {
			result = true;
			LOG_MARK(LOG_MOD_CUSTOMER);
		}
		LOG_MARK(LOG_MOD_CUSTOMER);
	} break;
	default:
		LOG_MARK(LOG_MOD_CUSTOMER);
		break;
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "result: %s", string_boolalpha(result));
	return result;
}


//===============================================================================================================================================

void terminal_config_set_shift_status(bool shift_status) {
	terminalConfig.shift_status = shift_status;
}
bool terminal_config_get_shift_status() {
	return terminalConfig.shift_status;
}
void terminal_config_set_pos_id(char* pos_id) {
	if (!pos_id) {
		return;
	}
	hps_cstr_copy_unbounded(terminalConfig.pos_id, pos_id);
}
char* terminal_config_get_pos_id(void) {
	if (!terminalConfig.pos_id)
		return (char*)NULL;
	return terminalConfig.pos_id;
}
void terminal_config_reset_pos_id(void) {
	hps_memset(terminalConfig.pos_id, 0, sizeof(terminalConfig.pos_id));
}



const DateTime* terminal_config_get_local_date_time_to_connect_to_tms() {
	return &terminalConfig.localDateTimeToConnectToTms;
}
void terminal_config_set_local_date_time_to_connect_to_tms(const DateTime* const localDateTime) {
	if (!localDateTime)return;
	hps_copy_obj(terminalConfig.localDateTimeToConnectToTms, *localDateTime);
}
bool terminal_config_get_today_downloading_status() {
	return terminalConfig.today_downloading_status;
}
void terminal_config_set_today_downloading_status(bool today_downloading_status) {
	terminalConfig.today_downloading_status = today_downloading_status;
}
bool terminal_config_get_try_count() {
	return terminalConfig.tryCount;
}
void terminal_config_set_try_count(bool tryCount) {
	terminalConfig.tryCount = tryCount;
}


//==========================================================================================================================
void terminal_config_configuration_server_set_last_connection_date_time(const DateTime* const lastConnectionDateTime) {
	lastConnectionDateTime ?
		hps_copy_obj(terminalConfig.configuration_server.lastConnectionDateTime, *lastConnectionDateTime)
		:
		NULL;
}
const DateTime* terminal_config_configuration_server_get_last_connection_date_time() {
	return &terminalConfig.configuration_server.lastConnectionDateTime;
}
void terminal_config_configuration_server_set_need_to_connect_today(bool need_to_connect_today) {
	terminalConfig.configuration_server.need_to_connect_today = need_to_connect_today;
}
bool terminal_config_configuration_server_get_need_to_connect_today() {
	return terminalConfig.configuration_server.need_to_connect_today;
}
void terminal_config_configuration_server_set_today_try_count(uint8_t today_try_count) {
	terminalConfig.configuration_server.today_try_count = today_try_count;
}
uint8_t terminal_config_configuration_server_get_today_try_count() {
	return terminalConfig.configuration_server.today_try_count;
}
bool terminal_config_configuration_server_is_the_first_time() {
	DateTime dateTime1 = (*terminal_config_configuration_server_get_last_connection_date_time());
	DateTime dateTime2 = {0};
	hps_memset(&dateTime2, 0, sizeof(DateTime));
	bool result =(hps_cmp_obj(dateTime1, dateTime2) == 0);
	LOG_DBG(LOG_MOD_TMS, "result: %s", string_boolalpha(result));
	return result;
}
DateTime* terminal_config_configuration_server_set_only_time_based_on_serial_number_1(DateTime* const thisLocalDateTime, uint8_t* serialNumber) {
	if (!thisLocalDateTime || string_is_empty(serialNumber) || string_length(serialNumber) < 5 || !string_is_decimal(serialNumber + hps_cstr_length(serialNumber) - 5)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t _5_last_digits_of_serial_number[5 + 1];
	hps_cstr_copy_padded(_5_last_digits_of_serial_number, serialNumber + hps_cstr_length(serialNumber) - 5, 5);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hour_string[1 + 1] = { 0 };
	hps_cstr_copy_padded(hour_string, _5_last_digits_of_serial_number, sizeof(hour_string) - 1);
	uint8_t hour = hps_cstr_to_int(hour_string);
	(0 <= hour && hour <= 7) ? hour += 12 : NULL;
	date_time_set_hours(thisLocalDateTime, hour);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t minute_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(minute_string, _5_last_digits_of_serial_number + 1, sizeof(minute_string) - 1);
	uint8_t minute = hps_cstr_to_int(minute_string);
	date_time_set_minutes(thisLocalDateTime, minute);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t second_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(second_string, _5_last_digits_of_serial_number + 1 + 2, sizeof(second_string) - 1);
	uint8_t second = hps_cstr_to_int(second_string);
	date_time_set_second(thisLocalDateTime, second);
	//---------------------------------------------------------------------------------------------------------------------------------------
	//---------------------------------------------------------------------------------------------------------------------------------------
	return thisLocalDateTime;
}
DateTime* terminal_config_configuration_server_set_only_time_based_on_serial_number(DateTime* const thisLocalDateTime, uint8_t* serialNumber) {
	if (!thisLocalDateTime || !string_has_content(serialNumber) ||
		string_length(serialNumber) < 6 ||
		!string_is_decimal(serialNumber + hps_cstr_length(serialNumber) - 6)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//===============================================================================================================================
	//===============================================================================================================================
	uint8_t _6_last_digits_of_serial_number[6 + 1] = { 0 };
	hps_cstr_copy_padded(_6_last_digits_of_serial_number, serialNumber + hps_cstr_length(serialNumber) - 6,		6);
	//===============================================================================================================================
	uint8_t hour_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(hour_string, _6_last_digits_of_serial_number, sizeof(hour_string) - 1);
	uint8_t hour = hps_cstr_to_int(hour_string);
	//===============================================================================================================================
	uint8_t minute_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(minute_string, _6_last_digits_of_serial_number + 2,		sizeof(minute_string) - 1);
	uint8_t minute = hps_cstr_to_int(minute_string);
	//===============================================================================================================================
	uint8_t second_string[2 + 1] = { 0 };
	hps_cstr_copy_padded(second_string, _6_last_digits_of_serial_number + 2 + 2,		sizeof(second_string) - 1);
	uint8_t second = hps_cstr_to_int(second_string);
	//===============================================================================================================================
	if (0 <= second && second < 60) {
		second = (second % 60) + 0;
		minute += 0;
		LOG_MARK(LOG_MOD_CONFIG);
	}
	else if (60 <= second && second <= 99) {
		second = (second % 60);
		minute += 1;
		LOG_MARK(LOG_MOD_CONFIG);
	}
	//===============================================================================================================================
	if (0 <= minute && minute < 60) {
		minute = (minute % 60);
		hour += 0;
		LOG_MARK(LOG_MOD_CONFIG);
	}
	else if (60 <= minute && minute <= 99) {
		minute = (minute % 60);
		hour += 1;
		LOG_MARK(LOG_MOD_CONFIG);
	}
	//===============================================================================================================================
	if (0 <= hour && hour <= 23) {
		hour = (hour % 24);
		LOG_MARK(LOG_MOD_CONFIG);
	}
	else if (24 <= hour && hour <= 47) {
		hour = (hour % 24);
		LOG_MARK(LOG_MOD_CONFIG);
	}
	else if (48 <= hour && hour <= 71) {
		hour = (hour % 24);
		LOG_MARK(LOG_MOD_CONFIG);
	}
	else if (72 <= hour && hour <= 95) {
		hour = (hour % 24);
		LOG_MARK(LOG_MOD_CONFIG);
	}
	else if (96 <= hour && hour <= 99) {
		hour = (hour % 24);
		LOG_MARK(LOG_MOD_CONFIG);
	}
	//===============================================================================================================================
	if (0 <= hour && hour < 8) {
		hour += 8;
		LOG_MARK(LOG_MOD_CONFIG);
	}
	else if (8 <= hour && hour < 16) {
		// do nothing
		LOG_MARK(LOG_MOD_CONFIG);
	}
	else if (16 <= hour && hour < 24) {
		hour -= 8;
		LOG_MARK(LOG_MOD_CONFIG);
	}
	//===============================================================================================================================
	date_time_set_hours(thisLocalDateTime, hour);
	date_time_set_minutes(thisLocalDateTime, minute);
	date_time_set_second(thisLocalDateTime, second);
	//===============================================================================================================================

	//===============================================================================================================================

	return thisLocalDateTime;
}
bool terminal_config_configuration_server_if_it_is_need_it_should_be_set_date_time_1() {
	bool result = false;
	if (terminal_config_configuration_server_is_the_first_time()) {
		result = true;
		DateTime dt = { 0 };
		terminal_get_date_time(&dt);
		uint8_t serialNumber[32 + 1] = { 0 };
		pal_system_read_sn(serialNumber);
		terminal_config_configuration_server_set_only_time_based_on_serial_number(&dt, serialNumber);
		terminal_config_configuration_server_set_last_connection_date_time(&dt);
		//terminalConfig_setTodayDownloadingStatus(true);
		//terminalConfig_setTryCount(3);
		terminal_config_save_file();
	}
	return result;
}
bool terminal_config_configuration_server_if_it_is_need_it_should_be_set_date_time() {
	bool result = false;
	if (terminal_config_configuration_server_is_the_first_time() || (!terminal_has_business_id())) {
		result = true;
		DateTime currentDateTime = { 0 };
		terminal_get_date_time(&currentDateTime);
		uint8_t serialNumber[32 + 1] = { 0 };
		pal_system_read_sn(serialNumber);
		terminal_config_configuration_server_set_only_time_based_on_serial_number(&currentDateTime, serialNumber);
		terminal_config_configuration_server_set_last_connection_date_time(&currentDateTime);
		//terminalConfig_setTodayDownloadingStatus(true);
		//terminalConfig_setTryCount(3);
		terminal_config_save_file();
	}
	return result;
}

bool terminal_config_configuration_server_set_next_date_time_to_schedule() {
	DateTime nextDateTime = { 0 };
	terminal_get_date_time(&nextDateTime);
	uint8_t serialNumber[32 + 1] = { 0 };
	pal_system_read_sn(serialNumber);
	terminal_config_configuration_server_set_only_time_based_on_serial_number(&nextDateTime, serialNumber);
	terminal_config_configuration_server_set_last_connection_date_time(&nextDateTime);
	//terminalConfig_setTodayDownloadingStatus(true);
	//terminalConfig_setTryCount(3);
	terminal_config_save_file();
}
bool terminal_config_configuration_server_is_it_time_to_connect(DateTime* currentDateTime, bool first_time_status) {
	//bool result = (
	//	//terminal_hasBusinessId()
	//	//&&
	//	(firstTimeStatus
	//		?
	//		true
	//		:
	//		(memcmp(currentDateTime, terminalConfig_configurationServer_getLastConnectionDateTime(), sizeof(DateTime)) > 0))
	//	);
	//return result;

	bool result = false;
	LOG_DBG(LOG_MOD_EVENT, "firstTimeStatus: %s", string_boolalpha(first_time_status));
	if (first_time_status) {
		result = true;
		LOG_DBG(LOG_MOD_EVENT, "result: %s", string_boolalpha(result));
	}
	else {
		uint8_t current_date_time_string[14 + 1] = { 0 };
		date_time_to_string_in_format_yyyy_mm_dd_hh_mm_ss(currentDateTime, current_date_time_string, ARRAY_LENGTH(current_date_time_string));
		LOG_DBG(LOG_MOD_EVENT, "currentDateTimeString: %s", current_date_time_string);
		uint8_t last_date_time_string[14 + 1] = { 0 };
		date_time_to_string_in_format_yyyy_mm_dd_hh_mm_ss(terminal_config_configuration_server_get_last_connection_date_time(), last_date_time_string, ARRAY_LENGTH(last_date_time_string));
		LOG_DBG(LOG_MOD_EVENT, "lastDateTimeString: %s", last_date_time_string);

		bool time_result = (hps_cstr_compare(current_date_time_string + 4 + 2, last_date_time_string + 4 + 2) > 0);
		LOG_DBG(LOG_MOD_EVENT, "timeResult: %s", string_boolalpha(time_result));

		//check day
		if (hps_cstr_compare_n(current_date_time_string + 4 + 2, last_date_time_string + 4 + 2, 2) > 0) {
			terminal_config_configuration_server_set_need_to_connect_today(true);
			LOG_MARK(LOG_MOD_EVENT);
		}
		bool need_to_connect_today_result = terminal_config_configuration_server_get_need_to_connect_today();
		LOG_DBG(LOG_MOD_EVENT, "needToConnectTodayResult: %s", string_boolalpha(need_to_connect_today_result));
		result = time_result && need_to_connect_today_result;
		//result = timeResult;
		LOG_DBG(LOG_MOD_EVENT, "result: %s", string_boolalpha(result));
	}
	return result;
}

//==========================================================================================================================

void terminal_config_tms_server_set_last_connecting_date_time(DateTime* dateTime) {
	(dateTime != NULL) ? hps_copy_obj(terminalConfig.tms_server.lastConnectingDateTime, *dateTime) : NULL;
}
DateTime* terminal_config_tms_server_get_last_connecting_date_time() {
	return &terminalConfig.tms_server.lastConnectingDateTime;
}
void terminal_config_tms_server_set_today_try_count(uint8_t today_try_count) {
	(today_try_count >= 0) ? (terminalConfig.tms_server.today_try_count = today_try_count) : NULL;
}
uint8_t terminal_config_tms_server_get_today_try_count() {
	return terminalConfig.tms_server.today_try_count;
}

management_center m_managementCenter;
char stxPCPOS[3] = { 0 };


static bool tc_wifi_load_adapter(wifi_connection_config *out_cfg, unsigned char *out_dhcp_flag) {
    if (!out_cfg) return false;
    hps_cstr_copy_unbounded(out_cfg->ssid, terminalConfig.netSetting.wifi.ssid);
    hps_cstr_copy_unbounded(out_cfg->password, terminalConfig.netSetting.wifi.password);
    hps_cstr_copy_unbounded(out_cfg->local_ip_address, terminalConfig.netSetting.wifi.local_ip);
    hps_cstr_copy_unbounded(out_cfg->sub_network_mask, terminalConfig.netSetting.wifi.subnet_mask);
    hps_cstr_copy_unbounded(out_cfg->gate_way, terminalConfig.netSetting.wifi.gate_way);
    hps_cstr_copy_unbounded(out_cfg->dns1, terminalConfig.netSetting.wifi.dns1);
    out_cfg->secure_mode_status = terminalConfig.netSetting.wifi.encrypted_mode;
    if (out_dhcp_flag) *out_dhcp_flag = terminalConfig.netSetting.wifi.dhcp_flag;
    return true;
}
static bool tc_wifi_save_adapter(const wifi_connection_config *in_cfg) {
    if (!in_cfg) return false;
    hps_cstr_copy_unbounded(terminalConfig.netSetting.wifi.local_ip, in_cfg->local_ip_address);
    hps_cstr_copy_unbounded(terminalConfig.netSetting.wifi.subnet_mask, in_cfg->sub_network_mask);
    hps_cstr_copy_unbounded(terminalConfig.netSetting.wifi.gate_way, in_cfg->gate_way);
    hps_cstr_copy_unbounded(terminalConfig.netSetting.wifi.dns1, in_cfg->dns1);
    hps_cstr_copy_unbounded(terminalConfig.netSetting.wifi.ssid, in_cfg->ssid);
    hps_cstr_copy_unbounded(terminalConfig.netSetting.wifi.password, in_cfg->password);
    terminalConfig.netSetting.wifi.encrypted_mode = in_cfg->secure_mode_status;
    return terminal_config_save_file();
}
static void tc_wifi_reset_adapter(void) {
    hps_memset(terminalConfig.netSetting.wifi.ssid, 0, sizeof(terminalConfig.netSetting.wifi.ssid));
    hps_memset(terminalConfig.netSetting.wifi.password, 0, sizeof(terminalConfig.netSetting.wifi.password));
    hps_memset(terminalConfig.netSetting.wifi.local_ip, 0, sizeof(terminalConfig.netSetting.wifi.local_ip));
    hps_memset(terminalConfig.netSetting.wifi.subnet_mask, 0, sizeof(terminalConfig.netSetting.wifi.subnet_mask));
    hps_memset(terminalConfig.netSetting.wifi.gate_way, 0, sizeof(terminalConfig.netSetting.wifi.gate_way));
    hps_memset(terminalConfig.netSetting.wifi.dns1, 0, sizeof(terminalConfig.netSetting.wifi.dns1));
    terminalConfig.netSetting.wifi.encrypted_mode = 0;
}
static const wifi_config_ops_t k_tc_wifi_ops = { tc_wifi_load_adapter, tc_wifi_save_adapter, tc_wifi_reset_adapter };

