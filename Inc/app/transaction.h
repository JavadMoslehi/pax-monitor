#ifndef _TRANSACTION_H
#define _TRANSACTION_H
//==================================================================================================
#include "pal/sdk/net.h"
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
#include "app/transaction_types.h"
#include "app/tx/transaction_record.h"
//==================================================================================================


typedef struct {
	char mti[4 + 1];
	int trace_number;
	char reference_number[MAXIMUM_NUMBER_OF_REFERENCE_NUMBER + 1];
	char terminalId[MAXIMUM_NUMBER_OF_TERMINAL_ID + 1];
} transaction_unique_data;


//==================================================================================================
int transaction_get_action_code(Transaction* thisTransaction);
void transaction_set_action_code(Transaction* thisTransaction, int actionCode);
unsigned char transaction_get_iso_message_type(Transaction* thisTransaction);
void transaction_set_iso_message_type(Transaction* thisTransaction, char iso_message_type);
int transaction_reset(Transaction* thisTransaction);
int transaction_set_reference_number(Transaction *thisTransaction, char* inputReferenceNumber);
int transaction_set_track2(Transaction* thisTransaction, char* track2);
int transaction_set_amount(Transaction* thisTransaction, char* amount);
int transaction_kahroba_set_application_id(Transaction* thisTransaction, char* application_id);
void transaction_set_field55(Transaction* thisTransaction, char* field55);
void transaction_set_field56(Transaction* thisTransaction, char* field56);
int transaction_add_field55(Transaction* thisTransaction, char* field55);
bool transaction_is_kahroba(Transaction* thisTransaction);
void transaction_kahroba_set_bin(Transaction* thisTransaction, uint8_t* bin);
uint8_t* transaction_kahroba_get_bin(Transaction* thisTransaction);
bool transaction_kahroba_get_pin_requirement(Transaction* thisTransaction);
void transaction_kahroba_set_pin_requirement(Transaction* thisTransaction, bool pin_requirement);
void transaction_kahroba_set_last4_digits_of_pan(Transaction* thisTransaction, char* last4_digits_of_pan);
char* transaction_kahroba_get_last4_digits_of_pan(Transaction* thisTransaction);
void transaction_kahroba_set_application_lable(Transaction* thisTransaction, char* application_lable);
char* transaction_kahroba_get_application_lable(Transaction* thisTransaction);
void transaction_debug(Transaction *thisTransaction);
unsigned char transaction_is_equal_financial_to_verify(Transaction* transaction1, Transaction* transaction2);
bool transaction_save_in_last_transaction_file(Transaction* thisTransaction);
void transaction_set_ok_last_transaction(void);
int transaction_send(Transaction* transaction, int is_established_network);
void transaction_send_bill_inquiry(Transaction* transaction);
bool transaction_is_successful(Transaction* thisTransaction);
bool transaction_confirmation_of_financial_send(const Transaction* inputFinancialTransaction, bool b_connect, bool b_change_connection);
bool transaction_correction_of_financial_send(const Transaction* inputFinancialTransaction, bool b_connect, bool b_change_connection);
bool transaction_should_it_be_reversed(Transaction* thisTransaction);
bool transaction_is_financial_type(Transaction* transaction);
char* transaction_get_card_number(Transaction* thisTransaction, char* outputCardNumber);
//==================================================================================================
Transaction* transaction_get_date_time(Transaction* thisTransaction);
//===============================================================================================================================================
int transaction_read_from_the_end_of_file(Transaction* outputTransaction, char* inputFileName);
int transaction_write_at_the_end_of_file(Transaction* inputTransaction,const char* inputFileName);
//===============================================================================================================================================
void transaction_send_confirmation_before_reciept(Transaction* transaction);
void transaction_send_confirmation_after_reciept(Transaction* transaction);


void transaction_to_record(const Transaction *legacy, transaction_record_t *out_rec);
void transaction_from_record(const transaction_record_t *rec, Transaction *out_legacy);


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
int common_generate_random_number(int floor, int ceil, DateTime transactionDateTime);


extern int  _CharityIndex;
extern int  _CharityParentIndex;
extern int  _discountIndex;
extern int  _nOriginalAmount;
extern int  _nMerchantAmt;
extern char fixedAmount[12 + 1];
extern bool fixedOtherAmount;
extern int  prePrintFlag;

bool transaction_save_to_default_file(Transaction *thisTransaction, const char *filename);

#endif
