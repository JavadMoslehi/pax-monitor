#ifndef _CUSTOMER_H_
#define _CUSTOMER_H_

#include "app/primitive_types.h"
#include "app/config/terminal_config.h"









typedef enum {
	PICC_NOT_OK,
	PICC_OK,
	PICC_NOT_EXIST,
	PICC_CANCELED,
}picc_test;



typedef enum {
	CUSTOMER_OK,
	CUSTOMER_NOK,
	CUSTOMER_FAIL
} CustomerResult;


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
char customer_magnetic_card_track2[38];
char customer_magnetic_card_plained_text_pin1[4 + 1];
char customer_magnetic_card_ciphered_text_pin1[16 + 1];
//-------------------------------------------------------------------------------------------------------------
void cust_customer_reset(void);

bool cust_check_printer_paper(void);
void customer_initialize_transaction(Transaction* transaction, char iso_message_type);
bool customer_check_transaction_result(Transaction* transaction);



int customer_tap_kahroba_or_swipe_magnetic_card(Transaction* outputTransaction, char* outputTrack2);


CustomerResult customer_oil_getBalance(int);
CustomerResult customer_oil_inquiery(int);


CustomerResult customer_account_get_balance(void);
CustomerResult customer_normal_charge(simcard_operator, unsigned long amount);
CustomerResult customer_direct_charge(topup_type type, char * i_amount, char * i_n_mobile_no, simcard_operator i_OperatorType);
CustomerResult cust_Nikookari(void);
CustomerResult customer_bill_inquiry( Transaction* pti);
int cust_change_auto_connection_type(int b_flag_connect, int TryCount);
int read_delimilator(char* begin, char* out, char delimitor, int skip);
bool _show_transaction_summary_on_up_down_key(int n_number, const char* sz_terminal_id);
menu_result menu_rep_trans_scroll_sale(const char* sz_terminal_id);
menu_result menu_rep_trans_scroll_charge(const char* sz_terminal_id);
menu_result menu_rep_trans_scroll_bill(const char* sz_terminal_id);
menu_result menu_rep_trans_scroll_all(const char* sz_terminal_id);
void menu_rep_trans_scroll(char _transkind, int _trans_count, const char* sz_terminal_id);
void _print_details_on_screen( Transaction* tran_info, char *_sz_temp_title, int _trans_count, int _counter);
int _get_next_position(int _cur_position, char _trans_kind);
int _get_prior_position(int _cur_position, char _trans_kind);
void _print_rep_scroll_trans_details( Transaction *tran_info);



CustomerResult customer_bakery_print_current_turn_for_customer();
CustomerResult customer_turning_print_current_turn_for_customer();
bool cust_is_this_card_track2_for_noor_institute(char* inputTrack2);
bool cust_check_shift_limit(const char* sz_terminal_id);




CustomerResult customer_terme_card_get_balance(void);
CustomerResult customer_contact_less_transaction();

//----------------------------------------------------------------------------------------------




void set_sale_and_balance_tpdu(char* tpdu);
char* get_sale_and_balance_tpdu();


//===============================================================================================

#endif


