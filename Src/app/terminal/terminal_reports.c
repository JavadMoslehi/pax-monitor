#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_storage.h"
#include "pal/net/pal_network_io.h"
#include "pal/ui/pal_screen_io.h"
#include "app/terminal/terminal.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/monitor/pal_system.h"
#include "pal/monitor/pal_serial.h"
#include "pal/monitor/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "app/protocol/monitor_ecd_bridge.h"

static bool transaction_is_purchase(const transaction_t *transaction)
{
    return transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSalewID;
}

hps_cstr_define(reportTerminalID, 8);
hps_cstr_define(reportMerchantID, 15);
hps_datetime_t reportStartDate;
hps_datetime_t reportEndDate;
hps_datetime_t reportStartTime;
hps_datetime_t reportEndTime;

void merchant_save_secondary_receipt(transaction_t* lpTranInfo) {
	file_management* fSecondaryPrint;
	if (transaction_is_purchase(lpTranInfo)) {
		lpTranInfo->receipt.secondary_print = true;
		file_management_delete_file_by_name(FILE_NAME_OF_SECONDARY_PRINT);
		fSecondaryPrint = file_management_create_file(FILE_NAME_OF_SECONDARY_PRINT);
		if (fSecondaryPrint) {
			transaction_storage_write(fSecondaryPrint, lpTranInfo);
			file_management_close_file(fSecondaryPrint);
		}
	}
}
bool merchant_print_secondary_receipt(void) {
	file_management* fSecondaryPrint = file_management_open_file(FILE_NAME_OF_SECONDARY_PRINT);
	if (fSecondaryPrint) {
		transaction_t TranInfo;
		if (transaction_storage_read(fSecondaryPrint, &TranInfo) == transaction_storage_size()) {
			file_management_close_file(fSecondaryPrint);
			TranInfo.receipt.secondary_print = true;
			TranInfo.receipt.print_type = PRINT_TYPE_FULL;
			if (transaction_is_purchase(&TranInfo)) {
				receipt_print_transaction(&TranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
				return true;
			}
			else {
				ui_show_secondary_receipt_error();
				return false;
			}
		}
		else {
			file_management_close_file(fSecondaryPrint);
			ui_show_secondary_receipt_error();
			return false;
		}
	}
	ui_show_secondary_receipt_error();
	return false;
}
bool terminal_is_exist_transaction_in_file_name_by_reference_number(transaction_t* input_transaction, char* terminal_id) {
	file_management* storage_file = (file_management*)NULL;
	transaction_t transaction;
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 1 ");


	if (!(storage_file = file_management_open_file((char*)terminal_config_get_all_transactions_file_name(terminal_id)))) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 2 ");
		return false;
	}
	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 3 ");
		file_management_close_file(storage_file);
		return false;
	}
	while (pv_merchant_receive_transaction2(storage_file, &transaction, 0, 0)) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 4 ");
		if (hps_cstr_compare(transaction.reference.rrn, input_transaction->reference.rrn) == 0) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 5 ");
			file_management_close_file(storage_file);
			return true;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 6 ");

		if (!file_management_seek_in_file(storage_file, 0 - ((int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 7 ");
			break;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 8 ");
		transaction_reset(&transaction);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 9 ");
			}
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 10 ");
	file_management_close_file(storage_file);
	return false;
}
bool merchant_detect_is_duplicate_transaction_by_reference_number(transaction_t* input_transaction) {
	int i;
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 1 ");
	for (i = 0; i < (1 /*main and charge*/ + terminal_config_get_sub_length_business_id()); i++) {
		char* p;

		switch (i) {
		case 0:
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 2 ");
		p = terminal_config_get_main_terminal_id();
			break;
		default:
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 3 ");
			p = terminal_config_get_sub_terminal_id(i - 1);
			break;
		}
		if (terminal_is_exist_transaction_in_file_name_by_reference_number(input_transaction, p) == true) {
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 4 ");
			return true;
		}

		LOG_DBG(LOG_MOD_TERMINAL, "----------------------------------------------------------");
	}
	return false;
}
//This is main function in 2.3.33



//This is main function in version 2.3.34

bool merchant_save_all_transaction(transaction_t* transaction) {
	bool must_be_changed_from_iso_isaco_verify_to_isaco_financial = false;
	bool must_be_changed_from_iso_fuel_verify_to_iso_fuel = false;
	bool saving_status = false;
	bool b_res = false;
	hps_cstr_field(sz_amt, 12);
	const char* fileName = terminal_config_get_all_transactions_file_name(transaction->terminal_id);
	LOG_DBG(LOG_MOD_FILE, "fileName: %s", fileName);
	//=========================================================================================================
	switch (transaction->c_iso_msg_type) {
}
	//=========================================================================================================	
	if (merchant_detect_is_duplicate_transaction_by_reference_number(transaction) == true) {
		LOG_MARK(LOG_MOD_FILE);
		return true;
	}
	LOG_MARK(LOG_MOD_FILE);
	//=========================================================================================================
	if (transaction->c_iso_msg_type == (-999)) {
		transaction->c_iso_msg_type = (-999);
		must_be_changed_from_iso_isaco_verify_to_isaco_financial = true;
	}
	if (transaction->c_iso_msg_type == (-999)) {
		transaction->c_iso_msg_type = (-999);
		must_be_changed_from_iso_fuel_verify_to_iso_fuel = true;
	}
	//====================================================================================================
	switch (transaction->c_iso_msg_type) {
	case isoSale:


	case isoSalewID:


	case isoBillPayment:

	case isoNormalCharge:
	case isoDirectCharge:

		saving_status = true;

		break;
	default:

		break;
	}
	LOG_DBG(LOG_MOD_FILE, "savingStatus: %s", string_boolalpha(saving_status));

	if (saving_status) {
		if (transaction_write_at_the_end_of_file(transaction, fileName) > 0) {
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_SaveAllTransaction() 9");
			if (terminal_config_get_shift_status()) {
				merchant_add_trans2_shift(transaction);
			}
			b_res = true;
		}
		//if (fileManagement_saveTransactionObjectWithoutPassword(fileManagement, transaction)) {
		//communicationPort_usb_string_send("merchant_SaveAllTransaction() 9", "", "");
		//	merchant_AddTrans2Shift(transaction);
		//	bRes = true;
		//}
		else {
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_SaveAllTransaction() 10");
			b_res = false;
		}
	}


	if (must_be_changed_from_iso_isaco_verify_to_isaco_financial == true
		&&
		transaction->c_iso_msg_type == (-999)) {
		transaction->c_iso_msg_type = (-999);
		must_be_changed_from_iso_isaco_verify_to_isaco_financial = false;
	}
	if (must_be_changed_from_iso_fuel_verify_to_iso_fuel == true
		&&
		transaction->c_iso_msg_type == (-999)) {
		transaction->c_iso_msg_type = (-999);
		must_be_changed_from_iso_fuel_verify_to_iso_fuel = false;
	}
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_SaveAllTransaction() 12");
	return b_res;
}

void merchant_show_transaction_by_factor_number(void) {
	hps_datetime_t dtGerg;
	transaction_t tran_info;
	int FactorNum = ui_get_factor_number();
	if (pv_find_transaction_by_factor_number(FactorNum, &tran_info)) {
		if (FactorNum != -1 && ui_get_shamsi_date(&dtGerg, TR("تاریخ فاکتور", "Invoice date"), TR("تاریخ فاکتور را وارد کنید", "Enter invoice date"))) {
			if (pv_find_transaction(FactorNum, &dtGerg, &tran_info)) {
				if (transaction_is_purchase(&tran_info)) {
					tran_info.receipt.print_type = PRINT_TYPE_FULL;
					tran_info.receipt.secondary_print = true;
					receipt_print_transaction(&tran_info, RECIEPT_PAPER_IS_FOR_CUSTOMER);
				}
			}
			else {
				ui_transaction_not_found();
			}
		}
	}
	else {
		ui_transaction_not_found();
	}
}
bool pv_check_transaction( transaction_t* strTran, hps_datetime_t* dtGreg, int factorNum) {
	return factorNum == strTran->reference.stan &&
		dtGreg->year == strTran->date_time.gregorian.year &&
		dtGreg->month == strTran->date_time.gregorian.month &&
		dtGreg->day == strTran->date_time.gregorian.day;
}
bool pv_check_transaction_by_factor( transaction_t* strTran, int factorNum) {
	if (factorNum == strTran->reference.stan) {
		return true;
	}
	else {
		return false;
	}
}
bool pv_find_transaction(int n_factor_number, hps_datetime_t* dtDate,  transaction_t* result) {
	bool b_ret = false;
	
	file_management* fs = file_management_open_file(terminal_config_get_main_all_transactions_file_name());
	if (fs) {
		while (transaction_storage_read(fs, result) == transaction_storage_size()) {
			if (pv_check_transaction(result, dtDate, n_factor_number)) {
				b_ret = true;
				break;
			}
		}
		file_management_close_file(fs);
	} else {
		;
	}
	return b_ret;
}
bool pv_find_transaction_by_factor_number(int n_factor_number,  transaction_t* result) {
	bool b_ret = false;
	file_management* fs = file_management_open_file(terminal_config_get_main_all_transactions_file_name());
	if (fs) {
		while (transaction_storage_read(fs, result) == transaction_storage_size()) {
			if (pv_check_transaction_by_factor(result, n_factor_number)) {

				b_ret = true;
				break;
			}
		}
		file_management_close_file(fs);
	}
	else {
		;
	}
	return b_ret;
}






bool pv_merchant_receive_transaction(file_management* fs, transaction_t* tran, hps_datetime_t* s_date, hps_datetime_t* e_date) {
	bool b_ret = false;
	int nsize_fs;
	hps_cstr_define(sdate, 8);
	hps_cstr_define(edate, 8);
	hps_cstr_define(datetran, 8);
	int n_lenght_tran;

	n_lenght_tran = transaction_storage_size();
	if (fs) {
		nsize_fs = transaction_storage_read(fs, tran);
		if (nsize_fs == n_lenght_tran) {
			if (s_date == NULL && e_date == NULL) {
				b_ret = true;
			}
			else {
				date_time_convert_date_to_string(&tran->date_time.gregorian, datetran);
				date_time_convert_date_to_string(s_date, sdate);
				date_time_convert_date_to_string(e_date, edate);
				if (hps_cstr_compare_n(datetran, sdate, 8) >= 0 && hps_cstr_compare_n(edate, datetran, 8) >= 0) {
					b_ret = true;
				}

			}
		}
		else {
			b_ret = false;
		}
	}
	else {
		b_ret = false;
	}
	return b_ret;
}
int pv_merchant_receive_transaction2(file_management* storage_file, transaction_t* transaction, hps_datetime_t* startDateTime, hps_datetime_t* endDateTime) {
	int b_ret = 0;
	hps_cstr_define(start_date_string, 8);
	hps_cstr_define(end_date_string, 8);
	hps_cstr_define(transaction_date_string, 8);

	if (storage_file) {
		if (!file_management_seek_in_file(storage_file, file_management_get_offset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		if (transaction_storage_read(storage_file, transaction) == transaction_storage_size()) {
			b_ret = 1;
			if ((startDateTime == (hps_datetime_t*)NULL) && (endDateTime == (hps_datetime_t*)NULL)) {
				b_ret = 2;
			}
			else {
				hps_datetime_t dt;
				date_time_convert_date_from_gregorian_to_persian(&dt, &transaction->date_time.gregorian);
				date_time_convert_date_to_string(&dt, transaction_date_string);
				date_time_convert_date_to_string(startDateTime, start_date_string);
				date_time_convert_date_to_string(endDateTime, end_date_string);
				if ((hps_cstr_compare_n(transaction_date_string, start_date_string, 8) >= 0) && (hps_cstr_compare_n(end_date_string, transaction_date_string, 8) >= 0)) {
					b_ret = 2;
				}
			}
		}
	}
	return b_ret;
}
int pv_merchant_receive_transaction_date_time(file_management* fs, transaction_t* tran, hps_datetime_t* s_date, hps_datetime_t* e_date, hps_datetime_t* s_time, hps_datetime_t* e_time) {
	int b_ret = 0;
	int nsize_fs;
	hps_cstr_define(sdate, 8);
	hps_cstr_define(edate, 8);
	hps_cstr_define(stime, 4);
	hps_cstr_define(etime, 4);
	hps_cstr_define(datetran, 8);
	hps_cstr_define(timetran, 4);
	int n_lenght_tran;


	n_lenght_tran = transaction_storage_size();
	if (fs) {
		if (!file_management_seek_in_file(fs, -n_lenght_tran, FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		nsize_fs = transaction_storage_read(fs, tran);
		if (nsize_fs == n_lenght_tran) {
			b_ret = 1;
			if (s_date == NULL && e_date == NULL) {
				b_ret = 2;
			}
			else {
				hps_datetime_t dt;
				date_time_convert_date_from_gregorian_to_persian(&dt, &tran->date_time.gregorian);
				date_time_convert_date_to_string(&dt, datetran);
				date_time_convert_date_to_string(s_date, sdate);
				date_time_convert_date_to_string(e_date, edate);

				date_time_convert_time_to_string(&tran->date_time.gregorian, timetran);
				date_time_convert_time_to_string(s_time, stime);
				date_time_convert_time_to_string(e_time, etime);

				//FARROKHI
				if (hps_cstr_compare_n(datetran, sdate, 8) > 0 && hps_cstr_compare_n(edate, datetran, 8) > 0) {
					b_ret = 2;
				}
				else if (hps_cstr_compare_n(datetran, sdate, 8) == 0 && hps_cstr_compare_n(edate, datetran, 8) == 0) {
					if (hps_cstr_compare_n(timetran, stime, 4) >= 0 && hps_cstr_compare_n(etime, timetran, 4) >= 0)
						b_ret = 2;
				}
				else if (hps_cstr_compare_n(datetran, sdate, 8) == 0 && hps_cstr_compare_n(edate, datetran, 8) > 0) {
					if (hps_cstr_compare_n(timetran, stime, 4) >= 0)
						b_ret = 2;
				}
				else if (hps_cstr_compare_n(datetran, sdate, 8) > 0 && hps_cstr_compare_n(edate, datetran, 8) == 0) {
					if (hps_cstr_compare_n(etime, timetran, 4) >= 0)
						b_ret = 2;
				}
			}
		}
	}
	return b_ret;
}

void terminal_show_transactionsby_number(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* storage_file = (file_management*)NULL;

	hps_vec_storage(n_counter, int, 5);
	hps_cstr_field(amttotal, 31);
	hps_cstr_define(amttotal_oil, 31);
	hps_cstr_define(volume_total, 31);
	hps_cstr_define(weigh_total_c, 31);
	hps_cstr_define(weigh_total_b, 31);
	bool b_check = false;
	transaction_t tran_info;
	int n_number;
	int ret;
	int b_summary;
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);


	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}
	LOG_MARK(LOG_MOD_TERMINAL);
	n_number = ui_get_numberof_report(true);
	LOG_MARK(LOG_MOD_TERMINAL);

	tran_info.receipt.secondary_print = false;
	if (n_number <= 0) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}


	if (n_number > MAX_FILE_COUNT) { // BUGGY: check later
		LOG_MARK(LOG_MOD_TERMINAL);
		n_number = MAX_FILE_COUNT;
	}

	screen_clear();
	if (0 >= (b_summary = terminal_shifts_show_transaction_summary(n_number, 0, 0, 0, 0, 0, terminal_id_text))) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	storage_file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!storage_file) {
		LOG_MARK(LOG_MOD_TERMINAL);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		file_management_close_file(storage_file);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(tran_info.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(tran_info.merchant_id, merchant_id_text);
	printform_print_report_date_header2_1(&tran_info, TR("تعداد تراکنشها", "Merchant Reportnumber"));
	{
		hps_cstr_field(s_date_pr, 63);
		hps_datetime_t dt1;
		hps_datetime_t dt2;

		terminal_get_date_time(&dt1);
		date_time_convert_date_from_gregorian_to_persian(&dt2, &dt1);

		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_print_field(TR("تاریخ چاپ", "Print date"), s_date_pr);
	}

	//strcpy(amttotal, "000000000000");
	hps_zero_obj(amttotal);
	hps_zero_obj(amttotal_oil);
	hps_zero_obj(volume_total);
	hps_zero_obj(weigh_total_c);
	hps_zero_obj(weigh_total_b);
	LOG_MARK(LOG_MOD_TERMINAL);

	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال انجام", "In progress"), NULL, BOTTOM, NULL);
	while ((ret = pv_merchant_receive_transaction2(storage_file, &tran_info, 0, 0)) > 0) {
		b_check = true;
		if (b_summary == 0x01) {
			printform_print_print_settlemnet2(&tran_info);
		}
		n_counter[0]++;
		switch (tran_info.c_iso_msg_type) {
		case isoSale:
		case isoSalewID:
			n_counter[1]++;
			{
				hps_cstr_field(amount_text, 31);
				hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
				//common_AddAmounts(tran_info.Amount, amttmp, amttotal);
				common_add_amounts_report(tran_info.amount, amount_text, amttotal);
			}
			break;

		case isoNormalCharge:
		case isoDirectCharge:
			n_counter[2]++;
			break;
		case isoBillPayment:
			n_counter[3]++;
			break;
		}
		if (b_summary == 0x01) {
			if (!printform_print_force(true, false)) {
				goto Cleanup;
			}
		}
		if (--n_number == 0)
			break;

		if (!file_management_seek_in_file(storage_file, 0 - ((int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (b_check) {
		LOG_MARK(LOG_MOD_TERMINAL);
		hps_cstr_field(s_tmp, 31);

		printer_print_line_rev(TR("گزارش جمع بر اساس تاریخ و ساعت", "Totals by date and time"));

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[0]);
		printform_print_amount(TR("همه تراکنش ها", "All transactions"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[1]);
		printform_print_amount(TR("تراکنش های خرید", "All purchases"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[4]);
		printform_print_amount(TR("تراکنش های سوخت", "All fuel purchases"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[2]);
		printform_print_amount(TR("تراکنش های شارژ", "All top-ups"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[3]);
		printform_print_amount(TR("تراکنش های پرداخت قبض", "All bill payments"), s_tmp, 0);
		printform_print_solid_line();

		printform_print_amount(TR("مبلغ کل خرید", "Total purchase amount"), amttotal, 0);

		if (n_counter[4] > 0) {
			printform_print_solid_line();
			printform_print_amount(TR("مبلغ کل خرید سوخت", "Total fuel sales"), amttotal_oil, 0);

			if (hps_cstr_length(volume_total) > 0)
				printform_print_volum(TR("حجم کل", "Total volume"), volume_total, 0);
			if (hps_cstr_length(weigh_total_c) > 0)
				printform_print_volum(TR("وزن کل سیلندر (کیلوگرم)", "Total cylinder weight (kg)"), weigh_total_c, 0);
			if (hps_cstr_length(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل فله (کیلوگرم)", "Total bulk weight (kg)"), weigh_total_b, 0);
		}

		printform_print_serialand_version();

		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);

	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}

	LOG_MARK(LOG_MOD_TERMINAL);


Cleanup:
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management_close_file(storage_file);
	printer_initialize();
	return;
}
void terminal_show_transaction_totally_current_date(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* storage_file;
	hps_vec_storage(n_counter, int, 5);
	hps_cstr_define(amttotal, 31);
	hps_cstr_define(amttotal_charge, 31);
	hps_cstr_define(amttotal_bill, 31);
	hps_cstr_define(amttotal_oil, 31);
	hps_cstr_define(volume_total, 31);
	hps_cstr_define(weigh_total_c, 31);
	hps_cstr_define(weigh_total_b, 31);
	bool b_check = false;
	transaction_t transaction;
	int n_number = 0;
	int ret;
	int b_summary;
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);

	hps_datetime_t GregDate;
	hps_datetime_t shamsiDate;
	hps_datetime_t startTime;
	hps_datetime_t endTime;

	transaction.receipt.secondary_print = false;
	n_number = MAX_FILE_COUNT;

	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	terminal_get_date_time(&GregDate);
	date_time_convert_date_from_gregorian_to_persian(&shamsiDate,&GregDate);
	startTime.hour = hps_cstr_to_int("00");
	startTime.minute = hps_cstr_to_int("00");
	endTime.hour = hps_cstr_to_int("23");
	endTime.minute = hps_cstr_to_int("59");


	screen_clear();
	if (0 >= (b_summary = terminal_shifts_show_transaction_summary(0, &shamsiDate, &shamsiDate, &startTime, &endTime, 0, terminal_id_text))) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	storage_file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!storage_file) {
		LOG_MARK(LOG_MOD_TERMINAL);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		file_management_close_file(storage_file);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	//print header
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال انجام", "In progress"), NULL, BOTTOM, NULL);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(transaction.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(transaction.merchant_id, merchant_id_text);
	printform_print_report_date_header2_1(&transaction, TR("گزارش سرجمع کل", "Merchant Reporttotally Currentdate"));

	printform_print_current_date_time_legacy();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	hps_zero_obj(amttotal);
	hps_zero_obj(amttotal_oil);
	hps_zero_obj(volume_total);
	hps_zero_obj(weigh_total_c);
	hps_zero_obj(weigh_total_b);
	hps_zero_obj(amttotal_charge);
	hps_zero_obj(amttotal_bill);

	while ((ret = pv_merchant_receive_transaction_date_time(storage_file, &transaction, &shamsiDate, &shamsiDate, &startTime, &endTime)) > 0) {
		if (ret == 2) {
			b_check = true;
			n_counter[0]++;
			switch (transaction.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
				n_counter[1]++;
				{
					hps_cstr_field(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
					//common_AddAmounts(transaction.amount, amttmp, amttotal);
					common_add_amounts_report(transaction.amount, amount_text, amttotal);

				}
				break;

			case isoNormalCharge:
			case isoDirectCharge:
				n_counter[2]++;
				{
					hps_cstr_define(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal_charge);
					//common_AddAmounts(transaction.amount, amttmp, amttotal_charge);
					common_add_amounts_report(transaction.amount, amount_text, amttotal_charge);
				}
				break;
			case isoBillPayment:
				n_counter[3]++;
				{
					hps_cstr_define(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal_bill);
					//common_AddAmounts(transaction.amount, amttmp, amttotal_bill);
					common_add_amounts_report(transaction.amount, amount_text, amttotal_bill);
				}
				break;
			}
		}
		if (--n_number == 0) {
			break;
		}
		if (!file_management_seek_in_file(storage_file, 0 -((int) transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (b_check) {
		LOG_MARK(LOG_MOD_TERMINAL);
		hps_cstr_field(s_tmp, 31);

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[0]);
		printform_print_amount(TR("همه تراکنش ها", "All transactions"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[1]);
		printform_print_amount(TR("تراکنش های خرید", "All purchases"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل خرید", "Total purchase amount"), amttotal, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[4]);
		printform_print_amount(TR("تراکنش های سوخت", "All fuel purchases"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل خرید سوخت", "Total fuel sales"), amttotal_oil, 0);

		if (n_counter[4] > 0) {
			if (hps_cstr_length(volume_total) > 0)
				printform_print_volum(TR("حجم کل", "Total volume"), volume_total, 0);
			if (hps_cstr_length(weigh_total_c) > 0)
				printform_print_volum(TR("وزن کل سیلندر (کیلوگرم)", "Total cylinder weight (kg)"), weigh_total_c, 0);
			if (hps_cstr_length(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل فله (کیلوگرم)", "Total bulk weight (kg)"), weigh_total_b, 0);
		}
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[2]);
		printform_print_amount(TR("تراکنش های شارژ", "All top-ups"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل شارژ", "Total top-ups"), amttotal_charge, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[3]);
		printform_print_amount(TR("تراکنش های پرداخت قبض", "All bill payments"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل قبض", "Total bill amount"), amttotal_bill, 0);

		printform_print_serialand_version();

		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}
	LOG_MARK(LOG_MOD_TERMINAL);
Cleanup:
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management_close_file(storage_file);
	printer_initialize();
	return;
}
void terminal_show_transaction_totally(void) { //in Date Time report
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* pFs;
	hps_vec_storage(n_counter, int, 5);
	hps_cstr_define(amttotal, 31);
	hps_cstr_define(amttotal_charge, 31);
	hps_cstr_define(amttotal_bill, 31);
	hps_cstr_define(amttotal_oil, 31);
	hps_cstr_define(volume_total, 31);
	hps_cstr_define(weigh_total_c, 31);
	hps_cstr_define(weigh_total_b, 31);
	bool b_check = false;
	transaction_t tran_info;
	int n_number = 0;
	int ret;
	int b_summary;

	tran_info.receipt.secondary_print = false;
	n_number = MAX_FILE_COUNT;

	screen_clear();
	if (0 >= (b_summary = terminal_shifts_show_transaction_summary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 0, reportTerminalID))) {
		return;
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(reportTerminalID));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}

	//print header
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال انجام", "In progress"), NULL, BOTTOM, NULL);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(tran_info.terminal_id, reportTerminalID);
	hps_cstr_copy_unbounded(tran_info.merchant_id, reportMerchantID);
	printform_print_report_date_header2_1(&tran_info, TR("گزارش سرجمع", "Totals report"));
	{
		hps_cstr_define(s_date_pr, 63);
		hps_cstr_define(s_time_pr, 63);
		printer_arabic_set_reverse_mode_printing(1, 1);
		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		font_convert_legacy_text(s_date_pr, -1, false);
		printer_print_line(s_date_pr, 'C');

		hps_cstr_format(s_time_pr, sizeof(s_time_pr), "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minute, reportEndTime.hour, reportEndTime.minute);
		font_convert_legacy_text(s_time_pr, -1, false);
		printer_print_line(s_time_pr, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);
	}
	printform_print_current_date_time_legacy();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	hps_zero_obj(amttotal);
	hps_zero_obj(amttotal_oil);
	hps_zero_obj(volume_total);
	hps_zero_obj(weigh_total_c);
	hps_zero_obj(weigh_total_b);
	hps_zero_obj(amttotal_charge);
	hps_zero_obj(amttotal_bill);

	while ((ret = pv_merchant_receive_transaction_date_time(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			b_check = true;
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
				n_counter[1]++;
				{
					hps_cstr_field(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_add_amounts_report(tran_info.amount, amount_text, amttotal);
				}
				break;

			case isoNormalCharge:
			case isoDirectCharge:
				n_counter[2]++;
				{
					hps_cstr_define(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal_charge);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_charge);
					common_add_amounts_report(tran_info.amount, amount_text, amttotal_charge);
				}
				break;
			case isoBillPayment:
				n_counter[3]++;
				{
					hps_cstr_define(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal_bill);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_bill);
					common_add_amounts_report(tran_info.amount, amount_text, amttotal_bill);
				}
				break;
			}
		}
		if (--n_number == 0)
			break;

		if (!file_management_seek_in_file(pFs, 0 - ((int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (b_check) {
		hps_cstr_field(s_tmp, 31);

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[0]);
		printform_print_amount(TR("همه تراکنش ها", "All transactions"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[1]);
		printform_print_amount(TR("تراکنش های خرید", "All purchases"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل خرید", "Total purchase amount"), amttotal, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[4]);
		printform_print_amount(TR("تراکنش های سوخت", "All fuel purchases"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل خرید سوخت", "Total fuel sales"), amttotal_oil, 0);

		if (n_counter[4] > 0) {
			if (hps_cstr_length(volume_total) > 0)
				printform_print_volum(TR("حجم کل", "Total volume"), volume_total, 0);
			if (hps_cstr_length(weigh_total_c) > 0)
				printform_print_volum(TR("وزن کل سیلندر (کیلوگرم)", "Total cylinder weight (kg)"), weigh_total_c, 0);
			if (hps_cstr_length(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل فله (کیلوگرم)", "Total bulk weight (kg)"), weigh_total_b, 0);
		}
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[2]);
		printform_print_amount(TR("تراکنش های شارژ", "All top-ups"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل شارژ", "Total top-ups"), amttotal_charge, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[3]);
		printform_print_amount(TR("تراکنش های پرداخت قبض", "All bill payments"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل قبض", "Total bill amount"), amttotal_bill, 0);

		printform_print_serialand_version();


		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);

	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}
	

//Cleanup:
	file_management_close_file(pFs);
	printer_initialize();

	return;
}
void terminal_show_transactions_all(bool b_just_print) {
	file_management* pFs;
	hps_vec_storage(n_counter, int, 5);
	hps_cstr_define(amttotal, 31);
	hps_cstr_define(amttotal_charge, 31);
	hps_cstr_define(amttotal_bill, 31);
	hps_cstr_define(amttotal_oil, 31);
	hps_cstr_define(volume_total, 31);
	hps_cstr_define(weigh_total_c, 31);
	hps_cstr_define(weigh_total_b, 31);
	bool b_check = false;
	 transaction_t tran_info;
	int n_number = 0;
	int ret;
	int b_summary;
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);

	//for MERCHANT_Current_Shift Function while changing merchant
	if (!terminal_has_business_id()) {
		return;
	}

	tran_info.receipt.secondary_print = false;
	n_number = MAX_FILE_COUNT;

	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}

	if (!b_just_print) {
		screen_clear();
		if (0 >= (b_summary = terminal_shifts_show_transaction_summary(0, 0, 0, 0, 0, 0, terminal_id_text))) {
			return;
		}
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	//print header
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال انجام", "In progress"), NULL, BOTTOM, NULL);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(tran_info.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(tran_info.merchant_id, merchant_id_text);
	printform_print_report_date_header2_1(&tran_info, TR("چاپ تراکنش ها", "Reports Transactions All"));

	printform_print_current_date_time_legacy();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	hps_zero_obj(amttotal);
	hps_zero_obj(amttotal_oil);
	hps_zero_obj(volume_total);
	hps_zero_obj(weigh_total_c);
	hps_zero_obj(weigh_total_b);
	hps_zero_obj(amttotal_charge);
	hps_zero_obj(amttotal_bill);

	while ((ret = pv_merchant_receive_transaction2(pFs, &tran_info, 0, 0)) > 0) {
		if (ret == 2) {
			b_check = true;
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
				n_counter[1]++;
				{
					hps_cstr_field(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_add_amounts_report(tran_info.amount, amount_text, amttotal);
				}
				break;


			case isoNormalCharge:
			case isoDirectCharge:
				n_counter[2]++;
				{
					hps_cstr_define(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal_charge);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_charge);
					common_add_amounts_report(tran_info.amount, amount_text, amttotal_charge);
				}
				break;

			case isoBillPayment:
				n_counter[3]++;
				{
					hps_cstr_define(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal_bill);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_bill);
					common_add_amounts_report(tran_info.amount, amount_text, amttotal_bill);
				}
				break;
			}
		}
		if (--n_number == 0)
			break;

		if (!file_management_seek_in_file(pFs, 0 - ((int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (b_check) {
		hps_cstr_field(s_tmp, 31);

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[0]);
		printform_print_amount(TR("همه تراکنش ها", "All transactions"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[1]);
		printform_print_amount(TR("تراکنش های خرید", "All purchases"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل خرید", "Total purchase amount"), amttotal, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[4]);
		printform_print_amount(TR("تراکنش های سوخت", "All fuel purchases"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل خرید سوخت", "Total fuel sales"), amttotal_oil, 0);

		if (n_counter[4] > 0) {
			if (hps_cstr_length(volume_total) > 0)
				printform_print_volum(TR("حجم کل", "Total volume"), volume_total, 0);
			if (hps_cstr_length(weigh_total_c) > 0)
				printform_print_volum(TR("وزن کل سیلندر (کیلوگرم)", "Total cylinder weight (kg)"), weigh_total_c, 0);
			if (hps_cstr_length(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل فله (کیلوگرم)", "Total bulk weight (kg)"), weigh_total_b, 0);
		}
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[2]);
		printform_print_amount(TR("تراکنش های شارژ", "All top-ups"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل شارژ", "Total top-ups"), amttotal_charge, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[3]);
		printform_print_amount(TR("تراکنش های پرداخت قبض", "All bill payments"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل قبض", "Total bill amount"), amttotal_bill, 0);

		printform_print_serialand_version();

		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);

	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	file_management_close_file(pFs);
	printer_initialize();

	return;
}
int terminal_check_transactionby_sale_id(char* szSaleID) {
	file_management* pFs;
	transaction_t tran_info;
	hps_cstr_define(send_buff, 1023);  //was 256
	hps_cstr_field(sz_card_no, 16);
	hps_cstr_field(sn_buff, 63);
	int len;
	hps_cstr_define_from(key, 8, "9ps)h#EH");
	hps_cstr_define(send_data, 255);
	hps_cstr_define(send_data_enc, 1023);
	hps_cstr_define(szid, 30);
	char *p = send_buff;
	hps_cstr_field(saleID, 30);
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);

	hps_zero_obj(saleID);
	hps_memcpy(saleID, szSaleID, 31);

	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return -2;
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return -2;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return -2;
	}

	while (pv_merchant_receive_transaction2(pFs, &tran_info, 0, 0)) {
		if (hps_cstr_compare(saleID, tran_info.service.purchase.sale_id) == 0) {
			break;
		}

		if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}

	if (hps_cstr_compare(szSaleID, tran_info.service.purchase.sale_id) == 0) {
		if (g_terminal_external_device == _MI2_ECR_EXT_DEVICE_TYPE_RAHAN) {
			hps_memset(sn_buff, 0, 64);
			hps_cstr_copy(sn_buff, sizeof(sn_buff), "0000");
			pal_system_read_sn((unsigned char*)(sn_buff + 4));
			if (8 != hps_cstr_length(sn_buff + 4))
				hps_cstr_copy_unbounded(sn_buff + 4, "22222222"); //_TEMP_SERIAL_NO

			hps_cstr_copy_padded(sz_card_no, tran_info.card.track2, 16);
			sz_card_no[16] = '\0';
			hps_cstr_copy(szid, sizeof(szid), tran_info.service.purchase.sale_id);
			common_pad_left(szid, 30, '0');
			//common_get

			hps_cstr_format(send_data, sizeof(send_data),
				"%06d|%s|%02d|%s|%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d|%s|%s|%s|%s|%s",
				tran_info.reference.stan, tran_info.reference.rrn, tran_info.result.action_code,
				sn_buff, tran_info.date_time.solar.year,
				tran_info.date_time.solar.month, tran_info.date_time.solar.day,
				tran_info.date_time.gregorian.hour, tran_info.date_time.gregorian.minute,
				tran_info.date_time.gregorian.second, tran_info.amount, tran_info.merchant_id,
				tran_info.terminal_id, sz_card_no,
				szid);
			des_encrypt_pf_full(send_data, key, send_data_enc, true);
			len = hps_cstr_length(send_data_enc);

			hps_memcpy(p, "\x02", 1);
			p += 1;

			hps_memcpy(p, send_data_enc, len);
			p += len;

			DEBUG("SENDDATA LEN");
			DEBUGDWORD(len);

			hps_memcpy(p, "\x04", 1);
		}
		else {
			hps_cstr_format(send_buff, sizeof(send_buff),
				"\x02%06d|%s|%02d|%s|%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d|%s|%s|%s|%s|%s\x04",
				tran_info.reference.stan, tran_info.reference.rrn, tran_info.result.action_code,
				sn_buff, tran_info.date_time.solar.year,
				tran_info.date_time.solar.month, tran_info.date_time.solar.day,
				tran_info.date_time.gregorian.hour, tran_info.date_time.gregorian.minute,
				tran_info.date_time.gregorian.second, tran_info.amount, tran_info.merchant_id,
				tran_info.terminal_id, sz_card_no,
				szid);
		}
		if (g_terminal_pc_pos_connection_type == PC_POS_CONNECTION_TYPE_IS_SERIAL) {
			pal_serial_send((unsigned char)g_terminal_u_ecr_port, (unsigned char*)send_buff, (unsigned short)hps_cstr_length(send_buff));
		}
		else if (g_terminal_pc_pos_connection_type == PC_POS_CONNECTION_TYPE_IS_LAN) {
			pal_net_socket_send(new_socket, &send_buff, hps_cstr_length(send_buff), 0);
		}

		return 1;
	}
	else {
		return 0;
	}
	file_management_close_file(pFs);
	return 0;
}
void terminal_show_transactionby_trace(void) {
	file_management* storage_file = (file_management*)NULL;
	transaction_t transaction = { 0 };
	hps_cstr_field(buffer, 6);
	int trace_no;
	int i;

	

	if (!ui_get_trace_numberfor_rep(buffer)) {
		return;
	}

	trace_no = hps_cstr_to_int(buffer);
	transaction.receipt.secondary_print = false;

	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال انجام", "In progress"), NULL, BOTTOM, NULL);
	//for (i = 0; i < (1/*Main and charge*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT); i++) {
	
	for (i = 0; i < 1/*Main and Charge*/ + terminal_config_get_sub_length_business_id(); i++) {
		char* p;
		if (
			((*(p = terminal_config_get_main_terminal_id()) == '\0') && (i == 0))
			||
			(((p = terminal_config_get_sub_terminal_id(i - 1)) == 0) && (i > 1))
			) {
			break;
		}
		switch (i) {
		case 0:
			p = terminal_config_get_main_terminal_id();
			break;
		default:
			p = terminal_config_get_sub_terminal_id(i - 1);
			break;
		}

		storage_file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(p));
		if (!storage_file) {
			continue;
		}

		if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
			file_management_close_file(storage_file);
			continue;
		}

		while (pv_merchant_receive_transaction2(storage_file, &transaction, 0, 0)) {
			if (transaction.reference.stan == trace_no) {
				break;
			}
			if (!file_management_seek_in_file(storage_file, 0 -((int) transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}

		if (transaction.reference.stan == trace_no) {
			reciept_paper_print_transaction_again(&transaction);

			file_management_close_file(storage_file);
			return;
		}
		file_management_close_file(storage_file);
	}
	screen_clear();
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
	return;
}
void terminal_show_transactionby_reference(void) {
	file_management* fileManagment=(file_management*)NULL;
	transaction_t tran_info;
	hps_cstr_field(buffer, 12);
	int i;

	if (!ui_get_rerefence_numberfor_rep(buffer)) {
		return;
	}

	tran_info.receipt.secondary_print = false;


	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال انجام", "In progress"), NULL, BOTTOM, NULL);
	for (i = 0; i < 1/*Main and Charge*/ + terminal_config_get_sub_length_business_id(); i++) {
		char* p;
		if (
			((*(p = terminal_config_get_main_terminal_id()) == '\0') && (i == 0))
			||
			(((p = terminal_config_get_sub_terminal_id(i - 1)) == 0) && (i > 1))
			) {
			break;
		}
		switch (i) {
		case 0:
			p = terminal_config_get_main_terminal_id();
			break;
		default:
			p = terminal_config_get_sub_terminal_id(i - 1);
			break;
		}



		fileManagment = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(p));
		if (!fileManagment) {
			continue;
		}

		if (!file_management_seek_in_file(fileManagment, 0, FILE_SEEK_FROM_END)) {
			//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
			file_management_close_file(fileManagment);
			continue;
		}

		while (pv_merchant_receive_transaction2(fileManagment, &tran_info, 0, 0)) {
			if (hps_cstr_compare(tran_info.reference.rrn, buffer) == 0) {
				break;
			}
			if (!file_management_seek_in_file(fileManagment, 0 - ((int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}

		if (hps_cstr_compare(tran_info.reference.rrn, buffer) == 0) {
			reciept_paper_print_transaction_again(&tran_info);

			file_management_close_file(fileManagment);
			return;
		}
		file_management_close_file(fileManagment);
	}
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
	return;
}

transaction_t* terminal_get_last_transaction_from_file_by_terminal_id(transaction_t* outputTransaction, char* inputTerminalId) {
	file_management* storage_file = (file_management*)NULL;
	transaction_t transaction = { 0 };
	if (!(storage_file = file_management_open_file((char*)terminal_config_get_all_transactions_file_name(inputTerminalId)))) {
		hps_memset(outputTransaction, 0, sizeof(transaction_t));
		return (transaction_t*)NULL;
	}
	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		hps_memset(outputTransaction, 0, sizeof(transaction_t));
		file_management_close_file(storage_file);
		return (transaction_t*)NULL;
	}
	if (pv_merchant_receive_transaction2(storage_file, &transaction, 0, 0)) {
		hps_copy_obj(*outputTransaction, transaction);
		file_management_close_file(storage_file);
		return outputTransaction;
	}
	file_management_close_file(storage_file);
	return (transaction_t*)NULL;
}
void terminal_show_transaction_last(void) {
	transaction_t transaction = { 0 };
	hps_cstr_field(terminal_id, 8);
	hps_cstr_field(merchant_id, 15);
	LOG_MARK(LOG_MOD_TERMINAL);


	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id, merchant_id, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}
	LOG_DBG(LOG_MOD_TERMINAL, "terminalId: %s", terminal_id);
	LOG_DBG(LOG_MOD_TERMINAL, "merchantId: %s", merchant_id);


	if (terminal_get_last_transaction_from_file_by_terminal_id(&transaction, terminal_id)) {
		LOG_MARK(LOG_MOD_TERMINAL);

		transaction_debug("Last stored transaction", &transaction);
		if (merchant_show_last_transaction_summary(&transaction)) {
			LOG_MARK(LOG_MOD_TERMINAL);
			reciept_paper_print_transaction_again(&transaction);
		}
	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);

		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
	}
	LOG_MARK(LOG_MOD_TERMINAL);

	return;
}
void terminal_show_transactionby_date(void) {
	file_management* pFs;
	hps_vec_storage(n_counter, int, 5);
	hps_cstr_field(amttotal, 31);
	hps_cstr_define(amttotal_oil, 31);
	hps_cstr_define(volume_total, 31);
	hps_cstr_define(weigh_total_c, 31);
	hps_cstr_define(weigh_total_b, 31);
	bool b_check = false;
	int ret;
	hps_datetime_t startDate;
	hps_datetime_t endDate;
	 transaction_t tran_info;
	int b_summary = 0;
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);

	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}

	tran_info.receipt.secondary_print = false;
	if (!ui_get_shamsi_date(&startDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از تاریخ", "Report start date")))
		return;
	if (!ui_get_shamsi_date(&endDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش تا تاریخ", "Report end date")))
		return;

	screen_clear();
	b_summary = terminal_shifts_show_transaction_summary(0, &startDate, &endDate, NULL, NULL, 0, terminal_id_text);
	if (0 >= b_summary) {
		return;
	}


	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		file_management_close_file(pFs);
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(tran_info.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(tran_info.merchant_id, merchant_id_text);
	printform_print_report_date_header2_1(&tran_info, TR("گزارش تا تاریخ", "Merchant Reportdate"));
	//strcpy(amttotal, "000000000000");
	hps_zero_obj(amttotal);
	hps_zero_obj(amttotal_oil);
	hps_zero_obj(volume_total);
	hps_zero_obj(weigh_total_c);
	hps_zero_obj(weigh_total_b);
	{
		hps_cstr_field(s_date_pr, 63);
		hps_datetime_t dt1, dt2;

		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d - %02d/%02d/%04d", startDate.day, startDate.month, startDate.year, endDate.day, endDate.month, endDate.year);
		printer_arabic_set_reverse_mode_printing(1, 1);
		font_convert_legacy_text(s_date_pr, -1, false);
		printer_print_line(s_date_pr, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);

		terminal_get_date_time(&dt1);
		date_time_convert_date_from_gregorian_to_persian(&dt2,&dt1);

		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_print_field(TR("تاریخ چاپ", "Print date"), s_date_pr);
	}

	while ((ret = pv_merchant_receive_transaction2(pFs, &tran_info, &startDate, &endDate)) > 0) {
		if (ret == 2) {
			b_check = true;
			if (b_summary == 0x01)
				printform_print_print_settlemnet2(&tran_info);
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
				n_counter[1]++;
				{
					hps_cstr_field(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_add_amounts_report(tran_info.amount, amount_text, amttotal);
				}
				break;

			case isoNormalCharge:
			case isoDirectCharge:
				n_counter[2]++;
				break;
			case isoBillPayment:
				n_counter[3]++;
				break;
			}
			if (b_summary == 0x01) {
				if (!printform_print_force(true, false)) {
					goto Cleanup;
				}
			}
		}

		if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (b_check) {
		hps_cstr_field(s_tmp, 31);

		printer_print_line_rev(TR("گزارش جمع بر اساس تاریخ و ساعت", "Totals by date and time"));

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[0]);
		printform_print_amount(TR("همه تراکنش ها", "All transactions"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[1]);
		printform_print_amount(TR("تراکنش های خرید", "All purchases"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[4]);
		printform_print_amount(TR("تراکنش های سوخت", "All fuel purchases"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[2]);
		printform_print_amount(TR("تراکنش های شارژ", "All top-ups"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[3]);
		printform_print_amount(TR("تراکنش های پرداخت قبض", "All bill payments"), s_tmp, 0);
		printform_print_solid_line();

		printform_print_amount(TR("مبلغ کل خرید", "Total purchase amount"), amttotal, 0);

		if (n_counter[4] > 0) {
			printform_print_solid_line();
			printform_print_amount(TR("مبلغ کل خرید سوخت", "Total fuel sales"), amttotal_oil, 0);

			if (hps_cstr_length(volume_total) > 0)
				printform_print_volum(TR("حجم کل", "Total volume"), volume_total, 0);
			if (hps_cstr_length(weigh_total_c) > 0)
				printform_print_volum(TR("وزن کل سیلندر (کیلوگرم)", "Total cylinder weight (kg)"), weigh_total_c, 0);
			if (hps_cstr_length(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل فله (کیلوگرم)", "Total bulk weight (kg)"), weigh_total_b, 0);
		}

		printer_print_shaparak_logo(0);

		printform_print_force(true, false);
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	file_management_close_file(pFs);
	printer_initialize();

	return;
}
void terminal_show_date_time_transaction(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* pFs;
	hps_vec_storage(n_counter, int, 5);
	hps_cstr_field(amttotal, 31);
	hps_cstr_define(amttotal_oil, 31);
	hps_cstr_define(volume_total, 31);
	hps_cstr_define(weigh_total_c, 31);
	hps_cstr_define(weigh_total_b, 31);
	bool b_check = false;
	int ret;

	 transaction_t tran_info;
	int b_summary = 0;
	hps_cstr_define(tmpp, 255);

	tran_info.receipt.secondary_print = false;

	hps_zero_obj(tmpp);
	hps_cstr_format(tmpp, sizeof(tmpp), "%02d%02d---%02d%02d", reportStartTime.hour, reportStartTime.minute, reportEndTime.hour, reportEndTime.minute);

	screen_clear();
	b_summary = terminal_shifts_show_transaction_summary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 0, reportTerminalID);
	if (0 >= b_summary) {
		return;
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(reportTerminalID));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال انجام", "In progress"), NULL, BOTTOM, NULL);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(tran_info.terminal_id, reportTerminalID);
	hps_cstr_copy_unbounded(tran_info.merchant_id, reportMerchantID);
	printform_print_report_date_header2_1(&tran_info, TR("بر اساس تاریخ-ساعت", "Merchant Reportdatetime"));

	//strcpy(amttotal, "000000000000");
	hps_zero_obj(amttotal);
	hps_zero_obj(amttotal_oil);
	hps_zero_obj(volume_total);
	hps_zero_obj(weigh_total_c);
	hps_zero_obj(weigh_total_b);
	{
		hps_cstr_define(s_date_pr, 63);
		hps_cstr_define(s_time_pr, 63);
		printer_arabic_set_reverse_mode_printing(1, 1);
		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		font_convert_legacy_text(s_date_pr, -1, false);
		printer_print_line(s_date_pr, 'C');

		hps_cstr_format(s_time_pr, sizeof(s_time_pr), "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minute, reportEndTime.hour, reportEndTime.minute);
		font_convert_legacy_text(s_time_pr, -1, false);
		printer_print_line(s_time_pr, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);

		printform_print_current_date_time_legacy();
	}

	while ((ret = pv_merchant_receive_transaction_date_time(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			b_check = true;
			if (b_summary == 0x01)
				printform_print_print_settlemnet2(&tran_info);
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
				n_counter[1]++;
				{
					hps_cstr_field(amount_text, 31);
					hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_add_amounts_report(tran_info.amount, amount_text, amttotal);
				}
				break;

			case isoNormalCharge:
			case isoDirectCharge:
				n_counter[2]++;
				break;
			case isoBillPayment:
				n_counter[3]++;
				break;
			}
			if (b_summary == 0x01) {
				if (!printform_print_force(true, false)) {
					goto Cleanup;
				}
			}
		}

		if (!file_management_seek_in_file(pFs, 0 -((int) transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}

	if (b_check) {
		hps_cstr_field(s_tmp, 31);

		printer_print_line_rev(TR("گزارش جمع بر اساس تاریخ و ساعت", "Totals by date and time"));

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[0]);
		printform_print_amount(TR("همه تراکنش ها", "All transactions"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[1]);
		printform_print_amount(TR("تراکنش های خرید", "All purchases"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[4]);
		printform_print_amount(TR("تراکنش های سوخت", "All fuel purchases"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[2]);
		printform_print_amount(TR("تراکنش های شارژ", "All top-ups"), s_tmp, 0);
		printform_print_solid_line();

		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[3]);
		printform_print_amount(TR("تراکنش های پرداخت قبض", "All bill payments"), s_tmp, 0);
		printform_print_solid_line();

		printform_print_amount(TR("مبلغ کل خرید", "Total purchase amount"), amttotal, 0);


		if (n_counter[4] > 0) {
			printform_print_solid_line();
			printform_print_amount(TR("مبلغ کل خرید سوخت", "Total fuel sales"), amttotal_oil, 0);

			if (hps_cstr_length(volume_total) > 0)
				printform_print_volum(TR("حجم کل", "Total volume"), volume_total, 0);
			if (hps_cstr_length(weigh_total_c) > 0)
				printform_print_volum(TR("وزن کل سیلندر (کیلوگرم)", "Total cylinder weight (kg)"), weigh_total_c, 0);
			if (hps_cstr_length(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل فله (کیلوگرم)", "Total bulk weight (kg)"), weigh_total_b, 0);
		}

		printform_print_serialand_version();


		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);

	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	file_management_close_file(pFs);
	printer_initialize();

	return;
}






// if nNumber = 0 then sDate & eDate is valid
int terminal_show_transaction_summary(int n_number, hps_datetime_t* s_date, hps_datetime_t* e_date, hps_datetime_t* s_time, hps_datetime_t* e_time, bool b_only_sale, const char* terminal_id_text, short n_shift) {
	hps_vec_storage(n_counter, int, 4);
	hps_cstr_field(amttotal, 31);
	int ret;

	hps_datetime_t* startDate = (n_number == 0) ? s_date : 0;
	hps_datetime_t* endDate = (n_number == 0) ? e_date : 0;
	hps_datetime_t* startTime = (n_number == 0) ? s_time : 0;
	hps_datetime_t* endTime = (n_number == 0) ? e_time : 0;
	file_management* pFs;
	transaction_t tran_info;

	tran_info.receipt.secondary_print = false;
	screen_clear();

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));

	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return -2;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);

		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return -2;
	}
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_receive_transaction2(pFs, &tran_info, 0, 0)) > 0) {
			if (ret == 2) {
				if (tran_info.receipt.shift_number == n_shift)
					break;
			}
			file_management_seek_in_file(pFs, -(int)transaction_storage_size(), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.receipt.shift_number != n_shift) {
			file_management_close_file(pFs);
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
			return -2;
		}
		hps_memset(&tran_info, 0, sizeof( transaction_t));
		file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END);
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	hps_zero_obj(n_counter);
	//strcpy(amttotal, "000000000000");
	hps_zero_obj(amttotal);
	if (s_time == NULL && e_time == NULL) {
		while ((ret = pv_merchant_receive_transaction2(pFs, &tran_info, startDate, endDate)) > 0) {
			if (ret == 2) {
				if (tran_info.receipt.shift_number == n_shift) {
					n_counter[0]++;
					switch (tran_info.c_iso_msg_type) {
					case isoSale:
					case isoSalewID:
						n_counter[1]++;
						{
							hps_cstr_field(amount_text, 31);
							hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
							//common_AddAmounts(tran_info.amount, amttmp, amttotal);
							common_add_amounts_report(tran_info.amount, amount_text, amttotal);
						}
						break;
					case isoNormalCharge:
					case isoDirectCharge:
						n_counter[2]++;
						break;
					case isoBillPayment:
						n_counter[3]++;
						break;
					}
				}
			}
			if (n_number > 0 && n_counter[0] >= n_number)
				break;
			if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	else {
		while ((ret = pv_merchant_receive_transaction_date_time(pFs, &tran_info, startDate, endDate, startTime, endTime)) > 0) {
			if (ret == 2) {
				if (tran_info.receipt.shift_number == n_shift) {
					n_counter[0]++;
					switch (tran_info.c_iso_msg_type) {
					case isoSale:
					case isoSalewID:
						n_counter[1]++;
						{
							hps_cstr_field(amount_text, 31);
							hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
							//common_AddAmounts(tran_info.amount, amttmp, amttotal);
							common_add_amounts_report(tran_info.amount, amount_text, amttotal);
						}
						break;
					case isoNormalCharge:
					case isoDirectCharge:
						n_counter[2]++;
						break;
					case isoBillPayment:
						n_counter[3]++;
						break;
					}
				}
			}
			if (n_number > 0 && n_counter[0] >= n_number)
				break;
			if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	//------------------------------------------------------------------------------------------------------------
	file_management_close_file(pFs);
	//------------------------------------------------------------------------------------------------------------
	if (n_counter[0] > 0) {
		hps_cstr_field(s_tmp, 255);
		char* p = amttotal;
		int n_width, n_height;

		switch (screen_is_color()) {
		case true:
			break;
		case false:

			font_select_default_screen();
			break;
		}


		switch (screen_is_color()) {
		case true:
			n_width = 300;
			break;
		case false:
			screen_get_size(&n_width, &n_height);
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		//1-sale
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
		{
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			hps_cstr_field(tmp_count, 15);

			hps_cstr_format(tmp_count, sizeof(tmp_count), "% 4u", n_counter[1]);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("خرید", "Purchase"));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_count);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_count);

			screen_show_string_on_center(0, s_tmp);
		}
		break;
		}
		//------------------------------------------------------------------------------------------------------------
		//2- bill
		switch (screen_is_color()) {
		case true:
		{
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			hps_cstr_field(tmp_count, 15);

			hps_cstr_format(tmp_count, sizeof(tmp_count), "% 4u", n_counter[3]);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("قبض", "Bill"));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_count);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_count);

			screen_show_string_on_center(1, s_tmp);
		}
			break;
		case false:
			break;
		}
		//------------------------------------------------------------------------------------------------------------
		//3- charge
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			hps_cstr_field(tmp_count, 15);

			hps_cstr_format(tmp_count, sizeof(tmp_count), "% 4u", n_counter[2]);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شارژ", "Charge"));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_count);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_count);


			switch (screen_is_color()) {
			case true:
				screen_show_string_on_center(2, s_tmp);
				break;
			case false:
				screen_show_string_on_center(1, s_tmp);
				break;
			}
		}
		//------------------------------------------------------------------------------------------------------------
		//4- total 
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_MONO:
		case DEVICE_MODEL_S58_COLOR:
		{
			hps_cstr_define(tmp, 31);
			hps_cstr_define(buffer_amt, 31);
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			while (*p == '0') {
				p++;
			}
			hps_cstr_copy(buffer_amt, sizeof(buffer_amt), ((*p) ? p : "0"));

			common_thousands_group(buffer_amt, tmp);
			if (!screen_is_color() && hps_cstr_length(buffer_amt) > 9) {
				hps_cstr_copy(s_tmp, sizeof(s_tmp), "");
			}
			else {
				hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("جمع خریدها", "Total Purchases"));
			}

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp);

			switch (screen_is_color()) {
			case true:
				screen_show_string_on_center(3, s_tmp);
				break;
			case false:
				screen_show_string_on_center(2, s_tmp);
				break;
			}

			if (n_yes + n_no + n_space < n_width) {
				n_yes = 0;
				n_no = 0;
				n_space = 0;
				n_spaces = 0;
				hps_zero_obj(tmp);

				hps_cstr_copy(tmp, sizeof(tmp), TR("عدم چاپ", "Not Printed"));
				hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("چاپ", "Printed"));


				n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
				n_no = screen_arabic_font_get_string_width((unsigned char*)tmp);
				n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

				while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
					hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
					n_spaces++;
				}
				hps_cstr_append(s_tmp, sizeof(s_tmp), tmp);

				switch (screen_is_color()) {
				case true:
					screen_show_string_on_center(4, s_tmp);
					break;
				case false:
					screen_show_string_on_center(3, s_tmp);
					break;
				}
			}
		}
		}
		//------------------------------------------------------------------------------------------------------------
		switch (screen_is_color()) {
		case true:
			break;
		case false:


			font_select_default_screen();
			break;
		}
		//------------------------------------------------------------------------------------------------------------
		{
			const char report_keys[] = { KBD_ENTER, KBD_ALPHA, KBD_CANCEL, '\0' };
			timer_start(&g_menu_timer);
			switch (keyboard_wait_for_key(&g_menu_timer, report_keys, 100u)) {
			case KBD_ENTER:
				return 1;
			case KBD_ALPHA:
				return 2;
			default:
				return 0;
			}
		}
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return -2;
	}
	return 0;
}
int terminal_shifts_show_transaction_summary(int n_number, hps_datetime_t* s_date, hps_datetime_t* e_date, hps_datetime_t* s_time, hps_datetime_t* e_time, bool b_only_sale, const char* terminal_id_text) {
	file_management* storage_file = (file_management*)NULL;
	hps_vec_storage(n_counter, int, 4);
	hps_cstr_field(amttotal, 31);
	int ret;




	hps_datetime_t* startDate = (n_number == 0) ? s_date : 0;
	hps_datetime_t* endDate = (n_number == 0) ? e_date : 0;
	hps_datetime_t* startTime = (n_number == 0) ? s_time : 0;
	hps_datetime_t* endTime = (n_number == 0) ? e_time : 0;
	transaction_t transaction;
	transaction_reset(&transaction);



	transaction.receipt.secondary_print = false;
	screen_clear();
	//=============================================================================================================================
	storage_file = file_management_open_file((char*)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!storage_file) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return -2;
	}
	//=============================================================================================================================
	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(storage_file);

		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return -2;
	}
	//=============================================================================================================================

	//memset(nCounter, 0, sizeof(int) * 4);
	hps_zero_obj(n_counter);
	//strcpy(amttotal, "000000000000");
	hps_zero_obj(amttotal);
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "Calculating"), NULL, BOTTOM, NULL);
	//=============================================================================================================================
	if (s_time == NULL && e_time == NULL) {
		while ((ret = pv_merchant_receive_transaction2(storage_file, &transaction, 0, 0)) > 0) {
			if (ret == 2) {
				n_counter[0]++;
				switch (transaction.c_iso_msg_type) {
				case isoSale:
				case isoSalewID:
					//this case has been added by Moslehi for getting report from 0220 successfull (-999)
					n_counter[1]++;
					{
						hps_cstr_field(amount_text, 31);
						hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
						//common_AddAmounts(transaction.amount, amttmp, amttotal);
						common_add_amounts_report(transaction.amount, amount_text, amttotal);
					}
					break;
				case isoNormalCharge:
				case isoDirectCharge:
					n_counter[2]++;
					break;
				case isoBillPayment:
					n_counter[3]++;
					break;
				}
			}
			if (n_number > 0 && n_counter[0] >= n_number)
				break;

			if (!file_management_seek_in_file(storage_file, 0 - ((int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	else {
		while ((ret = pv_merchant_receive_transaction_date_time(storage_file, &transaction, startDate, endDate, startTime, endTime)) > 0) {
			if (ret == 2) {
				n_counter[0]++;
				switch (transaction.c_iso_msg_type) {
				case isoSale:
				case isoSalewID:
					//this case has been added by Moslehi for getting report from 0220 successfull (-999)
					n_counter[1]++;
					{
						hps_cstr_field(amount_text, 31);
						hps_cstr_copy(amount_text, sizeof(amount_text), amttotal);
						//common_AddAmounts(transaction.amount, amttmp, amttotal);
						common_add_amounts_report(transaction.amount, amount_text, amttotal);
					}
					break;
				case isoNormalCharge:
				case isoDirectCharge:
					n_counter[2]++;
					break;
				case isoBillPayment:
					n_counter[3]++;
					break;
				}
			}
			if (n_number > 0 && n_counter[0] >= n_number)
				break;

			if (!file_management_seek_in_file(storage_file, 0 - ((int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	file_management_close_file(storage_file);
	screen_clear();
	//=============================================================================================================================
	if (n_counter[0] > 0) {
		hps_cstr_field(s_tmp, 255);
		char* p = amttotal;
		int n_width;
		int n_height;
		switch (screen_is_color()) {
		case true:
			break;
		case false:

			font_select_default_screen();
			break;
		}

		switch (screen_is_color()) {
		case true:
			n_width = 300;
			break;
		case false:
			screen_get_size(&n_width, &n_height);
			break;
		}
		//1-sale-------------------------------------------------------------------------------------------------------------------
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
		{
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			hps_cstr_field(tmp_count, 15);

			hps_cstr_format(tmp_count, sizeof(tmp_count), "% 4u", n_counter[1]);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("خرید", "Purchase"));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_count);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_count);

			screen_show_string_on_center(0, s_tmp);
		}
		break;
		}
		//2- bill------------------------------------------------------------------------------------------------------------------
		switch (screen_is_color()) {
		case true:
		{
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			hps_cstr_field(tmp_count, 15);

			hps_cstr_format(tmp_count, sizeof(tmp_count), "% 4u", n_counter[3]);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("قبض", "Bill"));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_count);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_count);

			screen_show_string_on_center(1, s_tmp);
		}
		break;
		case false:
			break;
		}
		//3- charge----------------------------------------------------------------------------------------------------------------
		{
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			hps_cstr_field(tmp_count, 15);

			hps_cstr_format(tmp_count, sizeof(tmp_count), "% 4u", n_counter[2]);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شارژ", "Charge"));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_count);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_count);




			switch (screen_is_color()) {
			case true:
				screen_show_string_on_center(2, s_tmp);
				break;
			case false:
				screen_show_string_on_center(1, s_tmp);
				break;
			}
		}
		//4- total-----------------------------------------------------------------------------------------------------------------
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
		{
			hps_cstr_define(tmp, 31);
			hps_cstr_define(buffer_amt, 11);
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			while (*p == '0') p++;
			hps_cstr_copy(buffer_amt, sizeof(buffer_amt), ((*p) ? p : "0"));
			common_thousands_group(buffer_amt, tmp);
			if(!screen_is_color() && hps_cstr_length(buffer_amt) > 9){
				hps_cstr_copy(s_tmp, sizeof(s_tmp), "");
			}
			else {
			    hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("جمع خریدها", "Total Purchases"));
			}

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp);

			switch (screen_is_color()) {
			case true:
				screen_show_string_on_center(3, s_tmp);
				break;
			case false:
				screen_show_string_on_center(2, s_tmp);
				break;
			}
		}
		break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			hps_cstr_field(tmp, 15);

			hps_cstr_copy(tmp, sizeof(tmp), TR("عدم چاپ", "Not Printed"));
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("چاپ", "Printed"));


			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp);


			switch (screen_is_color()) {
			case true:
				screen_show_string_on_center(4, s_tmp);
				break;
			case false:
				screen_show_string_on_center(3, s_tmp);
				break;
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------
		switch (screen_is_color()) {
		case true:
			break;
		case false:


			font_select_default_screen();
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		{
			const char report_keys[] = { KBD_ENTER, KBD_ALPHA, KBD_CANCEL, '\0' };
			timer_start(&g_menu_timer);
			switch (keyboard_wait_for_key(&g_menu_timer, report_keys, 100u)) {
			case KBD_ENTER:
				return 1;
			case KBD_ALPHA:
				return 2;
			default:
				return 0;
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return -2;
	}
	return 0;
}

int merchant_show_last_transaction_summary(transaction_t* transaction) {//terminal_showLastTransaction(Transaction* transaction)
	hps_cstr_define(s_tmp, 255);
	int n_width;
	int n_height;
	hps_cstr_define(title, 63);
	int line = 0;
	int ret = 0;

	if (transaction->c_iso_msg_type == NULL) {
		return false;
	}
	//=============================================================================================================================

	screen_clear();
	//=============================================================================================================================
	switch (screen_is_color()) {
	case true:
		break;
	case false:
		font_select_default_screen();

		break;
	}
	//=============================================================================================================================
	screen_is_color() ? 	(n_width = 300) : (screen_get_size(&n_width, &n_height));	
	//1. Title=====================================================================================================================
	switch (transaction->c_iso_msg_type) {
	case isoNormalCharge:
	case isoDirectCharge:
	{
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			hps_zero_obj(title);
			hps_cstr_copy(title, sizeof(title), transaction->c_iso_msg_type == isoDirectCharge ? TR("خرید شارژ مستقیم", "Direct top-up purchase") : TR("خرید کارت شارژ", "Voucher purchase"));
			screen_show_string_on_center(line, title);
			line++;
			break;
		}



		switch (screen_is_color()) {
		case true:
			//mobile no - serial
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 19);


			if (transaction->c_iso_msg_type == isoDirectCharge) {
				hps_memcpy(tmp_value, transaction->service.recharge.mobile_number, 11);
				hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شارژ مستقیم", "Direct top-up"));
			}
			else if (transaction->c_iso_msg_type == isoNormalCharge) {
				hps_memcpy(tmp_value, transaction->service.recharge.voucher_serial, hps_cstr_length(transaction->service.recharge.voucher_serial));
				hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("سریال کارت شارژ", "Voucher serial"));
			}

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			if (transaction->c_iso_msg_type == isoNormalCharge) {

				font_select_display_raw(FONT_SIZE_24_BOLD);
				screen_show_string_on_center(line, s_tmp);
			
				font_select_display_raw(FONT_SIZE_08);
			}
			else {
				screen_show_string_on_center(line, s_tmp);
			}
			line++;
		}
		break;
		case false:
			break;
		}
	}
	break;

	case isoSale:
	case isoSalewID:
	{
		hps_cstr_copy(title, sizeof(title), transaction->c_iso_msg_type == isoSale
			? TR("خرید", "Purchase")
			: TR("خرید با شناسه", "Purchase with ID"));
		screen_show_string_on_center(line, title);
		line++;
		if (transaction->c_iso_msg_type == isoSalewID) {
			switch (screen_is_color()) {
			case true:
			{
				int n_yes = 0;
				int n_no = 0;
				int n_space;
				int n_spaces = 0;
				hps_cstr_define(tmp_value, 30);

				//TODO: If sale with Id is for Zanjan, saleId must not be displayed
				{
					hps_memcpy(tmp_value, transaction->service.purchase.sale_id, hps_cstr_length(transaction->service.purchase.sale_id));
				}

				hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شناسه خرید", "Purchase ID"));

				if (hps_cstr_length(tmp_value) <= 15) {
					n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
					n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
					n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

					while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
						hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
						n_spaces++;
					}
					hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);
					screen_show_string_on_center(line, s_tmp);
				}
				else {
					hps_cstr_define(temporary1_value, 15);
					hps_cstr_define(temporary2_value, 15);

					display_show_text(line, 1, s_tmp);

					hps_cstr_copy_padded(temporary1_value, tmp_value + 0, 15);
					hps_cstr_copy_padded(temporary2_value, tmp_value + 15, 15);

					screen_arabic_font_set_align(PAL_TEXT_ALIGN_LEFT);
					screen_arabic_font_display_string_at_coordinate((unsigned char*)temporary1_value, 1 * screen_get_character_width(), (line * screen_get_row_height()) - (screen_get_row_height() / 4));
					screen_arabic_font_display_string_at_coordinate((unsigned char*)temporary2_value, 1 * screen_get_character_width(), (line * screen_get_row_height()) + (screen_get_row_height() / 4));
					screen_arabic_font_set_align(PAL_TEXT_ALIGN_RIGHT);
				}
				//void displayShowText(int nLine, int nRow, const char* szText) {

				line++;
			}
			break;
			case false:
				break;
			}
		}
	}
	break;

	case isoBillPayment:
	{
		hps_cstr_copy(title, sizeof(title), TR("پرداخت قبض", "Bill payment"));
		screen_show_string_on_center(line, title);
		line++;

		//bill id			
		switch (screen_is_color()) {
		case true:
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 15);

			hps_memcpy(tmp_value, transaction->service.bill.bill_id, hps_cstr_length(transaction->service.bill.bill_id));
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شناسه قبض", "Bill ID"));
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		break;
		case false:
			break;
		}

		//pay id
		{
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 15);

			hps_memcpy(tmp_value, transaction->service.bill.payment_id, hps_cstr_length(transaction->service.bill.payment_id));
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("مبلغ قبض", "Bill amount"));
			int n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			int n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			int n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}
	}
	break;

	}
	//3.auditNumber================================================================================================================
	switch (transaction->c_iso_msg_type) {
	case isoBillPayment:
	default:
	{
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 15);

			hps_cstr_format(tmp_value, sizeof(tmp_value), "%d", transaction->reference.stan);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شماره پیگیری", "Trace number"));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		break;
		}
	}
	break;
	}

	//if (transaction->cIsoMsgType != isoBillPayment) {
	//	if (transaction->cIsoMsgType != (-999)) {
	//		switch (deviceModel) {
	//		case DEVICE_MODEL_D210_COLOR:
	//		case DEVICE_MODEL_S910_COLOR:
	//		case DEVICE_MODEL_S910_MONO:
	//		case DEVICE_MODEL_S90_COLOR:
	//		case DEVICE_MODEL_S90_MONO:
	//		case DEVICE_MODEL_S80_COLOR:
	//		case DEVICE_MODEL_S80_MONO:
	//		case DEVICE_MODEL_S58_COLOR:
	//		case DEVICE_MODEL_S58_MONO:
	//		{
	//			int nYes, nNo, nSpace;
	//			int nSpaces = 0;
	//			char tmpValue[16] = { 0 };
	//
	//			sprintf(tmpValue, "%d", transaction->traceNumber);
	//			strcpy(sTmp, TR("ش پیگیری", "Trace No"));
	//			/* already CP1256 */
	//			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
	//			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
	//			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
	//
	//			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
	//				strcat(sTmp, "\x20");
	//				nSpaces++;
	//			}
	//			strcat(sTmp, tmpValue);
	//
	//			screen_showStringOnCenter(line, sTmp);
	//			line++;
	//		}
	//		break;
	//		}
	//	}
	//}
	
	//4.szTrack2Data===============================================================================================================
	switch (transaction->c_iso_msg_type) {
	case isoSale:

		switch (screen_is_color()) {
		case true:
		{
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 31);
			hps_cstr_define(sz_temp, 16);
			hps_cstr_define(sz_temp2, 255);

			if (transaction->c_iso_msg_type == isoSale) {
				
				hps_cstr_append_prefix(tmp_value, transaction_kahroba_get_last4_digits_of_pan(transaction), 4);
				hps_cstr_append(tmp_value, sizeof(tmp_value), "**");
				hps_cstr_append_prefix(tmp_value, transaction_kahroba_get_bin(transaction), 6);
				hps_cstr_copy(sz_temp2, sizeof(sz_temp2), card_get_issuer_bank_name_utf8(transaction_kahroba_get_bin(transaction)));
			}
			else {
				hps_cstr_append_prefix(tmp_value, transaction->card.track2 + 12, 4);
				hps_cstr_append(tmp_value, sizeof(tmp_value), "**");
				hps_cstr_append_prefix(tmp_value, transaction->card.track2, 6);
				hps_cstr_copy(sz_temp2, sizeof(sz_temp2), card_get_issuer_bank_name_utf8(transaction->card.track2));
			}

			font_select_display_raw(FONT_SIZE_24_BOLD);



			n_yes = screen_arabic_font_get_string_width((unsigned char*)sz_temp2);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(sz_temp2, sizeof(sz_temp2), "\x20");
				n_spaces++;
			}

			hps_cstr_append(sz_temp2, sizeof(sz_temp2), tmp_value);
			screen_show_string_on_center(line, sz_temp2);
			line++;
		
			font_select_display_raw(FONT_SIZE_08);
		}
		break;
		case false:
			break;
		}
		break;
	}
	//6.Amount=====================================================================================================================
	switch (g_device_model) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		int n_yes, n_no, n_space;
		int n_spaces = 0;
		hps_cstr_define(tmp_value, 15);
		hps_cstr_define(sz_temp, 24);
		hps_cstr_define(sz_thousands_number, 39);

		char* p = transaction->amount;
		while (*p == '0') p++;
		hps_cstr_copy(sz_temp, sizeof(sz_temp), *p ? p : "0");

		common_thousands_group(sz_temp, sz_thousands_number);
		hps_cstr_copy(tmp_value, sizeof(tmp_value), sz_thousands_number);
		if (!screen_is_color() && hps_cstr_length(sz_temp) > 9) {
			hps_cstr_copy(s_tmp, sizeof(s_tmp), "");
		}
		else {
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("مبلغ (ریال)", "Amount (rial)"));
		}
		
		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
			n_spaces++;
		}
		hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	break;
	}
	//7.yes or no==================================================================================================================
	{
		int n_yes, n_no, n_space;
		int n_spaces = 0;
		hps_cstr_field(tmp, 15);

		hps_cstr_copy(tmp, sizeof(tmp), TR("عدم چاپ", "Not Printed"));
		hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("چاپ", "Printed"));


		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
			n_spaces++;
		}
		hps_cstr_append(s_tmp, sizeof(s_tmp), tmp);

		switch (screen_is_color()) {
		case true:
			screen_show_string_on_center(4, s_tmp);
			break;
		case false:
			screen_show_string_on_center(3, s_tmp);

			font_select_default_screen();
			break;
		}
	}
	//=============================================================================================================================
	timer_start(&g_menu_timer);
	switch (keyboard_wait_for_key(&g_menu_timer, keyboard_confirm_cancel_keys, 0u)) {
	case KBD_ENTER:
		return true;
	case KBD_CANCEL:
		return false;
	default:
		break;
	}
	//=============================================================================================================================
	return ret;
}
int merchant_show_last_transaction_summary_and_get_confirm(transaction_t* pTranInfo) {
	hps_cstr_define(s_tmp, 255);
	int n_width;
	int n_height;
	hps_cstr_define(title, 63);
	int line = 0;
	int ret = 0;

	if (pTranInfo->c_iso_msg_type == 0) {
		return false;
	}

	screen_clear();

	switch (screen_is_color()) {
	case true:
		break;
	case false:

		font_select_default_screen();

		break;
	}
	switch (screen_is_color()) {
	case true:
		n_width = 300;
		break;
	case false:
		screen_get_size(&n_width, &n_height);
		break;
	}
	//1. Title---------------------------------------------------------------------------------------------------------------------
	switch (pTranInfo->c_iso_msg_type) {
	case isoNormalCharge:
	case isoDirectCharge:
	{
		//Title
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			hps_zero_obj(title);
			hps_cstr_copy(title, sizeof(title), pTranInfo->c_iso_msg_type == isoDirectCharge ? TR("خرید شارژ مستقیم", "Direct top-up purchase") : TR("خرید کارت شارژ", "Voucher purchase"));
			screen_show_string_on_center(line, title);
			line++;
			break;
		}

		switch (screen_is_color()) {
		case true:
			//mobile no - serial
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 19);


			if (pTranInfo->c_iso_msg_type == isoDirectCharge) {
				hps_memcpy(tmp_value, pTranInfo->service.recharge.mobile_number, 11);
				hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شارژ مستقیم", "Direct top-up"));
			}
			else if (pTranInfo->c_iso_msg_type == isoNormalCharge) {
				hps_memcpy(tmp_value, pTranInfo->service.recharge.voucher_serial, hps_cstr_length(pTranInfo->service.recharge.voucher_serial));
				hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("سریال کارت شارژ", "Voucher serial"));
			}

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			if (pTranInfo->c_iso_msg_type == isoNormalCharge) {

				font_select_display_raw(FONT_SIZE_24_BOLD);
				screen_show_string_on_center(line, s_tmp);

				font_select_display_raw(FONT_SIZE_08);
			}
			else {
				screen_show_string_on_center(line, s_tmp);
			}

			line++;
		}
		break;
		case false:
			break;
		}
	}
	break;

	case isoSale:
	case isoSalewID:
		hps_cstr_copy(title, sizeof(title), pTranInfo->c_iso_msg_type == isoSale
			? TR("خرید", "Purchase")
			: TR("خرید با شناسه", "Purchase with ID"));
		screen_show_string_on_center(line++, title);
		break;
	case isoBillPayment:
	{
		hps_cstr_copy(title, sizeof(title), TR("پرداخت قبض", "Bill payment"));
		screen_show_string_on_center(line, title);
		line++;

		//bill id			
		switch (screen_is_color()) {
		case true:
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 15);

			hps_memcpy(tmp_value, pTranInfo->service.bill.bill_id, hps_cstr_length(pTranInfo->service.bill.bill_id));
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شناسه قبض", "Bill ID"));
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		break;
		case false:
			break;
		}

		//pay id
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 15);

			hps_memcpy(tmp_value, pTranInfo->service.bill.payment_id, hps_cstr_length(pTranInfo->service.bill.payment_id));
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("مبلغ قبض", "Bill amount"));
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}
	}
	break;
	
}
	//3.auditNumber----------------------------------------------------------------------------------------------------------------
	if (pTranInfo->c_iso_msg_type != isoBillPayment) {
		if (pTranInfo->c_iso_msg_type != (-999)) {
			if (pTranInfo->c_iso_msg_type != (-999)) {
				switch (g_device_model) {
				case DEVICE_MODEL_D210_COLOR:
				case DEVICE_MODEL_S910_COLOR:
				case DEVICE_MODEL_S910_MONO:
				case DEVICE_MODEL_S90_COLOR:
				case DEVICE_MODEL_S90_MONO:
				case DEVICE_MODEL_S80_COLOR:
				case DEVICE_MODEL_S80_MONO:
				case DEVICE_MODEL_S80_MONO_GPRS:
				case DEVICE_MODEL_S80_COLOR_GPRS:
				case DEVICE_MODEL_S58_COLOR:
				case DEVICE_MODEL_S58_MONO:
				{
					int n_yes, n_no, n_space;
					int n_spaces = 0;
					hps_cstr_define(tmp_value, 15);

					hps_cstr_format(tmp_value, sizeof(tmp_value), "%d", pTranInfo->reference.stan);
					hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("شماره پیگیری", "Trace number"));

					n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
					n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
					n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

					while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
						hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
						n_spaces++;
					}
					hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

					screen_show_string_on_center(line, s_tmp);
					line++;
				}
				break;
				}
			}

		}
	}
	//4.szTrack2Data---------------------------------------------------------------------------------------------------------------
	if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
		switch (screen_is_color()) {
		case true:
		{
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			hps_cstr_define(tmp_value, 31);
			hps_cstr_define(sz_temp, 16);
			hps_cstr_define(sz_temp2, 255);


			font_select_display_raw(FONT_SIZE_24_BOLD);
			hps_cstr_append_prefix(tmp_value, pTranInfo->card.track2 + 12, 4);
			hps_cstr_append(tmp_value, sizeof(tmp_value), "**");
			hps_cstr_append_prefix(tmp_value, pTranInfo->card.track2, 6);

			hps_cstr_copy(sz_temp2, sizeof(sz_temp2), card_get_issuer_bank_name_utf8(pTranInfo->card.track2));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)sz_temp2);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				hps_cstr_append(sz_temp2, sizeof(sz_temp2), "\x20");
				n_spaces++;
			}

			hps_cstr_append(sz_temp2, sizeof(sz_temp2), tmp_value);
			screen_show_string_on_center(line, sz_temp2);
			line++;
			font_select_display_raw(FONT_SIZE_08);

		}
		break;
		case false:
			break;
		}
	}
	//6.Amount---------------------------------------------------------------------------------------------------------------------
	switch (g_device_model) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		int n_yes;
		int n_no;
		int n_space;
		int n_spaces = 0;
		hps_cstr_define(tmp_value, 15);
		hps_cstr_define(sz_temp, 24);
		hps_cstr_define(sz_thousands_number, 39);

		char* p = pTranInfo->amount;
		while (*p == '0') p++;
		hps_cstr_copy(sz_temp, sizeof(sz_temp), *p ? p : "0");

		common_thousands_group(sz_temp, sz_thousands_number);
		hps_cstr_copy(tmp_value, sizeof(tmp_value), sz_thousands_number);
		if (!screen_is_color() && hps_cstr_length(sz_temp) > 9) {
			hps_cstr_copy(s_tmp, sizeof(s_tmp), "");
		}
		else {
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TR("مبلغ (ریال)", "Amount (rial)"));
		}
		n_yes = screen_arabic_font_get_string_width((unsigned char *)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char *)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char *)"\x20");

		while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
			hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
			n_spaces++;
		}
		hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	break;
	}
	//7.yes or no------------------------------------------------------------------------------------------------------------------
	{
		int n_yes;
		int n_no;
		int n_space;
		int n_spaces = 0;
		const char *tmp = TR("عدم تایید", "Not Verified");
		hps_cstr_copy(s_tmp, sizeof(s_tmp),     TR("تایید", "Verified"));


		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
			hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
			n_spaces++;
		}
		hps_cstr_append(s_tmp, sizeof(s_tmp), tmp);

		switch (screen_is_color()) {
		case true:
			screen_show_string_on_center(4, s_tmp);
			break;
		case false:
			screen_show_string_on_center(3, s_tmp);
		
			font_select_default_screen();
			break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	timer_start(&g_menu_timer);
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (keyboard_wait_for_key(&g_menu_timer, keyboard_confirm_cancel_keys, 0u)) {
	case KBD_ENTER:
		return 1;
	case KBD_CANCEL:
		return 0;
	default:
		break;
	}
	return ret;
}
void merchant_show_transaction_column(unsigned char b_by_ref) {
	LOG_DBG(LOG_MOD_TERMINAL, "bByRef: %d", b_by_ref);
	file_management* pFs;
	hps_vec_storage(n_counter, int, 5);
	hps_cstr_field(amttotal, 31);
	hps_cstr_define(amttotal_oil, 31);
	bool b_check = false;
	int ret;
	 transaction_t tran_info;
	hps_cstr_define(sz_last_date, 8);
	int b_summary;

	//strcpy(amttotal, "000000000000");
	hps_zero_obj(amttotal);
	//strcpy(amttotalOil, "000000000000");
	hps_zero_obj(amttotal_oil);

	tran_info.receipt.secondary_print = false;
	screen_clear();
	if (0 >= (b_summary = terminal_shifts_show_transaction_summary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 1, reportTerminalID))) {
		return;
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(reportTerminalID));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال انجام", "In progress"), NULL, BOTTOM, NULL);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(tran_info.terminal_id, reportTerminalID);
	hps_cstr_copy_unbounded(tran_info.merchant_id, reportMerchantID);
	if (!b_by_ref) {
		printform_print_report_date_header2_1(&tran_info, TR("گزارش خلاصه", "Summary report"));
	}
	else {
		printform_print_report_date_header2_1(&tran_info, TR("خلاصه با شماره مرجع", "Summary with reference"));
	}
	{
		hps_datetime_t dt1;
		hps_datetime_t dt2;
		hps_cstr_define(s_date_pr, 63);
		hps_cstr_define(s_time_pr, 63);
		printer_arabic_set_reverse_mode_printing(1, 1);
		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		font_convert_legacy_text(s_date_pr, -1, false);
		printer_print_line(s_date_pr, 'C');

		hps_cstr_format(s_time_pr, sizeof(s_time_pr), "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minute, reportEndTime.hour, reportEndTime.minute);
		font_convert_legacy_text(s_time_pr, -1, false);
		printer_print_line(s_time_pr, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);

		terminal_get_date_time(&dt1);
		date_time_convert_date_from_gregorian_to_persian(&dt2,&dt1);

		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_print_field(TR("تاریخ چاپ", "Print date"), s_date_pr);
	}

	while ((ret = pv_merchant_receive_transaction_date_time(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
				if (false == b_check && b_summary == 0x01) {
					if (b_by_ref)
						printform_print_trans_col_reference(0);
					else
						printform_print_trans_col(0);
				}
				b_check = true;
				if (b_summary == 0x01) {
					hps_cstr_field(date_text, 8);
					date_time_convert_date_to_string(&tran_info.date_time.gregorian, date_text);
					if ((*sz_last_date == '\0') || (hps_cstr_compare(date_text, sz_last_date) != 0)) {
						hps_cstr_field(s_date_pr, 63);
						hps_datetime_t dt;
						date_time_convert_date_from_gregorian_to_persian(&dt, &tran_info.date_time.gregorian);

						hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d", dt.day, dt.month, dt.year);
						font_convert_legacy_text(s_date_pr, -1, false);
						printer_arabic_set_reverse_mode_printing(1, 1);
						printer_print_line(s_date_pr, 'C');
						printer_arabic_set_reverse_mode_printing(0, 0);
					}
					hps_cstr_copy(sz_last_date, sizeof(sz_last_date), date_text);
				}
				if (b_summary == 0x01) {
					if (b_by_ref)
						printform_print_trans_col_reference(&tran_info);
					else
						printform_print_trans_col(&tran_info);
				}
				n_counter[0]++;
				if (tran_info.c_iso_msg_type == isoSale || tran_info.c_iso_msg_type == isoSale) {
					hps_cstr_field(amttemp_oil, 31);
					n_counter[4]++;
					hps_cstr_copy(amttemp_oil, sizeof(amttemp_oil), amttotal_oil);
					//common_AddAmounts(tran_info.amount, amttempOil, amttotalOil);
					common_add_amounts_report(tran_info.amount, amttemp_oil, amttotal_oil);
				}
				else {
					hps_cstr_field(formatted_amount, 31);
					n_counter[1]++;
					hps_cstr_copy(formatted_amount, sizeof(formatted_amount), amttotal);
					//common_AddAmounts(tran_info.amount, amttemp, amttotal);
					common_add_amounts_report(tran_info.amount, formatted_amount, amttotal);
				}
				break;
			}
		}

		if (!file_management_seek_in_file(pFs, 0 - ((int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

		if (b_check && (n_counter[0] % 20 == 0) && (b_summary == 0x01)) {
			if (!printform_print_force(false, false))
				break;
		}
	}
	if (b_check) {
		hps_cstr_field(s_tmp, 31);
		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[1]);
		printform_print_amount(TR("تراکنش های خرید", "All purchases"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل خرید", "Total purchase amount"), amttotal, 0);

		if (n_counter[4] > 0) {
			printform_print_solid_line();
			hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter[4]);
			printform_print_amount(TR("تراکنش های سوخت", "All fuel purchases"), s_tmp, 0);
			printform_print_amount(TR("مبلغ کل خرید سوخت", "Total fuel sales"), amttotal_oil, 0);
		}

		printform_print_serialand_version();


		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}
Cleanup:
	file_management_close_file(pFs);
	printer_initialize();
	return;
}
int pv_find_transaction_refound(int n_factor_number, hps_datetime_t* dtDate,  transaction_t* result) {
	int b_ret = 0;
	file_management* fs = file_management_open_file(terminal_config_get_main_all_transactions_file_name());
	if (fs) {
		while (transaction_storage_read(fs, result) == transaction_storage_size()) {
			if (pv_check_transaction(result, dtDate, n_factor_number)) {
				if (result->result.reversed || result->c_iso_msg_type == isoReversal ||
				    result->c_iso_msg_type == isoReversalCharge) {
					b_ret = 2;
				}
				else {
					b_ret = 1;
				}
			}
		}
		file_management_close_file(fs);
	}
	return b_ret;
}
bool merchant_check_file_count(void) {
	bool b_ret = false;
	int file_count = 0;
	transaction_t tran_info;
	file_management* fs = file_management_open_file(terminal_config_get_main_all_transactions_file_name());
	if (fs) {
		while (pv_merchant_receive_transaction(fs, &tran_info, NULL, NULL)) {
			file_count = file_count + 1;
			if (file_count == MAX_FILE_COUNT) {
				file_management_close_file(fs);
				b_ret = true;
				break;
			}
		}
		file_management_close_file(fs);
	}
	else {
		file_management_close_file(fs);
		b_ret = false;
	}
	return b_ret;
}

