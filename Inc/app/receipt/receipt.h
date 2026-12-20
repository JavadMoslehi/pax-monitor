
/*
 * Reciept.h -- Layered Receipt & Printing Architecture
 * 
 * Layer 1: Physical Paper Receipt (رسید کاغذی) - Thermal printer formatting, headers, footers, cutting.
 * Layer 2: Screen Display Preview Receipt (رسید نمایشی) - UI display buffers, scrollable views.
 * Layer 3: Common Formatting & Data Renderers (توابع مشترک رندرینگ اطلاعات تراکنش و شیفت).
 */

#ifndef _RECIEPT_H_
#define _RECIEPT_H_

#include "app/tx/transaction_types.h"
#include "app/config/shift.h"

#define RECIEPT_PAPER_IS_FOR_CUSTOMER                   0
#define RECIEPT_PAPER_IS_FOR_MERCHANT                   1
#define RECIEPT_PAPER_FOR_AGAIN                         2
#define RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED      3
#define RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING       4
#define RECIEPT_PAPER_FOR_BONUS                         5

/* ==========================================================================
 * LAYER 1: Physical Paper Receipt APIs (رسید کاغذی)
 * ========================================================================== */
void printform_print_merchants_report(bool updated, char *merchant, char *terminal_id);
bool printform_print_force(bool b_ui, bool b_feed);
void printform_print_header(const char* terminal_id_text);
void printer_print_transaction_title(const char* sz_text);
void reciept_paper_print_title_of_charge_type(transaction_t* transaction, int b_sec);
void printform_print_charge_help(transaction_t*);
void printform_print_charge_code(transaction_t*);
void printform_print_charge_serial(transaction_t*);
void printform_print_factor_number(int factor_number);
void printform_print_solid_line(void);
void printform_print_field(const char* szFieldNameUtf8, char *sz_data);
void printform_print_line_resource(const char* szTextUtf8, char Align);
void reciept_paper_print_date_time(const transaction_t*);
void printform_print_current_date_time_legacy(void);
void reciept_paper_print_merchant_id(transaction_t* pti);
void reciept_paper_print_terminal_id(transaction_t* pti);
void printform_print_report_date_header2_1(transaction_t* transaction, const char* title);
void printform_print_settlement_header(transaction_t* Tran_info);
void printform_print_settlement_header2(transaction_t* Tran_info);
void reciept_paper_print_card_number(transaction_t *transaction);
void receipt_show_service(const transaction_t *transaction, bool allow_print);
/* Output holds MAXIMUM_NUMBER_OF_AMOUNT digits and a terminator. */
void receipt_purchase_amount(const transaction_t *transaction, bool customer_copy, char *amount);
void printform_print_amount(const char* szFieldNameUtf8, char* amount, int b_rev);
void printform_print_volum(const char* szFieldNameUtf8, char* amount, int b_rev);
bool printform_print_receipt_header(transaction_t*);
bool printform_print_receipt_remnent(transaction_t*);
bool printform_print_current_turn_of_business_turning(transaction_t *transaction, int number);
bool printform_print_transaction_failed(transaction_t *transaction);
bool printform_print_bonus(transaction_t *transaction);
void printform_pre_print_failed(transaction_t *transaction, int shift);
void printform_pre_print_failed_charge(transaction_t *transaction);
void printform_print_shift(terminal_shift_t *shift, terminal_shift_t *current);
void printform_print_print_settlemnet2(transaction_t *transaction);
void printform_print_serialand_version(void);
void reciept_paper_print_transaction_again(transaction_t *transaction);
void printform_print_trans_col_reference(transaction_t *transaction);
void printform_print_trans_col(transaction_t *transaction);
void printform_print_brand_footer(void);
void print_rep_scroll_trans_details(transaction_t *transaction);
void reciept_demo_show_transaction(transaction_t *transaction);
bool receipt_print_transaction(transaction_t*, int n_print_num);

/* ==========================================================================
 * LAYER 2: Screen Display Preview Receipt APIs (رسید نمایشی روی ال سی دی)
 * ========================================================================== */
bool reciept_display_preview_transaction(transaction_t* transaction, int n_print_num);
bool reciept_display_preview_report(void);

/* ==========================================================================
 * LAYER 3: Common Data Renderers & Formatters
 * ========================================================================== */
void reciept_common_format_amount(const char* srcAmount, char* outFormatted);

#endif /* _RECIEPT_H_ */
