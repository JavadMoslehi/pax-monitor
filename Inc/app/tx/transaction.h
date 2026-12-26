#ifndef _TRANSACTION_H
#define _TRANSACTION_H
#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"
//==================================================================================================
#include "hal/net/hal_net.h"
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
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "app/ui/app_ui.h"
#include "app/protocol/messaging.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
#include "app/tx/transaction_types.h"
#include "app/tx/transaction_record.h"
#include "app/tx/transaction_debug.h"
//==================================================================================================


typedef struct {
	hps_cstr_field(mti, 4);
	int trace_number;
	hps_cstr_field(reference_number, MAXIMUM_NUMBER_OF_REFERENCE_NUMBER);
	hps_cstr_field(terminal_id, MAXIMUM_NUMBER_OF_TERMINAL_ID);
} transaction_unique_data;


//==================================================================================================
int transaction_get_action_code(transaction_t* current_transaction);
void transaction_set_action_code(transaction_t* current_transaction, int actionCode);
unsigned char transaction_get_iso_message_type(transaction_t* current_transaction);
void transaction_set_iso_message_type(transaction_t* current_transaction, char iso_message_type);
int transaction_reset(transaction_t* current_transaction);
int transaction_set_reference_number(transaction_t *current_transaction, char* inputReferenceNumber);
int transaction_set_track2(transaction_t* current_transaction, char* track2);
int transaction_set_amount(transaction_t* current_transaction, char* amount);
int transaction_kahroba_set_application_id(transaction_t* current_transaction, char* application_id);
bool transaction_is_kahroba(transaction_t* current_transaction);
void transaction_kahroba_set_bin(transaction_t* current_transaction, uint8_t* bin);
uint8_t* transaction_kahroba_get_bin(transaction_t* current_transaction);
bool transaction_kahroba_get_pin_requirement(transaction_t* current_transaction);
void transaction_kahroba_set_pin_requirement(transaction_t* current_transaction, bool pin_requirement);
void transaction_kahroba_set_last4_digits_of_pan(transaction_t* current_transaction, char* last4_digits_of_pan);
char* transaction_kahroba_get_last4_digits_of_pan(transaction_t* current_transaction);
void transaction_kahroba_set_application_lable(transaction_t* current_transaction, char* application_lable);
char* transaction_kahroba_get_application_lable(transaction_t* current_transaction);
bool transaction_save_in_last_transaction_file(transaction_t* current_transaction);
void transaction_set_ok_last_transaction(void);
int transaction_send(transaction_t* transaction, int is_established_network);
bool transaction_is_successful(transaction_t* current_transaction);
bool transaction_send_confirmation(const transaction_t* original_transaction, bool connect_first, bool allow_connection_change);
bool transaction_send_reversal(const transaction_t* original_transaction, bool connect_first, bool allow_connection_change);
bool transaction_should_it_be_reversed(const transaction_t* current_transaction);
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
void transaction_debug_build_confirmation(const transaction_t *original);
#endif
bool transaction_is_financial_type(const transaction_t* transaction);
char* transaction_get_card_number(transaction_t* current_transaction, char* outputCardNumber);
//==================================================================================================
transaction_t* transaction_fill_data_time(transaction_t* self);
transaction_t* transaction_get_date_time(transaction_t* current_transaction);
//===============================================================================================================================================
int transaction_read_from_the_end_of_file(transaction_t* outputTransaction, char* inputFileName);
int transaction_write_at_the_end_of_file(transaction_t* input_transaction,const char* inputFileName);
//===============================================================================================================================================
void transaction_send_confirmation_before_reciept(transaction_t* transaction);
void transaction_send_confirmation_after_reciept(transaction_t* transaction);


void transaction_to_record(const transaction_t *legacy, transaction_record_t *out_rec);
void transaction_from_record(const transaction_record_t *rec, transaction_t *out_legacy);


/* Financial amount & bill validation helpers */
void common_convert_amount2_string(unsigned long amount, char* sz_text);
void common_convert_string2_amount(char* sz_text, unsigned long* pAmount);
void common_thousands_group(char* szInput, char* szOutput);
void common_add_amounts(const char* amt1, const char* amt2, char* output);
void common_add_amounts_report(const char* amt1, const char* amt2, char* output);
bool common_check_bill_id(char* Bbuffer);
bool common_check_bill_amount(char* bufferID, char* bufferAmount);
bool common_check_bill_id_new(char* Bbuffer);
bool common_check_bill_amount_new(char* bufferID, char* bufferAmount);
bool common_check_national_code(const char* p);
const char*common_get_res_value(int n_process_code);
int common_generate_random_number(int floor, int ceil, hps_datetime_t transactionDateTime);


extern int  _CharityIndex;
extern int  _CharityParentIndex;
extern int  _discountIndex;
extern int  _nOriginalAmount;
extern int  _nMerchantAmt;
hps_cstr_extern(fixedAmount, 12);
extern bool fixedOtherAmount;
extern int  prePrintFlag;

bool transaction_save_to_default_file(transaction_t *current_transaction, const char *filename);


#ifdef __cplusplus
extern "C" {
#endif
/* New transaction only. Resets all fields, including previous card and result data. */
transaction_t *transaction_init(transaction_t *self, char iso_msg_type, int process_code);
/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
transaction_t *(transaction_default)(transaction_t *self);
transaction_t *(transaction_copy)(transaction_t *self, const transaction_t *other);
transaction_t *(transaction_move)(transaction_t *self, transaction_t *other);
void (transaction_clear)(transaction_t *self);
void (transaction_swap)(transaction_t *a, transaction_t *b);
bool (transaction_is_valid)(const transaction_t *self);
bool (transaction_equals)(const transaction_t *a, const transaction_t *b);
bool (transaction_is_default)(const transaction_t *self);
uint8_t *(transaction_to_string)(const transaction_t *self, uint8_t *buffer, size_t capacity);

transaction_t (transaction_value)(char iso_msg_type, int process_code);
transaction_t (transaction_make)(char iso_msg_type, int process_code);
#define transaction_make transaction_value
#ifdef __cplusplus
}
#endif

#endif
