#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_storage.h"
#include "pal/net/pal_network_io.h"
#include "pal/ui/pal_screen_io.h"
#include "hps/encoding/hps_hex.h"
#include "hps/memory/hps_memory.h"
#include "app/customer/customer.h"
#include "pal/monitor/pal_system.h"
#include "pal/monitor/pal_serial.h"
#include "pal/monitor/pal_magcard.h"
#include "hps/memory/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(cust_rrn_pool, 16u, 8u)
#include "pal/monitor/pal_timer.h"
//=============================================================================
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
#include "hal/net/hal_net.h"
#include "app/startup/event_management.h"
#include "app/ui/utility.h"
#include "pal/net/pal_wifi.h"
#include "pal/net/pal_wireless.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/storage/hal_storage.h"
#include "app/receipt/receipt.h"
#include "app/protocol/iso8583_message.h"
#include "app/tx/transaction.h"
//=============================================================================
unsigned char has_been_entered_pin1_by_pos;

//=============================================================================================================
extern bool repscroll_HeaderMustPrint ;//defined in PrintForm....(F.F.)
//=============================================================================================================
int _rep_trans_scroll_all_count;
int _rep_trans_scroll_sale_count;
int _rep_trans_scroll_charge_count;
int _rep_trans_scroll_bill_count;
hps_cstr_field(_rep_trans_scroll_positions, 99);
//=============================================================================================================
char* cust_generate_and_set_rrn_for_transaction(transaction_t *transaction) {
	char* reference_number = (char *)cust_rrn_pool_malloc(sizeof(char) * (12 + 1));
	//=============================================================================================
	{
		int random_number = common_generate_random_number(10000, 90000, transaction->date_time.solar);
		hps_cstr_field(string_of_random_number, 5);
		hps_zero_obj(string_of_random_number);
		hps_cstr_format(string_of_random_number, sizeof(string_of_random_number), "%05d", random_number);
		hps_memcpy(reference_number + 0, string_of_random_number, 5);
	}
	//=============================================================================================
	{
		int spent_days_from_starting_solar_year = date_time_get_spent_days_from_start_of_solar_year(&transaction->date_time.solar);
		hps_cstr_field(string_of_spent_days_from_starting_solar_year, 3);
		hps_cstr_format(string_of_spent_days_from_starting_solar_year, sizeof(string_of_spent_days_from_starting_solar_year), "%03d", spent_days_from_starting_solar_year);
		hps_memcpy(reference_number + 0 + 5, string_of_spent_days_from_starting_solar_year, 3);
	}
	//=============================================================================================
	{
		hps_cstr_field(string_of_audit_number, 12);
		hps_cstr_field(two_last_digits_of_audit_number, 2);

		hps_zero_obj(string_of_audit_number);
		hps_zero_obj(two_last_digits_of_audit_number);
		
		hps_cstr_format(string_of_audit_number, sizeof(string_of_audit_number), "%d", transaction->reference.stan);//sprintf(stringOfAuditNumber, "%lld", transaction->auditNumber);
		
		if (hps_cstr_length(string_of_audit_number) > 1) {
			hps_memcpy(two_last_digits_of_audit_number, string_of_audit_number + (hps_cstr_length(string_of_audit_number) - 2), 2);
		}
		else {
			two_last_digits_of_audit_number[0] = '0';
			two_last_digits_of_audit_number[1] = string_of_audit_number[0];
		}
		hps_memcpy(reference_number + 0 + 5 + 3, two_last_digits_of_audit_number, 2);
	}
	//=============================================================================================
	{
		hps_cstr_field(string_of_transaction_seconds, 2);
		hps_zero_obj(string_of_transaction_seconds);
		hps_cstr_format(string_of_transaction_seconds, sizeof(string_of_transaction_seconds), "%02d", transaction->date_time.solar.second);
		hps_memcpy(reference_number + 0 + 5 + 3 + 2, string_of_transaction_seconds, 2);
	}
	//=============================================================================================
	reference_number[0 + 5 + 3 + 2 + 2] = '\0';
	//=============================================================================================
	transaction_set_reference_number(transaction, reference_number);
	//=============================================================================================
	return reference_number;
}
//=============================================================================
//=============================================================================
int cust_change_auto_connection_type(int b_flag_connect, int TryCount) {
	int connect_first = false;
	int i = 0;
	int ret = -1;

	m_force_disconnect = true;
	if (terminal_config_get_auto_change_connection_type_status() == false) {
		return -1;
	}

	for(i = 0 ; i < TryCount ; i++) {
		if (ui_show_dialog(DIALOG_OK_CANCEL, 1, TR("از نوع اتصال دیگر استفاده شود؟", "Try the other network type?"))) {
			if(terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				int res = -1;
				res = merchant_change_connection_type(CONNECTION_TYPE_WIFI);
				if(res != -1) {
					screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_ENABLE);
					m_auto_change_connection = true;
					ret = res;
					break;
				}
			} else if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
				int res = -1;
				res = merchant_change_connection_type(CONNECTION_TYPE_GPRS);
				if(res != -1) {
					terminal_refresh_mobile_data_icon();
					m_auto_change_connection = true;
					ret = res;
					break;
				}
			}

			if (b_flag_connect) {
				connect_first = net_connect();
				if (connect_first) {
					break;
				}
			} else {
				if (ret == 1) {
					break;
				}
			}
		} else {
			ret = -1;
			break;
		}
	}
	return ret;
}
bool cust_check_trans_limit(transaction_t* pti) {
	//TODO: Added for handling flash memory pos and maximum file transactions
	int maximum_file_count = 0;
	switch (g_device_model) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
	maximum_file_count = MAX_FILE_COUNT;
		break;
	case DEVICE_MODEL_S910_COLOR:
	maximum_file_count = MAX_FILE_COUNT / 8;
		break;
	case DEVICE_MODEL_S910_MONO:
    maximum_file_count = MAX_FILE_COUNT / 16;
		break;
	}

	if (terminal_config_get_merchant_current_shift(pti->terminal_id)->shift_number == 0) {
		merchant_load_current_shift(pti->terminal_id);
	}
	
	//if (pal_storage_file_exists_status(FILE_NAME_OF_LAST_TRANSACTION) == -1) {
	//	return true;
	//}
	//BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS
	if (file_management_get_file_size_by_name((char *)terminal_config_get_all_transactions_file_name(pti->terminal_id)) >=
		(int)(/*MAX_FILE_COUNT*/(maximum_file_count - 1) * transaction_storage_size())) {//BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS
		;
	} else {
		return true;
	}
	
	
	{
		ui_dialog_lines_t udl = ui_dialog_lines_make(DIALOG_SHOW_ANY_KEY);
		ui_dialog_lines_add(&udl, TR("تعداد تراکنش بیش از حد مجاز", "Transaction limit reached"));
		ui_dialog_lines_add(&udl, TR("محدودیت تراکنش", "Transaction limit"));
		ui_dialog_lines_show(&udl);
	}
	return false;
}
bool cust_check_shift_limit(const char* terminal_id_text) {
	if (terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number >= MAX_SHIFTS) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("به سقف مجاز رسید", "Limit reached"), TR("تعداد شیفت ها", "Shift count"));
		return false;
	}
	return true;
}
void cust_customer_reset(void) {
    hps_memset(customer_magnetic_card_track2, 0, sizeof(customer_magnetic_card_track2));
    hps_memset(customer_magnetic_card_plained_text_pin1, 0, sizeof(customer_magnetic_card_plained_text_pin1));
}
//this is main function
bool cust_get_pin(bool b_sec, char* amt) { //Reworked //v2.2.30-PF990624
	bool ret = true;
	//   return ui_GetPin(customer_plainedPin1, bSec, amt);
	
		if (!hps_cstr_length(customer_magnetic_card_track2)) {
			magnetic_card_reader_reset();
			ui_show_swipe_magnet();
			if (!magnetic_card_reader_read(customer_magnetic_card_track2)) {
				return false;
			}
		}
		ret = ui_get_pin(customer_magnetic_card_plained_text_pin1, b_sec, amt);
	


	return ret;
}
//this is test function for handling 76 response and no pin transaction
bool cust_get_pin_for_kahroba(transaction_t* current_transaction, bool b_sec, char* amt) {
	bool ret = true;
	//   return ui_GetPin(customer_plainedPin1, bSec, amt);
	
		if (!hps_cstr_length(customer_magnetic_card_track2)) {
			LOG_MARK(LOG_MOD_CARD);
			//magneticCardReader_reset();
			//ui_ShowSwipeMagnet();
			//if (!magneticCardReader_read(customer_magneticCard_track2)) {
			//	return false;
			//}
			magnetic_card_reader_reset();
			ui_show_swipe_magnet();
			//if (!magneticCardReader_read(customer_magneticCard_track2)) {

			//ui_showApproximateSmartCardOrMobile();
			if (customer_tap_kahroba_or_swipe_magnetic_card(current_transaction, customer_magnetic_card_track2) != 0) {
				LOG_MARK(LOG_MOD_CARD);
				return false;
			}
		}
		LOG_DBG(LOG_MOD_CARD, "pinRequirement: %s", string_boolalpha(transaction_kahroba_get_pin_requirement(current_transaction)));
		switch (transaction_is_kahroba(current_transaction)) {
		case true:
			transaction_kahroba_get_pin_requirement(current_transaction)
				?
				(ret = ui_get_pin(customer_magnetic_card_plained_text_pin1, b_sec, amt))
				:
				NULL;
			LOG_DBG(LOG_MOD_CARD, "ret: %s", string_boolalpha(ret));
			break;
		case false:
			ret = ui_get_pin(customer_magnetic_card_plained_text_pin1, b_sec, amt);
			LOG_DBG(LOG_MOD_CARD, "ret: %s", string_boolalpha(ret));
			break;
		}

		//if (transaction_isKahroba(thisTransaction) && transaction_kahroba_getPinRequirement(thisTransaction)) {
		//	ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt);
		//}
		//else {
		//	ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt);
		//}
		
	return ret;
}


bool cust_check_printer_paper(void) {
    while (printer_has_paper() == false) {
		if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("دوباره تلاش کنید", "Try again"))) {
            return false;
        }
    }
    return true;
}
void customer_initialize_transaction(transaction_t* transaction, char c_iso_msg_type) {
	hps_cstr_copy_unbounded(transaction->card.track2, customer_magnetic_card_track2);
	hps_cstr_copy_unbounded(transaction->card.encrypted_pin, customer_magnetic_card_plained_text_pin1);
	




	transaction->c_iso_msg_type = c_iso_msg_type;

	transaction->process_code = -1;

	transaction->result.action_code = -1;

	if (c_iso_msg_type == isoSale || c_iso_msg_type == isoSalewID) {
		hps_cstr_copy_unbounded(transaction->service.purchase.tip, "000000000000");
	}

	transaction->service.recharge.operator_type = OPERATOR_INVALID;

	transaction->result.communication_error = COMM_ERR_SUCCESSFUL;


	switch (transaction->c_iso_msg_type) {
	case isoSale:
	case isoBillPaymentInq:
	case isoSalewID:
		break;
	default:
		terminal_get_date_time(&transaction->date_time.gregorian);
		date_time_convert_date_from_gregorian_to_persian(&transaction->date_time.solar, &transaction->date_time.gregorian);
		break;
	}
	//terminal_getDateTime(&transaction->gregorianDateTime);
	//dateTime_convertDateFromGregorianToPersian(&transaction->solarDateTime, &transaction->gregorianDateTime);


	switch (transaction->c_iso_msg_type) {
	case isoManagement:
		break;
	default:
		transaction->reference.stan = terminal_config_next_stan();
		break;
	}

	transaction->receipt.secondary_print = false;


	transaction->receipt.print_type = PRINT_TYPE_FULL;

	transaction->result.reversed = false;



	hps_memset(transaction->reference.rrn, 0, sizeof(transaction->reference.rrn));
	terminal_config_set_special_tpdu_status(false);

	if (terminal_config_get_shift_status() == true) {
		transaction->receipt.shift_number = terminal_config_get_merchant_current_shift(transaction->terminal_id)->shift_number;
	}
	

	if (hps_cstr_length(terminal_config_get_pos_id()) != 0) {
		hps_cstr_copy_unbounded(transaction->receipt.pos_id, terminal_config_get_pos_id());
	}
	else {
		hps_memset(transaction->receipt.pos_id, 0, hps_cstr_length(transaction->receipt.pos_id));
	}
	if (!transaction->receipt.is_test) {
		terminal_config_save_file();
	}

}
//Gas========================================================================================
//==================================================================================================
//==================================================================================================
//==================================================================================================
//==================================================================================================
//==================================================================================================
int read_delimilator(char* begin, char* out, char delimitor, int skip) {
	char *end;
	if (begin == NULL) {
		return -1;
	}

	end = hps_cstr_find_char(begin, delimitor);
	if (end != NULL) {
		int len = end - begin;
		if (skip == 0) {
			hps_memcpy(out, begin, len);
			out[len] = 0;
		}
		return len;
	} else {
		return 0;
	}
}
//==================================================================================================
customer_result_t customer_bakery_print_current_turn_for_customer() {
	return CUSTOMER_OK;
}
customer_result_t customer_turning_print_current_turn_for_customer() {
	printform_print_current_turn_of_business_turning(NULL, 0);
	return CUSTOMER_OK;
}
typedef enum {
    CUSTOMER_TRANSACTION_HANDLED,
    CUSTOMER_TRANSACTION_RESULT_FAILED,
    CUSTOMER_TRANSACTION_PIN_CANCELLED
} customer_transaction_result_t;

static customer_transaction_result_t customer_execute_transaction(
    transaction_t* transaction, int connected, bool retry_kahroba_pin)
{
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    const bool debug_payment = transaction_is_financial_type(transaction) &&
        terminal_config_debug_followup() != TERMINAL_DEBUG_OFF;
    if (debug_payment) {
        terminal_config_debug_begin();
        LOG_INFO(LOG_MOD_CUSTOMER, "Customer payment: consumed mode=%d armed=0 stan=%d",
                 (int)terminal_config_debug_current(), (int)transaction->reference.stan);
    }
#endif
    transaction_send(transaction, connected);

    if (retry_kahroba_pin && transaction_is_kahroba(transaction) &&
        transaction->result.action_code == 76 && !transaction_kahroba_get_pin_requirement(transaction)) {
        transaction_kahroba_set_pin_requirement(transaction, true);
        transaction_debug("Kahroba PIN retry", transaction);
        screen_clear();
        if (!cust_get_pin_for_kahroba(transaction, false, transaction->amount)) {
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
            if (debug_payment) terminal_config_debug_end();
#endif
            return CUSTOMER_TRANSACTION_PIN_CANCELLED;
        }

        hps_cstr_copy_unbounded(transaction->card.encrypted_pin, customer_magnetic_card_plained_text_pin1);
        transaction->reference.stan = terminal_config_next_stan();
        terminal_config_save_stan();
        transaction_send(transaction, connected);
    }

#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    if (debug_payment && terminal_config_debug_hold_active() &&
        transaction->result.communication_error == COMM_ERR_SUCCESSFUL &&
        transaction->result.action_code == 0) {
        transaction_debug_build_confirmation(transaction);
    }
#endif
    /* Even a failed exchange goes through error, receipt and recovery handling. */
    {
        bool handled = customer_check_transaction_result(transaction);
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
        if (debug_payment) {
            if (terminal_config_debug_hold_active() && terminal_has_pending_transactions()) {
                timer_set_time_out(&transactionReverseTimer, 30 SECONDS);
                timer_start(&transactionReverseTimer);
            }
            terminal_config_debug_end();
        }
#endif
        return handled ? CUSTOMER_TRANSACTION_HANDLED : CUSTOMER_TRANSACTION_RESULT_FAILED;
    }
}

customer_result_t customer_purchase(bool with_purchase_id) {
	LOG_DBG(LOG_MOD_CUSTOMER, "bWID: %s", string_boolalpha(with_purchase_id));

	customer_result_t ret = CUSTOMER_OK;
	transaction_t transaction = { 0 };
	hps_cstr_define(amt, 12);
	hps_cstr_define(amt_balance, 12);
	int connect_first = false;
	hps_cstr_define(tmp_amt, 31);
	unsigned char CustomerRecieptStatus = 0;
	//----------------------------------------------------------------------------------------------------------------
	CustomerRecieptStatus = terminal_config_get_customer_reciept_status();
	//----------------------------------------------------------------------------------------------------------------
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_has_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	terminal_get_date_time(&transaction.date_time.gregorian);
	date_time_convert_date_from_gregorian_to_persian(&transaction.date_time.solar, &transaction.date_time.gregorian);
		//----------------------------------------------------------------------------------------------------------------
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id, transaction.merchant_id, 0x00)) {
		ret = CUSTOMER_OK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.terminalId: %s", transaction.terminal_id);
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.merchantId: %s", transaction.merchant_id);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (cust_check_trans_limit(&transaction) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{
		bool is_market = false;
		if (with_purchase_id) {
			is_market = false;
		}
		else {
			is_market = true;
		}
		{
			if (!ui_get_amount(transaction.amount, is_market)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (g_terminal_options.sales.purchase_mode == TERMINAL_PURCHASE_WITH_TIP) {
		if (!ui_get_amount_bonus(transaction.service.purchase.tip)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		hps_cstr_copy(amt_balance, sizeof(amt_balance), transaction.service.purchase.tip);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (with_purchase_id) {
		{
			//========================================================================================================
			if (!ui_get_sale_id(transaction.service.purchase.sale_id)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			//========================================================================================================
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (g_terminal_options.sales.purchase_mode == TERMINAL_PURCHASE_WITH_TIP) {
		common_add_amounts(transaction.amount, transaction.service.purchase.tip, amt);
	}
	else {
		hps_cstr_copy(amt, sizeof(amt), transaction.amount);
	}
	//----------------------------------------------------------------------------------------------------------------
	screen_clear();
	//if (!cust_GetPin(false, amt)) {
	net_purchase_prepare();
	if (!cust_get_pin_for_kahroba(&transaction, false, amt)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		connect_first = net_connect();
        net_purchase_cancel();
		if (!connect_first) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	//----------------------------------------------------------------------------------------------------------------

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);

	terminal_config_save_file();

	{
		ui_dialog_lines_t udl = ui_dialog_lines_make(DIALOG_SHOW_NO_SLEEP);
		ui_dialog_lines_add(&udl, TR("تراکنش", "Transaction"));
		ui_dialog_lines_add(&udl, TR("در حال پردازش", "Processing"));
		ui_dialog_lines_show(&udl);
	}
	transaction.receipt.is_test = false;



	switch (transaction_is_kahroba(&transaction)) {
	case true:
		customer_initialize_transaction(&transaction, isoSale);
		break;
	case false:
		customer_initialize_transaction(&transaction, with_purchase_id ? isoSalewID : isoSale);
		break;
	}


	if (!terminal_config_print_has_condition(&transaction)) {
		terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	//else if (terminalConfig_printHasCondition(&transaction) == 2) {
	//	terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
	//}



	if (terminal_config_get_customer_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (g_terminal_options.receipts.customer_mode == 0x00) {
		//	printform_PrePrint(&transaction);
	}


	if (g_terminal_options.sales.purchase_mode == TERMINAL_PURCHASE_WITH_TIP) {
		hps_cstr_copy_unbounded(transaction.service.purchase.tip, amt_balance);
	}

    customer_transaction_result_t result = customer_execute_transaction(&transaction, connect_first, true);
    if (result == CUSTOMER_TRANSACTION_PIN_CANCELLED) {
        ret = CUSTOMER_NOK;
        goto cleanup;
    }
    bool customer_result = result == CUSTOMER_TRANSACTION_HANDLED;
	LOG_DBG(LOG_MOD_CUSTOMER, "customerResult: %s", string_boolalpha(customer_result));
	if (!transaction_is_successful(&transaction)) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if (transaction_should_it_be_reversed(&transaction) && terminal_has_pending_transactions()) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			int i = 0;
			for (i = 0; i < 1; i++) {
				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش", "Reversing transaction"), TR("در حال انجام", "In progress"));
				if (transaction_send_reversal(&transaction, true, true)) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					transaction_set_ok_last_transaction();
					show_message_box(TR("برگشت تراکنش موفق بود", "Reversal successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					LOG_MARK(LOG_MOD_CUSTOMER);
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش انجام نشد", "Reversal failed"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
					timer_set_time_out(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
		LOG_MARK(LOG_MOD_CUSTOMER);
	}
	else if (g_terminal_options.sales.purchase_mode == TERMINAL_PURCHASE_WITH_TIP) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if (hps_cstr_to_int(transaction.service.purchase.tip) > 0) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			if (ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("رسید انعام", "Tip receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
				LOG_MARK(LOG_MOD_CUSTOMER);
				printform_print_bonus(&transaction);
			}
		}
	}
	if (!terminal_config_print_has_condition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		terminal_config_set_customer_reciept_status(CustomerRecieptStatus);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customer_result == true) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		return ret;
	}
	else {
		LOG_MARK(LOG_MOD_CUSTOMER);
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	LOG_MARK(LOG_MOD_CUSTOMER);
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
    net_purchase_cancel();
	LOG_DBG(LOG_MOD_CUSTOMER, "in to cleanup");
	if ((transaction_is_kahroba(&transaction)) && (ret == CUSTOMER_NOK)) {
		transaction_set_ok_last_transaction();
		LOG_DBG(LOG_MOD_CUSTOMER, "ret: %d", ret);
		net_disconnect();
		LOG_DBG(LOG_MOD_CUSTOMER, "ret: %d", ret);
		return ret;
	}
	if (!terminal_config_print_has_condition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		terminal_config_set_customer_reciept_status(CustomerRecieptStatus);
	}
	net_disconnect();
	//printform_PrePrint_Failed(&transaction, 0);
	if (printform_print_receipt_header(&transaction) == true) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		printform_print_transaction_failed(&transaction);
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "ret: %d", ret);
	return ret;
}


customer_result_t customer_terme_card_get_balance(void) {
	customer_result_t customer_result = CUSTOMER_OK;
	transaction_t transaction;
	int connect_first = false;

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			customer_result = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_has_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
		break;
	}





	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id, transaction.merchant_id, 0x01)) {
		customer_result = false;
		goto cleanup;
	}
	if (!cust_check_trans_limit(&transaction)) {
		customer_result = CUSTOMER_NOK;
		goto cleanup;
	}

	if (!cust_get_pin(true, 0)) {
		customer_result = CUSTOMER_NOK;
		goto cleanup;
	}

	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		connect_first = net_connect();
		if (!connect_first) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				customer_result = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش", "Transaction"), TR("در حال پردازش", "Processing"));
	customer_initialize_transaction(&transaction, isoSale);
	//cust_GenerateAndSetRRNForTransaction(&transaction);

    (void)customer_execute_transaction(&transaction, connect_first, false);

	return customer_result;
cleanup:
	return customer_result;
}

















customer_result_t customer_account_get_balance(void) {
	customer_result_t customer_result = CUSTOMER_OK;
	transaction_t transaction = {0};
	int connect_first = false;

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			customer_result = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_has_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id, transaction.merchant_id, 0x01)) {
		customer_result = false;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!cust_check_trans_limit(&transaction)) {
		customer_result = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
    if (!cust_get_pin(true, 0)) {
		customer_result = CUSTOMER_NOK;
		goto cleanup;
    }
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS
		||
		terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		connect_first = net_connect();
		if (!connect_first) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				customer_result = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش", "Transaction"), TR("در حال پردازش", "Processing"));
	customer_initialize_transaction(&transaction, isoBalanceInquiry);
	//cust_GenerateAndSetRRNForTransaction(&tran_info);




	bool customer_response = customer_execute_transaction(&transaction, connect_first, false) == CUSTOMER_TRANSACTION_HANDLED;
	if (customer_response == true) {
		return customer_result;
	}
	else {
		goto cleanup;
	}


	return customer_result;
cleanup:
	
    return customer_result;
}
customer_result_t customer_normal_charge(simcard_operator type, unsigned long amount) {
	customer_result_t ret = CUSTOMER_OK;
	transaction_t transaction = { 0 };
	int i;
	int n_number;
	hps_cstr_field(s_temp, 12);
	int connect_first = false;
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 1");


	if (!cust_check_printer_paper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id, transaction.merchant_id, 0x02)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 2, transaction.terminalId: %s", (const char*)(transaction.terminal_id));
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 2, transaction.merchantId: %s", (const char*)(transaction.merchant_id));
	if (!cust_check_trans_limit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 3");
	n_number = ui_get_numberof_charges();
    if (n_number < 1 || n_number > 9) return CUSTOMER_NOK;
    LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 4, nNumber: %d", (int)(n_number));


	hps_cstr_format(s_temp, sizeof(s_temp), "%012lu", amount);
    for (i = 0; i < n_number; ++i) {
        /* Each 282 buys one voucher. Each requires a separate authorization. */
        if (n_number > 1) {
            hps_cstr_define(progress, 63);
            hps_cstr_format(progress, sizeof(progress), "%s %d/%d",
                            TR("کارت شارژ", "Voucher"), i + 1, n_number);
            if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, progress,
                                TR("پرداخت جداگانه؟", "Separate payment?")))
                return CUSTOMER_NOK;
        }
        if (i > 0) {
            hps_secure_zero(&transaction, sizeof(transaction));
            if (!cust_check_printer_paper() ||
                !ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id,
                                                             transaction.merchant_id, 0x02) ||
                !cust_check_trans_limit(&transaction)) return CUSTOMER_NOK;
        }
        if (!cust_get_pin(false, s_temp)) return CUSTOMER_NOK;
        connect_first = net_connect();
        if (!connect_first) {
            net_disconnect();
            ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("اتصال برقرار نشد", "Connection failed"));
            return CUSTOMER_NOK;
        }
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش", "Transaction"), TR("در حال پردازش", "Processing"));
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 9");

		customer_initialize_transaction(&transaction, isoNormalCharge);
        /* Never reuse a previous voucher if this response lacks its tags. */
        hps_zero_obj(transaction.service.recharge.voucher_pin);
        hps_zero_obj(transaction.service.recharge.voucher_serial);
		//cust_GenerateAndSetRRNForTransaction(&transaction);
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 10");

		transaction.service.recharge.operator_type = type;
		hps_cstr_format(transaction.amount, sizeof(transaction.amount), "%012lu", amount);
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 11, transaction.amount: %s", (const char*)(transaction.amount));

		hps_cstr_format(transaction.service.recharge.voucher_amount, sizeof(transaction.service.recharge.voucher_amount), "%012lu", amount);
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 12, tran_info.balance: %s", (const char*)(transaction.service.recharge.voucher_amount));

        bool customer_result = customer_execute_transaction(&transaction, connect_first, false)
            == CUSTOMER_TRANSACTION_HANDLED;
		net_disconnect();
        if (!customer_result || !transaction_is_successful(&transaction) ||
            !transaction.service.recharge.voucher_pin[0] || terminal_has_pending_transactions()) {
            return CUSTOMER_NOK;
        }
    }
    return CUSTOMER_OK;
cleanup:
	net_disconnect();

	printform_pre_print_failed_charge(&transaction);
	return ret;
}
customer_result_t customer_direct_charge(topup_type type, char* i_amount, char* i_MobileNo, simcard_operator o_OperatorType) {
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 1");
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() %s", (const char*)(i_amount));

	unsigned long amount = 0;
	customer_result_t ret = CUSTOMER_OK;
	transaction_t transaction = {0};
	hps_cstr_define(s_temp, 12);
	int connect_first = false;


	hps_memset(&transaction, 0, sizeof(transaction_t));

	if (!cust_check_printer_paper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 2");

	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id, transaction.merchant_id, 0x02)) {
		LOG_INFO(LOG_MOD_CUSTOMER, "Direct charge stopped at terminal_selection");
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 3, transaction.terminalId: %s", (const char*)(transaction.terminal_id));
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 4, transaction.merchantId: %s", (const char*)(transaction.merchant_id));

	if (!cust_check_trans_limit(&transaction)) {
		LOG_INFO(LOG_MOD_CUSTOMER, "Direct charge stopped at transaction_limit");
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 5");


	common_convert_string2_amount(i_amount, &amount);
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 6");


	hps_cstr_format(s_temp, sizeof(s_temp), "%012lu", amount);
	if (!cust_get_pin(false, s_temp)) {
		LOG_INFO(LOG_MOD_CUSTOMER, "Direct charge stopped at pin_entry");
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 7");

	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		connect_first = net_connect();
		if (!connect_first) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
		LOG_INFO(LOG_MOD_CUSTOMER, "Direct charge stopped at connection");
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 8");

	//printform_PrePrint(&transaction);
	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش", "Transaction"), TR("در حال پردازش", "Processing"));

	customer_initialize_transaction(&transaction, isoDirectCharge);
	//cust_GenerateAndSetRRNForTransaction(&transaction);

	hps_cstr_copy(transaction.service.recharge.mobile_number, sizeof(transaction.service.recharge.mobile_number), i_MobileNo);

	transaction.service.recharge.operator_type = o_OperatorType;
	hps_cstr_format(transaction.amount, sizeof(transaction.amount), "%012lu", amount);
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    const bool hold_topup = terminal_config_debug_followup() == TERMINAL_DEBUG_HOLD_0220;
#endif
    bool customer_result = customer_execute_transaction(&transaction, connect_first, false)
        == CUSTOMER_TRANSACTION_HANDLED;

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 11");

	if (customer_result && transaction_is_successful(&transaction)) {
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
        if (!hold_topup)
#endif
        transaction_set_ok_last_transaction();
	} else {
		ret = CUSTOMER_NOK;
	}

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 12");

	//-----------------------------------------------------------------------------------------------------------------------------
	if (customer_result == true) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 13");
        net_disconnect();
		return ret;
	}
	else {

		LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 14");
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 15");

	net_disconnect();

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 16");
	printform_pre_print_failed_charge(&transaction);

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 17");

	return ret;
}
customer_result_t customer_bill_inquiry(transaction_t* pti) {
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 1");


    transaction_send_bill_inquiry(pti);

	if (transaction_is_successful(pti)) {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 7");
		pti->result.action_code = -1;
		return CUSTOMER_OK;
	}
	else {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 8");

		if (pti->result.communication_error) {
			LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 9");
			ui_show_communication_error(pti->result.communication_error, false);
		}
		else {
			LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 10");

			if (pti->result.action_code == 48) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 11");
				customer_check_transaction_result(pti);
			}
			else {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 12");
				ui_show_transaction_error2(pti, false);
			}
		}
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 13");
	return CUSTOMER_NOK;
}
customer_result_t customer_bill_pay_1(void) {
	customer_result_t ret = CUSTOMER_OK;
	bool customer_response;
	hps_cstr_define(BillID, 18);
	hps_cstr_define(bill_amount, 18);

	transaction_t transaction = { 0 };
	hps_cstr_define(temp_amount, 18);
	int connect_first = false;
	

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_has_paper() == false) {
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
		}
		break;
	}




	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id, transaction.merchant_id, /*0x00*/0x01)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_check_trans_limit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	//================================================================================================================
	{
		if (ui_get_bill_id(BillID)) {
			if (ui_get_bill_amount(BillID, bill_amount)) {


				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش", "Transaction"), TR("در حال پردازش", "Processing"));
				customer_initialize_transaction(&transaction, isoBillPaymentInq);
				//cust_GenerateAndSetRRNForTransaction(&tran_info);


				hps_cstr_copy_unbounded(transaction.service.bill.bill_id, BillID);
				hps_cstr_copy_unbounded(transaction.service.bill.payment_id, bill_amount);



				if ((ret = customer_bill_inquiry(&transaction)) == CUSTOMER_OK) {
					char* p = transaction.amount;
					while (*p == '0' && p[1] != '\0') {
						p++;
					}
					hps_cstr_copy(bill_amount, sizeof(bill_amount), *p ? p : "0");
					if (ui_show_bill_details(BillID, bill_amount)) {
						if (!cust_get_pin(false, transaction.amount)) {
							ret = CUSTOMER_NOK;
							goto cleanup;
						}
						//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)
						connect_first = net_connect();
						if (!connect_first) {
							m_force_disconnect = true;
						}
						//printform_PrePrint(&transaction);


						//v2.2.30-PF990625
						hps_cstr_copy_unbounded(transaction.card.track2, customer_magnetic_card_track2);
						hps_cstr_copy_unbounded(transaction.card.encrypted_pin, customer_magnetic_card_plained_text_pin1);


						transaction.c_iso_msg_type = isoBillPayment;
						transaction.reference.stan = terminal_config_next_stan();
						terminal_config_save_stan();
						
						customer_response = customer_execute_transaction(&transaction, connect_first, false) == CUSTOMER_TRANSACTION_HANDLED;
						if (customer_response == true) {
							return ret;
						}
						else {
							goto cleanup;
						}
					}
				}
			}
			else {
				ret = CUSTOMER_NOK;
			}
		}
		else {
			ret = CUSTOMER_NOK;
		}
	}
	return ret;

cleanup:
	net_disconnect();
	printform_pre_print_failed(&transaction, 0);
	return ret;
}
//=============================================================================================================
static bool bill_calc_amount(const char *payment_id, char *amount)
{
    size_t digits = hps_cstr_length(payment_id);
    size_t i;
    if (digits <= 5u) return false;
    for (i = 0u; i < digits; ++i) {
        if (payment_id[i] < '0' || payment_id[i] > '9') return false;
    }
    digits -= 5u;
    while (digits > 1u && *payment_id == '0') {
        ++payment_id;
        --digits;
    }
    if (digits + 3u > MAXIMUM_NUMBER_OF_AMOUNT || *payment_id == '0') return false;
    hps_memcpy(amount, payment_id, digits);
    hps_memcpy(amount + digits, "000", 4u);
    return true;
}
//=============================================================================================================
customer_result_t customer_bill_pay(void) {
	customer_result_t ret = CUSTOMER_NOK;
	bool customer_response;
	hps_cstr_define(BillID, 18);
	hps_cstr_define(bill_amount, 18);
	hps_cstr_define(payId, 18);

	transaction_t transaction = { 0 };
	hps_cstr_define(temp_amount, 18);
	int connect_first = false;
	bool bill_id_check = true;
	hps_cstr_define(prefix, 127);

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_has_paper() == false) {
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
		}
		break;
	}
	font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);

	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id, transaction.merchant_id, /*0x00*/0x01)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!cust_check_trans_limit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//================================================================================================================
	{
		if (ui_get_bill_id(BillID)) {
			if (ui_get_bill_amount(BillID,bill_amount)) {

				
				

				
				//cust_GenerateAndSetRRNForTransaction(&tran_info);


				//=================================================================================
				//billid and payid check

				//if (billIdCheck == false) {
				//	screen_clear();
				//	screen_showStringOnCenter(2, TR("انجام شد", "Tran Error Inavalid Bill Or Pay"));
				//	ret = CUSTOMER_NOK;
				//	goto cleanup;
				//}

				hps_cstr_copy_unbounded(transaction.service.bill.payment_id, bill_amount);
				if (!bill_calc_amount(bill_amount, transaction.amount)) {
                    ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("شناسه پرداخت نامعتبر است", "Invalid payment ID"));
                    ret = CUSTOMER_NOK;
                    goto cleanup;
                }
				hps_cstr_copy_unbounded(transaction.service.bill.bill_id, BillID);
				/*strcpy(transaction.payId, BillAmount);*/


				//if ((ret = customer_bill_inquiry(&transaction)) == CUSTOMER_OK) {

				char* p = transaction.amount;
				while (*p == '0' && p[1] != '\0') {
					p++;
				}
				hps_cstr_copy(bill_amount, sizeof(bill_amount), *p ? p : "0");
				if (ui_show_bill_details(BillID, bill_amount)) {
					if (!cust_get_pin(false, transaction.amount)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش", "Transaction"), TR("در حال پردازش", "Processing"));
					/* ECD 280 is a single bill payment after local ID checks and confirmation. */
                    customer_initialize_transaction(&transaction, isoBillPayment);
                    if (!net_connect()) {
                        m_force_disconnect = true;
                        goto cleanup;
                    }
                    connect_first = true;
                    customer_response = customer_execute_transaction(&transaction, connect_first, false) == CUSTOMER_TRANSACTION_HANDLED;
                    net_disconnect();
					if (customer_response == true) {
						font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
						return transaction_is_successful(&transaction) ? CUSTOMER_OK : CUSTOMER_NOK;
					}
					else {
						goto cleanup;
					}

				}

			}
			else {
				ret = CUSTOMER_NOK;
			}
		}
		else {
			ret = CUSTOMER_NOK;
		}
	}
	font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
	return ret;

cleanup:
	net_disconnect();
	printform_pre_print_failed(&transaction, 0);
	font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
	return ret;
}


int customer_tap_kahroba_or_swipe_magnetic_card(transaction_t* outputTransaction, char* outputTrack2) {
	int result = -1;
	bool picc_reader = false;
	unsigned char mode = 0;
	unsigned char* cardType = NULL;
	unsigned char* serial_number = NULL;
	unsigned char* card_logical_channel = NULL;
	unsigned char* detailedError = NULL;
	if (g_device.has_contactless_reader && ((result = iso14443_open_picc_reader()) == 0)) {
		LOG_MARK(LOG_MOD_TXN);
		picc_reader = true;
	}
	Timer timer;
	timer_start(timer_timer(&timer, 0, 15 SECONDS));
	//while (!magneticCardReader_isSwiped()) {// no swipe?
	while (pal_magcard_swiped() != 0) {// no swipe?
		if (keyboard_is_pressed_cancle_key()) {// if cancel is pressed just return
			result = -1;
			LOG_DBG(LOG_MOD_TXN, "result: %d", result);
			return result;
		}
		if (timer_is_timed_out(&timer)) {// if timeout's been reached return BUGGY
			result = -2;
			LOG_DBG(LOG_MOD_TXN, "result: %d", result);
			return result;
		}
		if (picc_reader && (result = iso14443_detect_picc(mode, cardType, serial_number, card_logical_channel, detailedError)) == 0) {
			if ((result = kahroba_transmit(outputTransaction)) == 0) {
				result = 0;
				if (picc_reader) {
					iso14443_close_picc_reader();
					picc_reader = false;
				}
				LOG_DBG(LOG_MOD_TXN, "result: %d", result);
				LOG_DBG(LOG_MOD_TXN, "piccReader: %s", string_boolalpha(picc_reader));
				//break;
				return result;
			}
		}
	}
	uint8_t u_ret = pal_magcard_read(0, (unsigned char*)outputTrack2, 0);
	if (u_ret == 0) {// ERROR reading card
		//any error handling
		result = -4;
		LOG_DBG(LOG_MOD_TXN, "result: %d", result);
		return result;
	}
	result = (u_ret & 0x02) ? 0 : -3; // if Track2 data has been read successfully
	LOG_DBG(LOG_MOD_TXN, "result: %d", result);
	return result;
}

customer_result_t customer_contact_less_transaction() {
	//tag 9F10 ba spectra fargh dareh

	//----------------------------------------------------------------------------------------------------
	//At first sending reversal
	//----------------------------------------------------------------------------------------------------
	int i = 0;
	customer_result_t ret = CUSTOMER_OK;
	transaction_t transaction = { 0 };
	int connect_first = false;
	hps_cstr_define(user_amount, 12);
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminal_config_get_customer_reciept_status();
	//----------------------------------------------------------------------------------------------------
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_has_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
		break;
	}
	//----------------------------------------------------------------------------------------------------	
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 1");
	//----------------------------------------------------------------------------------------------------
	//At first sending reversal
	//----------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	terminal_get_date_time(&transaction.date_time.gregorian);
	date_time_convert_date_from_gregorian_to_persian(&transaction.date_time.solar, &transaction.date_time.gregorian);
	//----------------------------------------------------------------------------------------------------
	if (!ui_get_amount(transaction.amount, false)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	////----------------------------------------------------------------------------------------------------
	bool status = false;
	Timer timer;
	timer_start(timer_timer(&timer, 0, 15 SECONDS));
	////----------------------------------------------------------------------------------------------------
	//ui_showApproximateSmartCardOrMobile();
	//unsigned char mode = 0;
	//unsigned char* cardType = NULL;
	//unsigned char* serialNumber = NULL;
	//unsigned char* cardLogicalChannel = NULL;
	//unsigned char* detailedError = NULL;
	//timer_start(timer_timer(&timer, 0, 10 SECONDS));
	//while (!timer_isTimedOut(&timer)) {
	//	if (iso14443_detectPicc(mode, cardType, serialNumber, cardLogicalChannel, detailedError) == PICC_RESPONSE_SUCCESSFULLY_DETECTED) {
	//		break;
	//	}
	//	if (keyboard_isPressedCancleKey()) {//if cancel is pressed just return
	//		timer_createDelay(100 MILISECONDS);
	//		return (ret = CUSTOMER_OK);
	//	}
	//}
	////----------------------------------------------------------------------------------------------------
	//timer_start(&timer);
	//while (!timer_isTimedOut(&timer)) {
	//	if (kahroba_transmit(&transaction) == 0) {
	//		status = true;
	//		break;
	//	}
	//}


	if (customer_tap_kahroba_or_swipe_magnetic_card(&transaction, customer_magnetic_card_track2) == 0) {
		if (transaction_is_kahroba(&transaction)) {
			LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 6, ");
			transaction.kahroba.pin_requirement = true;
			status = true;
		}
	}
	if (!status) {
		screen_clear();
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 7");
		//ret = CUSTOMER_NOK;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	////----------------------------------------------------------------------------------------------------
	//if (!ui_GetAmount(transaction.amount, false)) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	////----------------------------------------------------------------------------------------------------
	screen_clear();




	if (!cust_get_pin(false, transaction.amount)) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 8");
		//ret = CUSTOMER_NOK;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 9");
	////----------------------------------------------------------------------------------------------------	
	//switch (terminalConfig_getCustomerRecieptStatus()) {
	//case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
	//	if (!cust_CheckPrinterPaper()) {
	//		ret = CUSTOMER_NOK;
	//		goto cleanup;
	//	}
	//case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
	//	if (printer_isExsitPaper() == false)
	//		uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
	//	break;
	//}
	//----------------------------------------------------------------------------------------------------	
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminal_id, transaction.merchant_id, 0x00)) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 10");

		//ret = false;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 11");

	//----------------------------------------------------------------------------------------------------
	if (cust_check_trans_limit(&transaction) == false) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 12");

		//ret = CUSTOMER_NOK;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 13");
	//----------------------------------------------------------------------------------------------------
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS
		||
		terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 14");

		connect_first = net_connect();

		if (!connect_first) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 15");
	//----------------------------------------------------------------------------------------------------
	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش", "Transaction"), TR("در حال پردازش", "Processing"));
	customer_initialize_transaction(&transaction, isoSale);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 16");
	if (!terminal_config_print_has_condition(&transaction)) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 17");
		terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 18");
	//----------------------------------------------------------------------------------------------------
    bool customer_result = customer_execute_transaction(&transaction, connect_first, false)
        == CUSTOMER_TRANSACTION_HANDLED;
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 20");
	if (!terminal_config_print_has_condition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 21");
		terminal_config_set_customer_reciept_status(CustomerRecieptStatus);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 22");
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customer_result) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 23");
		return ret;
	}
	else {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 24");
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 25");
cleanup:
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 26");
	if (!terminal_config_print_has_condition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 27");
		terminal_config_set_customer_reciept_status(CustomerRecieptStatus);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 28");
	net_disconnect();
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 29");
	printform_pre_print_failed(&transaction, 0);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 30");

	//if (printform_PrintReceiptHeader(&transaction) == true) {
	//	printform_PrintTransactionFailed(&transaction);
	//}
	return ret;
}


bool reciept_show_second_transaction(transaction_t* transaction, int n_print_number) {
	LOG_MARK(LOG_MOD_CUSTOMER);
	switch (transaction->c_iso_msg_type) {
	case isoBillPayment: {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if ((terminal_config_get_bill_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON)) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			//if (uiShowDialog(DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
			return receipt_print_transaction(transaction, n_print_number);
			//}
		}
	}
	break;
	case isoDirectCharge:
	case isoNormalCharge:{
		LOG_MARK(LOG_MOD_CUSTOMER);
		return true;
	}
	break;
	default:{
		LOG_MARK(LOG_MOD_CUSTOMER);
		if (terminal_config_get_merchant_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			//if (uiShowDialog(DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
			return receipt_print_transaction(transaction, n_print_number);
			//}
		}
	}break;
	}
	LOG_MARK(LOG_MOD_CUSTOMER);
	return true;
}

void reciept_print_after_timeout(transaction_t* transaction) {
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
	{
		if (terminal_config_print_has_condition(transaction)) {
			if (printer_has_paper() == false) {
				ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
				if (printer_has_paper() == true) {
					//=====================================================================================
					ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
					//====================================================================
					receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
					//=====================================================================================
					transaction_send_confirmation_after_reciept(transaction);
					//=====================================================================================										
					if (!transaction->receipt.is_test) {
						reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
					}
					//=====================================================================================
					return true;
				}
			}
			else {
				ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
				//====================================================================
				receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//=========================================================================================
				transaction_send_confirmation_after_reciept(transaction);
				if (!transaction->receipt.is_test) {
					reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
				}

				//=========================================================================================
				return true;
			}

		}
	}
	break;
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
	{
		if (printer_has_paper() == false) {
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
			if (printer_has_paper() == true) {
				//=====================================================================================
				ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
				//=====================================================================================
				receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//=====================================================================================
				transaction_send_confirmation_after_reciept(transaction);
				//=====================================================================================
				if (!transaction->receipt.is_test) {
					reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
				}
				//=====================================================================================
				return true;
			}
		}
		else {
			//=========================================================================================
			ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
			//=========================================================================================
			receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
			//=========================================================================================
			transaction_send_confirmation_after_reciept(transaction);
			//=========================================================================================

			if (!transaction->receipt.is_test) {
				reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
			}
			//=========================================================================================
			return true;
		}
	}
	break;
	}
}

/* An approved recharge always gets its customer copy, regardless of the
 * purchase threshold. A printer failure must not trigger another debit. */
static bool customer_finish_recharge(transaction_t *transaction)
{
    bool printed;
    transaction->receipt.print_type = PRINT_TYPE_FULL;
    transaction_send_confirmation_before_reciept(transaction);
    reciept_demo_show_transaction(transaction);
    printed = receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
    LOG_INFO(LOG_MOD_CUSTOMER, "Recharge receipt: stan=%d printed=%d",
             (int)transaction->reference.stan, (int)printed);
    transaction_send_confirmation_after_reciept(transaction);
    if (!printed) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("تراکنش موفق بود", "Payment approved"),
                       TR("رسید چاپ نشد", "Receipt not printed"));
    }
    return true;
}

bool customer_check_transaction_result(transaction_t* transaction) {
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction->cIsoMsgType: %d", transaction->c_iso_msg_type);
	//=============================================================================================================================
	bool b_rev_ver;
	bool transaction_truth_status = false;
	//=============================================================================================================================
	bool is_timeout = true;
	//=============================================================================================================================
	switch (transaction->c_iso_msg_type) {
	case isoReversal:
	case isoVerify:

	case isoSale:
	case isoSalewID:

	case isoBillPaymentInq:
	case isoBillPayment:
	case isoNormalCharge:
	case isoDirectCharge:
		//case isoReversalCharge:
		//case isoVerifyCharge:
	default:
		b_rev_ver = false;
	break;
	}
	//================================================================================================
	if (b_rev_ver) {
		if (transaction_is_successful(transaction)) {
			show_message_box(TR("تراکنش موفق", "Transaction successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
			transaction_set_ok_last_transaction();
			//---------------------------------------------------------------------------------------------------------------------
			switch (transaction->c_iso_msg_type) {
}
			//---------------------------------------------------------------------------------------------------------------------
		}
		else {

			display_beep_not_ok();
			//showMessageBox(NULL, TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation"), MB_ERROR, TOP, NULL);
			show_message_box(NULL, TR("عملیات ناموفق بود", "Operation failed"), MB_ERROR, TOP, DIALOG_SHOW_NO_SLEEP);
			if (transaction->result.communication_error) {
				ui_show_communication_error(transaction->result.communication_error, false);
			}
			else {
				ui_show_transaction_error2(transaction, false);
			}
		}
		return true;
	}
	//=============================================================================================================================
	//terminal_getDateTime(&transaction->gregorianDateTime);
	//dateTime_convertDateFromGregorianToPersian(&transaction->solarDateTime, &transaction->gregorianDateTime);
	transaction_get_date_time(transaction);
	//=============================================================================================================================

	switch (transaction->c_iso_msg_type) {
	case isoSale:
	case isoSalewID:
	case isoBillPaymentInq:
	case isoBillPayment:
	case isoNormalCharge:
	case isoDirectCharge:
	case isoVerifyCharge:
		break;
		//-------------------------------------------------------------------------------------------------------------------------
	default:
	{

		
	}
	break;
	}
	//=============================================================================================================================
continue0220Transaction:
	switch (transaction_is_successful(transaction)) {
	case true:
	{
		LOG_DBG(LOG_MOD_CUSTOMER, "transaction is successful");
		//-------------------------------------------------------------------------------------------------------------------------

		//if (transactionTruthStatus == true || (lpTran->cIsoMsgType == (-999)&&lpTran->actionCode == 0)) {
		pal_system_beep_freq(4, 200);
		if ((transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSale)
			&&
			(g_terminal_options.sales.purchase_mode == TERMINAL_PURCHASE_WITH_TIP)) {//with Bonus(Anaam)

			hps_cstr_define(amt, 12);
			hps_cstr_copy(amt, sizeof(amt), transaction->amount);
			common_add_amounts(amt, transaction->service.purchase.tip, transaction->amount);
			if (_CharityIndex == 0 || _CharityParentIndex == 0) {
				merchant_save_all_transaction(transaction);
			}
			hps_cstr_copy_unbounded(transaction->amount, amt);
		}
		else {
			if (transaction->receipt.is_test == false) {
				if (_CharityIndex == 0 || _CharityParentIndex == 0) {
					merchant_save_all_transaction(transaction);
				}
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------
        if (transaction->c_iso_msg_type == isoNormalCharge ||
            transaction->c_iso_msg_type == isoDirectCharge) {
            return customer_finish_recharge(transaction);
        }
		transaction_send_confirmation_before_reciept(transaction);
		//-------------------------------------------------------------------------------------------------------------------------
		transaction->receipt.print_type = PRINT_TYPE_FULL /*trying to fix Amount not Printing */;
		//-------------------------------------------------------------------------------------------------------------------------
		switch (transaction->c_iso_msg_type) {
		case isoBalanceInquiry:
		case isoSale:
		case isoSalewID:
		case isoBillPaymentInq:
			LOG_MARK(LOG_MOD_CUSTOMER);
			break;
			//---------------------------------------------------------------------------------------------------------------------
		default:
		{
			if (_CharityParentIndex == 1) {
				show_message_box(TR("پرداخت نیکوکاری موفق بود", "Donation successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
			}
			else {
				switch (transaction_is_financial_type(transaction)) {
				case true:
				{
					//---------------------------------------------------------------------------------------------------------
					switch (terminal_config_get_customer_reciept_status()) {
					case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
					{
						LOG_MARK(LOG_MOD_CUSTOMER);
						//-----------------------------------------------------------------------------------------------------
						if (transaction->c_iso_msg_type != isoSale) {
							reciept_demo_show_transaction(transaction);
						}
						LOG_MARK(LOG_MOD_CUSTOMER);
						//-----------------------------------------------------------------------------------------------------
						//for (timer_start(&menuTimer); (timer_isTimedOut(&menuTimer) == false); NULL) {
						//	isTimeout = true;
						//	char keyPressedByUser = -1;
						//	if (transaction->cIsoMsgType == isoSale) {
						//		keyPressedByUser = KBD_ENTER;
						//	}
						//	else {
						//		if (!(keyPressedByUser = keyboard_getKey())) {
						//			timer_createDelay(100);
						//			continue;
						//		}
						//	}
						//	switch (terminalConfig_getCustomerRecieptStatus()) {
						//	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
						//	{
						//		if (terminalConfig_printHasCondition(transaction)) {
						// 
						//			if (keyPressedByUser == KBD_ENTER) {
						//				if (printer_isExsitPaper() == false) {
						//					uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
						//					if (printer_isExsitPaper() == true) {
						//						//=====================================================================================
						//						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//						//====================================================================
						//						reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//						//=====================================================================================
						//						transaction_sendConfirmationAfterReciept(transaction);
						//						//=====================================================================================										
						//						if (!transaction->testStatus) {
						//							reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
						//						}
						//						//=====================================================================================
						//						return true;
						//					}
						//				}
						//				else {
						//					uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//					//====================================================================
						//					reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//					//=========================================================================================
						//					transaction_sendConfirmationAfterReciept(transaction);
						//					//=========================================================================================
						//					if (!transaction->testStatus) {
						//						reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
						//					}
						//					//=========================================================================================
						// 
						//					//=========================================================================================
						//					return true;
						//				}
						//			}
						//		}
						//	}
						//	break;
						//	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
						//	{
						//		transaction->cIsoMsgType == isoSale ? (keyPressedByUser = KBD_ENTER) : NULL;
						//		if (keyPressedByUser == KBD_ENTER) {
						//			if (printer_isExsitPaper() == false) {
						//				uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
						//				if (printer_isExsitPaper() == true) {
						//					//=====================================================================================
						//					uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//					//=====================================================================================
						//					reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//					//=====================================================================================
						//					transaction_sendConfirmationAfterReciept(transaction);
						//					//=====================================================================================
						//					if (!transaction->testStatus) {
						//						reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
						//					}
						//					//=====================================================================================
						//					return true;
						//				}
						//			}
						//			else {
						//				//=========================================================================================
						//				uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//				//=========================================================================================
						//				reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//				//=========================================================================================
						//				transaction_sendConfirmationAfterReciept(transaction);
						//				//=========================================================================================
						//				if (!transaction->testStatus) {
						//					reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
						//				}
						//				//=========================================================================================
						//				return true;
						//			}
						//		}
						//	}
						//	break;
						//	}
						//	isTimeout = false;
						//	break;
						//}
						for (timer_start(&g_menu_timer); (timer_is_timed_out(&g_menu_timer) == false); NULL) {
							is_timeout = true;
							char key_pressed_by_user = -1;


							//if (!(keyPressedByUser = keyboard_getKey())) {
							//	timer_createDelay(100);
							//	continue;
							//}

							if (transaction->c_iso_msg_type == isoSale) {
								key_pressed_by_user = KBD_ENTER;
							} else if(!(key_pressed_by_user = keyboard_get_key())) {
								LOG_DBG(LOG_MOD_CUSTOMER, "waiting to enter key");
								timer_create_delay(100);
								continue;
							}


							if (terminal_config_print_has_condition(transaction) && (key_pressed_by_user == KBD_ENTER)) {
								LOG_MARK(LOG_MOD_CUSTOMER);
								switch (printer_has_paper()) {
								case true:
									LOG_MARK(LOG_MOD_CUSTOMER);
									//====================================================================
									ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
									receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
									//=========================================================================================
									transaction_send_confirmation_after_reciept(transaction);
									LOG_MARK(LOG_MOD_CUSTOMER);
									//=========================================================================================
									if (!transaction->receipt.is_test) {
										LOG_MARK(LOG_MOD_CUSTOMER);
										reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
									}
									//=========================================================================================
									LOG_DBG(LOG_MOD_CUSTOMER, "terminal_checkIsThereAnyTransactionForSending(): %s", string_boolalpha(terminal_has_pending_transactions()));
									//=========================================================================================
									return true;
									break;
								case false:
									LOG_MARK(LOG_MOD_CUSTOMER);
									ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
									if (printer_has_paper() == true) {
										//=====================================================================================
										ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
										LOG_MARK(LOG_MOD_CUSTOMER);
										//====================================================================
										receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
										//=====================================================================================
										transaction_send_confirmation_after_reciept(transaction);
										//=====================================================================================										
										if (!transaction->receipt.is_test) {
											LOG_MARK(LOG_MOD_CUSTOMER);
											reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
										}
										//=====================================================================================
										LOG_MARK(LOG_MOD_CUSTOMER);
										return true;
									}
									break;
								}
							}
							is_timeout = false;
							break;
						}
						//=========================================================================================================
						if (is_timeout == true) {
							switch (transaction->c_iso_msg_type) {
							case isoNormalCharge:
							case isoBillPayment:
								LOG_MARK(LOG_MOD_CUSTOMER);
								reciept_print_after_timeout(transaction);
								break;
							default:
								LOG_MARK(LOG_MOD_CUSTOMER);
								break;
							}
						}
						//=========================================================================================================
						LOG_MARK(LOG_MOD_CUSTOMER);
						//=========================================================================================================
						transaction_send_confirmation_after_reciept(transaction);
						//=========================================================================================================
						screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
						//=========================================================================================================
						prePrintFlag = false; //fixed: print without amount
						LOG_MARK(LOG_MOD_CUSTOMER);

						return true;
					}
					break;
					case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
					{
						LOG_MARK(LOG_MOD_CUSTOMER);
						show_message_box(TR("تراکنش موفق", "Transaction successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
						switch (printer_has_paper()) {
						case true:
						{
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
							//=========================================================================================
							receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							transaction_send_confirmation_after_reciept(transaction);
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							if (!transaction->receipt.is_test) {
								reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							}
							//=========================================================================================
							return true;
						}
						break;
						case false:
						{
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=====================================================================================================
							ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
							if (printer_has_paper() == true) {
								LOG_MARK(LOG_MOD_CUSTOMER);
								//=====================================================================================
								ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
								//=====================================================================================
								receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
								//=====================================================================================
								transaction_send_confirmation_after_reciept(transaction);
								//=====================================================================================
								if (!transaction->receipt.is_test) {
									reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
								}
								//=====================================================================================
								LOG_MARK(LOG_MOD_CUSTOMER);
								return true;
							}
						}
						break;
						}
						//=========================================================================================================
						transaction_send_confirmation_after_reciept(transaction);
						//=========================================================================================================
						screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
						//=========================================================================================================
						prePrintFlag = false; //fixed: print without amount
					}
					break;
					}
					//---------------------------------------------------------------------------------------------------------
				}
				break;
				case false:
				{
					show_message_box(TR("تراکنش موفق", "Transaction successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
					LOG_MARK(LOG_MOD_CUSTOMER);
				}
				break;
				}
			}
		}
		break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		switch (ui_show_balance(transaction)) {
		case true:
		{
			LOG_MARK(LOG_MOD_CUSTOMER);
			////lpTran->nPrintType = PRINT_TYPE_FULL;
			switch (terminal_config_get_customer_reciept_status()) {
			case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
			{
				LOG_MARK(LOG_MOD_CUSTOMER);
				receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//-----------------------------------------------------------------------------------------------------------------
				if (transaction->c_iso_msg_type == (-999)) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					return true;
				}
				//-----------------------------------------------------------------------------------------------------------------
				transaction_send_confirmation_after_reciept(transaction);
				//-----------------------------------------------------------------------------------------------------------------
				if (terminal_config_get_merchant_reciept_status() && transaction_is_financial_type(transaction)) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
				}
				//-----------------------------------------------------------------------------------------------------------------
				screen_clear();
				return true;
				//-----------------------------------------------------------------------------------------------------------------
			}
			break;
			case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
			{
				LOG_MARK(LOG_MOD_CUSTOMER);
				if (printer_has_paper() == false) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
					if (printer_has_paper() == true) {
						LOG_MARK(LOG_MOD_CUSTOMER);
						//=========================================================================================================
						ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
						//=========================================================================================================
						receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//=========================================================================================================
						transaction_send_confirmation_after_reciept(transaction);
						//=========================================================================================================
						switch (terminal_config_get_merchant_reciept_status()) {
						case SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON:
							receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							LOG_MARK(LOG_MOD_CUSTOMER);
							break;
						}
						return true;
					}
				}
				else {
					LOG_MARK(LOG_MOD_CUSTOMER);
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
					receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
					//=============================================================================================================
					transaction_send_confirmation_after_reciept(transaction);
					//=============================================================================================================
					switch (transaction_is_financial_type(transaction)) {
					case true:
						switch (terminal_config_get_merchant_reciept_status()) {
						case SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON:
							LOG_MARK(LOG_MOD_CUSTOMER);
							receipt_print_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							break;
						}
						break;
					case false:
						LOG_MARK(LOG_MOD_CUSTOMER);
						break;
					}
					return true;
				}
			}
			break;
			}
		}
		break;
		case false:
		{
			LOG_MARK(LOG_MOD_CUSTOMER);
		}
		break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	break;
	//=============================================================================================================================
	case false:
	{
		LOG_DBG(LOG_MOD_CUSTOMER, "transaction is not successful");
		bool b_print = false;
		bool customer_response = false;
		display_beep_not_ok();
		//screen_clear();
		//showMessageBox(TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation"), NULL,MB_ERROR , TOP, DIALOG_SHOW_SLEEP);
		//-------------------------------------------------------------------------------------------------------------------------
		switch (transaction->c_iso_msg_type) {
}
		//-------------------------------------------------------------------------------------------------------------------------
	
		switch (transaction_should_it_be_reversed(transaction)) {
		case true:
			switch (transaction->c_iso_msg_type) {
			default:
				b_print = true;
				LOG_MARK(LOG_MOD_CUSTOMER);
				break;
			}
			break;
		case false:
			LOG_MARK(LOG_MOD_CUSTOMER);
			if (transaction->result.communication_error == COMM_ERR_SUCCESSFUL &&
                transaction->result.action_code > 0 && transaction_is_financial_type(transaction)) {
                transaction_set_ok_last_transaction();
			}
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		if (transaction->result.communication_error) {
			switch (transaction->c_iso_msg_type) {
			default:
				LOG_MARK(LOG_MOD_CUSTOMER);
				//customerResponse = ui_ShowCommunicationError(transaction->communicationError, true);
				customer_response = ui_show_communication_error_with_timeout(transaction->result.communication_error, true, 2 SECONDS);
				LOG_MARK(LOG_MOD_CUSTOMER);
				//bPrint = bPrint || customerResponse;
				b_print = true;
				//if (customerResponse == false) {
				//	return true;
				//}
			break;
			}
		}
		else {
			switch (transaction->c_iso_msg_type) {
			default:
				LOG_MARK(LOG_MOD_CUSTOMER);
				//customerResponse = ui_ShowTransactionError2(transaction, true);
				customer_response = ui_show_transaction_error_with_timeout(transaction, true, 2 SECONDS);
				LOG_MARK(LOG_MOD_CUSTOMER);
				//bPrint = bPrint || customerResponse;
				b_print = true;
				//if (customerResponse == false) {
				//	//if (printform_PrintReceiptHeader(&transaction) == true) {
				//	//	printform_PrintTransactionFailed(&transaction);
				//	//}
				// 
				//	return true;
				//}
			break;
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------
		switch (transaction->c_iso_msg_type) {
		case isoSale:
			LOG_MARK(LOG_MOD_CUSTOMER);
			if (b_print) {
				LOG_MARK(LOG_MOD_CUSTOMER);
				LOG_MARK(LOG_MOD_CUSTOMER);
			}
			break;

		default:
			if (b_print) {
				LOG_MARK(LOG_MOD_CUSTOMER);
				switch (printer_has_paper()) {
				case true:
					switch (transaction->c_iso_msg_type) {
					default:
						ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
						LOG_MARK(LOG_MOD_CUSTOMER);
						if (printform_print_receipt_header(transaction) == true) {
							LOG_MARK(LOG_MOD_CUSTOMER);
							printform_print_transaction_failed(transaction);
						}
						break;
					}
					break;
				case false:
					
					LOG_MARK(LOG_MOD_CUSTOMER);
					ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
					LOG_MARK(LOG_MOD_CUSTOMER);
					if (printer_has_paper()) {
						LOG_MARK(LOG_MOD_CUSTOMER);
						ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("در حال چاپ رسید مشتری", "Printing customer receipt"));
						LOG_MARK(LOG_MOD_CUSTOMER);
						if (printform_print_receipt_header(transaction)) {
							LOG_MARK(LOG_MOD_CUSTOMER);
							printform_print_transaction_failed(transaction);
							LOG_MARK(LOG_MOD_CUSTOMER);
						}
					}
					break;
				}			
			}
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	break;
	}
	LOG_MARK(LOG_MOD_CUSTOMER);
	return true;
}
//This is main function

//===============================================================================================


//===============================================================================================
void report_trans_scroll(void) {
	hps_cstr_define(_sz_titles_temp, 63);
	hps_cstr_define(_sz_temp1, 63);
	int _n_report_trans = 100;
	unsigned char pressed_key;
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);
	//------------------------------------------------------------------------------------------------------------------
	screen_clear();

	screen_arabic_font_set_align(PAL_TEXT_ALIGN_LEFT);
	//------------------------------------------------------------------------------------------------------------------
	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}
	//------------------------------------------------------------------------------------------------------------------
	if (!_show_transaction_summary_on_up_down_key(_n_report_trans, terminal_id_text)) {
		return;
	}
	//------------------------------------------------------------------------------------------------------------------
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	{
		char key_pressed_by_user = keyboard_get_key_with_timer(&g_menu_timer);
		if (key_pressed_by_user == '\0') {//time outed
			return;
		}
		pressed_key = key_pressed_by_user;
	}
	//------------------------------------------------------------------------------------------------------------------


	if (pressed_key == KBD_CANCEL) {
		return;
	}

	if (pressed_key == KBD_ENTER) {
		menu_result ret = MENU_STAY;
		repscroll_HeaderMustPrint = false;

	GoBack:
		screen_clear();
		bmp_draw_bg_image(0, 0, "mnu_RepScroll.jpg");

		if (repscroll_HeaderMustPrint) {
			printform_print_brand_footer();
			printform_print_force(false, false);
			repscroll_HeaderMustPrint = false;
		}


		timer_start(&g_menu_timer);
		while (!timer_is_timed_out(&g_menu_timer)) {
			char key_pressed_by_user = -1;
			if (!(key_pressed_by_user = keyboard_get_key())) {
				timer_create_delay(100);
				continue;
			}
			switch (key_pressed_by_user) {
			case KBD_KEY1:
				ret = menu_rep_trans_scroll_sale(terminal_id_text);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY2:
				ret = menu_rep_trans_scroll_charge(terminal_id_text);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY3:
				ret = menu_rep_trans_scroll_bill(terminal_id_text);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY4:
				ret = menu_rep_trans_scroll_all(terminal_id_text);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_CANCEL:
				goto _end;
			}
		}
	_end:
		screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
		/*
		if(repscroll_HeaderMustPrint){
		  printform_printBrandFooter() ;
		  printform_printForce(false,false) ;
		  repscroll_HeaderMustPrint = false ;
		}
		*/
		return;
	}
}
menu_result menu_rep_trans_scroll_sale(const char* terminal_id_text) {
	if (!_rep_trans_scroll_sale_count) {
		show_message_box(TR("تراکنش یافت نشد", "Transaction not found"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
    menu_rep_trans_scroll('S', _rep_trans_scroll_sale_count, terminal_id_text) ;//Sale
	screen_clear() ;
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	font_select_display_raw(FONT_SIZE_08) ;
	return(MENU_STAY) ;
}
menu_result menu_rep_trans_scroll_charge(const char* terminal_id_text) {
	if (!_rep_trans_scroll_charge_count) {
		show_message_box(TR("تراکنش یافت نشد", "Transaction not found"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
	menu_rep_trans_scroll('C', _rep_trans_scroll_charge_count, terminal_id_text) ;//Charge
	screen_clear() ;
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	font_select_display_raw(FONT_SIZE_08) ;
	return(MENU_STAY) ;
}
menu_result menu_rep_trans_scroll_bill(const char* terminal_id_text) {
	if (!_rep_trans_scroll_bill_count) {
		show_message_box(TR("تراکنش یافت نشد", "Transaction not found"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
    menu_rep_trans_scroll('B', _rep_trans_scroll_bill_count, terminal_id_text) ;//Bill
	screen_clear() ;
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	font_select_display_raw(FONT_SIZE_08) ;
	return(MENU_STAY) ;
}
menu_result menu_rep_trans_scroll_all(const char* terminal_id_text) {
	if (!_rep_trans_scroll_all_count) {
		show_message_box(TR("تراکنش یافت نشد", "Transaction not found"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
	menu_rep_trans_scroll('A', _rep_trans_scroll_all_count, terminal_id_text);//All
	screen_clear();
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	font_select_display_raw(FONT_SIZE_08);
	return (MENU_STAY);
}
void menu_rep_trans_scroll(char _transkind, int _trans_count, const char* terminal_id_text) {
	file_management* storage_file = NULL;
	transaction_t tran_info;
	int n_lenght_tran;
	int _counter;
	int _record_pos;
	unsigned char _key_pressed='\0';
	hps_cstr_define(_sz_temp_title, 63);
	int first_flag = 1;

	n_lenght_tran = transaction_storage_size();

	storage_file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!storage_file) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}

	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(storage_file, -n_lenght_tran, FILE_SEEK_FROM_CURRENT)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	screen_clear();
	bmp_draw_bg_image(0, 0, "Print_Next_Prior.jpg");
	
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BADEMJANI));

	_counter = 1;
	font_select_display_raw(FONT_SIZE_24_BOLD);

	_record_pos = _get_next_position(-1, _transkind);
	file_management_seek_in_file(storage_file, -(n_lenght_tran * _record_pos) - n_lenght_tran, FILE_SEEK_FROM_END);

	while (transaction_storage_read(storage_file, &tran_info) > 0) {
		timer_start(&g_menu_timer);
		pal_screen_clear();
		switch (tran_info.c_iso_msg_type) {
		case isoSale:
		case isoSalewID:
		case isoBillPaymentInq:
		case isoVerifyCharge:
		{
			if (_transkind == 'S' || _transkind == 'A') {
				hps_zero_obj(_sz_temp_title);
				if (_transkind == 'S') {
					hps_cstr_copy(_sz_temp_title, sizeof(_sz_temp_title), TR("جزئیات تراکنش خرید", "Purchase Transaction Details"));
				}
				if (_transkind == 'A') {
					hps_cstr_copy(_sz_temp_title, sizeof(_sz_temp_title), TR("جزئیات تراکنش ها (خرید)", "Transactions Details (Purchase)"));
				}

				_print_details_on_screen(&tran_info, _sz_temp_title, _trans_count, _counter);

				_key_pressed = (unsigned char)keyboard_wait_for_key(&g_menu_timer, NULL, 0u);
			}
		}
		break;
		case isoNormalCharge:
		case isoDirectCharge:
		{
			if (_transkind == 'C' || _transkind == 'A') {
				hps_zero_obj(_sz_temp_title);
				if (_transkind == 'C') {
					hps_cstr_copy(_sz_temp_title, sizeof(_sz_temp_title), TR("جزئیات تراکنش شارژ", "Charge Transaction Details"));
				}
				if (_transkind == 'A') {
					hps_cstr_copy(_sz_temp_title, sizeof(_sz_temp_title), TR("جزئیات تراکنش ها (شارژ)", "Transactions Details (Charge)"));
				}

				_print_details_on_screen(&tran_info, _sz_temp_title, _trans_count, _counter);

				_key_pressed = (unsigned char)keyboard_wait_for_key(&g_menu_timer, NULL, 0u);
			}
		}
		break;
		case isoBillPayment:
		{
			if (_transkind == 'B' || _transkind == 'A') {
				hps_zero_obj(_sz_temp_title);
				if (_transkind == 'B') {
					hps_cstr_copy(_sz_temp_title, sizeof(_sz_temp_title), TR("جزئیات تراکنش قبض", "Bill Transaction Details"));
				}
				if (_transkind == 'A') {
					hps_cstr_copy(_sz_temp_title, sizeof(_sz_temp_title), TR("جزئیات تراکنش ها (قبض)", "Transactions Details (Bill)"));
				}

				_print_details_on_screen(&tran_info, _sz_temp_title, _trans_count, _counter);

				_key_pressed = (unsigned char)keyboard_wait_for_key(&g_menu_timer, NULL, 0u);
			}
		}
		break;

		case isoReversalCharge:
		case isoManagement:
		{
			if (_transkind == 'A') {
				hps_zero_obj(_sz_temp_title);
				hps_cstr_copy(_sz_temp_title, sizeof(_sz_temp_title), TR("جزئیات تراکنش ها (سوخت)", "Transactions Details (Fuel)"));

				_print_details_on_screen(&tran_info, _sz_temp_title, _trans_count, _counter);

				_key_pressed = (unsigned char)keyboard_wait_for_key(&g_menu_timer, NULL, 0u);
			}
		}
		break;
		}

		if (_key_pressed == KBD_DOWN) {//Next
			int _prior_position = _record_pos;
			_record_pos = _get_next_position(_record_pos, _transkind);
			if (_prior_position != _record_pos)
				_counter++;
		}
		if (_key_pressed == KBD_UP) {//Prior
			int _prior_position = _record_pos;
			_record_pos = _get_prior_position(_record_pos, _transkind);
			if (_prior_position != _record_pos)
				_counter--;
		}

		if (_key_pressed == KBD_CANCEL || _key_pressed < 1) //Exit 
			goto Cleanup;

		if (_key_pressed == KBD_ENTER) {//Print
			if (first_flag == 1) {
				printform_print_report_date_header2_1(&tran_info, TR("نمایش تراکنش ها", "Show transactions"));
				printform_print_current_date_time_legacy();
			}
			_print_rep_scroll_trans_details(&tran_info);
			first_flag++;
		}

		file_management_seek_in_file(storage_file, -(n_lenght_tran * _record_pos) - n_lenght_tran, FILE_SEEK_FROM_END);
	}

Cleanup:
	file_management_close_file(storage_file);
	return;
}
//=============================================================================
int _get_next_position(int current_position, char _trans_kind) {
	int position = 0;
	if (_trans_kind == 'A') {//All
		if (current_position + 1 >= _rep_trans_scroll_all_count) {
			return(current_position);
		}
		else {
			return(current_position + 1);
		}
	}
	for (position = current_position + 1; position < 100; position++) {
		if (_rep_trans_scroll_positions[position] == _trans_kind) {
			return(position);
		}
	}
	return(current_position);
}
int _get_prior_position(int current_position, char _trans_kind) {
	int position = 0 ;
	if (_trans_kind == 'A') {//All
		if (current_position - 1 < 0) {
			return(current_position);
		}
		else {
			return(current_position - 1);
		}
	}
	for (position = current_position - 1; position >= 0; position--) {
		if (_rep_trans_scroll_positions[position] == _trans_kind) {
			return(position);
		}
	}
	return (current_position);
}
void _print_rep_scroll_trans_details( transaction_t *tran_info) {
	print_rep_scroll_trans_details(tran_info);
}
void _print_details_on_screen( transaction_t *tran_info, char *_sz_temp_title, int _trans_count, int _counter) {
	hps_cstr_define(_sz_temp1, 31);
	hps_cstr_define(_sz_thousands_number, 12);
	
	font_select_display_raw(FONT_SIZE_08);//Big
	screen_arabic_font_set_reverse_mode(1, 1);
	screen_show_string_on_center(0, _sz_temp_title);
	screen_arabic_font_set_reverse_mode(0, 0);
	font_select_display_raw(FONT_SIZE_24_BOLD);//Small
	screen_arabic_font_set_align(PAL_TEXT_ALIGN_LEFT);

	hps_zero_obj(_sz_temp1);
	hps_cstr_copy(_sz_temp1, sizeof(_sz_temp1), TR("پیگیری:", "Trace:"));

	hps_cstr_append_format(_sz_temp1, sizeof(_sz_temp1), " %d", tran_info->reference.stan);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,320 - screen_arabic_font_get_string_width((unsigned char*)_sz_temp1) - 6, 1 * screen_get_row_height() + 1);

	hps_zero_obj(_sz_temp1);
	hps_cstr_format(_sz_temp1, sizeof(_sz_temp1), "(%d / %d)", _trans_count, _counter);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,6, 1 * screen_get_row_height() + 1);
					  
	hps_zero_obj(_sz_temp1);
	hps_cstr_copy(_sz_temp1, sizeof(_sz_temp1), TR("زمان:", "Time:"));

	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,320 - screen_arabic_font_get_string_width((unsigned char*)_sz_temp1) - 6, 2 * screen_get_row_height() - 5);

	hps_zero_obj(_sz_temp1);
	hps_cstr_format(_sz_temp1, sizeof(_sz_temp1), "%2.2d:%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", tran_info->date_time.gregorian.hour, tran_info->date_time.gregorian.minute, tran_info->date_time.gregorian.second, tran_info->date_time.solar.day, tran_info->date_time.solar.month, tran_info->date_time.solar.year);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,6, 2 * screen_get_row_height() - 5);
                      
	{
		const char *bank_name = card_get_issuer_bank_name_utf8(tran_info->card.track2);
		int width = screen_arabic_font_get_string_width((unsigned char *)bank_name);
		screen_arabic_font_display_string_at_coordinate((unsigned char *)bank_name,
			320 - width - 6, 3 * screen_get_row_height() - 12);
	}
	hps_zero_obj(_sz_temp1);
	hps_cstr_append_prefix(_sz_temp1, tran_info->card.track2 + 12, 4);
	hps_cstr_append(_sz_temp1, sizeof(_sz_temp1), " ** ");
	hps_cstr_append_prefix(_sz_temp1, tran_info->card.track2, 6) ;
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,6, 3 * screen_get_row_height() - 12);

	hps_zero_obj(_sz_temp1);
	hps_cstr_copy(_sz_temp1, sizeof(_sz_temp1), TR("مبلغ(ریال):", "Amount(Rial):"));

	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1, 320 - screen_arabic_font_get_string_width((unsigned char*)_sz_temp1) - 6, 4 * screen_get_row_height() - 19);
	{
		char* p = tran_info->amount;
		while (*p == '0') p++;
		hps_zero_obj(_sz_temp1);
		hps_cstr_copy(_sz_temp1, sizeof(_sz_temp1), *p ? p : "0");
		hps_zero_obj(_sz_thousands_number);
		common_thousands_group(_sz_temp1, _sz_thousands_number);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_thousands_number, 6, 4 * screen_get_row_height() - 19);
	}
}
bool _show_transaction_summary_on_up_down_key(int n_number, const char* terminal_id_text) {
	file_management* pFs;
	transaction_t tran_info;

	hps_cstr_field(_sale_total, 12);
	hps_cstr_field(_charge_total, 12);
	hps_cstr_field(_bill_total, 12);
	hps_cstr_field(_all_total, 12);

	hps_cstr_field(_oil_total, 12);

	hps_cstr_define(_sz_temp1, 63);
	hps_cstr_define(_sz_temp2, 63);

	hps_cstr_define(amount_text, 12);

	int  n_lenght_tran;
	int _str_width;

	bool ret = true;

	screen_clear();

	hps_memset(_rep_trans_scroll_positions, 0, sizeof(_rep_trans_scroll_positions));

	if (n_number <= 0) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return false;
	}

	n_lenght_tran = transaction_storage_size();

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		ret = false;
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		ret = false;
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, -n_lenght_tran, FILE_SEEK_FROM_CURRENT)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		ret = false;
		goto Cleanup;
	}
	font_select_display_raw(FONT_SIZE_24_BOLD);
	screen_arabic_font_set_align(PAL_TEXT_ALIGN_LEFT);
	bmp_draw_bg_image(0, 0, "Rep_Scroll_Sum.jpg");

	_rep_trans_scroll_all_count = 0; _rep_trans_scroll_sale_count = 0; _rep_trans_scroll_charge_count = 0; _rep_trans_scroll_bill_count = 0;
	hps_cstr_copy(_sale_total, sizeof(_sale_total), "000000000000");
	hps_cstr_copy(_charge_total, sizeof(_charge_total), "000000000000");
	hps_cstr_copy(_bill_total, sizeof(_bill_total), "000000000000");
	hps_cstr_copy(_oil_total, sizeof(_oil_total), "000000000000");

	while (transaction_storage_read(pFs, &tran_info) > 0) {
		_rep_trans_scroll_all_count++;
		switch (tran_info.c_iso_msg_type) {
		case isoSale:
		case isoSalewID:
		case isoBillPaymentInq:
		case isoVerifyCharge:
		{
			_rep_trans_scroll_positions[_rep_trans_scroll_all_count - 1] = 'S';
			_rep_trans_scroll_sale_count++;
			hps_zero_obj(amount_text);
			hps_cstr_copy(amount_text, sizeof(amount_text), _sale_total);
			common_add_amounts(tran_info.amount, amount_text, _sale_total);
		}
		break;
		case isoNormalCharge:
		case isoDirectCharge: {
			_rep_trans_scroll_positions[_rep_trans_scroll_all_count - 1] = 'C';
			_rep_trans_scroll_charge_count++;
			hps_zero_obj(amount_text);
			hps_cstr_copy(amount_text, sizeof(amount_text), _charge_total);
			common_add_amounts(tran_info.amount, amount_text, _charge_total);
		}
							  break;
		case isoBillPayment: {
			_rep_trans_scroll_positions[_rep_trans_scroll_all_count - 1] = 'B';
			_rep_trans_scroll_bill_count++;
			hps_zero_obj(amount_text);
			hps_cstr_copy(amount_text, sizeof(amount_text), _bill_total);
			common_add_amounts(tran_info.amount, amount_text, _bill_total);
		}
							 break;
		case isoReversalCharge:
		case isoManagement:
		{
			hps_zero_obj(amount_text);
			hps_cstr_copy(amount_text, sizeof(amount_text), _oil_total);
			common_add_amounts(tran_info.amount, amount_text, _oil_total);
		}
		break;
		}
		if (_rep_trans_scroll_all_count >= n_number) {
			break;
		}

		if (!file_management_seek_in_file(pFs, -(n_lenght_tran * 2), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}

	if (_rep_trans_scroll_all_count == 0) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		ret = false;
		goto Cleanup;
	}

	hps_zero_obj(_sz_temp1);//Kharid Count
	hps_cstr_format(_sz_temp1, sizeof(_sz_temp1), "%d", _rep_trans_scroll_sale_count);
	_str_width = screen_arabic_font_get_string_width((unsigned char*)_sz_temp1);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,180 + ((235 - 180 - _str_width) / 2), 1 * screen_get_row_height() + 18);

	hps_zero_obj(_sz_temp1);//Charge Count
	hps_cstr_format(_sz_temp1, sizeof(_sz_temp1), "%d", _rep_trans_scroll_charge_count);
	_str_width = screen_arabic_font_get_string_width((unsigned char*)_sz_temp1);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1, 180 + ((235 - 180 - _str_width) / 2), 2 * screen_get_row_height() + 10);

	hps_zero_obj(_sz_temp1);//Bill Count
	hps_cstr_format(_sz_temp1, sizeof(_sz_temp1), "%d", _rep_trans_scroll_bill_count);
	_str_width = screen_arabic_font_get_string_width((unsigned char*)_sz_temp1);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1, 180 + ((235 - 185 - _str_width) / 2), 3 * screen_get_row_height() + 3);

	hps_zero_obj(_sz_temp1);//All Count
	hps_cstr_format(_sz_temp1, sizeof(_sz_temp1), "%d", _rep_trans_scroll_all_count);
	_str_width = screen_arabic_font_get_string_width((unsigned char*)_sz_temp1);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,180 + ((235 - 185 - _str_width) / 2), 4 * screen_get_row_height() - 7);

	{
		hps_cstr_define(buffer_amt, 12);
		char* p;

		p = _sale_total;
		while (*p == '0') p++;
		hps_zero_obj(buffer_amt);//Kharid Sum
		hps_cstr_copy(buffer_amt, sizeof(buffer_amt), ((*p) ? p : "0"));
		common_thousands_group(buffer_amt, _sz_temp1);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,8, 1 * screen_get_row_height() + 18);

		p = _charge_total;
		while (*p == '0') p++;
		hps_zero_obj(buffer_amt);//Charge Sum
		hps_cstr_copy(buffer_amt, sizeof(buffer_amt), ((*p) ? p : "0"));
		common_thousands_group(buffer_amt, _sz_temp1);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,8, 2 * screen_get_row_height() + 10);

		p = _bill_total;
		while (*p == '0') p++;
		hps_zero_obj(buffer_amt);//Bill Sum
		hps_cstr_copy(buffer_amt, sizeof(buffer_amt), ((*p) ? p : "0"));
		common_thousands_group(buffer_amt, _sz_temp1);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,8, 3 * screen_get_row_height() + 3);

		hps_cstr_copy(_all_total, sizeof(_all_total), "000000000000");
		hps_zero_obj(amount_text);
		common_add_amounts(_sale_total, _charge_total, _all_total);
		hps_zero_obj(amount_text);
		hps_cstr_copy(amount_text, sizeof(amount_text), _all_total);
		common_add_amounts(_bill_total, amount_text, _all_total);
		hps_zero_obj(amount_text);
		hps_cstr_copy(amount_text, sizeof(amount_text), _all_total);
		common_add_amounts(_oil_total, amount_text, _all_total);

		p = _all_total;
		while (*p == '0') p++;
		hps_zero_obj(buffer_amt);
		hps_cstr_copy(buffer_amt, sizeof(buffer_amt), ((*p) ? p : "0"));
		common_thousands_group(buffer_amt, _sz_temp1);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,8, 4 * screen_get_row_height() - 7);
	}

Cleanup:
	file_management_close_file(pFs);
	return ret;
}
//=============================================================================
//=============================================================================
//added
typedef struct test_unit_config
{

	hps_cstr_field(terminal_id, 8);
	hps_cstr_field(merchant_id, 15);
	hps_cstr_field(merchant_name, 32);
	hps_cstr_field(merchant_phone_number, 18);
	hps_cstr_field(amount, 12);
	connection_config connectionConfig;

}test_unit_config;

char* get_sale_and_balance_tpdu() {
	if (!g_terminal_transaction_settings.tpdu.sale_and_balance) {
		return (char*)NULL;
	}
	return g_terminal_transaction_settings.tpdu.sale_and_balance;
}
void set_sale_and_balance_tpdu(char* tpdu) {
	char *destination = g_terminal_transaction_settings.tpdu.sale_and_balance;
    const size_t capacity = sizeof(g_terminal_transaction_settings.tpdu.sale_and_balance);
    if (tpdu != NULL && hps_cstr_length(tpdu) == capacity * 2u)
        (void)hps_hex_decode(tpdu, capacity * 2u, (uint8_t *)destination, capacity);
}
void set_transaction_amount(transaction_t* transaction, char* amount) {
	if (!amount) {
		return;
	}
	if (!transaction) {
		return;
	}
	hps_cstr_copy_unbounded(transaction->amount, amount);
}
void set_transaction_terminal_id(transaction_t* transaction,char* terminal_id){
	if (!terminal_id) {
		return;
	}
	if (!transaction) {
		return;
	}
	hps_cstr_copy_unbounded(transaction->terminal_id, terminal_id);
}
void set_transaction_merchant_id(transaction_t* transaction, char* merchant_id){
	if (!merchant_id) {
		return;
	}
	if (!transaction) {
		return;
	}
	hps_cstr_copy_unbounded(transaction->merchant_id, merchant_id);
}

test_unit_config get_default_config()  {
	test_unit_config defualtConfig;
	hps_cstr_copy_unbounded(defualtConfig.terminal_id, terminal_config_get_main_terminal_id());
	hps_cstr_copy_unbounded(defualtConfig.merchant_id, terminal_config_get_main_merchant_id());
	hps_cstr_copy_unbounded(defualtConfig.merchant_name, terminal_config_get_main_merchant_name());
	hps_cstr_copy_unbounded(defualtConfig.merchant_phone_number, terminal_config_get_main_merchant_phone_number());
	extern connection_config get_connection_config();
	defualtConfig.connectionConfig = get_connection_config();
	//defualtConfig.printingStatus = terminalConfig_getCustomerRecieptStatus();
	return defualtConfig;
}

connection_config get_test_unit_connection_config() {
	connection_config connectionConfig;

	hps_memset(connectionConfig.sale_and_balancetpdu, 0, sizeof(connectionConfig.sale_and_balancetpdu));
    (void)hps_hex_decode("60010C0001", 10u, (uint8_t *)connectionConfig.sale_and_balancetpdu,
                         sizeof(connectionConfig.sale_and_balancetpdu) - 1u);
	hps_cstr_copy_unbounded(connectionConfig.netSetting.hdlc.telephone_number1, "23059");
	hps_cstr_copy_unbounded(connectionConfig.netSetting.hdlc.telephone_number2, "23069");
	hps_cstr_copy_unbounded(connectionConfig.netSetting.gprs.host_ip,   "185.79.63.100");
	hps_cstr_copy_unbounded(connectionConfig.netSetting.lan.host_ip,    "185.79.63.100");
	hps_cstr_copy_unbounded(connectionConfig.netSetting.wifi.local_ip,  "185.79.63.100");
	connectionConfig.netSetting.gprs.host_port = 17777;
	connectionConfig.netSetting.lan.host_port =  17777;
	connectionConfig.netSetting.wifi.local_port = 17777;

	return connectionConfig;
}
test_unit_config get_test_unit_config() {
	test_unit_config testUnitConfig;

	TR("خرید آزمایشی", "Test purchase");

	hps_cstr_copy_unbounded(testUnitConfig.amount,"1000" );
	hps_cstr_copy_unbounded(testUnitConfig.terminal_id, "05488808");
	hps_cstr_copy_unbounded(testUnitConfig.merchant_id, "000000000762836");
	hps_cstr_copy_unbounded(testUnitConfig.merchant_name, "Maintenance & Repair");//TR("خرید جهاد کالا", "Test Unit Purchase")
	hps_cstr_copy_unbounded(testUnitConfig.merchant_phone_number, "0218594000");
	testUnitConfig.connectionConfig = get_test_unit_connection_config();

	return testUnitConfig;
}

void set_default_config(test_unit_config inputConfig, transaction_t* outputTransaction) {

	//outputTransaction is optional
	if (outputTransaction) {
		hps_memset(outputTransaction, 0, sizeof(transaction_t));

		set_transaction_amount(outputTransaction, inputConfig.amount);
		set_transaction_terminal_id(outputTransaction, inputConfig.terminal_id);
		set_transaction_merchant_id(outputTransaction, inputConfig.merchant_id);
	}
	terminal_config_set_main_terminal_id(inputConfig.terminal_id);
	terminal_config_set_main_merchant_id(inputConfig.merchant_id);
	terminal_config_set_main_merchant_name(inputConfig.merchant_name);
	terminal_config_set_main_merchant_phone_number(inputConfig.merchant_phone_number);
	//--------------------------------------------------------------	
	set_connection_config(inputConfig.connectionConfig);
	//terminalConfig_setCustomerRecieptStatus(defaultConfig.printingStatus);

}

//-------------------------------------------------------------------------------------
bool has_contactless_reader() {
	return pal_system_get_capabilities(NULL).has_contactless;
}

//-------------------------------------------------------------------------------------
bool check_connection() {
	//if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
	//	int modemChk = 0x0a;
	//	mdm_dial();
	//	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ارتباط", "Com Dialing Data"), TR("در حال", "Com Dialing Data"));
	//	while (modemChk == 0x0a) {
	//		modemChk = pal_net_modem_check();
	////	communicationPort_usb_integer_sendAsHexaDecimal("modemchk: ", modemChk, "");
	//	}
	//	screen_clear();
	//}
	if (!net_preconnect(true)) {
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			show_message_box(TR("اتصال برقرار نشد", "Could not connect"), NULL, MB_WARRNING, TOP, NULL);
			timer_start(&g_menu_timer);
			if (keyboard_wait_for_pending_key(&g_menu_timer) == '\0') {
				net_post_disconnect();
				return false;
			}
			net_post_disconnect();
			return false;
		}
		else if (terminal_config_get_connection_type() != CONNECTION_TYPE_WIFI) {
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("خط تلفن در دسترس نیست", "No telephone line") : TR("شبکه در دسترس نیست", "Network unavailable"));
		}
		net_post_disconnect();
		return false;
	}
	else {
		return true;
	}
}
customer_result_t test_unit_purchase(bool with_purchase_id) {
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 1");
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 2, bWID: %d", (int)(with_purchase_id));
	customer_result_t ret = CUSTOMER_OK;
	transaction_t transaction;
	hps_cstr_define(amt, 12);
	hps_cstr_define(amt_balance, 12);
	int connect_first = false;
	hps_cstr_define(tmp_amt, 31);
	test_unit_config defaultConfig;
	test_unit_config testUnitConfig;
	unsigned char recieptstatus;

	recieptstatus = terminal_config_get_customer_reciept_status();
	terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);

	defaultConfig = get_default_config();
	testUnitConfig = get_test_unit_config();

	set_default_config(testUnitConfig,&transaction);

	//----------------------------------------------------------------------------------------------------------------
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_has_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کاغذ تمام شد", "Out of paper"), TR("رول کاغذ را قرار دهید", "Insert paper roll"));
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 4, transaction.terminalId: %s", (const char*)(transaction.terminal_id));
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 5, transaction.merchantId: %s", (const char*)(transaction.merchant_id));
	if (!check_connection()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	transaction.receipt.picc_status = terminal_picc_detector();
	//----------------------------------------------------------------------------------------------------------------
	magnetic_card_reader_reset();
	ui_show_swipe_magnet();
	if (!magnetic_card_reader_read(customer_magnetic_card_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	bool is_market = false;
	if (!ui_get_amount_editable(transaction.amount, is_market)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	hps_cstr_copy(amt, sizeof(amt), transaction.amount);
	//----------------------------------------------------------------------------------------------------------------
	if (!ui_get_sale_id(transaction.service.purchase.sale_id)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (hps_cstr_compare(transaction.service.purchase.sale_id, "1234567890")) {
		show_message_box(TR("شناسه خرید نامعتبر است", "Invalid purchase ID"), NULL, MB_WARRNING, TOP, NULL);
		keyboard_wait_for_pressing_key();
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	screen_clear();
	if (!cust_get_pin(false, amt)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		connect_first = net_connect();
		if (!connect_first) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	//----------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_customer_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (g_terminal_options.receipts.customer_mode == 0x00) {
	//	printform_PrePrint(&transaction);
	}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	//transaction_saveInLastTransactionFile(&transaction);


	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش", "Transaction"), TR("در حال پردازش", "Processing"));
	hps_cstr_copy_unbounded(transaction.card.track2, customer_magnetic_card_track2);
	hps_cstr_copy_unbounded(transaction.card.encrypted_pin, customer_magnetic_card_plained_text_pin1);

	//=====================================================================================
	transaction.receipt.is_test = true;
	customer_initialize_transaction(&transaction, isoSalewID);


	bool customer_result = customer_execute_transaction(&transaction, connect_first, false) == CUSTOMER_TRANSACTION_HANDLED;
	
	//terminal_checkIsThereAnyTransactionForSending()
	if (!transaction_is_successful(&transaction)) {
		if (terminal_has_pending_transactions()) {
			int i = 0;
			for (i = 0; i < 1; i++) {//v.j//for (i = 0; i < 2; i++) {//v.j
				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش", "Reversing transaction"), TR("در حال انجام", "In progress"));
				if (transaction_send_reversal(&transaction, true, true)) {
					transaction_set_ok_last_transaction();
					show_message_box(TR("برگشت تراکنش موفق بود", "Reversal successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش انجام نشد", "Reversal failed"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("برگشت تراکنش انجام نشد", "Reversal failed"));
					timer_set_time_out(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
		pal_net_modem_hangup();
	}
	set_default_config(defaultConfig,NULL);
	terminal_config_set_customer_reciept_status(recieptstatus);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customer_result == true) {
		return ret;
	}
	else {
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
	terminal_config_set_customer_reciept_status(recieptstatus);
	net_disconnect();
	set_default_config(defaultConfig,NULL);
	//printform_PrePrint_Failed(&transaction, 0);
	if (printform_print_receipt_header(&transaction) == true) {
		printform_print_transaction_failed(&transaction);
	}
	return ret;
}


