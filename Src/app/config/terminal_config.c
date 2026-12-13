#include "hps/base/hps_policy.h"
#include "app/config/terminal_config.h"
#include "pal/monitor/pal_system.h"
#include "pal/net/pal_wifi.h"
#include "hps/memory/hps_memory.h"
//=========================================================================================================================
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
#include <app/protocol/monitor_ecd_bridge.h>

static const wifi_config_ops_t k_tc_wifi_ops;

static unsigned char g_terminal_multi_merchant_status;
business_setting g_terminal_business_settings;
transaction_setting g_terminal_transaction_settings;
net_setting g_terminal_network_settings;
support_setting g_terminal_support_settings;
Qr g_terminal_qr;
static pinpad_setting g_terminal_pinpad_settings;
int g_terminal_merchant_password;
static hardware_specification g_terminal_hardware_specification;
unsigned char g_terminal_menu_status[9 + 1];
terminal_options_t g_terminal_options;
unsigned char g_terminal_pc_pos_connection_type;
unsigned char g_terminal_pc_pos_status;
unsigned char g_terminal_external_device;
unsigned short g_terminal_u_ecr_port;
static unsigned char g_terminal_reciept_paper_high_light_status;
static unsigned char g_terminal_shift_printing_status;
static unsigned char g_terminal_key_beep_status;
unsigned char g_terminal_sleep_status;
unsigned char g_terminal_two_line_status;
unsigned char g_terminal_receipt_sign_status;
static unsigned int g_terminal_default_back_ground_color;
static unsigned int g_terminal_default_fore_ground_color;
int g_terminal_receipt_sign_lines;
char g_terminal_additional_data[150];
char g_terminal_advertising_text[192];
static char g_terminal_minimum_amount_for_print[12 + 1];
static bool g_terminal_shift_status;
static char g_terminal_pos_id[12 + 1];
sharing g_terminal_sharings[5];
static hps_datetime_t g_terminal_local_tms_time;
static bool g_terminal_today_downloading_status;
static uint8_t g_terminal_tms_try_count;
static terminal_configuration_server_t g_terminal_configuration_server;
char g_terminal_config_update_date_time[12 + 1];
static terminal_tms_server_t g_terminal_tms_server;
static Merchant g_terminal_main_merchant;
static char g_terminal_main_tid[BUSINESS_ID_MAXIMUM_TERMINAL_ID_LENGTH + 1];
static BusinessId g_terminal_sub_business_ids[BUSINESS_ID_MAXIMUM_SUB_COUNT];
static int g_terminal_sub_business_count;
static BusinessId g_terminal_charge_business_id;
static int g_terminal_stan;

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
/* Raw records contain dates. Compare with the deployed declaration using
 * the active ABI, including its rules for struct size and alignment. */
struct terminal_legacy_datetime_layout {
    short int year;
    char month;
    char day;
    char hour;
    char minute;
    char second;
    char weekday;
};

struct terminal_legacy_datetime_alignment {
    uint8_t prefix;
    struct terminal_legacy_datetime_layout date;
};

struct terminal_datetime_alignment {
    uint8_t prefix;
    hps_datetime_t date;
};

#define TERMINAL_DATETIME_OFFSET_MATCH(member) \
    (offsetof(hps_datetime_t, member) == \
     offsetof(struct terminal_legacy_datetime_layout, member))

HPS_STATIC_ASSERT(terminal_datetime_disk_layout,
    sizeof(hps_datetime_t) == sizeof(struct terminal_legacy_datetime_layout) &&
    offsetof(struct terminal_datetime_alignment, date) ==
        offsetof(struct terminal_legacy_datetime_alignment, date) &&
    TERMINAL_DATETIME_OFFSET_MATCH(year) &&
    TERMINAL_DATETIME_OFFSET_MATCH(month) &&
    TERMINAL_DATETIME_OFFSET_MATCH(day) &&
    TERMINAL_DATETIME_OFFSET_MATCH(hour) &&
    TERMINAL_DATETIME_OFFSET_MATCH(minute) &&
    TERMINAL_DATETIME_OFFSET_MATCH(second) &&
    TERMINAL_DATETIME_OFFSET_MATCH(weekday));

#undef TERMINAL_DATETIME_OFFSET_MATCH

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
    struct {
        int current_trace_number;
        char pin_block_key[32 + 1];
        char mac_key[32 + 1];
        char data_key[32 + 1];
        char testKey[32 + 1];
        transaction_tpdu_t tpdu;
        unsigned char special_tpdu_status;
        unsigned char sending_confirmation_before_paper_recipt_status;
    } transactionSetting;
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
    hps_datetime_t localDateTimeToConnectToTms;
    bool today_downloading_status;
    uint8_t tryCount;
    struct {
        hps_datetime_t lastConnectionDateTime;
        bool need_to_connect_today;
        uint8_t today_try_count;
    } configuration_server;
    char config_update_date_time[12 + 1];
    struct {
        hps_datetime_t lastConnectingDateTime;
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
    TERMINAL_DISK_LANGUAGE = 21,
    TERMINAL_DISK_KEY_STATE = 22,
    KEY_STATE_PENDING = 0x5A,
    KEY_STATE_INSTALLED = 0xA5
};

/* Keep a snapshot of the last saved record to patch changed fields in place. */
static terminal_config_disk_t terminal_disk_record;
static bool terminal_disk_record_valid;
static uint8_t working_key_state;

/* The ARM compiler can align the runtime options beyond the legacy byte slot.
 * Copy matching fields by name so the record does not depend on runtime padding. */
#define TERMINAL_CONFIG_COPY_FIELDS(COPY_CONFIG_FIELD) \
    COPY_CONFIG_FIELD(0, multi_merchant_status, g_terminal_multi_merchant_status); \
    COPY_CONFIG_FIELD(1, businessId.main.merchant, g_terminal_main_merchant); \
    COPY_CONFIG_FIELD(2, businessId.main.terminalId, g_terminal_main_tid); \
    COPY_CONFIG_FIELD(3, businessId.sub, g_terminal_sub_business_ids); \
    COPY_CONFIG_FIELD(4, businessId.sub_length, g_terminal_sub_business_count); \
    COPY_CONFIG_FIELD(5, businessId.charge, g_terminal_charge_business_id); \
    COPY_CONFIG_FIELD(6, businessSetting, g_terminal_business_settings); \
    COPY_CONFIG_FIELD(7, transactionSetting.current_trace_number, g_terminal_stan); \
    COPY_CONFIG_FIELD(8, transactionSetting.pin_block_key, g_terminal_transaction_settings.pin_block_key); \
    COPY_CONFIG_FIELD(9, transactionSetting.mac_key, g_terminal_transaction_settings.mac_key); \
    COPY_CONFIG_FIELD(10, transactionSetting.data_key, g_terminal_transaction_settings.data_key); \
    COPY_CONFIG_FIELD(11, transactionSetting.testKey, g_terminal_transaction_settings.testKey); \
    COPY_CONFIG_FIELD(12, transactionSetting.tpdu, g_terminal_transaction_settings.tpdu); \
    COPY_CONFIG_FIELD(13, transactionSetting.special_tpdu_status, g_terminal_transaction_settings.special_tpdu_status); \
    COPY_CONFIG_FIELD(14, transactionSetting.sending_confirmation_before_paper_recipt_status, g_terminal_transaction_settings.sending_confirmation_before_paper_recipt_status); \
    COPY_CONFIG_FIELD(15, netSetting, g_terminal_network_settings); \
    COPY_CONFIG_FIELD(16, supportSetting, g_terminal_support_settings); \
    COPY_CONFIG_FIELD(17, qr, g_terminal_qr); \
    COPY_CONFIG_FIELD(18, pinpadSetting, g_terminal_pinpad_settings); \
    COPY_CONFIG_FIELD(19, merchant_password, g_terminal_merchant_password); \
    COPY_CONFIG_FIELD(20, hardwareSpecification, g_terminal_hardware_specification); \
    COPY_CONFIG_FIELD(21, menu_status, g_terminal_menu_status); \
    COPY_CONFIG_FIELD(22, pc_pos_connection_type, g_terminal_pc_pos_connection_type); \
    COPY_CONFIG_FIELD(23, pc_pos_status, g_terminal_pc_pos_status); \
    COPY_CONFIG_FIELD(24, external_device, g_terminal_external_device); \
    COPY_CONFIG_FIELD(25, u_ecr_port, g_terminal_u_ecr_port); \
    COPY_CONFIG_FIELD(26, reciept_paper_high_light_status, g_terminal_reciept_paper_high_light_status); \
    COPY_CONFIG_FIELD(27, shift_printing_status, g_terminal_shift_printing_status); \
    COPY_CONFIG_FIELD(28, key_beep_status, g_terminal_key_beep_status); \
    COPY_CONFIG_FIELD(29, sleep_status, g_terminal_sleep_status); \
    COPY_CONFIG_FIELD(30, two_line_status, g_terminal_two_line_status); \
    COPY_CONFIG_FIELD(31, receipt_sign_status, g_terminal_receipt_sign_status); \
    COPY_CONFIG_FIELD(32, default_back_ground_color, g_terminal_default_back_ground_color); \
    COPY_CONFIG_FIELD(33, default_fore_ground_color, g_terminal_default_fore_ground_color); \
    COPY_CONFIG_FIELD(34, receipt_sign_lines, g_terminal_receipt_sign_lines); \
    COPY_CONFIG_FIELD(35, additional_data, g_terminal_additional_data); \
    COPY_CONFIG_FIELD(36, advertising_text, g_terminal_advertising_text); \
    COPY_CONFIG_FIELD(37, minimum_amount_for_print, g_terminal_minimum_amount_for_print); \
    COPY_CONFIG_FIELD(38, shift_status, g_terminal_shift_status); \
    COPY_CONFIG_FIELD(39, pos_id, g_terminal_pos_id); \
    COPY_CONFIG_FIELD(40, sharings, g_terminal_sharings); \
    COPY_CONFIG_FIELD(41, localDateTimeToConnectToTms, g_terminal_local_tms_time); \
    COPY_CONFIG_FIELD(42, today_downloading_status, g_terminal_today_downloading_status); \
    COPY_CONFIG_FIELD(43, tryCount, g_terminal_tms_try_count); \
    COPY_CONFIG_FIELD(44, configuration_server, g_terminal_configuration_server); \
    COPY_CONFIG_FIELD(45, config_update_date_time, g_terminal_config_update_date_time); \
    COPY_CONFIG_FIELD(47, option_bytes[TERMINAL_DISK_KEY_STATE], working_key_state); \
    COPY_CONFIG_FIELD(46, tms_server, g_terminal_tms_server);

#define CHECK_FIELD_SIZE(index, field, object) \
    HPS_STATIC_ASSERT(terminal_config_disk_field_size_##index, \
                      sizeof(object) == sizeof(((terminal_config_disk_t *)0)->field))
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

static void terminal_config_decode_disk(const terminal_config_disk_t *disk)
{
#define COPY_FIELD(index, field, object) hps_copy_obj(object, disk->field)
    TERMINAL_CONFIG_COPY_FIELDS(COPY_FIELD);
#undef COPY_FIELD
#define COPY_OPTION(member, slot) g_terminal_options.member = disk->option_bytes[slot]
    TERMINAL_CONFIG_COPY_OPTIONS(COPY_OPTION);
#undef COPY_OPTION
}

static void terminal_config_encode_disk(terminal_config_disk_t *disk)
{
    hps_zero_obj(*disk);
#define COPY_FIELD(index, field, object) hps_copy_obj(disk->field, object)
    TERMINAL_CONFIG_COPY_FIELDS(COPY_FIELD);
#undef COPY_FIELD
#define COPY_OPTION(member, slot) disk->option_bytes[slot] = g_terminal_options.member
    TERMINAL_CONFIG_COPY_OPTIONS(COPY_OPTION);
#undef COPY_OPTION
}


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
    terminal_disk_record_valid = false;
    if (!file)
        return false;

    bytes_read = file_management_read_from_file(file, &terminal_disk_record, expected);
    terminal_disk_record_valid = bytes_read == expected;
    if (terminal_disk_record_valid) {
        terminal_config_decode_disk(&terminal_disk_record);
    } else {
        LOG_WARN(LOG_MOD_CONFIG, "Stored configuration read failed: bytes_read=%d expected_bytes=%d",
                 bytes_read, expected);
    }
    if (!terminal_disk_record_valid) {
        hps_secure_zero(&terminal_disk_record, sizeof(terminal_disk_record));
    }
    file_management_close_file(file);
    return terminal_disk_record_valid;
}

static bool terminal_config_write_field(file_management *file, void *saved,
                                        const void *value, size_t size)
{
    const int offset = (int)((unsigned char *)saved - (unsigned char *)&terminal_disk_record);
    if (terminal_disk_record_valid && hps_memcmp(saved, value, size) == 0) {
        return true;
    }
    if (!file_management_seek_in_file(file, offset, FILE_SEEK_FROM_START)) {
        LOG_DBG(LOG_MOD_CONFIG, "Config field seek failed: offset=%d", offset);
        terminal_disk_record_valid = false;
        return false;
    }
    {
        const int written = file_management_write_in_file(file, (void *)value, (int)size);
        if (written != (int)size) {
            LOG_DBG(LOG_MOD_CONFIG, "Config field write incomplete: offset=%d bytes=%d expected=%d",
                    offset, written, (int)size);
            terminal_disk_record_valid = false;
            return false;
        }
    }
    if (terminal_disk_record_valid) {
        hps_memcpy(saved, value, size);
    }
    return true;
}

static bool terminal_config_write_changes(file_management *file)
{
#define WRITE_FIELD(index, field, object) \
    if (!terminal_config_write_field(file, &terminal_disk_record.field, &object, sizeof(object))) return false
    TERMINAL_CONFIG_COPY_FIELDS(WRITE_FIELD);
#undef WRITE_FIELD
#define WRITE_OPTION(member, slot) \
    if (!terminal_config_write_field(file, &terminal_disk_record.option_bytes[slot], \
                                    &g_terminal_options.member, 1u)) return false
    TERMINAL_CONFIG_COPY_OPTIONS(WRITE_OPTION);
#undef WRITE_OPTION
    return true;
}

#undef TERMINAL_CONFIG_COPY_FIELDS
#undef TERMINAL_CONFIG_COPY_OPTIONS

/* Some devices reject in-place writes. Keep the existing record format and
 * retry from byte zero before reporting a persistent storage failure. */
static bool terminal_config_write_snapshot(file_management *file)
{
    const int size = (int)sizeof(terminal_disk_record);
    terminal_disk_record_valid = file_management_seek_in_file(file, 0, FILE_SEEK_FROM_START) &&
        file_management_write_in_file(file, &terminal_disk_record, size) == size;
    return terminal_disk_record_valid;
}

bool terminal_config_save_file(void)
{
    char name[13];
    file_management *file;
    bool saved;
    const int expected = (int)sizeof(terminal_disk_record);

    terminal_config_file_name(name);
    file = file_management_open_file(name);
    if (!file) {
        terminal_disk_record_valid = false;
        file = file_management_create_file(name);
    }
    if (!file) return false;

    if (!terminal_disk_record_valid && file_management_get_file_size_on_bytes(file) == expected) {
        terminal_disk_record_valid =
            file_management_read_from_file(file, &terminal_disk_record, expected) == expected;
        if (!terminal_disk_record_valid) {
            file_management_close_file(file);
            LOG_WARN(LOG_MOD_CONFIG, "Could not read terminal settings before saving");
            return false;
        }
    }
    saved = terminal_disk_record_valid && terminal_config_write_changes(file);
    if (!saved) {
        terminal_config_encode_disk(&terminal_disk_record);
        saved = terminal_config_write_snapshot(file);
        if (saved) {
            LOG_DBG(LOG_MOD_CONFIG, "Terminal settings saved as a full record");
        }
    }

    file_management_close_file(file);
    if (!saved) {
        LOG_WARN(LOG_MOD_CONFIG, "Could not save terminal settings");
    }
    return saved;
}

static bool terminal_config_save_field(void *saved, const void *value, size_t size)
{
    char name[13];
    file_management *file;
    bool result;

    terminal_config_file_name(name);
    file = file_management_open_file(name);
    if (!file) return terminal_config_save_file();
    if (file_management_get_file_size_on_bytes(file) != (long)sizeof(terminal_disk_record)) {
        terminal_disk_record_valid = false;
        file_management_close_file(file);
        return terminal_config_save_file();
    }

    result = terminal_config_write_field(file, saved, value, size);
    if (!result &&
        file_management_seek_in_file(file, 0, FILE_SEEK_FROM_START) &&
        file_management_read_from_file(file, &terminal_disk_record, sizeof(terminal_disk_record))
            == (int)sizeof(terminal_disk_record)) {
        hps_memcpy(saved, value, size);
        result = terminal_config_write_snapshot(file);
    }
    file_management_close_file(file);
    if (!result) {
        LOG_WARN(LOG_MOD_CONFIG, "Could not save terminal config field");
    }
    return result;
}

bool terminal_config_save_network(void)
{
    return terminal_config_save_field(&terminal_disk_record.netSetting,
                                      &g_terminal_network_settings,
                                      sizeof(g_terminal_network_settings));
}

int terminal_config_next_stan(void)
{
    if (g_terminal_stan < 0 || g_terminal_stan >= 999999) {
        g_terminal_stan = 0;
    }
    return ++g_terminal_stan;
}

bool terminal_config_save_stan(void)
{
    return terminal_config_save_field(&terminal_disk_record.transactionSetting.current_trace_number,
                                      &g_terminal_stan, sizeof(g_terminal_stan));
}

bool terminal_config_save_main_terminal_id(void)
{
    return terminal_config_save_field(&terminal_disk_record.businessId.main.terminalId,
                                      &g_terminal_main_tid, sizeof(g_terminal_main_tid));
}
//=================================================================================================================================
bool terminal_config_initialize() {
	hal_hw_spec_detect_device();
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
static void terminal_config_clear_settings(void)
{
	hps_zero_obj(g_terminal_multi_merchant_status);
	hps_zero_obj(g_terminal_business_settings);
	hps_zero_obj(g_terminal_transaction_settings);
	hps_zero_obj(g_terminal_network_settings);
	hps_zero_obj(g_terminal_support_settings);
	hps_zero_obj(g_terminal_qr);
	hps_zero_obj(g_terminal_pinpad_settings);
	hps_zero_obj(g_terminal_merchant_password);
	hps_zero_obj(g_terminal_hardware_specification);
	hps_zero_obj(g_terminal_menu_status);
	hps_zero_obj(g_terminal_options);
	hps_zero_obj(g_terminal_pc_pos_connection_type);
	hps_zero_obj(g_terminal_pc_pos_status);
	hps_zero_obj(g_terminal_external_device);
	hps_zero_obj(g_terminal_u_ecr_port);
	hps_zero_obj(g_terminal_reciept_paper_high_light_status);
	hps_zero_obj(g_terminal_shift_printing_status);
	hps_zero_obj(g_terminal_key_beep_status);
	hps_zero_obj(g_terminal_sleep_status);
	hps_zero_obj(g_terminal_two_line_status);
	hps_zero_obj(g_terminal_receipt_sign_status);
	hps_zero_obj(g_terminal_default_back_ground_color);
	hps_zero_obj(g_terminal_default_fore_ground_color);
	hps_zero_obj(g_terminal_receipt_sign_lines);
	hps_zero_obj(g_terminal_additional_data);
	hps_zero_obj(g_terminal_advertising_text);
	hps_zero_obj(g_terminal_minimum_amount_for_print);
	hps_zero_obj(g_terminal_shift_status);
	hps_zero_obj(g_terminal_pos_id);
	hps_zero_obj(g_terminal_sharings);
	hps_zero_obj(g_terminal_local_tms_time);
	hps_zero_obj(g_terminal_today_downloading_status);
	hps_zero_obj(g_terminal_tms_try_count);
	hps_zero_obj(g_terminal_configuration_server);
	hps_zero_obj(g_terminal_config_update_date_time);
	hps_zero_obj(g_terminal_tms_server);
	hps_zero_obj(g_terminal_main_merchant);
	hps_zero_obj(g_terminal_main_tid);
	hps_zero_obj(g_terminal_sub_business_ids);
	hps_zero_obj(g_terminal_sub_business_count);
	hps_zero_obj(g_terminal_charge_business_id);
	hps_zero_obj(g_terminal_stan);
}

static void terminal_config_set_ui_defaults(void)
{
    bool highlighted = false;
    bool compact = false;
    hps_cstr_define(minimum_amount_to_print, 12);

    switch (deviceModel) {
    case DEVICE_MODEL_D210_COLOR:
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S80_COLOR:
    case DEVICE_MODEL_S58_COLOR:
    case DEVICE_MODEL_S80_COLOR_GPRS:
        highlighted = true;
        break;
    case DEVICE_MODEL_S80_MONO:
    case DEVICE_MODEL_S80_MONO_GPRS:
        highlighted = true;
        compact = true;
        break;
    case DEVICE_MODEL_S58_MONO:
        compact = true;
        break;
    default:
        break;
    }
    terminal_config_set_default_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_DARK_BLUE));
    terminal_config_set_default_back_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_WHITE));
    terminal_config_set_paper_reciept_high_light_status(highlighted);
    terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
    terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
    g_terminal_options.display.compact_mode = compact;
    g_terminal_options.pinpad.pin_entry_mode = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
    g_terminal_options.pinpad.magstripe_enabled = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;
    g_terminal_options.pinpad.pin_entry_on_both_devices = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;
    g_terminal_receipt_sign_lines = 12;
    hps_cstr_format(minimum_amount_to_print, sizeof(minimum_amount_to_print), "%d", MINIMUM_AMOUNT_TO_PRINT);
    terminal_config_set_minimum_amount_for_print(minimum_amount_to_print);
}

static void terminal_config_set_default_endpoints(void)
{
    if (!hps_cstr_has_content(g_terminal_network_settings.gprs.host_ip)) {
        hps_cstr_copy_unbounded(g_terminal_network_settings.gprs.host_ip, SERVER_IP_CSTR);
        g_terminal_network_settings.gprs.host_port = SERVER_PORT_U16;
    }
    if (!hps_cstr_has_content(g_terminal_network_settings.lan.host_ip)) {
        hps_cstr_copy_unbounded(g_terminal_network_settings.lan.host_ip, SERVER_IP_CSTR);
        g_terminal_network_settings.lan.host_port = SERVER_PORT_U16;
    }
}

static void terminal_config_set_network_defaults(void)
{
    switch (deviceModel) {
    case DEVICE_MODEL_S80_MONO:
    case DEVICE_MODEL_S80_COLOR:
    case DEVICE_MODEL_S80_MONO_GPRS:
    case DEVICE_MODEL_S80_COLOR_GPRS:
        terminal_config_set_connection_type(CONNECTION_TYPE_LAN);
        hps_cstr_copy_unbounded(g_management_dial_prefix, "0");
        break;
    case DEVICE_MODEL_D210_COLOR:
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S910_MONO:
    case DEVICE_MODEL_S90_MONO:
    case DEVICE_MODEL_S90_COLOR:
    case DEVICE_MODEL_S58_COLOR:
    case DEVICE_MODEL_S58_MONO:
        terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
        g_terminal_network_settings.wifi.dhcp_flag = DHCP_IP;
        break;
    default:
        break;
    }
    hps_cstr_copy_unbounded(g_terminal_network_settings.gprs.apn, "KICCC");
    hps_cstr_copy_unbounded(g_terminal_network_settings.lan.sub_network_mask, "255.255.255.255");
    terminal_config_set_default_endpoints();
}

static bool terminal_config_key_valid(const char key[33])
{
    size_t i;
    for (i = 0u; i < 32u; ++i) {
        if (!hps_char_hex(key[i])) return false;
    }
    return key[32] == 0;
}

bool terminal_config_has_working_keys(void)
{
    return working_key_state == KEY_STATE_INSTALLED;
}

static void terminal_config_set_initial_keys(void)
{
    const transaction_setting *keys = &g_terminal_transaction_settings;
    bool complete = terminal_config_key_valid(keys->mac_key) &&
                    terminal_config_key_valid(keys->pin_block_key) &&
                    terminal_config_key_valid(keys->data_key);

    /* Older records filled all three slots with the initial MAC key. */
    if (complete && (working_key_state == 0u || working_key_state == 0xffu)) {
        complete = hps_memcmp(keys->mac_key, keys->testKey, 32u) != 0 &&
                   hps_memcmp(keys->mac_key, ECD_DEFAULT_INIT_MAC_KEY, 32u) != 0 &&
                   hps_memcmp(keys->mac_key, keys->pin_block_key, 32u) != 0 &&
                   hps_memcmp(keys->mac_key, keys->data_key, 32u) != 0;
        if (complete) working_key_state = KEY_STATE_INSTALLED;
    }
    if (!complete || !terminal_config_has_working_keys()) {
        working_key_state = KEY_STATE_PENDING;
        hps_secure_zero(g_terminal_transaction_settings.mac_key, 33u);
        hps_secure_zero(g_terminal_transaction_settings.pin_block_key, 33u);
        hps_secure_zero(g_terminal_transaction_settings.data_key, 33u);
    }
    terminal_config_set_test_key(ECD_DEFAULT_INIT_MAC_KEY);
}

int terminal_config_management_stan(void)
{
    if (!terminal_config_has_working_keys()) return 1;
    (void)terminal_config_next_stan();
    return terminal_config_save_stan() ? g_terminal_stan : 0;
}

/* Reopen the record so verification does not rely on the write cache. */
static bool terminal_config_verify_key_record(void)
{
    char name[13];
    file_management *file;
    const int size = (int)sizeof(terminal_disk_record);
    const transaction_setting *keys = &g_terminal_transaction_settings;

    terminal_config_file_name(name);
    terminal_disk_record_valid = false;
    file = file_management_open_file(name);
    if (!file) return false;
    terminal_disk_record_valid = file_management_read_from_file(file, &terminal_disk_record, size) == size;
    file_management_close_file(file);
    return terminal_disk_record_valid &&
           terminal_disk_record.option_bytes[TERMINAL_DISK_KEY_STATE] == working_key_state &&
           terminal_disk_record.transactionSetting.current_trace_number == g_terminal_stan &&
           hps_memcmp(terminal_disk_record.transactionSetting.mac_key, keys->mac_key, 33u) == 0 &&
           hps_memcmp(terminal_disk_record.transactionSetting.pin_block_key, keys->pin_block_key, 33u) == 0 &&
           hps_memcmp(terminal_disk_record.transactionSetting.data_key, keys->data_key, 33u) == 0;
}

bool terminal_config_install_working_keys(const char *mac, const char *pin, const char *data)
{
    transaction_setting previous;
    const uint8_t previous_state = working_key_state;
    const int previous_stan = g_terminal_stan;
    bool saved;

    if (!mac || !pin || !data || !terminal_config_key_valid(mac) ||
        !terminal_config_key_valid(pin) || !terminal_config_key_valid(data)) {
        return false;
    }
    previous = g_terminal_transaction_settings;
    /* Invalidate the old set before writing individual fields. A restart
     * during this step must never select a mixture of old and new keys. */
    working_key_state = KEY_STATE_PENDING;
    saved = terminal_config_save_file();
    if (saved) {
        hps_memcpy(g_terminal_transaction_settings.mac_key, mac, 33u);
        hps_memcpy(g_terminal_transaction_settings.pin_block_key, pin, 33u);
        hps_memcpy(g_terminal_transaction_settings.data_key, data, 33u);
        if (previous_state != KEY_STATE_INSTALLED) g_terminal_stan = 1;
        saved = terminal_config_save_file() && terminal_config_verify_key_record();
    }
    if (saved) {
        working_key_state = KEY_STATE_INSTALLED;
        saved = terminal_config_save_file() && terminal_config_verify_key_record();
    }
    if (!saved) {
        g_terminal_transaction_settings = previous;
        g_terminal_stan = previous_stan;
        working_key_state = KEY_STATE_PENDING;
        if (terminal_config_save_file() && terminal_config_verify_key_record()) {
            working_key_state = previous_state;
            if (!terminal_config_save_file() || !terminal_config_verify_key_record()) {
                working_key_state = KEY_STATE_PENDING;
            }
        }
        LOG_ERR(LOG_MOD_CONFIG, "Working key storage or readback failed");
    }
    hps_secure_zero(&previous, sizeof(previous));
    return saved;
}

int terminal_config_load_config(void)
{
    working_key_state = KEY_STATE_PENDING;
    terminal_config_clear_settings();
    if (terminalconfig_load_file()) {
        LOG_INFO(LOG_MOD_CONFIG, "Stored terminal configuration loaded");
        terminal_load_management();
    } else {
        LOG_INFO(LOG_MOD_CONFIG, "Stored terminal configuration unavailable; loading defaults");
        terminal_config_set_ui_defaults();
        terminal_config_set_network_defaults();
        g_terminal_support_settings.static_password = 1356;
        g_terminal_sleep_status = true;
        g_terminal_pc_pos_connection_type = PC_POS_CONNECTION_TYPE_IS_SERIAL;
        g_terminal_u_ecr_port = pal_serial_usb_channel();
        g_terminal_external_device = _MI2_ECR_EXT_DEVICE_TYPE_KICCC;
        hps_cstr_copy_unbounded(stxPCPOS, "02");
        terminal_config_save_file();
    }

    terminal_config_set_initial_keys();
    terminal_config_set_default_endpoints();
    wifi_bind_config_ops(&k_tc_wifi_ops);
    lang_set((app_lang_t)g_terminal_options.display.language);
    return 0;
}

static bool terminal_config_load_shift(const char *terminal_id)
{
    return terminal_config_get_merchant_current_shift(terminal_id) != NULL &&
           pal_storage_file_exists_status(
               (char *)terminal_config_get_merchant_shifts_file_name(terminal_id)) != -1 &&
           merchant_load_current_shift_v2(terminal_id);
}

void terminal_config_load_all_shifts(void)
{
    int i;
    const int sub_configured = terminal_config_get_sub_length_business_id();
    bool main_loaded;
    unsigned int sub_loaded = 0u;

    hps_zero_obj(mainShift);
    hps_zero_obj(subShift);
    main_loaded = terminal_config_load_shift(terminal_config_get_main_terminal_id());
    for (i = 0; i < sub_configured; ++i) {
        if (terminal_config_load_shift(terminal_config_get_sub_terminal_id(i))) {
            ++sub_loaded;
        }
    }
    LOG_DBG(LOG_MOD_CONFIG, "Shift load complete: main_loaded=%d sub_loaded=%u sub_configured=%d",
            (int)main_loaded, sub_loaded, sub_configured);
    (void)main_loaded;
}

void terminal_config_set_special_tpdu_status(unsigned char special_tpdu_status) {
	g_terminal_transaction_settings.special_tpdu_status = special_tpdu_status;
}
unsigned char terminal_config_get_special_tpdu_status() {
	return g_terminal_transaction_settings.special_tpdu_status;
}
unsigned char terminal_config_get_customer_reciept_status() {
	return g_terminal_options.receipts.customer_mode;
}
void terminal_config_set_customer_reciept_status(unsigned char customerRecieptStatus) {
	g_terminal_options.receipts.customer_mode = customerRecieptStatus;
}

unsigned char terminal_config_get_merchant_reciept_status() {
	return g_terminal_options.receipts.merchant_mode;
}
void terminal_config_set_merchant_reciept_status(unsigned char merchant_reciept_status) {
	g_terminal_options.receipts.merchant_mode = merchant_reciept_status;
}

unsigned char terminal_config_get_bill_reciept_status() {
	return g_terminal_options.receipts.bill_mode;
}
void terminal_config_set_bill_reciept_status(unsigned char bill_reciept_status) {
	g_terminal_options.receipts.bill_mode = bill_reciept_status;
}

unsigned char terminal_config_get_paper_reciept_high_light_status() {
	return g_terminal_reciept_paper_high_light_status;
}
void terminal_config_set_paper_reciept_high_light_status(unsigned char paper_reciept_high_light_status) {
	 g_terminal_reciept_paper_high_light_status = paper_reciept_high_light_status;
}

unsigned char terminal_config_get_shift_printing_status() {
	return g_terminal_shift_printing_status;
}
void terminal_config_set_shift_printing_status(unsigned char shift_printing_status) {
	g_terminal_shift_printing_status = shift_printing_status;
}

unsigned char terminal_config_get_key_beep_status() {
	return g_terminal_key_beep_status;
}
void terminal_config_set_key_beep_status(unsigned char key_beep_status) {
	g_terminal_key_beep_status = key_beep_status;
}

unsigned char terminal_config_get_auto_change_connection_type_status() {
	return g_terminal_network_settings.auto_change_connection_type_status;
}
void terminal_config_set_auto_change_connection_type_status(unsigned char auto_change_connection_type_status) {
	g_terminal_network_settings.auto_change_connection_type_status = auto_change_connection_type_status;
}

unsigned char terminal_config_get_connection_type() {
	return g_terminal_network_settings.connectionType;
}
void terminal_config_set_connection_type(unsigned char connectionType) {
	g_terminal_network_settings.connectionType = connectionType;
}

unsigned char terminal_config_get_ssl_status() {
	return g_terminal_network_settings.ssl_status;
}
void terminal_config_set_ssl_status(unsigned char ssl_status) {
	g_terminal_network_settings.ssl_status = ssl_status;
}


int terminal_config_set_pin_block_key(char* inputPinBlockKey) {
	if (inputPinBlockKey == NULL) {
		return -1;
	}
	hps_cstr_copy_unbounded(g_terminal_transaction_settings.pin_block_key, inputPinBlockKey);
	//string_copy(g_terminal_transaction_settings.pinBlockKey, ARRAY_LENGTH(g_terminal_transaction_settings.pinBlockKey), inputPinBlockKey);
	return 0;
}
int terminal_config_get_pin_block_key(char* outputPinBlockKey, int output_pin_block_key_total_length) {
	if (outputPinBlockKey == NULL) {
		return -1;
	}
	if (string_length(g_terminal_transaction_settings.pin_block_key) > output_pin_block_key_total_length - 1) {
		return -2;
	}
	string_copy(outputPinBlockKey, output_pin_block_key_total_length, g_terminal_transaction_settings.pin_block_key);
	return 0;
}


int terminal_config_set_mac_key(char* inputMacKey) {
	if (inputMacKey == NULL) {
		return -1;
	}
	hps_cstr_copy_unbounded(g_terminal_transaction_settings.mac_key, inputMacKey);
	//string_copy(g_terminal_transaction_settings.macKey, ARRAY_LENGTH(g_terminal_transaction_settings.macKey), inputMacKey);
	return 0;
}
int terminal_config_get_mac_key(char* outputMacKey, int output_mac_key_total_length) {
	if (outputMacKey == NULL) {
		return -1;
	}
	if (string_length(g_terminal_transaction_settings.mac_key) > output_mac_key_total_length - 1) {
		return -2;
	}
	string_copy(outputMacKey, output_mac_key_total_length, g_terminal_transaction_settings.mac_key);
	return 0;
}
int terminal_config_set_data_key(char* inputDataKey) {
	if (inputDataKey == NULL) return -1;
	hps_cstr_copy_padded(g_terminal_transaction_settings.data_key, inputDataKey, 32);
	g_terminal_transaction_settings.data_key[32] = '\0';
	return 0;
}
int terminal_config_get_data_key(char* outputDataKey, int output_data_key_total_length) {
	if (outputDataKey == NULL) return -1;
	if (string_length(g_terminal_transaction_settings.data_key) > output_data_key_total_length - 1) return -2;
	string_copy(outputDataKey, output_data_key_total_length, g_terminal_transaction_settings.data_key);
	return 0;
}
int terminal_config_set_test_key(char* inputTestKey) {
	if (inputTestKey == NULL) return -1;
	hps_cstr_copy_padded(g_terminal_transaction_settings.testKey, inputTestKey, 32);
	g_terminal_transaction_settings.testKey[32] = '\0';
	return 0;
}
int terminal_config_get_test_key(char* outputTestKey, int output_test_key_total_length) {
	if (outputTestKey == NULL) return -1;
	if (string_length(g_terminal_transaction_settings.testKey) > output_test_key_total_length - 1) return -2;
	string_copy(outputTestKey, output_test_key_total_length, g_terminal_transaction_settings.testKey);
	return 0;
}
void terminal_config_set_default_back_ground_color(unsigned int default_back_ground_color) {
	g_terminal_default_back_ground_color = default_back_ground_color;
}
void terminal_config_set_default_fore_ground_color(unsigned int default_fore_ground_color) {
	g_terminal_default_fore_ground_color = default_fore_ground_color;
}
unsigned int terminal_config_get_default_back_ground_color() {
	return g_terminal_default_back_ground_color;
}
unsigned int terminal_config_get_default_fore_ground_color() {
	return g_terminal_default_fore_ground_color;
}
//===============================================================================================================================================
void terminal_config_resume_current_pc_pos_status(void) {}
//===============================================================================================================================================
void terminal_config_reset_main_terminal_id() {
	hps_zero_obj(g_terminal_main_tid);
}
void terminal_config_reset_main_merchant_id() {
	merchant_model_reset_id(&g_terminal_main_merchant);
}
void terminal_config_reset_main_merchant_name() {
	merchant_model_reset_name(&g_terminal_main_merchant);
}
void terminal_config_reset_main_merchant_address() {
	merchant_model_reset_address(&g_terminal_main_merchant);
}
void terminal_config_reset_main_merchant_phone_number() {
	merchant_model_reset_phone_number(&g_terminal_main_merchant);
}
void terminal_config_reset_main_merchant_postal_code() {
	merchant_model_reset_postal_code(&g_terminal_main_merchant);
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
	business_id_reset_terminal_id(&g_terminal_charge_business_id);
}
void terminal_config_reset_charge_merchant_id() {
	business_id_reset_merchant_id(&g_terminal_charge_business_id);
}
void terminal_config_reset_charge_merchant_name() {
	business_id_reset_merchant_name(&g_terminal_charge_business_id);
}
void terminal_config_reset_charge_merchant_address() {
	business_id_reset_merchant_address(&g_terminal_charge_business_id);
}
void terminal_config_reset_charge_merchant_phone_number() {
	business_id_reset_merchant_phone_number(&g_terminal_charge_business_id);
}
void terminal_config_reset_charge_merchant_postal_code() {
	business_id_reset_merchant_postal_code(&g_terminal_charge_business_id);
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
	business_id_reset_terminal_id(&g_terminal_sub_business_ids[index]);
}
void terminal_config_reset_sub_merchant_id(int index) {
	business_id_reset_merchant_id(&g_terminal_sub_business_ids[index]);
}
void terminal_config_reset_sub_merchant_name(int index) {
	business_id_reset_merchant_name(&g_terminal_sub_business_ids[index]);
}
void terminal_config_reset_sub_merchant_address(int index) {
	business_id_reset_merchant_address(&g_terminal_sub_business_ids[index]);
}
void terminal_config_reset_sub_merchant_phone_number(int index) {
	business_id_reset_merchant_phone_number(&g_terminal_sub_business_ids[index]);
}
void terminal_config_reset_sub_merchant_postal_code(int index) {
	business_id_reset_merchant_postal_code(&g_terminal_sub_business_ids[index]);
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
	return g_terminal_main_tid;
}
char* terminal_config_get_main_merchant_id() {
	return merchant_model_get_id(&g_terminal_main_merchant);
}
char* terminal_config_get_main_merchant_name() {
	return merchant_model_get_name(&g_terminal_main_merchant);
}
char* terminal_config_get_main_merchant_address() {
	return merchant_model_get_address(&g_terminal_main_merchant);
}
char* terminal_config_get_main_merchant_phone_number() {
	return merchant_model_get_phone_number(&g_terminal_main_merchant);
}
char* terminal_config_get_main_merchant_postal_code() {
	return merchant_model_get_postal_code(&g_terminal_main_merchant);
}
//===============================================================================================================================================
void terminal_config_set_main_terminal_id(char* terminalId) {
	if (terminalId) {
		hps_cstr_copy_padded(g_terminal_main_tid, terminalId, sizeof(g_terminal_main_tid) - 1u);
		g_terminal_main_tid[sizeof(g_terminal_main_tid) - 1u] = '\0';
	}
}
void terminal_config_set_main_merchant_id(char* merchantId) {
	merchant_model_set_id(&g_terminal_main_merchant, merchantId);
}
void terminal_config_set_main_merchant_name(char* merchant_name) {
	merchant_model_set_name(&g_terminal_main_merchant, merchant_name);
}
void terminal_config_set_main_merchant_address(char* merchant_address) {
	merchant_model_set_address(&g_terminal_main_merchant, merchant_address);
}
void terminal_config_set_main_merchant_phone_number(char* merchant_phone_number) {
	 merchant_model_set_phone_number(&g_terminal_main_merchant,merchant_phone_number);
}
void terminal_config_set_main_merchant_postal_code(char* merchant_postal_code) {
	merchant_model_set_postal_code(&g_terminal_main_merchant, merchant_postal_code);
}
//===============================================================================================================================================
char* terminal_config_get_charge_terminal_id() {
	return business_id_get_terminal_id(&g_terminal_charge_business_id);
}
char* terminal_config_get_charge_merchant_id() {
	return business_id_get_merchant_id(&g_terminal_charge_business_id);
}
char* terminal_config_get_charge_merchant_name() {
	return business_id_get_merchant_name(&g_terminal_charge_business_id);
}
char* terminal_config_get_charge_merchant_address() {
	return business_id_get_merchant_address(&g_terminal_charge_business_id);
}
char* terminal_config_get_charge_merchant_phone_number() {
	return business_id_get_merchant_phone_number(&g_terminal_charge_business_id);
}
char* terminal_config_get_charge_merchant_postal_code() {
	return business_id_get_merchant_postal_code(&g_terminal_charge_business_id);
}
//===============================================================================================================================================
void terminal_config_set_charge_terminal_id(char* terminalId) {
	business_id_set_terminal_id(&g_terminal_charge_business_id, terminalId);
}
void terminal_config_set_charge_merchant_id(char* merchantId) {
	business_id_set_merchant_id(&g_terminal_charge_business_id, merchantId);
}
void terminal_config_set_charge_merchant_name(char* merchant_name) {
	business_id_set_merchant_name(&g_terminal_charge_business_id, merchant_name);
}
void terminal_config_set_charge_merchant_address(char* merchant_address) {
	business_id_set_merchant_address(&g_terminal_charge_business_id, merchant_address);
}
void terminal_config_set_charge_merchant_phone_number(char* merchant_phone_number) {
	business_id_set_merchant_phone_number(&g_terminal_charge_business_id, merchant_phone_number);
}
void terminal_config_set_charge_merchant_postal_code(char* merchant_postal_code) {
	 business_id_set_merchant_postal_code(&g_terminal_charge_business_id, merchant_postal_code);
}
//===============================================================================================================================================
int terminal_config_get_total_sub_length_business_id() {
	return (int)ARRAY_LENGTH(g_terminal_sub_business_ids);
}
//===============================================================================================================================================
int terminal_config_get_sub_length_business_id() {
	return g_terminal_sub_business_count;
}
char* terminal_config_get_sub_terminal_id(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_terminal_id(&g_terminal_sub_business_ids[index]);
}
char* terminal_config_get_sub_merchant_id(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_id(&g_terminal_sub_business_ids[index]);
}
char* terminal_config_get_sub_merchant_name(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_name(&g_terminal_sub_business_ids[index]);
}
char* terminal_config_get_sub_merchant_address(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_address(&g_terminal_sub_business_ids[index]);
}
char* terminal_config_get_sub_merchant_phone_number(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_phone_number(&g_terminal_sub_business_ids[index]);
}
char* terminal_config_get_sub_merchant_postal_code(int index) {
	if (index < 0)
		return (char*)NULL;
	if (terminal_config_get_sub_length_business_id() <= 0)
		return (char*)NULL;
	if (index > (terminal_config_get_sub_length_business_id() - 1))
		return (char*)NULL;
	return business_id_get_merchant_postal_code(&g_terminal_sub_business_ids[index]);
}
//===============================================================================================================================================
void terminal_config_set_sub_length_business_id(int sub_length) {
	g_terminal_sub_business_count = sub_length;
}
void terminal_config_set_sub_terminal_id(char* terminalId, int index) {
	if (!terminalId)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	business_id_set_terminal_id(&g_terminal_sub_business_ids[index], terminalId);
}
void terminal_config_set_sub_merchant_id(char* merchantId,int index) {
	if (!merchantId)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_id(&g_terminal_sub_business_ids[index], merchantId);
}
void terminal_config_set_sub_merchant_name(char* merchant_name, int index) {
	if (!merchant_name)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_name(&g_terminal_sub_business_ids[index], merchant_name);
}
void terminal_config_set_sub_merchant_address(char* merchant_address,int index) {
	if (!merchant_address)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_address(&g_terminal_sub_business_ids[index],merchant_address);
}
void terminal_config_set_sub_merchant_phone_number(char* merchant_phone_number, int index) {
	if (!merchant_phone_number)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_phone_number(&g_terminal_sub_business_ids[index], merchant_phone_number);
}
void terminal_config_set_sub_merchant_postal_code(char* merchant_postal_code, int index) {
	if (!merchant_postal_code)
		return;
	if (index < 0)
		return;
	if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
		return;
	 business_id_set_merchant_postal_code(&g_terminal_sub_business_ids[index], merchant_postal_code);
}
//===============================================================================================================================================
char* terminal_config_to_string_main_business_id(char* output_string) {
	BusinessId id = { 0 };
	hps_copy_obj(id.terminalId, g_terminal_main_tid);
	id.merchant = g_terminal_main_merchant;
	return business_id_to_string(&id, output_string);
}
char* terminal_config_to_string_charge_business_id(char* output_string) {
	return business_id_to_string(&g_terminal_charge_business_id, output_string);
}
char* terminal_config_to_string_sub_business_id(char* output_string, int index) {
	return business_id_to_string(&g_terminal_sub_business_ids[index], output_string);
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
	harware_specification_set_model(&g_terminal_hardware_specification, model);
}
unsigned char terminal_config_get_model() {
	return harware_specification_get_model(&g_terminal_hardware_specification);
}
//===============================================================================================================================================
void terminal_config_set_printer_module(unsigned char printer_module) {
	harware_specification_set_printer_module(&g_terminal_hardware_specification, printer_module);
}
unsigned char terminal_config_get_printer_module() {
	return harware_specification_get_printer_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_printer_module() {
	return (harware_specification_get_printer_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_modem_module(unsigned char modem_module) {
	harware_specification_set_modem_module(&g_terminal_hardware_specification, modem_module);
}
char* terminal_config_get_modem_module() {
	return harware_specification_get_modem_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_modem_module() {
	return (harware_specification_get_modem_module(&g_terminal_hardware_specification) != NULL);
}
void terminal_config_set_modem_highest_synchronization_baudrate(unsigned char modem_highest_synchronization_baudrate) {
	harware_specification_set_modem_highest_synchronization_baudrate(&g_terminal_hardware_specification, modem_highest_synchronization_baudrate);
}
unsigned char terminal_config_get_modem_highest_synchronization_baudrate() {
	return harware_specification_get_modem_highest_synchronization_baudrate(&g_terminal_hardware_specification);
}
void terminal_config_set_modem_highest_asynchronization_baudrate(unsigned char modem_highest_asynchronization_baudrate) {
	harware_specification_set_modem_highest_asynchronization_baudrate(&g_terminal_hardware_specification, modem_highest_asynchronization_baudrate);
}
unsigned char terminal_config_get_modem_highest_asynchronization_baudrate() {
	return harware_specification_get_modem_highest_asynchronization_baudrate(&g_terminal_hardware_specification);
}
//===============================================================================================================================================
void terminal_config_set_pci_module(unsigned char pci_module) {
	harware_specification_set_pci_module(&g_terminal_hardware_specification, pci_module);
}
unsigned char terminal_config_get_pci_module() {
	return harware_specification_get_pci_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_pci_module() {
	return (harware_specification_get_pci_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_usb_host_interface(unsigned char usb_host_interface) {
	harware_specification_set_usb_host_interface(&g_terminal_hardware_specification, usb_host_interface);
}
unsigned char terminal_config_get_usb_host_interface() {
	return harware_specification_get_usb_host_interface(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_usb_host_interface() {
	return (harware_specification_get_usb_host_interface(&g_terminal_hardware_specification)!=0);
}
//===============================================================================================================================================
void terminal_config_set_usb_device_interface(unsigned char usb_device_interface) {
	harware_specification_set_usb_device_interface(&g_terminal_hardware_specification, usb_device_interface);
}
unsigned char terminal_config_get_usb_device_interface() {
	return harware_specification_get_usb_device_interface(&g_terminal_hardware_specification);
}
//===============================================================================================================================================
void terminal_config_set_lan_module(unsigned char lan_module) {
	harware_specification_set_lan_module(&g_terminal_hardware_specification, lan_module);
}
unsigned char terminal_config_get_lan_module() {
	return harware_specification_get_lan_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_lan_module() {
	return (harware_specification_get_lan_module(&g_terminal_hardware_specification)!=0);
}
//===============================================================================================================================================
void terminal_config_set_gprs_module(unsigned char gprs_module) {
	harware_specification_set_gprs_module(&g_terminal_hardware_specification, gprs_module);
}
unsigned char terminal_config_get_gprs_module() {
	return harware_specification_get_gprs_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_gprs_module() {
	return (harware_specification_get_gprs_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_cdma_module(unsigned char cdma_module) {
	harware_specification_set_cdma_module(&g_terminal_hardware_specification, cdma_module);
}
unsigned char terminal_config_get_cdma_module() {
	return harware_specification_get_cdma_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_cdma_module() {
	return (harware_specification_get_cdma_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_wifi_module(unsigned char wifi_module) {
	harware_specification_set_wifi_module(&g_terminal_hardware_specification, wifi_module);
}
unsigned char terminal_config_get_wifi_module() {
	return harware_specification_get_wifi_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_wifi_module() {
	return (harware_specification_get_wifi_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_picc_reader_module(unsigned char picc_reader_module) {
	harware_specification_set_picc_reader_module(&g_terminal_hardware_specification, picc_reader_module);
}
unsigned char terminal_config_get_picc_reader_module() {
	return harware_specification_get_picc_reader_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_picc_reader_module() {
	return (harware_specification_get_picc_reader_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_chinese_font_library(unsigned char chinese_font_library) {
	harware_specification_set_chinese_font_library(&g_terminal_hardware_specification, chinese_font_library);
}
unsigned char terminal_config_get_chinese_font_library() {
	return harware_specification_get_chinese_font_library(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_chinese_font_library() {
	return (harware_specification_get_chinese_font_library(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_version_information_of_font_library(unsigned char version_information_of_font_library) {
	harware_specification_set_version_information_of_font_library(&g_terminal_hardware_specification, version_information_of_font_library);
}
unsigned char terminal_config_get_version_information_of_font_library() {
	return harware_specification_get_version_information_of_font_library(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_version_information_of_font_library() {
	return (harware_specification_get_version_information_of_font_library(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_icc_reader_module(unsigned char icc_reader_module) {
	harware_specification_set_icc_reader_module(&g_terminal_hardware_specification, icc_reader_module);
}
unsigned char terminal_config_get_icc_reader_module() {
	return harware_specification_get_icc_reader_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_icc_reader_module() {
	return (harware_specification_get_icc_reader_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_magnetic_reader_module(unsigned char magnetic_reader_module) {
	harware_specification_set_magnetic_reader_module(&g_terminal_hardware_specification, magnetic_reader_module);
}
unsigned char terminal_config_get_magnetic_reader_module() {
	return harware_specification_get_magnetic_reader_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_magnetic_reader_module() {
	return (harware_specification_get_magnetic_reader_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_tilt_sensor_module(unsigned char tilt_sensor_module) {
	harware_specification_set_tilt_sensor_module(&g_terminal_hardware_specification, tilt_sensor_module);
}
unsigned char terminal_config_get_tilt_sensor_module() {
	return harware_specification_get_tilt_sensor_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_tilt_sensor_module() {
	return (harware_specification_get_tilt_sensor_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_wcdma_module(unsigned char wcdma_module) {
	harware_specification_set_wcdma_module(&g_terminal_hardware_specification, wcdma_module);
}
unsigned char terminal_config_get_wcdma_module() {
	return harware_specification_get_wcdma_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_wcdma_module() {
	return (harware_specification_get_wcdma_module(&g_terminal_hardware_specification) != 0);
}
//===============================================================================================================================================
void terminal_config_set_touch_screen_module(unsigned char touch_screen_module) {
	harware_specification_set_touch_screen_module(&g_terminal_hardware_specification, touch_screen_module);
}
unsigned char terminal_config_get_touch_screen_module() {
	return harware_specification_get_touch_screen_module(&g_terminal_hardware_specification);
}
unsigned char terminal_config_has_touch_screen_module() {
	return (harware_specification_get_touch_screen_module(&g_terminal_hardware_specification) & /*0b00000001*/0x01);
}
unsigned char terminal_config_has_monitor_plus_screen_module() {
	return (harware_specification_get_touch_screen_module(&g_terminal_hardware_specification) & /*0b00000010*/0x02);
}
//===============================================================================================================================================
void terminal_config_set_serial_number(char* serialNumber) {
	harware_specification_set_serial_number(&g_terminal_hardware_specification, serialNumber);
}
 char* terminal_config_get_serial_number() {
	return harware_specification_get_serial_number(&g_terminal_hardware_specification);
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
	hps_cstr_copy_unbounded(g_terminal_minimum_amount_for_print, minimum_amount_for_print);
}
void terminal_config_get_minimum_amount_for_print(char* minimum_amount) {
	if (!g_terminal_minimum_amount_for_print) {
		return;
	}
	hps_cstr_copy_unbounded(minimum_amount, g_terminal_minimum_amount_for_print);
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
	g_terminal_shift_status = shift_status;
}
bool terminal_config_get_shift_status() {
	return g_terminal_shift_status;
}
void terminal_config_set_pos_id(char* pos_id) {
	if (!pos_id) {
		return;
	}
	hps_cstr_copy_unbounded(g_terminal_pos_id, pos_id);
}
char* terminal_config_get_pos_id(void) {
	if (!g_terminal_pos_id)
		return (char*)NULL;
	return g_terminal_pos_id;
}
void terminal_config_reset_pos_id(void) {
	hps_memset(g_terminal_pos_id, 0, sizeof(g_terminal_pos_id));
}



const hps_datetime_t* terminal_config_get_local_date_time_to_connect_to_tms() {
	return &g_terminal_local_tms_time;
}
void terminal_config_set_local_date_time_to_connect_to_tms(const hps_datetime_t* const localDateTime) {
	if (!localDateTime)return;
	hps_copy_obj(g_terminal_local_tms_time, *localDateTime);
}
bool terminal_config_get_today_downloading_status() {
	return g_terminal_today_downloading_status;
}
void terminal_config_set_today_downloading_status(bool today_downloading_status) {
	g_terminal_today_downloading_status = today_downloading_status;
}
bool terminal_config_get_try_count() {
	return g_terminal_tms_try_count;
}
void terminal_config_set_try_count(bool tryCount) {
	g_terminal_tms_try_count = tryCount;
}


//==========================================================================================================================
void terminal_config_configuration_server_set_last_connection_date_time(const hps_datetime_t* const lastConnectionDateTime) {
	lastConnectionDateTime ?
		hps_copy_obj(g_terminal_configuration_server.lastConnectionDateTime, *lastConnectionDateTime)
		:
		NULL;
}
const hps_datetime_t* terminal_config_configuration_server_get_last_connection_date_time() {
	return &g_terminal_configuration_server.lastConnectionDateTime;
}
void terminal_config_configuration_server_set_need_to_connect_today(bool need_to_connect_today) {
	g_terminal_configuration_server.need_to_connect_today = need_to_connect_today;
}
bool terminal_config_configuration_server_get_need_to_connect_today() {
	return g_terminal_configuration_server.need_to_connect_today;
}
void terminal_config_configuration_server_set_today_try_count(uint8_t today_try_count) {
	g_terminal_configuration_server.today_try_count = today_try_count;
}
uint8_t terminal_config_configuration_server_get_today_try_count() {
	return g_terminal_configuration_server.today_try_count;
}
bool terminal_config_configuration_server_is_the_first_time() {
	hps_datetime_t dateTime1 = (*terminal_config_configuration_server_get_last_connection_date_time());
	hps_datetime_t dateTime2 = {0};
	hps_memset(&dateTime2, 0, sizeof(hps_datetime_t));
	bool result =(hps_cmp_obj(dateTime1, dateTime2) == 0);
	LOG_DBG(LOG_MOD_TMS, "result: %s", string_boolalpha(result));
	return result;
}
hps_datetime_t* terminal_config_configuration_server_set_only_time_based_on_serial_number_1(hps_datetime_t* const thisLocalDateTime, uint8_t* serialNumber) {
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
hps_datetime_t* terminal_config_configuration_server_set_only_time_based_on_serial_number(hps_datetime_t* const thisLocalDateTime, uint8_t* serialNumber) {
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
		hps_datetime_t dt = { 0 };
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
		hps_datetime_t currentDateTime = { 0 };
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
	hps_datetime_t nextDateTime = { 0 };
	terminal_get_date_time(&nextDateTime);
	uint8_t serialNumber[32 + 1] = { 0 };
	pal_system_read_sn(serialNumber);
	terminal_config_configuration_server_set_only_time_based_on_serial_number(&nextDateTime, serialNumber);
	terminal_config_configuration_server_set_last_connection_date_time(&nextDateTime);
	//terminalConfig_setTodayDownloadingStatus(true);
	//terminalConfig_setTryCount(3);
	terminal_config_save_file();
}
bool terminal_config_configuration_server_is_it_time_to_connect(hps_datetime_t* currentDateTime, bool first_time_status) {
	//bool result = (
	//	//terminal_hasBusinessId()
	//	//&&
	//	(firstTimeStatus
	//		?
	//		true
	//		:
	//		(memcmp(currentDateTime, terminalConfig_configurationServer_getLastConnectionDateTime(), sizeof(hps_datetime_t)) > 0))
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

void terminal_config_tms_server_set_last_connecting_date_time(hps_datetime_t* dateTime) {
	(dateTime != NULL) ? hps_copy_obj(g_terminal_tms_server.lastConnectingDateTime, *dateTime) : NULL;
}
hps_datetime_t* terminal_config_tms_server_get_last_connecting_date_time() {
	return &g_terminal_tms_server.lastConnectingDateTime;
}
void terminal_config_tms_server_set_today_try_count(uint8_t today_try_count) {
	(today_try_count >= 0) ? (g_terminal_tms_server.today_try_count = today_try_count) : NULL;
}
uint8_t terminal_config_tms_server_get_today_try_count() {
	return g_terminal_tms_server.today_try_count;
}

char stxPCPOS[3] = { 0 };


static bool tc_wifi_load_adapter(wifi_connection_config *out_cfg, unsigned char *out_dhcp_flag) {
    if (!out_cfg) return false;
    hps_cstr_copy_n(out_cfg->ssid, sizeof(out_cfg->ssid),
                    g_terminal_network_settings.wifi.ssid, sizeof(g_terminal_network_settings.wifi.ssid));
    hps_cstr_copy_n(out_cfg->password, sizeof(out_cfg->password),
                    g_terminal_network_settings.wifi.password, sizeof(g_terminal_network_settings.wifi.password));
    hps_cstr_copy_n(out_cfg->local_ip_address, sizeof(out_cfg->local_ip_address),
                    g_terminal_network_settings.wifi.local_ip, sizeof(g_terminal_network_settings.wifi.local_ip));
    hps_cstr_copy_n(out_cfg->sub_network_mask, sizeof(out_cfg->sub_network_mask),
                    g_terminal_network_settings.wifi.subnet_mask, sizeof(g_terminal_network_settings.wifi.subnet_mask));
    hps_cstr_copy_n(out_cfg->gate_way, sizeof(out_cfg->gate_way),
                    g_terminal_network_settings.wifi.gate_way, sizeof(g_terminal_network_settings.wifi.gate_way));
    hps_cstr_copy_n(out_cfg->dns1, sizeof(out_cfg->dns1),
                    g_terminal_network_settings.wifi.dns1, sizeof(g_terminal_network_settings.wifi.dns1));
    out_cfg->secure_mode_status = g_terminal_network_settings.wifi.encrypted_mode;
    if (out_dhcp_flag) *out_dhcp_flag = g_terminal_network_settings.wifi.dhcp_flag;
    return true;
}
static bool tc_wifi_save_adapter(const wifi_connection_config *in_cfg) {
    if (!in_cfg) return false;
    hps_cstr_copy(g_terminal_network_settings.wifi.local_ip, sizeof(g_terminal_network_settings.wifi.local_ip), in_cfg->local_ip_address);
    hps_cstr_copy(g_terminal_network_settings.wifi.subnet_mask, sizeof(g_terminal_network_settings.wifi.subnet_mask), in_cfg->sub_network_mask);
    hps_cstr_copy(g_terminal_network_settings.wifi.gate_way, sizeof(g_terminal_network_settings.wifi.gate_way), in_cfg->gate_way);
    hps_cstr_copy(g_terminal_network_settings.wifi.dns1, sizeof(g_terminal_network_settings.wifi.dns1), in_cfg->dns1);
    /* The on-disk slot is a fixed 32-byte field. PAL adds the NUL on load. */
    hps_cstr_copy_padded(g_terminal_network_settings.wifi.ssid, in_cfg->ssid,
                         sizeof(g_terminal_network_settings.wifi.ssid));
    hps_cstr_copy(g_terminal_network_settings.wifi.password, sizeof(g_terminal_network_settings.wifi.password), in_cfg->password);
    g_terminal_network_settings.wifi.encrypted_mode = in_cfg->secure_mode_status;
    return terminal_config_save_network();
}
static void tc_wifi_reset_adapter(void) {
    hps_memset(g_terminal_network_settings.wifi.ssid, 0, sizeof(g_terminal_network_settings.wifi.ssid));
    hps_memset(g_terminal_network_settings.wifi.password, 0, sizeof(g_terminal_network_settings.wifi.password));
    hps_memset(g_terminal_network_settings.wifi.local_ip, 0, sizeof(g_terminal_network_settings.wifi.local_ip));
    hps_memset(g_terminal_network_settings.wifi.subnet_mask, 0, sizeof(g_terminal_network_settings.wifi.subnet_mask));
    hps_memset(g_terminal_network_settings.wifi.gate_way, 0, sizeof(g_terminal_network_settings.wifi.gate_way));
    hps_memset(g_terminal_network_settings.wifi.dns1, 0, sizeof(g_terminal_network_settings.wifi.dns1));
    g_terminal_network_settings.wifi.encrypted_mode = 0;
}
static const wifi_config_ops_t k_tc_wifi_ops = { tc_wifi_load_adapter, tc_wifi_save_adapter, tc_wifi_reset_adapter };

