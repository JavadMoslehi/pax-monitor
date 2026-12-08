#include "app/customer.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "pal/pal_magcard.h"
#include "hps/memory/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(cust_rrn_pool, 16u, 8u)
#include "pal/pal_timer.h"
//=============================================================================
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
#include "pal/sdk/net.h"
#include "app/event_management.h"
#include "app/utility.h"
#include "pal/sdk/Wifi.h"
#include "pal/sdk/wl.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "pal/sdk/FileManagement.h"
#include "pal/sdk/arabic_farsi_api.h"
#include "receipt/receipt.h"
#include "protocol/iso8583_message.h"
#include "app/transaction.h"
//=============================================================================
unsigned char has_been_entered_pin1_by_pos;

//=============================================================================================================
extern bool repscroll_HeaderMustPrint ;//defined in PrintForm....(F.F.)
//=============================================================================================================
int _rep_trans_scroll_all_count;
int _rep_trans_scroll_sale_count;
int _rep_trans_scroll_charge_count;
int _rep_trans_scroll_bill_count;
char _rep_trans_scroll_positions[100];
//=============================================================================================================
char* cust_generate_and_set_rrn_for_transaction(Transaction *transaction) {
	char* reference_number = (char *)cust_rrn_pool_malloc(sizeof(char) * (12 + 1));
	//=============================================================================================
	{
		int random_number = common_generate_random_number(10000, 100000, transaction->solarDateTime);
		char string_of_random_number[5 + 1];
		memset(&string_of_random_number, 0, sizeof(string_of_random_number));
		sprintf(string_of_random_number, "%05d", random_number);
		memcpy(reference_number + 0, string_of_random_number, 5);
	}
	//=============================================================================================
	{
		int spent_days_from_starting_solar_year = date_time_get_spent_days_from_start_of_solar_year(&transaction->solarDateTime);
		char string_of_spent_days_from_starting_solar_year[3 + 1];
		sprintf(string_of_spent_days_from_starting_solar_year, "%03d", spent_days_from_starting_solar_year);
		memcpy(reference_number + 0 + 5, string_of_spent_days_from_starting_solar_year, 3);
	}
	//=============================================================================================
	{
		char string_of_audit_number[12 + 1];
		char two_last_digits_of_audit_number[2 + 1];

		memset(&string_of_audit_number, 0, sizeof(string_of_audit_number));
		memset(&two_last_digits_of_audit_number, 0, sizeof(two_last_digits_of_audit_number));
		
		sprintf(string_of_audit_number, "%d", transaction->trace_number);//sprintf(stringOfAuditNumber, "%lld", transaction->auditNumber);
		
		if (strlen(string_of_audit_number) > 1) {
			memcpy(two_last_digits_of_audit_number, string_of_audit_number + (strlen(string_of_audit_number) - 2), 2);
		}
		else {
			two_last_digits_of_audit_number[0] = '0';
			two_last_digits_of_audit_number[1] = string_of_audit_number[0];
		}
		memcpy(reference_number + 0 + 5 + 3, two_last_digits_of_audit_number, 2);
	}
	//=============================================================================================
	{
		char string_of_transaction_seconds[2 + 1];
		memset(&string_of_transaction_seconds, 0, sizeof(string_of_transaction_seconds));
		sprintf(string_of_transaction_seconds, "%02d", transaction->solarDateTime.seconds);
		memcpy(reference_number + 0 + 5 + 3 + 2, string_of_transaction_seconds, 2);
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
	int b_connect = false;
	int i = 0;
	int ret = -1;

	m_force_disconnect = true;
	if (terminal_config_get_auto_change_connection_type_status() == false) {
		return -1;
	}

	for(i = 0 ; i < TryCount ; i++) {
		if (ui_show_dialog(DIALOG_OK_CANCEL, 1, TR("گزارش براساس تاریخ-ساعت", "Changed Connection"))) {
			if(terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				int res = -1;
				res = merchant_change_connection_type(CONNECTION_TYPE_WIFI);
				if(res != -1) {
					RouteSetDefault(WIFI_ROUTE_NUM);
					terminal_config_save_file();
					screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_ENABLE);
					m_auto_change_connection = true;
					ret = res;
					break;
				}
			} else if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
				int res = -1;
				res = merchant_change_connection_type(CONNECTION_TYPE_GPRS);
				if(res != -1) {
					RouteSetDefault(GPRS_ROUTE_NUM);
					terminal_config_save_file();
					screen_icon_set(SCREEN_ICON_SIGNAL, SCREEN_ICON_ENABLE);
					m_auto_change_connection = true;
					ret = res;
					break;
				}
			}

			if (b_flag_connect) {
				b_connect = net_connect();
				if (b_connect) {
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
bool cust_check_trans_limit(Transaction* pti) {
	//TODO: Added for handling flash memory pos and maximum file transactions
	int maximum_file_count = 0;
	switch (deviceModel) {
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

	if (terminal_config_get_merchant_current_shift(pti->terminalId)->shift_number == 0) {
		merchant_load_current_shift(pti->terminalId);
	}
	
	//if (fexist(FILE_NAME_OF_LAST_TRANSACTION) == -1) {
	//	return true;
	//}
	//BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS
	if (file_management_get_file_size_by_name((char *)terminal_config_get_all_transactions_file_name(pti->terminalId)) >=
		(int)(/*MAX_FILE_COUNT*/(maximum_file_count - 1) * sizeof(Transaction))) {//BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS
		;
	} else {
		return true;
	}
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("تراکنش ناشناخته", "Error Trans Limit"), TR("در حال انجام", "Error Trans Limit"));
	return false;
}
bool cust_check_shift_limit(const char* sz_terminal_id) {
	if (terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number >= MAX_SHIFTS) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("انتخاب پذیرنده", "Shift Number Limit"), TR("سقف تعداد شیفتها", "Shift Number Limit"));
		return false;
	}
	return true;
}
void cust_customer_reset(void) {
    memset(customer_magnetic_card_track2, NULL, sizeof(customer_magnetic_card_track2));
    memset(customer_magnetic_card_plained_text_pin1, NULL, sizeof(customer_magnetic_card_plained_text_pin1));
}
//this is main function
bool cust_get_pin(bool b_sec, char* amt) { //Reworked //v2.2.30-PF990624
	bool ret = true;
	//   return ui_GetPin(customer_plainedPin1, bSec, amt);
	
		if (!strlen(customer_magnetic_card_track2)) {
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
bool cust_get_pin_for_kahroba(Transaction* thisTransaction, bool b_sec, char* amt) {
	bool ret = true;
	//   return ui_GetPin(customer_plainedPin1, bSec, amt);
	
		if (!strlen(customer_magnetic_card_track2)) {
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
			if (customer_tap_kahroba_or_swipe_magnetic_card(thisTransaction, customer_magnetic_card_track2) != 0) {
				LOG_MARK(LOG_MOD_CARD);
				return false;
			}
		}
		LOG_DBG(LOG_MOD_CARD, "pinRequirement: %s", string_boolalpha(transaction_kahroba_get_pin_requirement(thisTransaction)));
		switch (transaction_is_kahroba(thisTransaction)) {
		case true:
			transaction_kahroba_get_pin_requirement(thisTransaction)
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
    while (printer_is_exsit_paper() == false) {
		if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کارمزد: 0441 ریال", "Out of Paper"), TR("کاغذ تمام شد", "Try Again"))) {
            return false;
        }
    }
    return true;
}
void customer_initialize_transaction(Transaction* transaction, char c_iso_msg_type) {
	strcpy(transaction->track2, customer_magnetic_card_track2);
	strcpy(transaction->encrypted_pin1, customer_magnetic_card_plained_text_pin1);
	




	transaction->c_iso_msg_type = c_iso_msg_type;

	transaction->process_code = -1;

	transaction->actionCode = -1;

	strcpy(transaction->balance, "000000000000");

	transaction->OperatorType = OPERATOR_INVALID;

	transaction->communication_error = 0;


	switch (transaction->c_iso_msg_type) {
	case isoSale:
	case isoBillPaymentInq:
	case isoSalewID:
		break;
	default:
		terminal_get_date_time(&transaction->gregorianDateTime);
		date_time_convert_date_from_gregorian_to_persian(&transaction->solarDateTime, &transaction->gregorianDateTime);
		break;
	}
	//terminal_getDateTime(&transaction->gregorianDateTime);
	//dateTime_convertDateFromGregorianToPersian(&transaction->solarDateTime, &transaction->gregorianDateTime);


	switch (transaction->c_iso_msg_type) {
	case isoManagement:
		break;
	default:
		transaction->trace_number = ++terminalConfig.transactionSetting.current_trace_number;
		break;
	}

	transaction->b_secondary_print = false;

	transaction->message_type_id = 0;

	transaction->n_print_type = PRINT_TYPE_FULL;

	transaction->b_is_reversal = false;

	memset(transaction->field46, 0, sizeof(transaction->field46));

	memset(transaction->reserved, 0, sizeof(transaction->reserved));

	memset(transaction->reference_number, 0, sizeof(transaction->reference_number));
	terminal_config_set_special_tpdu_status(false);

	if (terminal_config_get_shift_status() == true) {
		transaction->n_shift = terminal_config_get_merchant_current_shift(transaction->terminalId)->shift_number;
	}
	

	if (strlen(terminal_config_get_pos_id()) != 0) {
		strcpy(transaction->pos_id, terminal_config_get_pos_id());
	}
	else {
		memset(transaction->pos_id, 0, strlen(transaction->pos_id));
	}
	if (!transaction->test_status) {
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

	end = strchr(begin, delimitor);
	if (end != NULL) {
		int len = end - begin;
		if (skip == 0) {
			memcpy(out, begin, len);
			out[len] = 0;
		}
		return len;
	} else {
		return 0;
	}
}
//==================================================================================================
CustomerResult customer_bakery_print_current_turn_for_customer() {
	return CUSTOMER_OK;
}
CustomerResult customer_turning_print_current_turn_for_customer() {
	printform_print_current_turn_of_business_turning(NULL, 0);
	return CUSTOMER_OK;
}
CustomerResult customer_purchase(bool b_wid, bool b_pc_pos) {
	LOG_DBG(LOG_MOD_CUSTOMER, "bWID: %s", string_boolalpha(b_wid));
	LOG_DBG(LOG_MOD_CUSTOMER, "bPcPos: %s", string_boolalpha(b_pc_pos));

	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = { 0 };
	char amt[12 + 1] = { 0 };
	char amt_balance[12 + 1] = { 0 };
	int b_connect = false;
	char tmp_amt[32] = { 0 };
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
		if (printer_is_exsit_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	terminal_get_date_time(&transaction.gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&transaction.solarDateTime, &transaction.gregorianDateTime);
		//----------------------------------------------------------------------------------------------------------------
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminalId, transaction.merchantId, 0x00)) {
		ret = CUSTOMER_OK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.terminalId: %s", transaction.terminalId);
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.merchantId: %s", transaction.merchantId);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (cust_check_trans_limit(&transaction) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (0) {}
	else {
		bool is_market = false;
		if (b_wid) {
			is_market = false;
		}
		else {
			is_market = true;
		}
		if (0) {}
		else {
			if (!ui_get_amount(transaction.amount, is_market)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		if (!ui_get_amount_bonus(transaction.balance)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		strcpy(amt_balance, transaction.balance);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (b_wid) {
		if (0) {}
		else {
			//========================================================================================================
			if (!ui_get_sale_id(transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			//========================================================================================================
			if (0) {}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		common_add_amounts(transaction.amount, transaction.balance, amt);
	}
	else {
		strcpy(amt, transaction.amount);
	}
	//----------------------------------------------------------------------------------------------------------------
	screen_clear();
	//if (!cust_GetPin(false, amt)) {
	if (!cust_get_pin_for_kahroba(&transaction, false, amt)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		b_connect = net_connect();
		if (!b_connect) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (0) {}
	//----------------------------------------------------------------------------------------------------------------

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_save_in_last_transaction_file(&transaction);

	terminalConfig.reserved[9] = 0x00;
	terminal_config_save_file();

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	transaction.test_status = false;



	switch (transaction_is_kahroba(&transaction)) {
	case true:
		customer_initialize_transaction(&transaction, isoSale);
		break;
	case false:
		customer_initialize_transaction(&transaction, b_wid ? isoSalewID : isoSale);
		break;
	}


	if (!terminal_config_print_has_condition(&transaction)) {
		terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	//else if (terminalConfig_printHasCondition(&transaction) == 2) {
	//	terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
	//}



	if (terminal_config_get_customer_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
		//	printform_PrePrint(&transaction);
	}

	if (0) {}

	if (terminalConfig.reserved[17] == true) {
		strcpy(transaction.balance, amt_balance);
	}

	transaction_send(&transaction, b_connect);


	if (transaction_is_kahroba(&transaction) && (transaction.actionCode == 76) && (transaction_kahroba_get_pin_requirement(&transaction) == false)) {
		//================================================================
		transaction_kahroba_set_pin_requirement(&transaction, true);
		//================================================================
		transaction_debug(&transaction);
		//================================================================
		screen_clear();
		//if (!cust_GetPin(false, amt)) {
		if (!cust_get_pin_for_kahroba(&transaction, false, transaction.amount)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		//================================================================
		strcpy(transaction.encrypted_pin1, customer_magnetic_card_plained_text_pin1);
		//================================================================
		transaction.trace_number = ++terminalConfig.transactionSetting.current_trace_number;
		terminal_config_save_file();
		//================================================================
		transaction_send(&transaction, b_connect);
		//================================================================
	}

	if (0) {}



	bool customerResult = customer_check_transaction_result(&transaction);
	LOG_DBG(LOG_MOD_CUSTOMER, "customerResult: %s", string_boolalpha(customerResult));
	if (!transaction_is_successful(&transaction)) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if (terminal_check_is_there_any_transaction_for_sending()) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			int i = 0;
			for (i = 0; i < 1; i++) {
				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
				if (transaction_correction_of_financial_send(&transaction, false, true)) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					transaction_set_ok_last_transaction();
					show_message_box(TR("تراکنش اصلاحیه", "Merchant Reversal Success"), NULL, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					LOG_MARK(LOG_MOD_CUSTOMER);
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
					timer_set_time_out(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
		LOG_MARK(LOG_MOD_CUSTOMER);
	}
	else if (terminalConfig.reserved[17] == 0x01) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if (atoi(transaction.balance) > 0) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			if (ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("مبلغ انعام (ریال)", "Print Bonus Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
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
	if (customerResult == true) {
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


CustomerResult customer_terme_card_get_balance(void) {
	CustomerResult customerResult = CUSTOMER_OK;
	Transaction transaction;
	int b_connect = false;

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			customerResult = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_is_exsit_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}





	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminalId, transaction.merchantId, 0x01)) {
		customerResult = false;
		goto cleanup;
	}
	if (!cust_check_trans_limit(&transaction)) {
		customerResult = CUSTOMER_NOK;
		goto cleanup;
	}

	if (!cust_get_pin(true, 0)) {
		customerResult = CUSTOMER_NOK;
		goto cleanup;
	}

	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		b_connect = net_connect();
		if (!b_connect) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				customerResult = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	customer_initialize_transaction(&transaction, isoSale);
	//cust_GenerateAndSetRRNForTransaction(&transaction);

	transaction_send(&transaction, b_connect);
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.amount: %s", transaction.amount);
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.balance: %s", transaction.balance);


	customer_check_transaction_result(&transaction);




	return customerResult;
cleanup:
	return customerResult;
}

















CustomerResult customer_account_get_balance(void) {
	CustomerResult customerResult = CUSTOMER_OK;
	Transaction transaction = {0};
	int b_connect = false;

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_check_printer_paper()) {
			customerResult = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_is_exsit_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminalId, transaction.merchantId, 0x01)) {
		customerResult = false;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!cust_check_trans_limit(&transaction)) {
		customerResult = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
    if (!cust_get_pin(true, 0)) {
		customerResult = CUSTOMER_NOK;
		goto cleanup;
    }
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS
		||
		terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		b_connect = net_connect();
		if (!b_connect) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				customerResult = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	customer_initialize_transaction(&transaction, isoBalanceInquiry);
	//cust_GenerateAndSetRRNForTransaction(&tran_info);




	transaction_send(&transaction, b_connect);
    bool customer_response = customer_check_transaction_result(&transaction);
	if (customer_response == true) {
		return customerResult;
	}
	else {
		goto cleanup;
	}


	return customerResult;
cleanup:
	
    return customerResult;
}
CustomerResult customer_normal_charge(simcard_operator type, unsigned long amount) {
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction;
	int i;
	int n_number;
	char s_temp[12 + 1];
	int b_connect = false;
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 1");
#endif

	if (!cust_check_printer_paper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminalId, transaction.merchantId, 0x02)) {
		ret = false;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 2, transaction.terminalId: %s", (const char*)(transaction.terminalId));
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 2, transaction.merchantId: %s", (const char*)(transaction.merchantId));
#endif
	if (!cust_check_trans_limit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 3");
#endif

	if ((n_number = ui_get_numberof_charges()) == 0) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 4, nNumber: %d", (int)(n_number));
#endif

	sprintf(s_temp, "%012d", n_number * amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 5, sTemp: %s", (const char*)(s_temp));
#endif
	if (!cust_get_pin(false, s_temp)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 6");
#endif
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		b_connect = net_connect();
		if (!b_connect) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 7");
#endif
	
	//printform_PrePrint(&transaction);

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 8");
#endif
	for (i = 0; i < n_number; i++) {
		ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 9");
#endif
		customer_initialize_transaction(&transaction, isoNormalCharge);
		//cust_GenerateAndSetRRNForTransaction(&transaction);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 10");
#endif
		transaction.OperatorType = type;
		transaction.service_type = SERVICE_TYPE_CHARGE;
		sprintf(transaction.amount, "%012d", amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 11, transaction.amount: %s", (const char*)(transaction.amount));
#endif
		sprintf(transaction.balance, "%012d", amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 12, tran_info.balance: %s", (const char*)(transaction.balance));
#endif
		if (!transaction_send(&transaction, b_connect)) {
			//goto cleanup;
		}

		bool customerResult = customer_check_transaction_result(&transaction);
		if (transaction_is_successful(&transaction)) {
			net_disconnect(); //BUGGY
			timer_create_delay(500);
		}/* else {
			if (terminal_checkIsThereAnyTransactionForSending()) {  //-reversal BUGGY
				int i = 0;
				for (i = 0; i < 2; i++) {//v.j
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
					if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
						transaction_setOkLastTransaction();
						showMessageBox(TR("اخطار", "Transaction Response"), TR("تراکنش اصلاحیه", "Merchant Reversal Success"), MB_REVERSAL_SUCCESSFULL, TOP, NULL);
					} else {
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
						//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
						timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
						timer_start(&transactionReverseTimer);
					}
				}
			}
			ret = CUSTOMER_NOK;
			goto cleanup;
		}*/

		if (customerResult == true) {
			return ret;
		}
		else {
			goto cleanup;
		}

	}
cleanup:
	net_disconnect();

	printform_pre_print_failed_charge(&transaction);
	return ret;
}
CustomerResult customer_direct_charge(topup_type type, char* i_amount, char* i_MobileNo, simcard_operator o_OperatorType) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 1");
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() %s", (const char*)(i_amount));
#endif

	unsigned long amount = 0;
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = {0};
	char s_temp[13] = { 0 };
	int b_connect = false;


	memset(&transaction, 0, sizeof(Transaction));

	if (!cust_check_printer_paper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 2");
#endif
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminalId, transaction.merchantId, 0x02)) {
		ret = false;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 3, transaction.terminalId: %s", (const char*)(transaction.terminalId));
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 4, transaction.merchantId: %s", (const char*)(transaction.merchantId));
#endif
	if (!cust_check_trans_limit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 5");
#endif

	common_convert_string2_amount(i_amount, &amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 6");
#endif

	sprintf(s_temp, "%012d", amount);
	if (!cust_get_pin(false, s_temp)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 7");
#endif
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		b_connect = net_connect();
		if (!b_connect) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 8");
#endif
	//printform_PrePrint(&transaction);
	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));

	customer_initialize_transaction(&transaction, isoDirectCharge);
	//cust_GenerateAndSetRRNForTransaction(&transaction);

	memcpy(transaction.saleId, i_MobileNo, 11 + 1);

	transaction.OperatorType = o_OperatorType;
	transaction.service_type = SERVICE_TYPE_CHARGE;
	sprintf(transaction.amount, "%012d", amount);
	if (!transaction_send(&transaction, b_connect)) {
		//goto cleanup;
 
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 9");

	}
 
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 10");


	bool customerResult = customer_check_transaction_result(&transaction);

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 11");

	transaction_set_ok_last_transaction();

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 12");

	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult == true) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 13");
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
CustomerResult customer_bill_inquiry(Transaction* pti) {
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 1");


	int b_connect = false;
	int Counter = 0;;
FirstLine:
	//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)danger
	b_connect = net_connect();

	if (!b_connect) {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 2");
		m_force_disconnect = true;
		pti->communication_error = COMM_ERR_NOSERVER;
	}
	else {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 3");

		//net_send(pti);
		if (!net_send(pti)) {
			LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 4");

			if (pti->communication_error == COMM_ERR_SENDINGFAILED && Counter == 0) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 5");

				b_connect = false;
				Counter++;
				m_force_disconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (pti->communication_error == 0) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 6");
				pti->communication_error = COMM_ERR_BADFORMAT;
			}
			m_force_disconnect = true;
			net_disconnect();
		}
	}
	if (transaction_is_successful(pti)) {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 7");
		pti->actionCode = -1;
		return CUSTOMER_OK;
	}
	else {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 8");

		if (pti->communication_error) {
			LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 9");
			ui_show_communication_error(pti->communication_error, false);
		}
		else {
			LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 10");

			if (pti->actionCode == 48) {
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
CustomerResult customer_bill_pay_1(bool pc_pos) {
	CustomerResult ret = CUSTOMER_OK;
	bool customer_response;
	char BillID[18 + 1] = { 0 };
	char bill_amount[18 + 1] = { 0 };

	Transaction transaction = { 0 };
	char temp_amount[18 + 1] = { 0 };
	int b_connect = false;
	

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
		if (printer_is_exsit_paper() == false) {
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		}
		break;
	}




	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminalId, transaction.merchantId, /*0x00*/0x01)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_check_trans_limit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	//================================================================================================================
	if (0) {}
	else {
		if (ui_get_bill_id(BillID)) {
			if (ui_get_bill_amount(BillID, bill_amount)) {

				transaction.service_type = SERVICE_TYPE_BILL_PAYMENT;

				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
				customer_initialize_transaction(&transaction, isoBillPaymentInq);
				//cust_GenerateAndSetRRNForTransaction(&tran_info);


				strcpy(transaction.billId, BillID);
				strcpy(transaction.payId, bill_amount);



				if ((ret = customer_bill_inquiry(&transaction)) == CUSTOMER_OK) {
					char* p = transaction.amount;
					while (*p == '\0') {
						p++;
					}
					strcpy(bill_amount, *p ? p : "0");
					if (ui_show_bill_details(BillID, bill_amount)) {
						if (!cust_get_pin(false, transaction.amount)) {
							ret = CUSTOMER_NOK;
							goto cleanup;
						}
						//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)
						b_connect = net_connect();
						if (!b_connect) {
							m_force_disconnect = true;
						}
						//printform_PrePrint(&transaction);


						//v2.2.30-PF990625
						strcpy(transaction.track2, customer_magnetic_card_track2);
						strcpy(transaction.encrypted_pin1, customer_magnetic_card_plained_text_pin1);


						transaction.c_iso_msg_type = isoBillPayment;
						transaction.trace_number = ++terminalConfig.transactionSetting.current_trace_number;
						terminal_config_save_file();
						
						transaction_send(&transaction, b_connect);
						customer_response = customer_check_transaction_result(&transaction);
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
void bill_calc_amount(char* _PayID, char* _BillAmount)
{
	//BillCalcAmount....
	char _amount[12 + 1] = { 0 };
	memcpy(_amount, _PayID, strlen(_PayID) - 5);
	strcat(_amount, "000");
	strcpy(_BillAmount, _amount);
}
//=============================================================================================================
CustomerResult customer_bill_pay(bool pc_pos) {
	CustomerResult ret = CUSTOMER_OK;
	bool customer_response;
	char BillID[18 + 1] = { 0 };
	char bill_amount[18 + 1] = { 0 };
	char payId[18+1] = {0};

	Transaction transaction = { 0 };
	char temp_amount[18 + 1] = { 0 };
	int b_connect = false;
	bool bill_id_check = true;
	char prefix[128] = {0};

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
		if (printer_is_exsit_paper() == false) {
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		}
		break;
	}
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminalId, transaction.merchantId, /*0x00*/0x01)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_check_trans_limit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//================================================================================================================
	if (0) {}
	else {
		if (ui_get_bill_id(BillID)) {
			if (ui_get_bill_amount(BillID,bill_amount)) {

				
				
				transaction.service_type = SERVICE_TYPE_BILL_PAYMENT;

				customer_initialize_transaction(&transaction, isoBillPaymentInq);
				//cust_GenerateAndSetRRNForTransaction(&tran_info);


				//=================================================================================
				//billid and payid check

				//if (billIdCheck == false) {
				//	screen_clear();
				//	screen_showStringOnCenter(2, TR_CP1256("انجام شد", "Tran Error Inavalid Bill Or Pay"));
				//	ret = CUSTOMER_NOK;
				//	goto cleanup;
				//}

				strcpy(transaction.payId, bill_amount);
				bill_calc_amount(bill_amount,transaction.amount);
				strcpy(transaction.billId, BillID);
				/*strcpy(transaction.payId, BillAmount);*/


				//if ((ret = customer_bill_inquiry(&transaction)) == CUSTOMER_OK) {

				char* p = transaction.amount;
				while (*p == '\0') {
					p++;
				}
				strcpy(bill_amount, *p ? p : "0");
				if (ui_show_bill_details(BillID, bill_amount)) {
					if (!cust_get_pin(false, transaction.amount)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
					if (customer_bill_inquiry(&transaction) == CUSTOMER_NOK) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
					//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)
					b_connect = net_connect();
					if (!b_connect) {
						m_force_disconnect = true;
					}
					if (terminal_config_get_customer_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
					//	printform_PrePrint(&transaction);
					}


					//v2.2.30-PF990625
					strcpy(transaction.track2, customer_magnetic_card_track2);
					strcpy(transaction.encrypted_pin1, customer_magnetic_card_plained_text_pin1);


					transaction.c_iso_msg_type = isoBillPayment;
					transaction.trace_number = ++terminalConfig.transactionSetting.current_trace_number;
					terminal_config_save_file();

					transaction_send(&transaction, b_connect);
					customer_response = customer_check_transaction_result(&transaction);
					if (customer_response == true) {
						fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
						return ret;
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
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	return ret;

cleanup:
	net_disconnect();
	printform_pre_print_failed(&transaction, 0);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	return ret;
}


int customer_tap_kahroba_or_swipe_magnetic_card(Transaction* outputTransaction, char* outputTrack2) {
	int result = -1;
	bool picc_reader = false;
	unsigned char mode = 0;
	unsigned char* cardType = NULL;
	unsigned char* serialNumber = NULL;
	unsigned char* card_logical_channel = NULL;
	unsigned char* detailedError = NULL;
	if (thisDevice.has_contactless_reader && ((result = iso14443_open_picc_reader()) == 0)) {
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
		if (picc_reader && (result = iso14443_detect_picc(mode, cardType, serialNumber, card_logical_channel, detailedError)) == 0) {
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
	LOG_DBG(LOG_MOD_TXN, "outputTrack2: %s", outputTrack2);
	return result;
}

CustomerResult customer_contact_less_transaction() {
	//tag 9F10 ba spectra fargh dareh

	//----------------------------------------------------------------------------------------------------
	//At first sending reversal
	//----------------------------------------------------------------------------------------------------
	int i = 0;
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = { 0 };
	int b_connect = false;
	char user_amount[12 + 1] = { 0 };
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
		if (printer_is_exsit_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}
	//----------------------------------------------------------------------------------------------------	
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 1");
	//----------------------------------------------------------------------------------------------------
	//At first sending reversal
	//----------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	terminal_get_date_time(&transaction.gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&transaction.solarDateTime, &transaction.gregorianDateTime);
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
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 5, customer_magneticCard_track2: %s", customer_magnetic_card_track2);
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
	if (!ui_get_merchant_id_and_terminal_id_from_user(transaction.terminalId, transaction.merchantId, 0x00)) {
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

		b_connect = net_connect();

		if (!b_connect) {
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
	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	customer_initialize_transaction(&transaction, isoSale);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 16");
	if (!terminal_config_print_has_condition(&transaction)) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 17");
		terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 18");
	//----------------------------------------------------------------------------------------------------
	transaction_send(&transaction, b_connect);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 19");
	bool customerResult = customer_check_transaction_result(&transaction);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 20");
	if (!terminal_config_print_has_condition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 21");
		terminal_config_set_customer_reciept_status(CustomerRecieptStatus);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 22");
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult) {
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


bool reciept_show_second_transaction(Transaction* transaction, int n_print_number) {
	LOG_MARK(LOG_MOD_CUSTOMER);
	switch (transaction->c_iso_msg_type) {
	case isoBillPayment: {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if ((terminal_config_get_bill_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON)) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			//if (uiShowDialog(DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
			return reciept_paper_print_transaction(transaction, n_print_number);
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
			return reciept_paper_print_transaction(transaction, n_print_number);
			//}
		}
	}break;
	}
	LOG_MARK(LOG_MOD_CUSTOMER);
	return true;
}

void reciept_print_after_timeout(Transaction* transaction) {
	switch (terminal_config_get_customer_reciept_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
	{
		if (terminal_config_print_has_condition(transaction)) {
			if (printer_is_exsit_paper() == false) {
				ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
				if (printer_is_exsit_paper() == true) {
					//=====================================================================================
					ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
					//====================================================================
					reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
					//=====================================================================================
					transaction_send_confirmation_after_reciept(transaction);
					//=====================================================================================										
					if (!transaction->test_status) {
						reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
					}
					//=====================================================================================
					return true;
				}
			}
			else {
				ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
				//====================================================================
				reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//=========================================================================================
				transaction_send_confirmation_after_reciept(transaction);
				if (!transaction->test_status) {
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
		if (printer_is_exsit_paper() == false) {
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
			if (printer_is_exsit_paper() == true) {
				//=====================================================================================
				ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
				//=====================================================================================
				reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//=====================================================================================
				transaction_send_confirmation_after_reciept(transaction);
				//=====================================================================================
				if (!transaction->test_status) {
					reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
				}
				//=====================================================================================
				return true;
			}
		}
		else {
			//=========================================================================================
			ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
			//=========================================================================================
			reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
			//=========================================================================================
			transaction_send_confirmation_after_reciept(transaction);
			//=========================================================================================

			if (!transaction->test_status) {
				reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
			}
			//=========================================================================================
			return true;
		}
	}
	break;
	}
}

bool customer_check_transaction_result(Transaction* transaction) {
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
			show_message_box(TR("صادرکننده", "Transaction Successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
			transaction_set_ok_last_transaction();
			//---------------------------------------------------------------------------------------------------------------------
			switch (transaction->c_iso_msg_type) {
}
			//---------------------------------------------------------------------------------------------------------------------
		}
		else {

			display_beep_not_ok();
			//showMessageBox(NULL, TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation"), MB_ERROR, TOP, NULL);
			show_message_box(NULL, TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation"), MB_ERROR, TOP, DIALOG_SHOW_NO_SLEEP);
			if (transaction->communication_error) {
				ui_show_communication_error(transaction->communication_error, false);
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

	//TODO: this if else expression is that oil transaction has no support for pinpad(either card swipe or get pin 1)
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
			(terminalConfig.reserved[17] == 0x01)) {//with Bonus(Anaam)

			char amt[12 + 1] = { 0 };
			strcpy(amt, transaction->amount);
			common_add_amounts(amt, transaction->balance, transaction->amount);
			if (_CharityIndex == 0 || _CharityParentIndex == 0) {
				merchant_save_all_transaction(transaction);
			}
			strcpy(transaction->amount, amt);
		}
		else {
			if (transaction->test_status == false) {
				if (_CharityIndex == 0 || _CharityParentIndex == 0) {
					merchant_save_all_transaction(transaction);
				}
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------
		transaction_send_confirmation_before_reciept(transaction);
		//-------------------------------------------------------------------------------------------------------------------------
		transaction->n_print_type = PRINT_TYPE_FULL /*trying to fix Amount not Printing */;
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
				show_message_box(TR("گزارش شیفت با شماره", "Transaction Successful Nikookari"), NULL, MB_SUCCESSFULL, TOP, NULL);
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
						for (timer_start(&menuTimer); (timer_is_timed_out(&menuTimer) == false); NULL) {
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
								switch (printer_is_exsit_paper()) {
								case true:
									LOG_MARK(LOG_MOD_CUSTOMER);
									//====================================================================
									ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
									reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
									//=========================================================================================
									transaction_send_confirmation_after_reciept(transaction);
									LOG_MARK(LOG_MOD_CUSTOMER);
									//=========================================================================================
									if (!transaction->test_status) {
										LOG_MARK(LOG_MOD_CUSTOMER);
										reciept_show_second_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
									}
									//=========================================================================================
									LOG_DBG(LOG_MOD_CUSTOMER, "terminal_checkIsThereAnyTransactionForSending(): %s", string_boolalpha(terminal_check_is_there_any_transaction_for_sending()));
									//=========================================================================================
									return true;
									break;
								case false:
									LOG_MARK(LOG_MOD_CUSTOMER);
									ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
									if (printer_is_exsit_paper() == true) {
										//=====================================================================================
										ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
										LOG_MARK(LOG_MOD_CUSTOMER);
										//====================================================================
										reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
										//=====================================================================================
										transaction_send_confirmation_after_reciept(transaction);
										//=====================================================================================										
										if (!transaction->test_status) {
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
						show_message_box(TR("صادرکننده", "Transaction Successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
						switch (printer_is_exsit_paper()) {
						case true:
						{
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
							//=========================================================================================
							reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							transaction_send_confirmation_after_reciept(transaction);
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							if (!transaction->test_status) {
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
							ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
							if (printer_is_exsit_paper() == true) {
								LOG_MARK(LOG_MOD_CUSTOMER);
								//=====================================================================================
								ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
								//=====================================================================================
								reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
								//=====================================================================================
								transaction_send_confirmation_after_reciept(transaction);
								//=====================================================================================
								if (!transaction->test_status) {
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
					show_message_box(TR("صادرکننده", "Transaction Successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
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
				reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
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
					reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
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
				if (printer_is_exsit_paper() == false) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
					if (printer_is_exsit_paper() == true) {
						LOG_MARK(LOG_MOD_CUSTOMER);
						//=========================================================================================================
						ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//=========================================================================================================
						reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//=========================================================================================================
						transaction_send_confirmation_after_reciept(transaction);
						//=========================================================================================================
						switch (terminal_config_get_merchant_reciept_status()) {
						case SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON:
							reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							LOG_MARK(LOG_MOD_CUSTOMER);
							break;
						}
						return true;
					}
				}
				else {
					LOG_MARK(LOG_MOD_CUSTOMER);
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
					reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
					//=============================================================================================================
					transaction_send_confirmation_after_reciept(transaction);
					//=============================================================================================================
					switch (transaction_is_financial_type(transaction)) {
					case true:
						switch (terminal_config_get_merchant_reciept_status()) {
						case SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON:
							LOG_MARK(LOG_MOD_CUSTOMER);
							reciept_paper_print_transaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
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
			if (transaction->c_iso_msg_type != isoSale
				&&
				transaction->c_iso_msg_type != isoSale
				&&
				transaction->c_iso_msg_type != (-999)
				//Added by Moslehi for isoFuel must not be saved in last transaction
				&&
				transaction->c_iso_msg_type != (-999)
				&&
				transaction->c_iso_msg_type != (-999)
				) {
				LOG_MARK(LOG_MOD_CUSTOMER);
				transaction_set_ok_last_transaction();
			}
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		if (transaction->communication_error) {
			switch (transaction->c_iso_msg_type) {
			default:
				LOG_MARK(LOG_MOD_CUSTOMER);
				//customerResponse = ui_ShowCommunicationError(transaction->communicationError, true);
				customer_response = ui_show_communication_error_with_timeout(transaction->communication_error, true, 2 SECONDS);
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
				switch (printer_is_exsit_paper()) {
				case true:
					switch (transaction->c_iso_msg_type) {
					default:
						ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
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
					ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
					LOG_MARK(LOG_MOD_CUSTOMER);
					if (printer_is_exsit_paper()) {
						LOG_MARK(LOG_MOD_CUSTOMER);
						ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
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
	char _sz_titles_temp[64] = { 0 };
	char _sz_temp1[64] = { 0 };
	int _n_report_trans = 100;
	unsigned char pressed_key;
	char sz_terminal_id[8 + 1];
	char sz_merchant_id[15 + 1];
	//------------------------------------------------------------------------------------------------------------------
	screen_clear();

	screen_arabic_font_set_align(AR_ALIGN_LEFT);
	//------------------------------------------------------------------------------------------------------------------
	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}
	//------------------------------------------------------------------------------------------------------------------
	if (!_show_transaction_summary_on_up_down_key(_n_report_trans, sz_terminal_id)) {
		return;
	}
	//------------------------------------------------------------------------------------------------------------------
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	{
		char key_pressed_by_user='\0';
		//--------------------------------------------------------------------------------------------------------------
		timer_start(&menuTimer);
		while (!timer_is_timed_out(&menuTimer)) {
			key_pressed_by_user = '\0';
			if (!(key_pressed_by_user = keyboard_get_key())) {
				timer_create_delay(100);
				continue;
			}
			else {
				break;
			}
		}
		//--------------------------------------------------------------------------------------------------------------
		if (key_pressed_by_user == '\0') {//time outed
			return;
		}
		pressed_key = key_pressed_by_user;
	}
	//------------------------------------------------------------------------------------------------------------------


	if (pressed_key == KEYCANCEL) {
		return;
	}

	if (pressed_key == KEYENTER) {
		menu_result ret = MENU_STAY;
		repscroll_HeaderMustPrint = false;

	GoBack:
		screen_clear();
		CLcdBgDrawImg(0, 0, "mnu_RepScroll.jpg");

		if (repscroll_HeaderMustPrint) {
			printform_print_brand_footer();
			printform_print_force(false, false);
			repscroll_HeaderMustPrint = false;
		}


		timer_start(&menuTimer);
		while (!timer_is_timed_out(&menuTimer)) {
			char key_pressed_by_user = -1;
			if (!(key_pressed_by_user = keyboard_get_key())) {
				timer_create_delay(100);
				continue;
			}
			switch (key_pressed_by_user) {
			case KBD_KEY1:
				ret = menu_rep_trans_scroll_sale(sz_terminal_id);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY2:
				ret = menu_rep_trans_scroll_charge(sz_terminal_id);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY3:
				ret = menu_rep_trans_scroll_bill(sz_terminal_id);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY4:
				ret = menu_rep_trans_scroll_all(sz_terminal_id);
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
menu_result menu_rep_trans_scroll_sale(const char* sz_terminal_id) {
	if (!_rep_trans_scroll_sale_count) {
		show_message_box(TR("نامعتبر است", "Response Code Transaction Not Found 25"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
    menu_rep_trans_scroll('S', _rep_trans_scroll_sale_count, sz_terminal_id) ;//Sale
	screen_clear() ;
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MENU_STAY) ;
}
menu_result menu_rep_trans_scroll_charge(const char* sz_terminal_id) {
	if (!_rep_trans_scroll_charge_count) {
		show_message_box(TR("نامعتبر است", "Response Code Transaction Not Found 25"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
	menu_rep_trans_scroll('C', _rep_trans_scroll_charge_count, sz_terminal_id) ;//Charge
	screen_clear() ;
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MENU_STAY) ;
}
menu_result menu_rep_trans_scroll_bill(const char* sz_terminal_id) {
	if (!_rep_trans_scroll_bill_count) {
		show_message_box(TR("نامعتبر است", "Response Code Transaction Not Found 25"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
    menu_rep_trans_scroll('B', _rep_trans_scroll_bill_count, sz_terminal_id) ;//Bill
	screen_clear() ;
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MENU_STAY) ;
}
menu_result menu_rep_trans_scroll_all(const char* sz_terminal_id) {
	if (!_rep_trans_scroll_all_count) {
		show_message_box(TR("نامعتبر است", "Response Code Transaction Not Found 25"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
	menu_rep_trans_scroll('A', _rep_trans_scroll_all_count, sz_terminal_id);//All
	screen_clear();
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1);
	return (MENU_STAY);
}
void menu_rep_trans_scroll(char _transkind, int _trans_count, const char* sz_terminal_id) {
	file_management* fileManagement = NULL;
	Transaction tran_info;
	int n_lenght_tran;
	int _counter;
	int _record_pos;
	unsigned char _key_pressed='\0';
	char _sz_temp_title[32] = { 0 };
	int first_flag = 1;

	n_lenght_tran = sizeof( Transaction);

	fileManagement = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!fileManagement) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(fileManagement, -n_lenght_tran, FILE_SEEK_FROM_CURRENT)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	screen_clear();
	CLcdBgDrawImg(0, 0, "Print_Next_Prior.jpg");
	
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BADEMJANI));

	_counter = 1;
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 5);

	_record_pos = _get_next_position(-1, _transkind);
	file_management_seek_in_file(fileManagement, -(n_lenght_tran * _record_pos) - n_lenght_tran, FILE_SEEK_FROM_END);

	while (file_management_read_from_file(fileManagement, &tran_info, n_lenght_tran) > 0) {
		timer_start(&menuTimer);
		ScrCls();
		switch (tran_info.c_iso_msg_type) {
		case isoSale:
		case isoSalewID:
		case isoBillPaymentInq:
		case isoVerifyCharge:
		{
			if (_transkind == 'S' || _transkind == 'A') {
				memset(_sz_temp_title, 0, sizeof(_sz_temp_title));
				if (_transkind == 'S') {
					strcpy(_sz_temp_title, TR_CP1256("جزئیات تراکنش خرید", "Purchase Transaction Details"));
				}
				if (_transkind == 'A') {
					strcpy(_sz_temp_title, TR_CP1256("جزئیات تراکنش ها (خرید)", "Transactions Details (Purchase)"));
				}
				/* already CP1256 */
				_print_details_on_screen(&tran_info, _sz_temp_title, _trans_count, _counter);

				//_KeyPressed = getkey();
				while (!timer_is_timed_out(&menuTimer)) {
					_key_pressed = keyboard_get_key();
					if (_key_pressed > 0) {
						break;
					}
				}
			}
		}
		break;
		case isoNormalCharge:
		case isoDirectCharge:
		{
			if (_transkind == 'C' || _transkind == 'A') {
				memset(_sz_temp_title, 0, sizeof(_sz_temp_title));
				if (_transkind == 'C') {
					strcpy(_sz_temp_title, TR_CP1256("جزئیات تراکنش شارژ", "Charge Transaction Details"));
				}
				if (_transkind == 'A') {
					strcpy(_sz_temp_title, TR_CP1256("جزئیات تراکنش ها (شارژ)", "Transactions Details (Charge)"));
				}
				/* already CP1256 */
				_print_details_on_screen(&tran_info, _sz_temp_title, _trans_count, _counter);

				//_KeyPressed = getkey();
				while (!timer_is_timed_out(&menuTimer)) {
					_key_pressed = keyboard_get_key();
					if (_key_pressed > 0) {
						break;
					}
				}
			}
		}
		break;
		case isoBillPayment:
		{
			if (_transkind == 'B' || _transkind == 'A') {
				memset(_sz_temp_title, 0, sizeof(_sz_temp_title));
				if (_transkind == 'B') {
					strcpy(_sz_temp_title, TR_CP1256("جزئیات تراکنش قبض", "Bill Transaction Details"));
				}
				if (_transkind == 'A') {
					strcpy(_sz_temp_title, TR_CP1256("جزئیات تراکنش ها (قبض)", "Transactions Details (Bill)"));
				}
				/* already CP1256 */
				_print_details_on_screen(&tran_info, _sz_temp_title, _trans_count, _counter);

				//_KeyPressed = getkey();
				while (!timer_is_timed_out(&menuTimer)) {
					_key_pressed = keyboard_get_key();
					if (_key_pressed > 0)
						break;
				}
			}
		}
		break;

		case isoReversalCharge:
		case isoManagement:
		{
			if (_transkind == 'A') {
				memset(_sz_temp_title, 0, sizeof(_sz_temp_title));
				strcpy(_sz_temp_title, TR_CP1256("جزئیات تراکنش ها (سوخت)", "Transactions Details (Fuel)"));
				/* already CP1256 */
				_print_details_on_screen(&tran_info, _sz_temp_title, _trans_count, _counter);

				//_KeyPressed = getkey();
				while (!timer_is_timed_out(&menuTimer)) {
					_key_pressed = keyboard_get_key();
					if (_key_pressed > 0)
						break;
				}
			}
		}
		break;
		}

		if (_key_pressed == KEYDOWN) {//Next
			int _prior_position = _record_pos;
			_record_pos = _get_next_position(_record_pos, _transkind);
			if (_prior_position != _record_pos)
				_counter++;
		}
		if (_key_pressed == KEYUP) {//Prior
			int _prior_position = _record_pos;
			_record_pos = _get_prior_position(_record_pos, _transkind);
			if (_prior_position != _record_pos)
				_counter--;
		}

		if (_key_pressed == KEYCANCEL || _key_pressed < 1) //Exit 
			goto Cleanup;

		if (_key_pressed == KEYENTER) {//Print
			if (first_flag == 1) {
				printform_print_report_date_header2_1(&tran_info, TR("شیفت غیر فعال میباشد", "Show Transactions"));
				printform_print_current_date_time_legacy();
			}
			_print_rep_scroll_trans_details(&tran_info);
			first_flag++;
		}

		file_management_seek_in_file(fileManagement, -(n_lenght_tran * _record_pos) - n_lenght_tran, FILE_SEEK_FROM_END);
	}

Cleanup:
	file_management_close_file(fileManagement);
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
void _print_rep_scroll_trans_details( Transaction *tran_info) {
	print_rep_scroll_trans_details(tran_info);
}
void _print_details_on_screen( Transaction *tran_info, char *_sz_temp_title, int _trans_count, int _counter) {
	char _sz_temp1[32] = { 0 };
	char _sz_thousands_number[13] = { 0 };
	
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1);//Big
	screen_arabic_font_set_reverse_mode(1, 1);
	screen_show_string_on_center(0, _sz_temp_title);
	screen_arabic_font_set_reverse_mode(0, 0);
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 5);//Small
	screen_arabic_font_set_align(AR_ALIGN_LEFT);

	memset(_sz_temp1, 0, sizeof(_sz_temp1));
	strcpy(_sz_temp1, TR_CP1256("پیگیری:", "Trace:"));
	/* already CP1256 */
	sprintf(_sz_temp1, "%s %d", _sz_temp1, tran_info->trace_number);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,320 - screen_arabic_font_get_string_width((unsigned char*)_sz_temp1) - 6, 1 * screen_get_row_height() + 1);

	memset(_sz_temp1, 0, sizeof(_sz_temp1));
	sprintf(_sz_temp1, "(%d / %d)", _trans_count, _counter);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,6, 1 * screen_get_row_height() + 1);
					  
	memset(_sz_temp1, 0, sizeof(_sz_temp1));
	strcpy(_sz_temp1, TR_CP1256("زمان:", "Time:"));
	/* already CP1256 */
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,320 - screen_arabic_font_get_string_width((unsigned char*)_sz_temp1) - 6, 2 * screen_get_row_height() - 5);

	memset(_sz_temp1, 0, sizeof(_sz_temp1));
	sprintf(_sz_temp1, "%2.2d:%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", tran_info->gregorianDateTime.hour, tran_info->gregorianDateTime.minutes, tran_info->gregorianDateTime.seconds, tran_info->solarDateTime.day, tran_info->solarDateTime.month, tran_info->solarDateTime.year);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,6, 2 * screen_get_row_height() - 5);
                      
	memset(_sz_temp1, 0, sizeof(_sz_temp1));
	strcpy(_sz_temp1, card_get_issuer_bank_name_cp1256(tran_info->track2));
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,320 - screen_arabic_font_get_string_width((unsigned char*)_sz_temp1) - 6, 3 * screen_get_row_height() - 12);
	memset(_sz_temp1, 0, sizeof(_sz_temp1));
	strncat(_sz_temp1, tran_info->track2 + 12, 4);
	strcat(_sz_temp1, " ** ");
	strncat(_sz_temp1, tran_info->track2, 6) ;
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,6, 3 * screen_get_row_height() - 12);

	memset(_sz_temp1, 0, sizeof(_sz_temp1));
	strcpy(_sz_temp1, TR_CP1256("مبلغ(ریال):", "Amount(Rial):"));
	/* already CP1256 */
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1, 320 - screen_arabic_font_get_string_width((unsigned char*)_sz_temp1) - 6, 4 * screen_get_row_height() - 19);
	{
		char* p = tran_info->amount;
		while (*p == '0') p++;
		memset(_sz_temp1, 0, sizeof(_sz_temp1));
		strcpy(_sz_temp1, *p ? p : "0");
		memset(_sz_thousands_number, 0, sizeof(_sz_thousands_number));
		common_thousands_group(_sz_temp1, _sz_thousands_number);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_thousands_number, 6, 4 * screen_get_row_height() - 19);
	}
}
bool _show_transaction_summary_on_up_down_key(int n_number, const char* sz_terminal_id) {
	file_management* pFs;
	Transaction tran_info;

	char _sale_total[13];
	char _charge_total[13];
	char _bill_total[13];
	char _all_total[13];

	char _oil_total[13];

	char _sz_temp1[64] = { 0 };
	char _sz_temp2[64] = { 0 };

	char amttmp[13] = { 0 };

	int  n_lenght_tran;
	int _str_width;

	bool ret = true;

	screen_clear();

	memset(_rep_trans_scroll_positions, 0, sizeof(_rep_trans_scroll_positions));

	if (n_number <= 0) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return false;
	}

	n_lenght_tran = sizeof(Transaction);

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		ret = false;
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		ret = false;
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, -n_lenght_tran, FILE_SEEK_FROM_CURRENT)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		ret = false;
		goto Cleanup;
	}
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 5);
	screen_arabic_font_set_align(AR_ALIGN_LEFT);
	CLcdBgDrawImg(0, 0, "Rep_Scroll_Sum.jpg");

	_rep_trans_scroll_all_count = 0; _rep_trans_scroll_sale_count = 0; _rep_trans_scroll_charge_count = 0; _rep_trans_scroll_bill_count = 0;
	strcpy(_sale_total, "000000000000");
	strcpy(_charge_total, "000000000000");
	strcpy(_bill_total, "000000000000");
	strcpy(_oil_total, "000000000000");

	while (file_management_read_from_file(pFs, &tran_info, n_lenght_tran) > 0) {
		_rep_trans_scroll_all_count++;
		switch (tran_info.c_iso_msg_type) {
		case isoSale:
		case isoSalewID:
		case isoBillPaymentInq:
		case isoVerifyCharge:
		{
			_rep_trans_scroll_positions[_rep_trans_scroll_all_count - 1] = 'S';
			_rep_trans_scroll_sale_count++;
			memset(amttmp, 0, sizeof(amttmp));
			strcpy(amttmp, _sale_total);
			common_add_amounts(tran_info.amount, amttmp, _sale_total);
		}
		break;
		case isoNormalCharge:
		case isoDirectCharge: {
			_rep_trans_scroll_positions[_rep_trans_scroll_all_count - 1] = 'C';
			_rep_trans_scroll_charge_count++;
			memset(amttmp, 0, sizeof(amttmp));
			strcpy(amttmp, _charge_total);
			common_add_amounts(tran_info.amount, amttmp, _charge_total);
		}
							  break;
		case isoBillPayment: {
			_rep_trans_scroll_positions[_rep_trans_scroll_all_count - 1] = 'B';
			_rep_trans_scroll_bill_count++;
			memset(amttmp, 0, sizeof(amttmp));
			strcpy(amttmp, _bill_total);
			common_add_amounts(tran_info.amount, amttmp, _bill_total);
		}
							 break;
		case isoReversalCharge:
		case isoManagement:
		{
			memset(amttmp, 0, sizeof(amttmp));
			strcpy(amttmp, _oil_total);
			common_add_amounts(tran_info.amount, amttmp, _oil_total);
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
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		ret = false;
		goto Cleanup;
	}

	memset(_sz_temp1, 0, sizeof(_sz_temp1));//Kharid Count
	sprintf(_sz_temp1, "%d", _rep_trans_scroll_sale_count);
	_str_width = screen_arabic_font_get_string_width((unsigned char*)_sz_temp1);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,180 + ((235 - 180 - _str_width) / 2), 1 * screen_get_row_height() + 18);

	memset(_sz_temp1, 0, sizeof(_sz_temp1));//Charge Count
	sprintf(_sz_temp1, "%d", _rep_trans_scroll_charge_count);
	_str_width = screen_arabic_font_get_string_width((unsigned char*)_sz_temp1);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1, 180 + ((235 - 180 - _str_width) / 2), 2 * screen_get_row_height() + 10);

	memset(_sz_temp1, 0, sizeof(_sz_temp1));//Bill Count
	sprintf(_sz_temp1, "%d", _rep_trans_scroll_bill_count);
	_str_width = screen_arabic_font_get_string_width((unsigned char*)_sz_temp1);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1, 180 + ((235 - 185 - _str_width) / 2), 3 * screen_get_row_height() + 3);

	memset(_sz_temp1, 0, sizeof(_sz_temp1));//All Count
	sprintf(_sz_temp1, "%d", _rep_trans_scroll_all_count);
	_str_width = screen_arabic_font_get_string_width((unsigned char*)_sz_temp1);
	screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,180 + ((235 - 185 - _str_width) / 2), 4 * screen_get_row_height() - 7);

	{
		char buffer_amt[13] = { 0 };
		char* p;

		p = _sale_total;
		while (*p == '0') p++;
		memset(buffer_amt, 0, sizeof(buffer_amt));//Kharid Sum
		strcpy(buffer_amt, ((*p) ? p : "0"));
		common_thousands_group(buffer_amt, _sz_temp1);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,8, 1 * screen_get_row_height() + 18);

		p = _charge_total;
		while (*p == '0') p++;
		memset(buffer_amt, 0, sizeof(buffer_amt));//Charge Sum
		strcpy(buffer_amt, ((*p) ? p : "0"));
		common_thousands_group(buffer_amt, _sz_temp1);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,8, 2 * screen_get_row_height() + 10);

		p = _bill_total;
		while (*p == '0') p++;
		memset(buffer_amt, 0, sizeof(buffer_amt));//Bill Sum
		strcpy(buffer_amt, ((*p) ? p : "0"));
		common_thousands_group(buffer_amt, _sz_temp1);
		screen_arabic_font_display_string_at_coordinate((unsigned char*)_sz_temp1,8, 3 * screen_get_row_height() + 3);

		strcpy(_all_total, "000000000000");
		memset(amttmp, 0, sizeof(amttmp));
		common_add_amounts(_sale_total, _charge_total, _all_total);
		memset(amttmp, 0, sizeof(amttmp));
		strcpy(amttmp, _all_total);
		common_add_amounts(_bill_total, amttmp, _all_total);
		memset(amttmp, 0, sizeof(amttmp));
		strcpy(amttmp, _all_total);
		common_add_amounts(_oil_total, amttmp, _all_total);

		p = _all_total;
		while (*p == '0') p++;
		memset(buffer_amt, 0, sizeof(buffer_amt));
		strcpy(buffer_amt, ((*p) ? p : "0"));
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

	char terminalId[9];
	char merchantId[16];
	char merchant_name[33];
	char merchant_phone_number[19];
	char amount[13];
	connection_config connectionConfig;

}test_unit_config;

char* get_sale_and_balance_tpdu() {
	if (!terminalConfig.transactionSetting.tpdu.sale_and_balance) {
		return (char*)NULL;
	}
	return terminalConfig.transactionSetting.tpdu.sale_and_balance;
}
void set_sale_and_balance_tpdu(char* tpdu) {
	if (!tpdu) {
		return;
	}
	hex2bin(terminalConfig.transactionSetting.tpdu.sale_and_balance, tpdu, 6);
}
void set_transaction_amount(Transaction* transaction, char* amount) {
	if (!amount) {
		return;
	}
	if (!transaction) {
		return;
	}
	strcpy(transaction->amount, amount);
}
void set_transaction_terminal_id(Transaction* transaction,char* terminalId){
	if (!terminalId) {
		return;
	}
	if (!transaction) {
		return;
	}
	strcpy(transaction->terminalId, terminalId);
}
void set_transaction_merchant_id(Transaction* transaction, char* merchantId){
	if (!merchantId) {
		return;
	}
	if (!transaction) {
		return;
	}
	strcpy(transaction->merchantId, merchantId);
}

test_unit_config get_default_config()  {
	test_unit_config defualtConfig;
	strcpy(defualtConfig.terminalId, terminal_config_get_main_terminal_id());
	strcpy(defualtConfig.merchantId, terminal_config_get_main_merchant_id());
	strcpy(defualtConfig.merchant_name, terminal_config_get_main_merchant_name());
	strcpy(defualtConfig.merchant_phone_number, terminal_config_get_main_merchant_phone_number());
	extern connection_config get_connection_config();
	defualtConfig.connectionConfig = get_connection_config();
	//defualtConfig.printingStatus = terminalConfig_getCustomerRecieptStatus();
	return defualtConfig;
}

connection_config get_test_unit_connection_config() {
	connection_config connectionConfig;

	strcpy(connectionConfig.sale_and_balancetpdu,"60010C0001");
	strcpy(connectionConfig.netSetting.hdlc.telephone_number1, "23059");
	strcpy(connectionConfig.netSetting.hdlc.telephone_number2, "23069");
	strcpy(connectionConfig.netSetting.gprs.host_ip,   "185.79.63.100");
	strcpy(connectionConfig.netSetting.lan.host_ip,    "185.79.63.100");
	strcpy(connectionConfig.netSetting.wifi.local_ip,  "185.79.63.100");
	connectionConfig.netSetting.gprs.host_port = 17777;
	connectionConfig.netSetting.lan.host_port =  17777;
	connectionConfig.netSetting.wifi.localPort = 17777;

	return connectionConfig;
}
test_unit_config get_test_unit_config() {
	test_unit_config testUnitConfig;

	TR_CP1256("خرید جهاد کالا", "Test Unit Purchase");

	strcpy(testUnitConfig.amount,"1000" );
	strcpy(testUnitConfig.terminalId, "05488808");
	strcpy(testUnitConfig.merchantId, "000000000762836");
	strcpy(testUnitConfig.merchant_name, "Maintenance & Repair");//TR("خرید جهاد کالا", "Test Unit Purchase")
	strcpy(testUnitConfig.merchant_phone_number, "0218594000");
	testUnitConfig.connectionConfig = get_test_unit_connection_config();

	return testUnitConfig;
}

void set_default_config(test_unit_config inputConfig, Transaction* outputTransaction) {

	//outputTransaction is optional
	if (outputTransaction) {
		memset(outputTransaction, 0, sizeof(Transaction));

		set_transaction_amount(outputTransaction, inputConfig.amount);
		set_transaction_terminal_id(outputTransaction, inputConfig.terminalId);
		set_transaction_merchant_id(outputTransaction, inputConfig.merchantId);
	}
	terminal_config_set_main_terminal_id(inputConfig.terminalId);
	terminal_config_set_main_merchant_id(inputConfig.merchantId);
	terminal_config_set_main_merchant_name(inputConfig.merchant_name);
	terminal_config_set_main_merchant_phone_number(inputConfig.merchant_phone_number);
	//--------------------------------------------------------------	
	set_connection_config(inputConfig.connectionConfig);
	//terminalConfig_setCustomerRecieptStatus(defaultConfig.printingStatus);

}

//-------------------------------------------------------------------------------------
bool has_contactless_reader() {
	bool has_contactless_reader;
	unsigned char terminal_information[32] = { 0 };

	memset(&terminal_information, 0, sizeof(terminal_information));
	pal_system_get_term_info(terminal_information);

	if (terminal_information[12] != 0) {
		 return has_contactless_reader = true;
	}
	else {
		return has_contactless_reader = false;
	}
}

//-------------------------------------------------------------------------------------
bool check_connection() {
	//if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
	//	int modemChk = 0x0a;
	//	mdm_dial();
	//	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ارتباط", "Com Dialing Data"), TR("در حال", "Com Dialing Data"));
	//	while (modemChk == 0x0a) {
	//		modemChk = ModemCheck();
	////	communicationPort_usb_integer_sendAsHexaDecimal("modemchk: ", modemChk, "");
	//	}
	//	screen_clear();
	//}
	if (!net_preconnect(true)) {
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			show_message_box(TR("تغییر خودکار", "Can Not Connect"), NULL, MB_WARRNING, TOP, NULL);
			timer_start(&menuTimer);
			while (!(keyboard_get_key())) {
				if (timer_is_timed_out(&menuTimer)) {
					net_post_disconnect();
					return false;
				}
				timer_create_delay(100);
				continue;
			}
			net_post_disconnect();
			return false;
		}
		else if (terminal_config_get_connection_type() != CONNECTION_TYPE_WIFI) {
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
		}
		net_post_disconnect();
		return false;
	}
	else {
		return true;
	}
}
CustomerResult test_unit_purchase(bool b_wid, bool b_pc_pos) {
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 1");
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 2, bWID: %d", (int)(b_wid));
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 3, bPcPos: %d", (int)(b_pc_pos));

	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction;
	char amt[12 + 1] = { 0 };
	char amt_balance[12 + 1] = { 0 };
	int b_connect = false;
	char tmp_amt[32] = { 0 };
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
		if (printer_is_exsit_paper() == false)
			ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 4, transaction.terminalId: %s", (const char*)(transaction.terminalId));
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 5, transaction.merchantId: %s", (const char*)(transaction.merchantId));
	if (!check_connection()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	transaction.piccStatus = terminal_picc_detector();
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
	strcpy(amt, transaction.amount);
	//----------------------------------------------------------------------------------------------------------------
	if (!ui_get_sale_id(transaction.saleId)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (strcmp(transaction.saleId, "1234567890")) {
		show_message_box(TR("نگهداری و تعمیرات", "Invalid Sale ID"), NULL, MB_WARRNING, TOP, NULL);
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
		b_connect = net_connect();
		if (!b_connect) {
			int result = -1;
			result = cust_change_auto_connection_type(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (0) {}
	//----------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_customer_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&transaction);
	}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	//transaction_saveInLastTransactionFile(&transaction);


	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	strcpy(transaction.track2, customer_magnetic_card_track2);
	strcpy(transaction.encrypted_pin1, customer_magnetic_card_plained_text_pin1);

	//=====================================================================================
	transaction.test_status = true;
	customer_initialize_transaction(&transaction, isoSalewID);


	transaction_send(&transaction, b_connect);


	bool customerResult = customer_check_transaction_result(&transaction);
	
	//terminal_checkIsThereAnyTransactionForSending()
	if (!transaction_is_successful(&transaction)) {
		if (terminal_check_is_there_any_transaction_for_sending()) {
			int i = 0;
			for (i = 0; i < 1; i++) {//v.j//for (i = 0; i < 2; i++) {//v.j
				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
				if (transaction_correction_of_financial_send(&transaction, false, true)) {
					transaction_set_ok_last_transaction();
					show_message_box(TR("تراکنش اصلاحیه", "Merchant Reversal Success"), NULL, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
					timer_set_time_out(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
		OnHook();
	}
	set_default_config(defaultConfig,NULL);
	terminal_config_set_customer_reciept_status(recieptstatus);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult == true) {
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


