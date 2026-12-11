#ifndef _TERMINAL_H__//#ifndef __MERCHANT_H__
#define _TERMINAL_H__
//====================================================================================================
#include "app/primitive_types.h"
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
#include "pal/sdk/UI.h"
#include "pal/sdk/arabic_farsi_api.h"
#include "pal/sdk/Wifi.h"
#include "app/utility.h"
#include "pal/sdk/net.h"
#include "app/event_management.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "pal/sdk/Wifi.h"
#include "app/protocol/iso8583_message.h"
#include "hal/device/hal_lcd.h"
#include "pal/sdk/FileManagement.h"


//====================================================================================================
#define _PCPOS_ERR_TIMEOUT				-7 
#define _PCPOS_ERR_NO_CONNECTION		-10
//====================================================================================================
//bool terminalconfig_loadFile(void);
//bool terminalConfig_saveFile(void);


void merchant_format(void);
void merchant_change_host_ip(void);
void merchant_change_broadcast_ip_address(void);
void merchant_change_sub_network_mask(void);
void merchant_delete_reversal(void);
void merchant_change_host_port(void);
void merchant_change_local_ip(void);
void merchant_refound(void);
void merchant_show_terminal_info(void);
void merchant_save_secondary_receipt( Transaction*);
bool merchant_save_all_transaction( Transaction* lpTran);
bool merchant_print_secondary_receipt(void);
void merchant_check_terminal(void);
bool terminal_check_is_there_any_transaction_for_sending(void);
bool merchant_check_file_count(void);
bool terminal_send_the_remaining_transaction(bool b_change_connection);

char* pv_read_param3(char* input_string, int index, char* output_string, char seprator_character);


bool pv_check_transaction(Transaction* strTran , DateTime* dtGreg , int factorNum);
bool pv_check_transaction_by_factor( Transaction* strTran , int factorNum);
void terminal_show_transaction_totally_current_date(void);
void merchant_change_manager_password(void);
void terminal_show_transactionby_date(void);
void terminal_show_date_time_transaction(void);
void terminal_show_transactionsby_number(void);
void merchant_show_last_transaction(void);
void terminal_show_transaction_totally(void);
void terminal_show_transactions_all(bool b_just_print);
void terminal_show_transactionby_trace(void);
void terminal_show_transactionby_reference(void);
int terminal_check_transactionby_sale_id(char* szSaleID);
void terminal_show_transaction_last(void);
void merchant_show_transaction_column(unsigned char b_by_ref);
bool merchant_search_transaction(file_management* fs, Transaction* tran, DateTime* s_date, DateTime* e_date);
bool pv_merchant_receive_transaction(file_management* fs, Transaction* tran, DateTime* s_date, DateTime* e_date);
void merchant_show_transaction_by_factor_number(void);
void merchant_initialize_tran_info( Transaction*);
bool pv_find_transaction(int n_factor_number, DateTime* dtDate, Transaction* result);
bool pv_find_transaction_by_factor_number(int n_factor_number, Transaction* result);
int pv_find_transaction_refound(int n_factor_number, DateTime* dtDate, Transaction* result);

bool terminal_connect_to_tms_and_downloading_and_installing(void);


bool terminal_has_business_id();



void terminal_change_merchant_tel(void);
void terminal_change_merchant_zip(void);
void terminal_change_merchant_number(void);
void merchant_change_vouch_merchant_number(void);
void merchant_change_voucher_number(void);
void merchant_change_terminal_number(void);
void merchant_change_merchant_name(void);
void merchant_change_merchant_address(void);
void terminal_change_connection_apn(void);
void merchant_change_connection_local_port(void);
void merchant_change_connection_ssl(void);
void merchant_change_keyboard_beep(void);
void merchant_change_two_line(void);
void terminal_change_sleep(void);
void terminal_auto_change_connection(void);
//void merchant_ChangePreviousShift(void);
bool ui_change_print_current_shift(void);
void merchant_change_active_sim(void);

void merchant_change_show_transaction(int index);
void merchant_change_shift(void);
void merchant_reset_current_shift_report(void);
bool terminal_connect_to_tms(void);
void merchant_change_receipt_sign_lines(int lines);

int merchant_change_connection_type(int connType);

void merchant_change_lan_host_ip(void);
void merchant_change_lan_port_no(void);
void merchant_change_lan_local_port_no(void); 
void merchant_change_lan_dhcp(void);
void merchant_change_lan_local_ip(void);
void merchant_change_lan_gateway(void);
void merchant_change_lan_subnet_mask(void);

void merchant_change_wifi_dhcp(void);
void merchant_change_wifi_ip(void); 
void merchant_change_wifi_mask(void);
void merchant_change_wifi_gat(void);
bool merchant_wifi_search(void);
void merchant_wifi_off(void);
void merchant_wifi_on(void);

void terminal_terminal_config_change_hdlc_tel1(void);
void terminal_terminal_config_change_hdlc_tel2(void);
void merchant_change_hdlc_nii(void);
void merchant_change_hdlc_tone(void);

//bool terminal_connectToManagement(unsigned char, bool);
int terminal_connect_to_management(unsigned char, bool);

bool merchant_do_management_adv(unsigned char update_status);
bool merchant_do_management_check_terminal_change(bool* pbMerchantChanged, bool* pbTerminalChanged);
bool merchant_do_management(bool*, bool);
bool terminal_load_management(void);
void terminal_save_management(void);

void merchant_reset_app_all(void);
int terminal_show_transaction_summary(int n_number, DateTime* s_date, DateTime* e_date, DateTime* s_time, DateTime* e_time, bool b_only_sale, const char* sz_terminal_id, short n_shift);
int terminal_shifts_show_transaction_summary(int n_number, DateTime* s_date, DateTime* e_date, DateTime* s_time, DateTime* e_time, bool b_only_sale, const char* sz_terminal_id);
int merchant_show_last_transaction_summary( Transaction* pTranInfo);
void merchant_print_cnn_settings(void);
bool terminal_connect_to_get_multi_merchant_config(void);




//bool merchant_UpdateNikookariFile(void);









void merchant_show_shiftsby_date(void); 
void merchant_show_shiftsby_number(int flag, const char* szTerminal, const char* szMerchant);
bool merchant_load_current_shift(const char*);
bool merchant_load_current_shift_v2(const char*);
void merchant_show_shifts_all(void); 
void merchant_show_current_shift(void);
bool merchant_load_shift(const char* sz_terminal_id, int n_shift,  Shift* pShift);
bool merchant_save_current_shift(const char* sz_terminal_id);
bool merchant_reset_current_shift(const char* sz_terminal_id);
bool merchant_add_new_shift(const char* sz_terminal_id);
void merchant_add_trans2_shift(const  Transaction* pTrans);
void terminal_shifts_reset(bool b_wrnng, const char* sz_terminal_id);
void terminal_shifts_reset_shifts_reports(bool b_transaction);
int merchant_reset_pass(int flag_type);
int merchant_change_pass(int flag_Type);
int pv_merchant_receive_transaction2(file_management* fs,  Transaction* tran, DateTime* s_date, DateTime* e_date) ;

void terminal_confirmation_of_financial_send(Transaction* pTranInfo);



unsigned char terminal_is_successful_sending_remain_transaction();

bool merchant_detect_is_duplicate_transaction_by_reference_number(Transaction* inputTransaction);

int merchant_show_last_transaction_summary_and_get_confirm(Transaction* pTranInfo);





//-----------------------------------------------------------------------------------------------------------------------------------------------
unsigned char to_bcd(unsigned char c);
void terminal_get_date_time(DateTime* outputDateTime);
void terminal_set_date_time(DateTime* inputDateTime);
//-----------------------------------------------------------------------------------------------------------------------------------------------

int terminal_picc_detector();
Transaction* terminal_get_last_transaction_from_file_by_terminal_id(Transaction* outputTransaction, char* inputTerminalId);

bool terminal_check_shift();
char* pv_read_param2(char* p, char* buffer);
char* pv_read_param4(char* input_string, int index, char* output_string, char* separatorString);

extern char reportTerminalID[9];
extern char reportMerchantID[16];
extern DateTime reportStartDate;
extern DateTime reportEndDate;
extern DateTime reportStartTime;
extern DateTime reportEndTime;

#endif

