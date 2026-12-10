#ifndef __UI_H__
#define __UI_H__

#include "app/menu_types.h"
#include "app/transaction_types.h"


enum TEXT_ALIGNMENT {
    ALIGN_LEFT,
    ALIGN_CENTER,
    ALIGN_RIGHT
};

struct UI_PAGE {
    char sz_line[3][96];
    enum TEXT_ALIGNMENT m_LineAlignment[3];
};

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "pal/sdk/arabic_farsi_api.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "pal/sdk/ssl.h"
#include "pal/sdk/Wifi.h"
#include "app/customer.h"
#include "app/utility.h"
#include "pal/sdk/net.h"
#include "pal/pal_font.h"
#include "app/language.h"

bool ui_show_transaction_error_with_timeout(Transaction* thisTransaction, bool print_status, uint16_t timeout);
bool ui_show_communication_error_with_timeout(int error_number, bool print_status, uint32_t timout);
bool ui_get_confirm_from_user(unsigned short time_out);
bool ui_confirm_reseting_turning();
bool ui_pinpad_simul_password(void);
bool ui_pinpad_card_swipe(void);
bool ui_change_get_pin_remotely(void);
bool ui_business_setting_turning_ratings_enable(void);
bool ui_change_reciept_paper_highlight(void);
bool ui_display_string(const char* ids_string);

bool ui_change_confirmation_transaction_status(void);
#ifndef RELEASE
void ui_show_boot_debug_notice(void);
#endif
menu_result ui_show_menu(Menu* p);
bool ui_get_manager_pin_for_dynamic_password(char* sz_pin, const char *n_field);
bool pv_get_pin_prompt(char* sz_pin, const char* szLine1, const char* szLine2, char* amt);
bool pv_get_pin_prompt_show_box(char* sz_pin, const char* szField, const char* szLine1, const char* szLine2);
bool pv_get_dynamic_password_from_user(char* sz_pin, const char *title, const char *prompt);
bool ui_get_pin(char* sz_pin, bool b_sec, char* amt);
bool ui_get_terminal_pin(char* sz_pin, const char *n_field);
bool ui_get_manager_pin(char* sz_pin, const char *n_field);
bool ui_get_s_hift_user_pin(char* sz_pin);
bool ui_get_private_pin(char* sz_pin);
bool ui_get_new_pin(char* sz_pin);
bool ui_get_new_pin_admin(char* sz_pin , int step);
bool ui_reget_new_pin(char* sz_pin);
bool ui_show_swipe_magnet(void);
bool ui_show_out_of_paper_retry(void);
bool ui_get_volum(char* , int type);
bool ui_get_amount(char* , bool is_market);
bool ui_get_amount_bonus(char* pAmount);
bool ui_get_peyment_count(char* sz_peyment_count);
bool ui_get_merchant_host_ip(void);
bool ui_get_merchant_wifi_ip(void);
bool ui_get_merchant_wifi_mask(void);
bool ui_get_merchant_wifi_gat(void);
bool ui_get_merchant_broadcast_ip_ip(void);
bool ui_get_merchant_sub_network_mask(void);
bool ui_get_merchant_host_port(void);
bool ui_support_get_test_ip(char *ip_buf, size_t ip_cap);
bool ui_support_get_test_port(unsigned short *out_port);
void ui_support_run_ping_test(const char *ip);
void ui_support_run_tcp_test(const char *ip, unsigned short port);
bool ui_get_merchant_local_ip(void);
bool ui_display_number_without_editable(char* buffer, int n_max_length, int n_line, bool b_get_dot, bool b_group_number, bool b_no_first_zero, bool b_not_empty);
bool ui_get_number(char* buffer,int n_max_length,int n_line, int b_get_dot, bool b_group_number, bool b_no_first_zero, bool b_not_empty);
bool ui_get_number_new(char* buffer,int n_max_length,int n_line, bool b_get_dot, bool b_group_number, bool b_no_first_zero, bool b_not_empty);
bool ui_get_number_range(char *buffer, size_t minLen, size_t maxLen, int n_line, bool b_get_dot, bool b_group_number, bool b_no_first_zero);
bool ui_get_alpha_range(char *buffer, size_t minLen, size_t maxLen, int n_line, bool alnum, bool uppercase);
bool ui_get_bill_id(char* buffer);
void ui_show_try_after15_minutes();
bool ui_get_bill_amount(char* bufferID, char* bufferAmount);
bool ui_show_bill_details(char* bufferID, char* bufferAmount);
void ui_show_doing_transaction(void);
void ui_show_doing_verify(void);
void ui_show_reversal_not_done(void);
void ui_transaction_not_found(void);
void ui_show_transaction_error(int n_error);
bool ui_print_customer_receipt(void);
void ui_show_pick_your_receipt_up(void);
void ui_show_terminal_info(void);
void ui_show_service_inactive(void);
void ui_show_amount(unsigned long amountpass, int line_num);
void ui_show_text_with_alignment(int n_line,enum TEXT_ALIGNMENT alignment,const char* sz_text);
void ui_show_page(struct UI_PAGE* lpPages,int n_count);
void ui_show_secondary_receipt_error(void);
void ui_show_transaction_not_found(void);
void ui_show_waitfor_information(void); 
void ui_process_information_was_successfull(void);
void ui_process_information_was_not_successfull(void);
bool ui_show_communication_error(int n_error, int b_print);
int ui_get_factor_number(void);
void ui_show_reversal_successful(void);
void ui_show_verify_successful(void);
void ui_show_verify_not_done(void);
void ui_show_invalid_pin(void);
void ui_show_pay_id(void);
bool ui_get_shamsi_date(DateTime* dtGreg,const char* szline1,const char* szline2);
bool ui_get_date_1(char* buffer,int n_line);
bool ui_get_date1(char* buffer, int n_line, int flag);
bool ui_get_date(char* buffer, int n_line, int flag, int* timeTypeOutput);
bool ui_get_shamsi_time(DateTime* dtGreg,const char* szline1,const char* szline2);
bool ui_get_time_1(char* buffer,int n_line,int szline2);
bool ui_get_time(char* buffer, int n_line, int line2, int timeType);
void ui_show_receiving_data(void);
void ui_show_sending_data(void);
void ui_show_connecting(void);
void ui_show_menu_second(void);
void ui_show_settlement_success(void);
void ui_show_password_changed(void);
void ui_show_password_does_not_match(void);
void ui_show_refound_failed(void);
void ui_show_refound_success(void);
void ui_show_max_file_count(void);
bool ui_is_settlement(void);
char ui_show_menu_reversal(void);
void ui_show_dialing(void);
void ui_bill_inq_failed(int i_code);
bool ui_show_transaction_error2(Transaction* Trans, int b_print);
void ui_show_transaction_successfull();
bool ui_get_national_code(char* outputNationalCodeString);
bool ui_get_sale_id(char* buffer);
int ui_get_numberof_report(bool);
bool ui_get_trace_numberfor_rep(char* buffer);
bool ui_get_rerefence_numberfor_rep(char* buffer);
bool ui_get_rerefence_number(const char *n_field, char* buffer);
int ui_get_numberof_charges(void);
int ui_get_numberof_shift_user(void);
int ui_get_idof_shift_user(const char* txt,char* o_data);
simcard_operator ui_get_mobile_no(char * o_mobile_no);
bool ui_get_factor_no(char* buffer);
bool ui_get_user_id(char* buffer);
bool ui_get_customer_id(char* buffer);

//bool ui_confirmResetingBakeryTurning(int titleId);
bool ui_confirm_reseting_bakery_turning();
void ui_show_transaction_un_successfull();

void ui_this_device_does_not_support();
bool ui_change_claculator_status(void);
void ui_show_terminal_has_no_config();
void ui_show_approximate_smart_card_or_mobile(void);

char ui_show_not_implemented(void);
bool ui_change_merchant_tel_number(void);
bool ui_merchant_information_change_zip(void);
bool ui_change_merchant_name(void);
bool ui_change_merchant_address(void);
bool ui_change_merchant_number(void);
bool ui_change_vouch_merchant_number(void);
bool ui_change_terminal_number(void);
bool ui_change_voucher_number(void);
bool ui_change_connection_apn(void);
bool ui_ente_wifi_pass(char *); 
bool ui_change_connection_local_port(void);
bool ui_change_connection_wifi_local_port(void);
bool ui_change_connection_ssl(void);
bool ui_change_keyboard_beep(void);
bool ui_change_two_line(void);
bool ui_change_receipt_sign(void);
bool ui_change_sleep(void);
bool ui_auto_change_connection(void);
bool ui_change_previous_shift(void);
bool ui_get_text(char* buffer, int n_max_length, int n_line, int bShiftOn);
bool ui_get_text_farsi(char* buffer, int n_max_length, int n_line);

bool ui_show_balance(const  Transaction* lpTran);
bool ui_change_show_transaction(const char* szTitleUtf8, int index);
void ui_show_about();
bool ui_show_change_active_sim();
void ui_show_no_sim_card();

#define DIALOG_OK_CANCEL		0
#define DIALOG_SHOW_NO_SLEEP	1
#define DIALOG_SHOW_SLEEP		2
#define DIALOG_SHOW_ANY_KEY		3
#define DIALOG_CANCEL_OK		4
#define DIALOG_PLS_WAIT		    5

bool ui_show_dialog_internal(int n_dlg_type, const char* szLine0, const char* szLine1, const char* szLine2, const char* szLine3, const char* szLine4);
bool ui_show_dialog(int n_dlg_type, int n_args, ...);
bool ui_net_setting_hdlc_change_tel_number(int index);
bool ui_net_setting_hdlc_change_nii();
bool ui_net_setting_hdlc_change_tone();
bool ui_net_setting_lan_change_dhcp(void);
bool ui_net_setting_lan_change_host_ip(void);
bool ui_net_setting_lan_change_port_number(void);
bool ui_net_setting_lan_change_local_port_number(void);
bool ui_net_setting_lan_change_local_ip(void);
bool ui_net_setting_lan_change_gateway_ip(void);
bool ui_net_setting_lan_change_subnet_mask_ip(void);
bool ui_net_setting_wifi_change_dhcp(void);
bool ui_get_management_code(void);
bool ui_confirm(const char* amt);
int ui_confirm_amount(const char* amt);
int ui_confirm_amount2(const char* amt);
bool ui_confirm_id(const char* txt , const char* id);
void ui_show_idle_screen(void);
void ui_advance_idle_frame(void);
bool ui_net_setting_hdlc_change_baudrate(void);
bool ui_change_auto_merchant_receipt(void);
bool ui_change_customer_receipt(void);
bool ui_change_bill_sec_receipte(void);
int ui_get_numberof_shift(char *);
bool ui_get_merchant_id_and_terminal_id_from_user(char* sz_terminal_id, char* sz_merchant_id, char b_pass);




bool ui_kish_lover_second_market_do_you_want_to_use_from_your_credit(const char* amt);

bool ui_get_amount_editable(char* pAmount, bool is_market);
bool ui_select_shift_status();
void ui_show_shift_not_active();
void ui_show_terminal_has_no_shift();
bool ui_show_battery_percentage();
bool ui_set_system_date_time();
bool ui_show_developer_version();
bool ui_show_default_date_time(char* dateTime, DateTime* dt);





#endif

