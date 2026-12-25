#ifndef _CUSTOMER_H_
#define _CUSTOMER_H_
#include "app/menu/menu_result.h"
#include "hps/string/hps_fixed_str.h"

#include "app/base/primitive_types.h"
#include "app/config/terminal_config.h"


#include "app/customer/picc_test.h"


#include "app/customer/customer_result.h"

bool has_contactless_reader(void);


////-------------------------------------------------------------------------------------------------------------
//typedef struct {
//	struct {
//		char track2[38];
//		char plainTextPin1[4 + 1];
//		char cipherTextPin1[16 + 1];
//	} magneticCard;
//	
//
//} Customer;
//Customer customer;
////-------------------------------------------------------------------------------------------------------------
hps_cstr_field(customer_magnetic_card_track2, 37);
hps_cstr_field(customer_magnetic_card_plained_text_pin1, 4);
//-------------------------------------------------------------------------------------------------------------
customer_result_t customer_venon_register(void);
customer_result_t customer_venon_purchase(void);
customer_result_t customer_purchase(bool with_purchase_id);
customer_result_t customer_bill_pay(void);
customer_result_t test_unit_purchase(bool with_purchase_id);
void cust_customer_reset(void);

bool cust_check_printer_paper(void);
void customer_initialize_transaction(transaction_t* transaction, char iso_message_type);
bool customer_check_transaction_result(transaction_t* transaction);


int customer_tap_kahroba_or_swipe_magnetic_card(transaction_t* outputTransaction, char* outputTrack2);


customer_result_t customer_oil_getBalance(int);
customer_result_t customer_oil_inquiery(int);


customer_result_t customer_account_get_balance(void);
customer_result_t customer_normal_charge(simcard_operator, unsigned long amount);
customer_result_t customer_direct_charge(topup_type type, char * i_amount, char * i_n_mobile_no, simcard_operator i_OperatorType);
customer_result_t cust_Nikookari(void);
customer_result_t customer_bill_inquiry( transaction_t* pti);
int cust_change_auto_connection_type(int b_flag_connect, int TryCount);
int read_delimilator(char* begin, char* out, char delimitor, int skip);
bool _show_transaction_summary_on_up_down_key(int n_number, const char* terminal_id_text);
menu_result menu_rep_trans_scroll_sale(const char* terminal_id_text);
menu_result menu_rep_trans_scroll_charge(const char* terminal_id_text);
menu_result menu_rep_trans_scroll_bill(const char* terminal_id_text);
menu_result menu_rep_trans_scroll_all(const char* terminal_id_text);
void menu_rep_trans_scroll(char _transkind, int _trans_count, const char* terminal_id_text);
void _print_details_on_screen( transaction_t* tran_info, char *_sz_temp_title, int _trans_count, int _counter);
int _get_next_position(int _cur_position, char _trans_kind);
int _get_prior_position(int _cur_position, char _trans_kind);
void _print_rep_scroll_trans_details( transaction_t *tran_info);


customer_result_t customer_bakery_print_current_turn_for_customer();
customer_result_t customer_turning_print_current_turn_for_customer();
bool cust_is_this_card_track2_for_noor_institute(char* inputTrack2);
bool cust_check_shift_limit(const char* terminal_id_text);


customer_result_t customer_terme_card_get_balance(void);
customer_result_t customer_contact_less_transaction();

//----------------------------------------------------------------------------------------------


void set_sale_and_balance_tpdu(char* tpdu);
char* get_sale_and_balance_tpdu();


//===============================================================================================

#endif


