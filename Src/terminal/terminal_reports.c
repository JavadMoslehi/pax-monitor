#include "app/terminal.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "pal/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "protocol/monitor_ecd_bridge.h"

char reportTerminalID[9] = { 0 };
char reportMerchantID[16] = { 0 };
DateTime reportStartDate;
DateTime reportEndDate;
DateTime reportStartTime;
DateTime reportEndTime;

void merchant_save_secondary_receipt(Transaction* lpTranInfo) {
	file_management* fSecondaryPrint;
	if (lpTranInfo->message_type_id == 200 && lpTranInfo->process_code == 0) {
		lpTranInfo->b_secondary_print = true;
		file_management_delete_file_by_name(FILE_NAME_OF_SECONDARY_PRINT);
		fSecondaryPrint = file_management_create_file(FILE_NAME_OF_SECONDARY_PRINT);
		if (fSecondaryPrint) {
			file_management_save_transaction_object_without_password(fSecondaryPrint, lpTranInfo);
			file_management_close_file(fSecondaryPrint);
		}
	}
}
bool merchant_print_secondary_receipt(void) {
	file_management* fSecondaryPrint = file_management_open_file(FILE_NAME_OF_SECONDARY_PRINT);
	if (fSecondaryPrint) {
		Transaction TranInfo;
		if (file_management_read_from_file(fSecondaryPrint, &TranInfo, sizeof(Transaction)) == sizeof(Transaction)) {
			file_management_close_file(fSecondaryPrint);
			TranInfo.b_secondary_print = true;
			TranInfo.n_print_type = PRINT_TYPE_FULL;
			if (TranInfo.process_code == 0 && TranInfo.message_type_id == 200) {
				reciept_paper_print_transaction(&TranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
				return true;
			}
			else {
				ui_show_secondary_receipt_error();
				return false;
			}
		}
		else {
			ui_show_secondary_receipt_error();
			return false;
		}
	}
	ui_show_secondary_receipt_error();
	return false;
}
bool terminal_is_exist_transaction_in_file_name_by_reference_number(Transaction* inputTransaction, char* terminalId) {
	file_management* fileManagement = (file_management*)NULL;
	Transaction transaction;
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 1 ");


	if (!(fileManagement = file_management_open_file((char*)terminal_config_get_all_transactions_file_name(terminalId)))) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 2 ");
		return false;
	}
	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 3 ");
		file_management_close_file(fileManagement);
		return false;
	}
	while (pv_merchant_receive_transaction2(fileManagement, &transaction, 0, 0)) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 4 ");
		if (strcmp(transaction.reference_number, inputTransaction->reference_number) == 0) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 5 ");
			file_management_close_file(fileManagement);
			return true;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 6 ");

		if (!file_management_seek_in_file(fileManagement, 0 - ((int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 7 ");
			break;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 8 ");
		transaction_reset(&transaction);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 9 ");
			}
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 10 ");
	file_management_close_file(fileManagement);
	return false;
}
bool merchant_detect_is_duplicate_transaction_by_reference_number(Transaction* inputTransaction) {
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
		if (terminal_is_exist_transaction_in_file_name_by_reference_number(inputTransaction, p) == true) {
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 4 ");
			return true;
		}

		LOG_DBG(LOG_MOD_TERMINAL, "----------------------------------------------------------");
	}
	return false;
}
//This is main function in 2.3.33



//This is main function in version 2.3.34

bool merchant_save_all_transaction(Transaction* transaction) {
	bool must_be_changed_from_iso_isaco_verify_to_isaco_financial = false;
	bool must_be_changed_from_iso_fuel_verify_to_iso_fuel = false;
	bool saving_status = false;
	bool b_res = false;
	char sz_amt[12 + 1];
	const char* fileName = terminal_config_get_all_transactions_file_name(transaction->terminalId);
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
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:

	case isoSale:
	case isoSale:

	case isoSalewID:

	case isoSale:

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
		if (0) {}
		if (transaction_write_at_the_end_of_file(transaction, fileName) > 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_SaveAllTransaction() 9");
#endif
			if (terminal_config_get_shift_status()) {
				merchant_add_trans2_shift(transaction);
			}
			b_res = true;
		}
		//if (fileManagement_saveTransactionObjectWithoutPassword(fileManagement, transaction)) {
		// #ifdef DEBUG_LEVEL_ON_CUSTOMER
		//communicationPort_usb_string_send("merchant_SaveAllTransaction() 9", "", "");
		//#endif
		//	merchant_AddTrans2Shift(transaction);
		//	bRes = true;
		//}
		else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_SaveAllTransaction() 10");
#endif
			b_res = false;
		}
		if (0) {}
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
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_SaveAllTransaction() 12");
#endif
	return b_res;
}

void merchant_show_transaction_by_factor_number(void) {
	DateTime dtGerg;
	Transaction tran_info;
	int FactorNum = ui_get_factor_number();
	if (pv_find_transaction_by_factor_number(FactorNum, &tran_info)) {
		if (FactorNum != -1 && ui_get_shamsi_date(&dtGerg, TR("سرویس غیر فعال", "Please Enter Invoice Date"), TR("تاریخ فاکتور را", "Please Enter Invoice Date"))) {
			if (pv_find_transaction(FactorNum, &dtGerg, &tran_info)) {
				if (tran_info.process_code == 0 && tran_info.message_type_id == 200) {
					tran_info.n_print_type = PRINT_TYPE_FULL;
					tran_info.b_secondary_print = true;
					reciept_paper_print_transaction(&tran_info, RECIEPT_PAPER_IS_FOR_CUSTOMER);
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
bool pv_check_transaction( Transaction* strTran, DateTime* dtGreg, int factorNum) {
	return factorNum == strTran->trace_number &&
		dtGreg->year == strTran->gregorianDateTime.year &&
		dtGreg->month == strTran->gregorianDateTime.month &&
		dtGreg->day == strTran->gregorianDateTime.day;
}
bool pv_check_transaction_by_factor( Transaction* strTran, int factorNum) {
	if (factorNum == strTran->trace_number) {
		return true;
	}
	else {
		return false;
	}
}
bool pv_find_transaction(int n_factor_number, DateTime* dtDate,  Transaction* result) {
	bool b_ret = false;
	
	file_management* fs = file_management_open_file(terminal_config_get_main_all_transactions_file_name());
	if (fs) {
		while (file_management_read_from_file(fs, result, sizeof( Transaction)) == sizeof( Transaction)) {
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
bool pv_find_transaction_by_factor_number(int n_factor_number,  Transaction* result) {
	bool b_ret = false;
	file_management* fs = file_management_open_file(terminal_config_get_main_all_transactions_file_name());
	if (fs) {
		while (file_management_read_from_file(fs, result, sizeof( Transaction)) == sizeof( Transaction)) {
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






bool pv_merchant_receive_transaction(file_management* fs, Transaction* tran, DateTime* s_date, DateTime* e_date) {
	bool b_ret = false;
	int nsize_fs;
	char sdate[9] = { 0 };
	char edate[9] = { 0 };
	char datetran[9] = { 0 };
	int n_lenght_tran;

	n_lenght_tran = sizeof( Transaction);
	if (fs) {
		nsize_fs = file_management_read_from_file(fs, tran, n_lenght_tran);
		if (nsize_fs == n_lenght_tran) {
			if (s_date == NULL && e_date == NULL) {
				b_ret = true;
			}
			else {
				date_time_convert_date_to_string(&tran->gregorianDateTime, datetran);
				date_time_convert_date_to_string(s_date, sdate);
				date_time_convert_date_to_string(e_date, edate);
				if (strncmp(datetran, sdate, 8) >= 0 && strncmp(edate, datetran, 8) >= 0) {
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
int pv_merchant_receive_transaction2(file_management* fileManagement, Transaction* transaction, DateTime* startDateTime, DateTime* endDateTime) {
	int b_ret = 0;
	char start_date_string[8 + 1] = { 0 };
	char end_date_string[8 + 1] = { 0 };
	char transaction_date_string[8 + 1] = { 0 };

	if (fileManagement) {
		if (!file_management_seek_in_file(fileManagement, file_management_get_offset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, sizeof(Transaction)), FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		if (file_management_read_from_file(fileManagement, transaction, sizeof(Transaction)) == sizeof(Transaction)) {
			b_ret = 1;
			if ((startDateTime == (DateTime*)NULL) && (endDateTime == (DateTime*)NULL)) {
				b_ret = 2;
			}
			else {
				DateTime dt;
				date_time_convert_date_from_gregorian_to_persian(&dt, &transaction->gregorianDateTime);
				date_time_convert_date_to_string(&dt, transaction_date_string);
				date_time_convert_date_to_string(startDateTime, start_date_string);
				date_time_convert_date_to_string(endDateTime, end_date_string);
				if ((strncmp(transaction_date_string, start_date_string, 8) >= 0) && (strncmp(end_date_string, transaction_date_string, 8) >= 0)) {
					b_ret = 2;
				}
			}
		}
	}
	return b_ret;
}
int pv_merchant_receive_transaction_date_time(file_management* fs, Transaction* tran, DateTime* s_date, DateTime* e_date, DateTime* s_time, DateTime* e_time) {
	int b_ret = 0;
	int nsize_fs;
	char sdate[9] = { 0 };
	char edate[9] = { 0 };
	char stime[5] = { 0 };
	char etime[5] = { 0 };
	char datetran[9] = { 0 };
	char timetran[5] = { 0 };
	int n_lenght_tran;


	n_lenght_tran = sizeof(Transaction);
	if (fs) {
		if (!file_management_seek_in_file(fs, -n_lenght_tran, FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		nsize_fs = file_management_read_from_file(fs, tran, n_lenght_tran);
		if (nsize_fs == n_lenght_tran) {
			b_ret = 1;
			if (s_date == NULL && e_date == NULL) {
				b_ret = 2;
			}
			else {
				DateTime dt;
				date_time_convert_date_from_gregorian_to_persian(&dt, &tran->gregorianDateTime);
				date_time_convert_date_to_string(&dt, datetran);
				date_time_convert_date_to_string(s_date, sdate);
				date_time_convert_date_to_string(e_date, edate);

				date_time_convert_time_to_string(&tran->gregorianDateTime, timetran);
				date_time_convert_time_to_string(s_time, stime);
				date_time_convert_time_to_string(e_time, etime);

				//FARROKHI
				if (strncmp(datetran, sdate, 8) > 0 && strncmp(edate, datetran, 8) > 0) {
					b_ret = 2;
				}
				else if (strncmp(datetran, sdate, 8) == 0 && strncmp(edate, datetran, 8) == 0) {
					if (strncmp(timetran, stime, 4) >= 0 && strncmp(etime, timetran, 4) >= 0)
						b_ret = 2;
				}
				else if (strncmp(datetran, sdate, 8) == 0 && strncmp(edate, datetran, 8) > 0) {
					if (strncmp(timetran, stime, 4) >= 0)
						b_ret = 2;
				}
				else if (strncmp(datetran, sdate, 8) > 0 && strncmp(edate, datetran, 8) == 0) {
					if (strncmp(etime, timetran, 4) >= 0)
						b_ret = 2;
				}
			}
		}
	}
	return b_ret;
}

void terminal_show_transactionsby_number(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* fileManagement = (file_management*)NULL;

	int n_counter[5];
	char amttotal[32];
	char amttotal_oil[32] = { 0 };
	char volume_total[32] = { 0 };
	char weigh_total_c[32] = { 0 };
	char weigh_total_b[32] = { 0 };
	bool b_check = false;
	Transaction tran_info;
	int n_number;
	int ret;
	int b_summary;
	char sz_terminal_id[9];
	char sz_merchant_id[16];


	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}
	LOG_MARK(LOG_MOD_TERMINAL);
	n_number = ui_get_numberof_report(true);
	LOG_MARK(LOG_MOD_TERMINAL);

	tran_info.b_secondary_print = false;
	if (n_number <= 0) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}


	if (n_number > MAX_FILE_COUNT) { // BUGGY: check later
		LOG_MARK(LOG_MOD_TERMINAL);
		n_number = MAX_FILE_COUNT;
	}

	screen_clear();
	if (0 >= (b_summary = terminal_shifts_show_transaction_summary(n_number, 0, 0, 0, 0, 0, sz_terminal_id))) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	fileManagement = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!fileManagement) {
		LOG_MARK(LOG_MOD_TERMINAL);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		file_management_close_file(fileManagement);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(tran_info.terminalId, sz_terminal_id);
	strcpy(tran_info.merchantId, sz_merchant_id);
	printform_PrintReportDateHeader2(&tran_info, TR("تعداد تراکنشها", "Merchant Reportnumber"));
	{
		char s_date_pr[64];
		DateTime dt1;
		DateTime dt2;

		terminal_get_date_time(&dt1);
		date_time_convert_date_from_gregorian_to_persian(&dt2, &dt1);

		sprintf(s_date_pr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_print_field(TR("را فشار دهید", "Print Current Date"), s_date_pr);
	}

	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotal_oil, 0, sizeof(amttotal_oil));
	memset(volume_total, 0, sizeof(volume_total));
	memset(weigh_total_c, 0, sizeof(weigh_total_c));
	memset(weigh_total_b, 0, sizeof(weigh_total_b));
	LOG_MARK(LOG_MOD_TERMINAL);

	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	while ((ret = pv_merchant_receive_transaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		b_check = true;
		if (b_summary == 0x01) {
			printform_print_print_settlemnet2(&tran_info);
		}
		n_counter[0]++;
		switch (tran_info.c_iso_msg_type) {
		case isoSale:
		case isoSalewID:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
			n_counter[1]++;
			{
				char amttmp[32];
				strcpy(amttmp, amttotal);
				//common_AddAmounts(tran_info.Amount, amttmp, amttotal);
				common_add_amounts_report(tran_info.amount, amttmp, amttotal);
			}
			break;
		case isoSale:
		case isoSale:
			n_counter[4]++;
			{
				char amttmp_oil[32] = { 0 };
				char weigh_tmp[32] = { 0 };

				if (tran_info.c_iso_msg_type == isoSale) {//Gas 
					if (atoi(tran_info.billId) == 1) {	//cylinder
						long cal_weight;
						char weigh_tmp2[32];

						memset(weigh_tmp, 0, sizeof(weigh_tmp));
						memset(weigh_tmp2, 0, sizeof(weigh_tmp2));
						strcpy(weigh_tmp, weigh_total_c);
						cal_weight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
						sprintf(weigh_tmp2, "%d", cal_weight);
						//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
						common_add_amounts_report(weigh_tmp2, weigh_tmp, weigh_total_c);
					}
					else if (atoi(tran_info.billId) == 2) { //Bulk
						memset(weigh_tmp, 0, sizeof(weigh_tmp));
						strcpy(weigh_tmp, weigh_total_b);
						//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
						common_add_amounts_report(tran_info.saleId, weigh_tmp, weigh_total_b);
					}
				}
				else if (tran_info.c_iso_msg_type == isoSale) {//Oil
					memset(weigh_tmp, 0, sizeof(weigh_tmp));
					strcpy(weigh_tmp, volume_total);
					//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
					common_add_amounts_report(tran_info.saleId, weigh_tmp, volume_total);
				}

				strcpy(amttmp_oil, amttotal_oil);
				//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
				common_add_amounts_report(tran_info.amount, amttmp_oil, amttotal_oil);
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

		if (!file_management_seek_in_file(fileManagement, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (b_check) {
		LOG_MARK(LOG_MOD_TERMINAL);
		char s_tmp[32];

		printer_print_line_rev(TR_CP1256("عدم پاسخ از صادر کننده", "Merchant Date & Time Totalreport"));

		sprintf(s_tmp, "%u", n_counter[0]);
		printform_print_amount(TR("جستجو با شماره مرجع", "Reports All Transactions"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[1]);
		printform_print_amount(TR("تعداد کل تراکنشها", "Reports All Sales"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[4]);
		printform_print_amount(TR("مبلغ کل سوخت", "Reports All Oil"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[2]);
		printform_print_amount(TR("تراکنشهای خرید", "Reports All Charges"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[3]);
		printform_print_amount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), s_tmp, 0);
		printform_print_solid_line();

		printform_print_amount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);

		if (n_counter[4] > 0) {
			printform_print_solid_line();
			printform_print_amount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotal_oil, 0);

			if (strlen(volume_total) > 0)
				printform_print_volum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volume_total, 0);
			if (strlen(weigh_total_c) > 0)
				printform_print_volum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weigh_total_c, 0);
			if (strlen(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weigh_total_b, 0);
		}

		printform_print_serialand_version();

		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);

	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}

	LOG_MARK(LOG_MOD_TERMINAL);


Cleanup:
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management_close_file(fileManagement);
	PrnInit();
	return;
}
void terminal_show_transaction_totally_current_date(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* fileManagement;
	int n_counter[5];
	char amttotal[32] = { 0 };
	char amttotal_charge[32] = { 0 };
	char amttotal_bill[32] = { 0 };
	char amttotal_oil[32] = { 0 };
	char volume_total[32] = { 0 };
	char weigh_total_c[32] = { 0 };
	char weigh_total_b[32] = { 0 };
	bool b_check = false;
	Transaction transaction;
	int n_number = 0;
	int ret;
	int b_summary;
	char sz_terminal_id[8 + 1];
	char sz_merchant_id[15 + 1];

	DateTime GregDate;
	DateTime shamsiDate;
	DateTime startTime;
	DateTime endTime;

	transaction.b_secondary_print = false;
	n_number = MAX_FILE_COUNT;

	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	terminal_get_date_time(&GregDate);
	date_time_convert_date_from_gregorian_to_persian(&shamsiDate,&GregDate);
	startTime.hour = atoi("00");
	startTime.minutes = atoi("00");
	endTime.hour = atoi("23");
	endTime.minutes = atoi("59");


	screen_clear();
	if (0 >= (b_summary = terminal_shifts_show_transaction_summary(0, &shamsiDate, &shamsiDate, &startTime, &endTime, 0, sz_terminal_id))) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	fileManagement = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!fileManagement) {
		LOG_MARK(LOG_MOD_TERMINAL);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		file_management_close_file(fileManagement);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//print header
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(transaction.terminalId, sz_terminal_id);
	strcpy(transaction.merchantId, sz_merchant_id);
	printform_PrintReportDateHeader2(&transaction, TR("گزارش سرجمع کل", "Merchant Reporttotally Currentdate"));

	printform_print_current_date_time_legacy();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotal_oil, 0, sizeof(amttotal_oil));
	memset(volume_total, 0, sizeof(volume_total));
	memset(weigh_total_c, 0, sizeof(weigh_total_c));
	memset(weigh_total_b, 0, sizeof(weigh_total_b));
	memset(amttotal_charge, 0, sizeof(amttotal_charge));
	memset(amttotal_bill, 0, sizeof(amttotal_bill));

	while ((ret = pv_merchant_receive_transaction_date_time(fileManagement, &transaction, &shamsiDate, &shamsiDate, &startTime, &endTime)) > 0) {
		if (ret == 2) {
			b_check = true;
			n_counter[0]++;
			switch (transaction.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
				n_counter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(transaction.amount, amttmp, amttotal);
					common_add_amounts_report(transaction.amount, amttmp, amttotal);

				}
				break;
			case isoSale:
			case isoSale:
				n_counter[4]++;
				{
					char amttmp_oil[32] = { 0 };
					char weigh_tmp[32] = { 0 };

					if (transaction.c_iso_msg_type == isoSale) {//Gas 
						if (atoi(transaction.billId) == 1) {//cylinder
							long cal_weight;
							char weigh_tmp2[32];

							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							memset(weigh_tmp2, 0, sizeof(weigh_tmp2));
							strcpy(weigh_tmp, weigh_total_c);
							cal_weight = atol(transaction.saleId) * atol(transaction.payId); //numOfCylinder * KG
							sprintf(weigh_tmp2, "%d", cal_weight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_add_amounts_report(weigh_tmp2, weigh_tmp, weigh_total_c);
						}
						else if (atoi(transaction.billId) == 2) {	 //Bulk
							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							strcpy(weigh_tmp, weigh_total_b);
							//common_AddAmounts(transaction.saleId, weighTmp, weighTotal_B);
							common_add_amounts_report(transaction.saleId, weigh_tmp, weigh_total_b);
						}
					}
					else if (transaction.c_iso_msg_type == isoSale) {//Oil
						memset(weigh_tmp, 0, sizeof(weigh_tmp));
						strcpy(weigh_tmp, volume_total);
						//common_AddAmounts(transaction.saleId, weighTmp, volumeTotal);
						common_add_amounts_report(transaction.saleId, weigh_tmp, volume_total);
					}

					strcpy(amttmp_oil, amttotal_oil);
					//common_AddAmounts(transaction.amount, amttmpOil, amttotalOil);
					common_add_amounts_report(transaction.amount, amttmp_oil, amttotal_oil);
				}
				break;
			case isoNormalCharge:
			case isoDirectCharge:
				n_counter[2]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_charge);
					//common_AddAmounts(transaction.amount, amttmp, amttotal_charge);
					common_add_amounts_report(transaction.amount, amttmp, amttotal_charge);
				}
				break;
			case isoBillPayment:
				n_counter[3]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_bill);
					//common_AddAmounts(transaction.amount, amttmp, amttotal_bill);
					common_add_amounts_report(transaction.amount, amttmp, amttotal_bill);
				}
				break;
			}
		}
		if (--n_number == 0) {
			break;
		}
		if (!file_management_seek_in_file(fileManagement, 0 -((int) sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (b_check) {
		LOG_MARK(LOG_MOD_TERMINAL);
		char s_tmp[32];

		sprintf(s_tmp, "%u", n_counter[0]);
		printform_print_amount(TR("جستجو با شماره مرجع", "Reports All Transactions"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[1]);
		printform_print_amount(TR("تعداد کل تراکنشها", "Reports All Sales"), s_tmp, 0);
		printform_print_amount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[4]);
		printform_print_amount(TR("مبلغ کل سوخت", "Reports All Oil"), s_tmp, 0);
		printform_print_amount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotal_oil, 0);

		if (n_counter[4] > 0) {
			if (strlen(volume_total) > 0)
				printform_print_volum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volume_total, 0);
			if (strlen(weigh_total_c) > 0)
				printform_print_volum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weigh_total_c, 0);
			if (strlen(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weigh_total_b, 0);
		}
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[2]);
		printform_print_amount(TR("تراکنشهای خرید", "Reports All Charges"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل قبض", "Reports All Charge Amounts"), amttotal_charge, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[3]);
		printform_print_amount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), s_tmp, 0);
		printform_print_amount(TR("گزارش شیفتها", "Reports All Bill Amounts"), amttotal_bill, 0);

		printform_print_serialand_version();

		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
	LOG_MARK(LOG_MOD_TERMINAL);
Cleanup:
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management_close_file(fileManagement);
	PrnInit();
	return;
}
void terminal_show_transaction_totally(void) { //in Date Time report
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* pFs;
	int n_counter[5];
	char amttotal[32] = { 0 };
	char amttotal_charge[32] = { 0 };
	char amttotal_bill[32] = { 0 };
	char amttotal_oil[32] = { 0 };
	char volume_total[32] = { 0 };
	char weigh_total_c[32] = { 0 };
	char weigh_total_b[32] = { 0 };
	bool b_check = false;
	Transaction tran_info;
	int n_number = 0;
	int ret;
	int b_summary;

	tran_info.b_secondary_print = false;
	n_number = MAX_FILE_COUNT;

	screen_clear();
	if (0 >= (b_summary = terminal_shifts_show_transaction_summary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 0, reportTerminalID))) {
		return;
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(reportTerminalID));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	//print header
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("لغو توسط کاربر", "Merchant Reporttotally"));
	{
		char s_date_pr[64] = { 0 };
		char s_time_pr[64] = { 0 };
		printer_arabic_set_reverse_mode_printing(1, 1);
		sprintf(s_date_pr, "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(s_date_pr, -1, 0);
		printer_print_line(s_date_pr, 'C');

		sprintf(s_time_pr, "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
		fontManagement_arabic_convertStringToPaxPS(s_time_pr, -1, 0);
		printer_print_line(s_time_pr, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);
	}
	printform_print_current_date_time_legacy();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotal_oil, 0, sizeof(amttotal_oil));
	memset(volume_total, 0, sizeof(volume_total));
	memset(weigh_total_c, 0, sizeof(weigh_total_c));
	memset(weigh_total_b, 0, sizeof(weigh_total_b));
	memset(amttotal_charge, 0, sizeof(amttotal_charge));
	memset(amttotal_bill, 0, sizeof(amttotal_bill));

	while ((ret = pv_merchant_receive_transaction_date_time(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			b_check = true;
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
				n_counter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_add_amounts_report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoSale:
			case isoSale:
				n_counter[4]++;
				{
					char amttmp_oil[32] = { 0 };
					char weigh_tmp[32] = { 0 };

					if (tran_info.c_iso_msg_type == isoSale) {//Gas
						if (atoi(tran_info.billId) == 1) {//cylinder
							long cal_weight;
							char weigh_tmp2[32];

							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							memset(weigh_tmp2, 0, sizeof(weigh_tmp2));
							strcpy(weigh_tmp, weigh_total_c);
							cal_weight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
							sprintf(weigh_tmp2, "%d", cal_weight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_add_amounts_report(weigh_tmp2, weigh_tmp, weigh_total_c);
						}
						else if (atoi(tran_info.billId) == 2) {//Bulk
							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							strcpy(weigh_tmp, weigh_total_b);
							//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
							common_add_amounts_report(tran_info.saleId, weigh_tmp, weigh_total_b);
						}
					}
					else if (tran_info.c_iso_msg_type == isoSale) {//Oil
						memset(weigh_tmp, 0, sizeof(weigh_tmp));
						strcpy(weigh_tmp, volume_total);
						//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
						common_add_amounts_report(tran_info.saleId, weigh_tmp, volume_total);
					}

					strcpy(amttmp_oil, amttotal_oil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_add_amounts_report(tran_info.amount, amttmp_oil, amttotal_oil);
				}
				break;
			case isoNormalCharge:
			case isoDirectCharge:
				n_counter[2]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_charge);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_charge);
					common_add_amounts_report(tran_info.amount, amttmp, amttotal_charge);
				}
				break;
			case isoBillPayment:
				n_counter[3]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_bill);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_bill);
					common_add_amounts_report(tran_info.amount, amttmp, amttotal_bill);
				}
				break;
			}
		}
		if (--n_number == 0)
			break;

		if (!file_management_seek_in_file(pFs, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (b_check) {
		char s_tmp[32];

		sprintf(s_tmp, "%u", n_counter[0]);
		printform_print_amount(TR("جستجو با شماره مرجع", "Reports All Transactions"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[1]);
		printform_print_amount(TR("تعداد کل تراکنشها", "Reports All Sales"), s_tmp, 0);
		printform_print_amount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[4]);
		printform_print_amount(TR("مبلغ کل سوخت", "Reports All Oil"), s_tmp, 0);
		printform_print_amount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotal_oil, 0);

		if (n_counter[4] > 0) {
			if (strlen(volume_total) > 0)
				printform_print_volum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volume_total, 0);
			if (strlen(weigh_total_c) > 0)
				printform_print_volum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weigh_total_c, 0);
			if (strlen(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weigh_total_b, 0);
		}
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[2]);
		printform_print_amount(TR("تراکنشهای خرید", "Reports All Charges"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل قبض", "Reports All Charge Amounts"), amttotal_charge, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[3]);
		printform_print_amount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), s_tmp, 0);
		printform_print_amount(TR("گزارش شیفتها", "Reports All Bill Amounts"), amttotal_bill, 0);

		printform_print_serialand_version();


		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);

	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
	

//Cleanup:
	file_management_close_file(pFs);
	PrnInit();

	return;
}
void terminal_show_transactions_all(bool b_just_print) {
	file_management* pFs;
	int n_counter[5];
	char amttotal[32] = { 0 };
	char amttotal_charge[32] = { 0 };
	char amttotal_bill[32] = { 0 };
	char amttotal_oil[32] = { 0 };
	char volume_total[32] = { 0 };
	char weigh_total_c[32] = { 0 };
	char weigh_total_b[32] = { 0 };
	bool b_check = false;
	 Transaction tran_info;
	int n_number = 0;
	int ret;
	int b_summary;
	char sz_terminal_id[8+1];
	char sz_merchant_id[15+1];

	//for MERCHANT_Current_Shift Function while changing merchant
	if (!terminal_has_business_id()) {
		return;
	}

	tran_info.b_secondary_print = false;
	n_number = MAX_FILE_COUNT;

	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}

	if (!b_just_print) {
		screen_clear();
		if (0 >= (b_summary = terminal_shifts_show_transaction_summary(0, 0, 0, 0, 0, 0, sz_terminal_id))) {
			return;
		}
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//print header
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(tran_info.terminalId, sz_terminal_id);
	strcpy(tran_info.merchantId, sz_merchant_id);
	printform_PrintReportDateHeader2(&tran_info, TR("چاپ تراکنش ها", "Reports Transactions All"));

	printform_print_current_date_time_legacy();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotal_oil, 0, sizeof(amttotal_oil));
	memset(volume_total, 0, sizeof(volume_total));
	memset(weigh_total_c, 0, sizeof(weigh_total_c));
	memset(weigh_total_b, 0, sizeof(weigh_total_b));
	memset(amttotal_charge, 0, sizeof(amttotal_charge));
	memset(amttotal_bill, 0, sizeof(amttotal_bill));

	while ((ret = pv_merchant_receive_transaction2(pFs, &tran_info, 0, 0)) > 0) {
		if (ret == 2) {
			b_check = true;
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
				n_counter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_add_amounts_report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoSale:
			case isoSale:
				n_counter[4]++;
				{
					char amttmp_oil[32] = { 0 };
					char weigh_tmp[32] = { 0 };

					if (tran_info.c_iso_msg_type == isoSale) {//Gas 
						if (atoi(tran_info.billId) == 1) {	//cylinder
							long cal_weight;
							char weigh_tmp2[32];

							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							memset(weigh_tmp2, 0, sizeof(weigh_tmp2));
							strcpy(weigh_tmp, weigh_total_c);
							cal_weight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
							sprintf(weigh_tmp2, "%d", cal_weight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_add_amounts_report(weigh_tmp2, weigh_tmp, weigh_total_c);
						}
						else if (atoi(tran_info.billId) == 2) { //Bulk
							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							strcpy(weigh_tmp, weigh_total_b);
							//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
							common_add_amounts_report(tran_info.saleId, weigh_tmp, weigh_total_b);
						}
					}
					else if (tran_info.c_iso_msg_type == isoSale) {//Oil
						memset(weigh_tmp, 0, sizeof(weigh_tmp));
						strcpy(weigh_tmp, volume_total);
						//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
						common_add_amounts_report(tran_info.saleId, weigh_tmp, volume_total);
					}

					strcpy(amttmp_oil, amttotal_oil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_add_amounts_report(tran_info.amount, amttmp_oil, amttotal_oil);
				}
				break;

			case isoNormalCharge:
			case isoDirectCharge:
				n_counter[2]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_charge);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_charge);
					common_add_amounts_report(tran_info.amount, amttmp, amttotal_charge);
				}
				break;

			case isoBillPayment:
				n_counter[3]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_bill);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_bill);
					common_add_amounts_report(tran_info.amount, amttmp, amttotal_bill);
				}
				break;
			}
		}
		if (--n_number == 0)
			break;

		if (!file_management_seek_in_file(pFs, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (b_check) {
		char s_tmp[32];

		sprintf(s_tmp, "%u", n_counter[0]);
		printform_print_amount(TR("جستجو با شماره مرجع", "Reports All Transactions"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[1]);
		printform_print_amount(TR("تعداد کل تراکنشها", "Reports All Sales"), s_tmp, 0);
		printform_print_amount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[4]);
		printform_print_amount(TR("مبلغ کل سوخت", "Reports All Oil"), s_tmp, 0);
		printform_print_amount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotal_oil, 0);

		if (n_counter[4] > 0) {
			if (strlen(volume_total) > 0)
				printform_print_volum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volume_total, 0);
			if (strlen(weigh_total_c) > 0)
				printform_print_volum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weigh_total_c, 0);
			if (strlen(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weigh_total_b, 0);
		}
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[2]);
		printform_print_amount(TR("تراکنشهای خرید", "Reports All Charges"), s_tmp, 0);
		printform_print_amount(TR("مبلغ کل قبض", "Reports All Charge Amounts"), amttotal_charge, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[3]);
		printform_print_amount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), s_tmp, 0);
		printform_print_amount(TR("گزارش شیفتها", "Reports All Bill Amounts"), amttotal_bill, 0);

		printform_print_serialand_version();

		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);

	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	file_management_close_file(pFs);
	PrnInit();

	return;
}
int terminal_check_transactionby_sale_id(char* szSaleID) {
	file_management* pFs;
	Transaction tran_info;
	char send_buff[1024] = { 0 };  //was 256
	char sz_card_no[17];
	char sn_buff[64];
	int len;
	char key[8 + 1] = "9ps)h#EH";
	char send_data[256] = { 0 };
	char send_data_enc[1024] = { 0 };
	char szid[31] = { 0 };
	char *p = send_buff;
	char saleID[31];
	char sz_terminal_id[9];
	char sz_merchant_id[16];

	memset(saleID, 0, sizeof(saleID));
	memcpy(saleID, szSaleID, 31);

	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return -2;
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}

	while (pv_merchant_receive_transaction2(pFs, &tran_info, 0, 0)) {
		if (strcmp(saleID, tran_info.saleId) == 0) {
			break;
		}

		if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}

	if (strcmp(szSaleID, tran_info.saleId) == 0) {
		if (terminalConfig.external_device == _MI2_ECR_EXT_DEVICE_TYPE_RAHAN) {
			memset(sn_buff, 0, 64);
			strcpy(sn_buff, "0000");
			pal_system_read_sn((uchar*)(sn_buff + 4));
			if (8 != strlen(sn_buff + 4))
				strcpy(sn_buff + 4, "22222222"); //_TEMP_SERIAL_NO

			strncpy(sz_card_no, tran_info.track2, 16);
			sz_card_no[16] = '\0';
			strcpy(szid, tran_info.saleId);
			common_pad_left(szid, 30, '0');
			//common_get

			sprintf(send_data,
				"%06d|%s|%02d|%s|%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d|%s|%s|%s|%s|%s",
				tran_info.trace_number, tran_info.reference_number, tran_info.actionCode,
				sn_buff, tran_info.solarDateTime.year,
				tran_info.solarDateTime.month, tran_info.solarDateTime.day,
				tran_info.gregorianDateTime.hour, tran_info.gregorianDateTime.minutes,
				tran_info.gregorianDateTime.seconds, tran_info.amount, tran_info.merchantId,
				tran_info.terminalId, sz_card_no,
				szid);
			des_encrypt_pf_full(send_data, key, send_data_enc, true);
			len = strlen(send_data_enc);

			memcpy(p, "\x02", 1);
			p += 1;

			memcpy(p, send_data_enc, len);
			p += len;

			DEBUG("SENDDATA LEN");
			DEBUGDWORD(len);

			memcpy(p, "\x04", 1);
		}
		else {
			sprintf(send_buff,
				"\x02%06d|%s|%02d|%s|%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d|%s|%s|%s|%s|%s\x04",
				tran_info.trace_number, tran_info.reference_number, tran_info.actionCode,
				sn_buff, tran_info.solarDateTime.year,
				tran_info.solarDateTime.month, tran_info.solarDateTime.day,
				tran_info.gregorianDateTime.hour, tran_info.gregorianDateTime.minutes,
				tran_info.gregorianDateTime.seconds, tran_info.amount, tran_info.merchantId,
				tran_info.terminalId, sz_card_no,
				szid);
		}
		if (terminalConfig.pc_pos_connection_type == PC_POS_CONNECTION_TYPE_IS_SERIAL) {
			pal_serial_send((unsigned char)terminalConfig.u_ecr_port, (unsigned char*)send_buff, (unsigned short)strlen(send_buff));
		}
		else if (terminalConfig.pc_pos_connection_type == PC_POS_CONNECTION_TYPE_IS_LAN) {
			NetSend(new_socket, &send_buff, strlen(send_buff), 0);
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
	file_management* fileManagement = (file_management*)NULL;
	Transaction transaction = { 0 };
	char buffer[6 + 1];
	int trace_no;
	int i;

	

	if (!ui_get_trace_numberfor_rep(buffer)) {
		return;
	}

	trace_no = atoi(buffer);
	transaction.b_secondary_print = false;

	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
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

		fileManagement = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(p));
		if (!fileManagement) {
			continue;
		}

		if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
			file_management_close_file(fileManagement);
			continue;
		}

		while (pv_merchant_receive_transaction2(fileManagement, &transaction, 0, 0)) {
			if (transaction.trace_number == trace_no) {
				break;
			}
			if (!file_management_seek_in_file(fileManagement, 0 -((int) sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}

		if (transaction.trace_number == trace_no) {
			reciept_paper_print_transaction_again(&transaction);

			file_management_close_file(fileManagement);
			return;
		}
		file_management_close_file(fileManagement);
	}
	screen_clear();
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
	return;
}
void terminal_show_transactionby_reference(void) {
	file_management* fileManagment=(file_management*)NULL;
	Transaction tran_info;
	char buffer[13];
	int i;

	if (!ui_get_rerefence_numberfor_rep(buffer)) {
		return;
	}

	tran_info.b_secondary_print = false;


	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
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
			if (strcmp(tran_info.reference_number, buffer) == 0) {
				break;
			}
			if (!file_management_seek_in_file(fileManagment, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}

		if (strcmp(tran_info.reference_number, buffer) == 0) {
			reciept_paper_print_transaction_again(&tran_info);

			file_management_close_file(fileManagment);
			return;
		}
		file_management_close_file(fileManagment);
	}
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
	return;
}

Transaction* terminal_get_last_transaction_from_file_by_terminal_id(Transaction* outputTransaction, char* inputTerminalId) {
	file_management* fileManagement = (file_management*)NULL;
	Transaction transaction = { 0 };
	if (!(fileManagement = file_management_open_file((char*)terminal_config_get_all_transactions_file_name(inputTerminalId)))) {
		memset(outputTransaction, 0, sizeof(Transaction));
		return (Transaction*)NULL;
	}
	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		memset(outputTransaction, 0, sizeof(Transaction));
		file_management_close_file(fileManagement);
		return (Transaction*)NULL;
	}
	if (pv_merchant_receive_transaction2(fileManagement, &transaction, 0, 0)) {
		memcpy(outputTransaction, &transaction, sizeof(transaction));
		file_management_close_file(fileManagement);
		return outputTransaction;
	}
	file_management_close_file(fileManagement);
	return (Transaction*)NULL;
}
void terminal_show_transaction_last(void) {
	Transaction transaction = { 0 };
	char terminalId[8 + 1];
	char merchantId[15 + 1];
	LOG_MARK(LOG_MOD_TERMINAL);


	if (!ui_get_merchant_id_and_terminal_id_from_user(terminalId, merchantId, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}
	LOG_DBG(LOG_MOD_TERMINAL, "terminalId: %s", terminalId);
	LOG_DBG(LOG_MOD_TERMINAL, "merchantId: %s", merchantId);


	if (terminal_get_last_transaction_from_file_by_terminal_id(&transaction, terminalId)) {
		LOG_MARK(LOG_MOD_TERMINAL);

		transaction_debug(&transaction);
		if (merchant_show_last_transaction_summary(&transaction)) {
			LOG_MARK(LOG_MOD_TERMINAL);
			reciept_paper_print_transaction_again(&transaction);
		}
	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);

		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
	}
	LOG_MARK(LOG_MOD_TERMINAL);

	return;
}
void terminal_show_transactionby_date(void) {
	file_management* pFs;
	int n_counter[5];
	char amttotal[32];
	char amttotal_oil[32] = { 0 };
	char volume_total[32] = { 0 };
	char weigh_total_c[32] = { 0 };
	char weigh_total_b[32] = { 0 };
	bool b_check = false;
	int ret;
	DateTime startDate;
	DateTime endDate;
	 Transaction tran_info;
	int b_summary = 0;
	char sz_terminal_id[9], sz_merchant_id[16];

	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}

	tran_info.b_secondary_print = false;
	if (!ui_get_shamsi_date(&startDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش", "Merchant Reportsartdate")))
		return;
	if (!ui_get_shamsi_date(&endDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از تاریخ", "Merchant Reportenddate")))
		return;

	screen_clear();
	b_summary = terminal_shifts_show_transaction_summary(0, &startDate, &endDate, NULL, NULL, 0, sz_terminal_id);
	if (0 >= b_summary) {
		return;
	}


	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		file_management_close_file(pFs);
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(tran_info.terminalId, sz_terminal_id);
	strcpy(tran_info.merchantId, sz_merchant_id);
	printform_PrintReportDateHeader2(&tran_info, TR("گزارش تا تاریخ", "Merchant Reportdate"));
	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotal_oil, 0, sizeof(amttotal_oil));
	memset(volume_total, 0, sizeof(volume_total));
	memset(weigh_total_c, 0, sizeof(weigh_total_c));
	memset(weigh_total_b, 0, sizeof(weigh_total_b));
	{
		char s_date_pr[64];
		DateTime dt1, dt2;

		sprintf(s_date_pr, "%02d/%02d/%04d - %02d/%02d/%04d", startDate.day, startDate.month, startDate.year, endDate.day, endDate.month, endDate.year);
		printer_arabic_set_reverse_mode_printing(1, 1);
		fontManagement_arabic_convertStringToPaxPS(s_date_pr, -1, 0);
		printer_print_line(s_date_pr, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);

		terminal_get_date_time(&dt1);
		date_time_convert_date_from_gregorian_to_persian(&dt2,&dt1);

		sprintf(s_date_pr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_print_field(TR("را فشار دهید", "Print Current Date"), s_date_pr);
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
			case isoSale:
				n_counter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_add_amounts_report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoSale:
			case isoSale:
				n_counter[4]++;
				{
					char amttmp_oil[32] = { 0 };
					char weigh_tmp[32] = { 0 };

					if (tran_info.c_iso_msg_type == isoSale) {//Gas 
						if (atoi(tran_info.billId) == 1) {	//cylinder
							long cal_weight;
							char weigh_tmp2[32];

							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							memset(weigh_tmp2, 0, sizeof(weigh_tmp2));
							strcpy(weigh_tmp, weigh_total_c);
							cal_weight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
							sprintf(weigh_tmp2, "%d", cal_weight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_add_amounts_report(weigh_tmp2, weigh_tmp, weigh_total_c);
						}
						else if (atoi(tran_info.billId) == 2) {//Bulk
							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							strcpy(weigh_tmp, weigh_total_b);
							//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
							common_add_amounts_report(tran_info.saleId, weigh_tmp, weigh_total_b);
						}
					}
					else if (tran_info.c_iso_msg_type == isoSale) {//Oil
						memset(weigh_tmp, 0, sizeof(weigh_tmp));
						strcpy(weigh_tmp, volume_total);
						//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
						common_add_amounts_report(tran_info.saleId, weigh_tmp, volume_total);
					}

					strcpy(amttmp_oil, amttotal_oil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_add_amounts_report(tran_info.amount, amttmp_oil, amttotal_oil);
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

		if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (b_check) {
		char s_tmp[32];

		printer_print_line_rev(TR_CP1256("عدم پاسخ از صادر کننده", "Merchant Date & Time Totalreport"));

		sprintf(s_tmp, "%u", n_counter[0]);
		printform_print_amount(TR("جستجو با شماره مرجع", "Reports All Transactions"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[1]);
		printform_print_amount(TR("تعداد کل تراکنشها", "Reports All Sales"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[4]);
		printform_print_amount(TR("مبلغ کل سوخت", "Reports All Oil"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[2]);
		printform_print_amount(TR("تراکنشهای خرید", "Reports All Charges"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[3]);
		printform_print_amount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), s_tmp, 0);
		printform_print_solid_line();

		printform_print_amount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);

		if (n_counter[4] > 0) {
			printform_print_solid_line();
			printform_print_amount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotal_oil, 0);

			if (strlen(volume_total) > 0)
				printform_print_volum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volume_total, 0);
			if (strlen(weigh_total_c) > 0)
				printform_print_volum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weigh_total_c, 0);
			if (strlen(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weigh_total_b, 0);
		}

		printer_print_shaparak_logo(0);

		printform_print_force(true, false);
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	file_management_close_file(pFs);
	PrnInit();

	return;
}
void terminal_show_date_time_transaction(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* pFs;
	int n_counter[5];
	char amttotal[32];
	char amttotal_oil[32] = { 0 };
	char volume_total[32] = { 0 };
	char weigh_total_c[32] = { 0 };
	char weigh_total_b[32] = { 0 };
	bool b_check = false;
	int ret;

	 Transaction tran_info;
	int b_summary = 0;
	char tmpp[256] = { 0 };

	tran_info.b_secondary_print = false;

	memset(tmpp, 0, sizeof(tmpp));
	sprintf(tmpp, "%02d%02d---%02d%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);

	screen_clear();
	b_summary = terminal_shifts_show_transaction_summary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 0, reportTerminalID);
	if (0 >= b_summary) {
		return;
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(reportTerminalID));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("بر اساس تاریخ-ساعت", "Merchant Reportdatetime"));

	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotal_oil, 0, sizeof(amttotal_oil));
	memset(volume_total, 0, sizeof(volume_total));
	memset(weigh_total_c, 0, sizeof(weigh_total_c));
	memset(weigh_total_b, 0, sizeof(weigh_total_b));
	{
		char s_date_pr[64] = { 0 };
		char s_time_pr[64] = { 0 };
		printer_arabic_set_reverse_mode_printing(1, 1);
		sprintf(s_date_pr, "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(s_date_pr, -1, 0);
		printer_print_line(s_date_pr, 'C');

		sprintf(s_time_pr, "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
		fontManagement_arabic_convertStringToPaxPS(s_time_pr, -1, 0);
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
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
				n_counter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_add_amounts_report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoSale:
			case isoSale:
				n_counter[4]++;
				{
					char amttmp_oil[32] = { 0 };
					char weigh_tmp[32] = { 0 };

					if (tran_info.c_iso_msg_type == isoSale) {//Gas 
						if (atoi(tran_info.billId) == 1) {	//cylinder
							long cal_weight;
							char weigh_tmp2[32];

							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							memset(weigh_tmp2, 0, sizeof(weigh_tmp2));
							strcpy(weigh_tmp, weigh_total_c);
							cal_weight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
							sprintf(weigh_tmp2, "%d", cal_weight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_add_amounts_report(weigh_tmp2, weigh_tmp, weigh_total_c);
						}
						else if (atoi(tran_info.billId) == 2) {//Bulk
							memset(weigh_tmp, 0, sizeof(weigh_tmp));
							strcpy(weigh_tmp, weigh_total_b);
							//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
							common_add_amounts_report(tran_info.saleId, weigh_tmp, weigh_total_b);
						}
					}
					else if (tran_info.c_iso_msg_type == isoSale) {//Oil
						memset(weigh_tmp, 0, sizeof(weigh_tmp));
						strcpy(weigh_tmp, volume_total);
						//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
						common_add_amounts_report(tran_info.saleId, weigh_tmp, volume_total);
					}

					strcpy(amttmp_oil, amttotal_oil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_add_amounts(tran_info.amount, amttmp_oil, amttotal_oil);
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

		if (!file_management_seek_in_file(pFs, 0 -((int) sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}

	if (b_check) {
		char s_tmp[32];

		printer_print_line_rev(TR_CP1256("عدم پاسخ از صادر کننده", "Merchant Date & Time Totalreport"));

		sprintf(s_tmp, "%u", n_counter[0]);
		printform_print_amount(TR("جستجو با شماره مرجع", "Reports All Transactions"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[1]);
		printform_print_amount(TR("تعداد کل تراکنشها", "Reports All Sales"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[4]);
		printform_print_amount(TR("مبلغ کل سوخت", "Reports All Oil"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[2]);
		printform_print_amount(TR("تراکنشهای خرید", "Reports All Charges"), s_tmp, 0);
		printform_print_solid_line();

		sprintf(s_tmp, "%u", n_counter[3]);
		printform_print_amount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), s_tmp, 0);
		printform_print_solid_line();

		printform_print_amount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);


		if (n_counter[4] > 0) {
			printform_print_solid_line();
			printform_print_amount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotal_oil, 0);

			if (strlen(volume_total) > 0)
				printform_print_volum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volume_total, 0);
			if (strlen(weigh_total_c) > 0)
				printform_print_volum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weigh_total_c, 0);
			if (strlen(weigh_total_b) > 0)
				printform_print_volum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weigh_total_b, 0);
		}

		printform_print_serialand_version();


		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);

	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	file_management_close_file(pFs);
	PrnInit();

	return;
}






// if nNumber = 0 then sDate & eDate is valid
int terminal_show_transaction_summary(int n_number, DateTime* s_date, DateTime* e_date, DateTime* s_time, DateTime* e_time, bool b_only_sale, const char* sz_terminal_id, short n_shift) {
	int n_counter[4];
	char amttotal[32];
	int ret;

	DateTime* startDate = (n_number == 0) ? s_date : 0;
	DateTime* endDate = (n_number == 0) ? e_date : 0;
	DateTime* startTime = (n_number == 0) ? s_time : 0;
	DateTime* endTime = (n_number == 0) ? e_time : 0;
	file_management* pFs;
	Transaction tran_info;

	tran_info.b_secondary_print = false;
	screen_clear();

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));

	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);

		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_receive_transaction2(pFs, &tran_info, 0, 0)) > 0) {
			if (ret == 2) {
				if (tran_info.n_shift == n_shift)
					break;
			}
			file_management_seek_in_file(pFs, -(int)sizeof(Transaction), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.n_shift != n_shift) {
			file_management_close_file(pFs);
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
			return -2;
		}
		memset(&tran_info, 0, sizeof( Transaction));
		file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END);
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(n_counter, 0, sizeof(n_counter));
	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	if (s_time == NULL && e_time == NULL) {
		while ((ret = pv_merchant_receive_transaction2(pFs, &tran_info, startDate, endDate)) > 0) {
			if (ret == 2) {
				if (tran_info.n_shift == n_shift) {
					n_counter[0]++;
					switch (tran_info.c_iso_msg_type) {
					case isoSale:
					case isoSalewID:
					case isoSale:
					case isoSale: //Put back
					case isoSale:
						n_counter[1]++;
						{
							char amttmp[32];
							strcpy(amttmp, amttotal);
							//common_AddAmounts(tran_info.amount, amttmp, amttotal);
							common_add_amounts_report(tran_info.amount, amttmp, amttotal);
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
			if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	else {
		while ((ret = pv_merchant_receive_transaction_date_time(pFs, &tran_info, startDate, endDate, startTime, endTime)) > 0) {
			if (ret == 2) {
				if (tran_info.n_shift == n_shift) {
					n_counter[0]++;
					switch (tran_info.c_iso_msg_type) {
					case isoSale:
					case isoSalewID:
					case isoSale:
					case isoSale: //Put back
					case isoSale:
						n_counter[1]++;
						{
							char amttmp[32];
							strcpy(amttmp, amttotal);
							//common_AddAmounts(tran_info.amount, amttmp, amttotal);
							common_add_amounts_report(tran_info.amount, amttmp, amttotal);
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
			if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	//------------------------------------------------------------------------------------------------------------
	file_management_close_file(pFs);
	//------------------------------------------------------------------------------------------------------------
	if (n_counter[0] > 0) {
		char s_tmp[256];
		char* p = amttotal;
		int n_width, n_height;

		switch (screen_is_color()) {
		case true:
			break;
		case false:
			//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
			if (font_special_device_model()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}


		switch (screen_is_color()) {
		case true:
			n_width = 300;
			break;
		case false:
			ScrGetLcdSize(&n_width, &n_height);
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		//1-sale
		switch (deviceModel) {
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
			char tmp_count[16];

			sprintf(tmp_count, "% 4u", n_counter[1]);
			strcpy(s_tmp, TR_CP1256("خرید", "Purchase"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_count);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_count);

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
			char tmp_count[16];

			sprintf(tmp_count, "% 4u", n_counter[3]);
			strcpy(s_tmp, TR_CP1256("قبض", "Bill"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_count);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_count);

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
			char tmp_count[16];

			sprintf(tmp_count, "% 4u", n_counter[2]);
			strcpy(s_tmp, TR_CP1256("شارژ", "Charge"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_count);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_count);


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
		switch (deviceModel) {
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
			char tmp[32] = { 0 };
			char buffer_amt[32] = { 0 };
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			while (*p == '0') {
				p++;
			}
			strcpy(buffer_amt, ((*p) ? p : "0"));

			common_thousands_group(buffer_amt, tmp);
			if (!screen_is_color() && strlen(buffer_amt) > 9) {
				strcpy(s_tmp, "");
			}
			else {
				strcpy(s_tmp, TR_CP1256("جمع خریدها", "Total Purchases"));
			}
			/* already CP1256 */

			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp);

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
				memset(tmp, 0, sizeof(tmp));

				strcpy(tmp, TR_CP1256("عدم چاپ", "Not Printed"));
				strcpy(s_tmp, TR_CP1256("چاپ", "Printed"));
				/* already CP1256 */
				/* already CP1256 */

				n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
				n_no = screen_arabic_font_get_string_width((uchar*)tmp);
				n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

				while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
					strcat(s_tmp, "\x20");
					n_spaces++;
				}
				strcat(s_tmp, tmp);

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


			if (font_special_device_model()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}
		//------------------------------------------------------------------------------------------------------------
		timer_start(&menuTimer);
		while (!timer_is_timed_out(&menuTimer)) {
			switch (keyboard_get_key()) {
			case KBD_ENTER:
				return 1;
			case KEYALPHA:
				return 2;
			case KBD_CANCEL:
				return 0;
			}
			timer_create_delay(100);
		}
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	return 0;
}
int terminal_shifts_show_transaction_summary(int n_number, DateTime* s_date, DateTime* e_date, DateTime* s_time, DateTime* e_time, bool b_only_sale, const char* sz_terminal_id) {
	file_management* fileManagement = (file_management*)NULL;
	int n_counter[4];
	char amttotal[32];
	int ret;




	DateTime* startDate = (n_number == 0) ? s_date : 0;
	DateTime* endDate = (n_number == 0) ? e_date : 0;
	DateTime* startTime = (n_number == 0) ? s_time : 0;
	DateTime* endTime = (n_number == 0) ? e_time : 0;
	Transaction transaction;
	transaction_reset(&transaction);



	transaction.b_secondary_print = false;
	screen_clear();
	//=============================================================================================================================
	fileManagement = file_management_open_file((char*)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!fileManagement) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	//=============================================================================================================================
	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(fileManagement);

		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	//=============================================================================================================================

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(n_counter, 0, sizeof(n_counter));
	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("پایانه/شیفت/زمان", "Calculating"), NULL, BOTTOM, NULL);
	//=============================================================================================================================
	if (s_time == NULL && e_time == NULL) {
		while ((ret = pv_merchant_receive_transaction2(fileManagement, &transaction, 0, 0)) > 0) {
			if (ret == 2) {
				n_counter[0]++;
				switch (transaction.c_iso_msg_type) {
				case isoSale:
				case isoSalewID:
				case isoSale:
				case isoSale:
				case isoSale: //Put back
				case isoSale:
					//this case has been added by Moslehi for getting report from 0220 successfull (-999)
				case isoSale:
				case isoSale:
				case isoSale:
				case isoSale:
					n_counter[1]++;
					{
						char amttmp[32];
						strcpy(amttmp, amttotal);
						//common_AddAmounts(transaction.amount, amttmp, amttotal);
						common_add_amounts_report(transaction.amount, amttmp, amttotal);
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

			if (!file_management_seek_in_file(fileManagement, 0 - ((int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	else {
		while ((ret = pv_merchant_receive_transaction_date_time(fileManagement, &transaction, startDate, endDate, startTime, endTime)) > 0) {
			if (ret == 2) {
				n_counter[0]++;
				switch (transaction.c_iso_msg_type) {
				case isoSale:
				case isoSalewID:
				case isoSale:
				case isoSale:
				case isoSale: //Put back
				case isoSale:
					//this case has been added by Moslehi for getting report from 0220 successfull (-999)
				case isoSale:
				case isoSale:
				case isoSale:
				case isoSale:
					n_counter[1]++;
					{
						char amttmp[32];
						strcpy(amttmp, amttotal);
						//common_AddAmounts(transaction.amount, amttmp, amttotal);
						common_add_amounts_report(transaction.amount, amttmp, amttotal);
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

			if (!file_management_seek_in_file(fileManagement, 0 - ((int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	file_management_close_file(fileManagement);
	screen_clear();
	//=============================================================================================================================
	if (n_counter[0] > 0) {
		char s_tmp[256];
		char* p = amttotal;
		int n_width;
		int n_height;
		switch (screen_is_color()) {
		case true:
			break;
		case false:
			//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
			if (font_special_device_model()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}

		switch (screen_is_color()) {
		case true:
			n_width = 300;
			break;
		case false:
			ScrGetLcdSize(&n_width, &n_height);
			break;
		}
		//1-sale-------------------------------------------------------------------------------------------------------------------
		switch (deviceModel) {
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
			char tmp_count[16];

			sprintf(tmp_count, "% 4u", n_counter[1]);
			strcpy(s_tmp, TR_CP1256("خرید", "Purchase"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_count);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_count);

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
			char tmp_count[16];

			sprintf(tmp_count, "% 4u", n_counter[3]);
			strcpy(s_tmp, TR_CP1256("قبض", "Bill"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_count);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_count);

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
			char tmp_count[16];

			sprintf(tmp_count, "% 4u", n_counter[2]);
			strcpy(s_tmp, TR_CP1256("شارژ", "Charge"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_count);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_count);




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
		switch (deviceModel) {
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
			char tmp[32] = { 0 };
			char buffer_amt[12] = { 0 };
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			while (*p == '0') p++;
			strcpy(buffer_amt, ((*p) ? p : "0"));
			common_thousands_group(buffer_amt, tmp);
			if(!screen_is_color() && strlen(buffer_amt) > 9){
				strcpy(s_tmp, "");
			}
			else {
			    strcpy(s_tmp, TR_CP1256("جمع خریدها", "Total Purchases"));
			}
			/* already CP1256 */

			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp);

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
			char tmp[16];

			strcpy(tmp, TR_CP1256("عدم چاپ", "Not Printed"));
			strcpy(s_tmp, TR_CP1256("چاپ", "Printed"));
			/* already CP1256 */
			/* already CP1256 */

			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp);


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


			if (font_special_device_model()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		timer_start(&menuTimer);
		while (!timer_is_timed_out(&menuTimer)) {
			switch (keyboard_get_key()) {
			case KBD_ENTER:
				return 1;
			case KEYALPHA:
				return 2;
			case KBD_CANCEL:
				return 0;
			}
			timer_create_delay(100);
		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	return 0;
}

int merchant_show_last_transaction_summary(Transaction* transaction) {//terminal_showLastTransaction(Transaction* transaction)
	char s_tmp[256] = { 0 };
	int n_width;
	int n_height;
	char title[64] = { 0 };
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
		if (font_special_device_model()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
		//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		break;
	}
	//=============================================================================================================================
	screen_is_color() ? 	(n_width = 300) : (ScrGetLcdSize(&n_width, &n_height));	
	//1. Title=====================================================================================================================
	switch (transaction->c_iso_msg_type) {
	case isoNormalCharge:
	case isoDirectCharge:
	{
		switch (deviceModel) {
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
			memset(title, 0, sizeof(title));
			strcpy(title, fontManagement_utf8ToPaxPSRing(transaction->c_iso_msg_type == isoDirectCharge ? TR("رمز تغییر نیافت", "Print Direct Charge Purchase") : TR("نحوه شارژ:   #رمز*141*", "Print Charge Purchase")));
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
			char tmp_value[20] = { 0 };


			if (transaction->c_iso_msg_type == isoDirectCharge) {
				memcpy(tmp_value, transaction->saleId, 11);
				strcpy(s_tmp, TR_CP1256("خرید شارژ مستقیم", "Charge Mobile No"));
			}
			else if (transaction->c_iso_msg_type == isoNormalCharge) {
				memcpy(tmp_value, transaction->serial_code, strlen(transaction->serial_code));
				strcpy(s_tmp, TR_CP1256("رمز شارژ", "Print Charge Serial"));
			}

			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_value);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

			if (transaction->c_iso_msg_type == isoNormalCharge) {

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
				screen_show_string_on_center(line, s_tmp);
			
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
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
	case isoSale:
	{
		strcpy(title, TR_CP1256("مشتری", "Customer Purchase"));
	}
	break;

	case isoSale:
	{
		strcpy(title, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
	}
	break;

	case isoSale:
	case isoSalewID:
	case isoSale:
	case isoSale:
	{
		if (transaction->c_iso_msg_type != isoSale) {
			if (0) {}
			else {
				strcpy(title, fontManagement_utf8ToPaxPSRing(transaction->c_iso_msg_type == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			}
		}
		else {
			strcpy(title, TR_CP1256("عدم ارتباط با مرکز", "Customer Purchase Parmiss"));
		}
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
				char tmp_value[31] = { 0 };

				//TODO: If sale with Id is for Zanjan, saleId must not be displayed
				if (0) {}
				else {
					memcpy(tmp_value, transaction->saleId, strlen(transaction->saleId));
				}

				strcpy(s_tmp, TR_CP1256("خرید با شناسه", "Print Sale ID Number"));

				if (strlen(tmp_value) <= 15) {
					n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
					n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
					n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

					while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
						strcat(s_tmp, "\x20");
						n_spaces++;
					}
					strcat(s_tmp, tmp_value);
					screen_show_string_on_center(line, s_tmp);
				}
				else {
					char temporary1_value[16] = { 0 };
					char temporary2_value[16] = { 0 };

					display_show_text(line, 1, s_tmp);

					strncpy(temporary1_value, tmp_value + 0, 15);
					strncpy(temporary2_value, tmp_value + 15, 15);

					screen_arabic_font_set_align(AR_ALIGN_LEFT);
					screen_arabic_font_display_string_at_coordinate((unsigned char*)temporary1_value, 1 * screen_get_character_width(), (line * screen_get_row_height()) - (screen_get_row_height() / 4));
					screen_arabic_font_display_string_at_coordinate((unsigned char*)temporary2_value, 1 * screen_get_character_width(), (line * screen_get_row_height()) + (screen_get_row_height() / 4));
					screen_arabic_font_set_align(AR_ALIGN_RIGHT);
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
		strcpy(title, TR_CP1256("همراه اول", "Customer Bill Payment"));
		screen_show_string_on_center(line, title);
		line++;

		//bill id			
		switch (screen_is_color()) {
		case true:
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			char tmp_value[16] = { 0 };

			memcpy(tmp_value, transaction->billId, strlen(transaction->billId));
			strcpy(s_tmp, TR_CP1256("شماره خطا", "Print Billid"));
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_value);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);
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
			char tmp_value[16] = { 0 };

			memcpy(tmp_value, transaction->payId, strlen(transaction->payId));
			strcpy(s_tmp, TR_CP1256("شماره تلفن پشتیبانی", "Print Billamount"));
			int n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			int n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			int n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}
	}
	break;

	case isoSale:
	case isoSale:
		strcpy(title, TR_CP1256("مشتری", "Customer Purchase"));
		screen_show_string_on_center(line, title);
		line++;
		break;

	case isoSale:		
		strcpy(title, TR_CP1256("ارتباط با مرکز مقدور نمیباشد", "Purchase With Emv"));
		screen_show_string_on_center(line, title);
		line++;
		break;
	}
	//3.auditNumber================================================================================================================
	switch (transaction->c_iso_msg_type) {
	case isoBillPayment:
	default:
	{
		switch (deviceModel) {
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
			char tmp_value[16] = { 0 };

			sprintf(tmp_value, "%d", transaction->trace_number);
			strcpy(s_tmp, TR_CP1256("ش پیگیری", "Trace No"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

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
	//			strcpy(sTmp, TR_CP1256("ش پیگیری", "Trace No"));
	//			/* already CP1256 */
	//			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
	//			nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
	//			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");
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
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:

		switch (screen_is_color()) {
		case true:
		{
			int n_yes;
			int n_no;
			int n_space;
			int n_spaces = 0;
			char tmp_value[32] = { 0 };
			char sz_temp[17] = { 0 };
			char sz_temp2[256] = { 0 };

			if (transaction->c_iso_msg_type == isoSale) {
				
				strncat(tmp_value, transaction_kahroba_get_last4_digits_of_pan(transaction), 4);
				strcat(tmp_value, "**");
				strncat(tmp_value, transaction_kahroba_get_bin(transaction), 6);
				strcpy(sz_temp2, card_get_issuer_bank_name_cp1256(transaction_kahroba_get_bin(transaction)));
			}
			else {
				strncat(tmp_value, transaction->track2 + 12, 4);
				strcat(tmp_value, "**");
				strncat(tmp_value, transaction->track2, 6);
				strcpy(sz_temp2, card_get_issuer_bank_name_cp1256(transaction->track2));
			}

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));



			n_yes = screen_arabic_font_get_string_width((unsigned char*)sz_temp2);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(sz_temp2, "\x20");
				n_spaces++;
			}

			strcat(sz_temp2, tmp_value);
			screen_show_string_on_center(line, sz_temp2);
			line++;
		
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
		break;
		case false:
			break;
		}
		break;
	}
	//6.Amount=====================================================================================================================
	switch (deviceModel) {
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
		char tmp_value[16] = { 0 };
		char sz_temp[25] = { 0 };
		char sz_thousands_number[40] = { 0 };

		char* p = transaction->amount;
		while (*p == '0') p++;
		strcpy(sz_temp, *p ? p : "0");

		common_thousands_group(sz_temp, sz_thousands_number);
		strcpy(tmp_value, sz_thousands_number);
		if (!screen_is_color() && strlen(sz_temp) > 9) {
			strcpy(s_tmp, "");
		}
		else {
			strcpy(s_tmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
		}
		
		n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
		n_no = screen_arabic_font_get_string_width((uchar*)tmp_value);
		n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			strcat(s_tmp, "\x20");
			n_spaces++;
		}
		strcat(s_tmp, tmp_value);

		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	break;
	}
	//7.yes or no==================================================================================================================
	{
		int n_yes, n_no, n_space;
		int n_spaces = 0;
		char tmp[16];

		strcpy(tmp, TR_CP1256("عدم چاپ", "Not Printed"));
		strcpy(s_tmp, TR_CP1256("چاپ", "Printed"));
		/* already CP1256 */
		/* already CP1256 */

		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			strcat(s_tmp, "\x20");
			n_spaces++;
		}
		strcat(s_tmp, tmp);

		switch (screen_is_color()) {
		case true:
			screen_show_string_on_center(4, s_tmp);
			break;
		case false:
			screen_show_string_on_center(3, s_tmp);

			if (font_special_device_model()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}
	}
	//=============================================================================================================================
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
	}
	//=============================================================================================================================
	return ret;
}
int merchant_show_last_transaction_summary_and_get_confirm(Transaction* pTranInfo) {
	char s_tmp[256] = { 0 };
	int n_width;
	int n_height;
	char title[64] = { 0 };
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

		if (font_special_device_model()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
		//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		break;
	}
	switch (screen_is_color()) {
	case true:
		n_width = 300;
		break;
	case false:
		ScrGetLcdSize(&n_width, &n_height);
		break;
	}
	//1. Title---------------------------------------------------------------------------------------------------------------------
	switch (pTranInfo->c_iso_msg_type) {
	case isoNormalCharge:
	case isoDirectCharge:
	{
		//Title
		switch (deviceModel) {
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
			memset(title, 0, sizeof(title));
			strcpy(title, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoDirectCharge ? TR("رمز تغییر نیافت", "Print Direct Charge Purchase") : TR("نحوه شارژ:   #رمز*141*", "Print Charge Purchase")));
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
			char tmp_value[20] = { 0 };


			if (pTranInfo->c_iso_msg_type == isoDirectCharge) {
				memcpy(tmp_value, pTranInfo->saleId, 11);
				strcpy(s_tmp, TR_CP1256("خرید شارژ مستقیم", "Charge Mobile No"));
			}
			else if (pTranInfo->c_iso_msg_type == isoNormalCharge) {
				memcpy(tmp_value, pTranInfo->serial_code, strlen(pTranInfo->serial_code));
				strcpy(s_tmp, TR_CP1256("رمز شارژ", "Print Charge Serial"));
			}

			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_value);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

			if (pTranInfo->c_iso_msg_type == isoNormalCharge) {

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
				screen_show_string_on_center(line, s_tmp);

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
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
	case isoSale:
	{
		strcpy(title, TR_CP1256("مشتری", "Customer Purchase"));
	}
	break;

	case isoSale:
	case isoSalewID:
	case isoSale:

	case isoBillPayment:
	{
		strcpy(title, TR_CP1256("همراه اول", "Customer Bill Payment"));
		screen_show_string_on_center(line, title);
		line++;

		//bill id			
		switch (screen_is_color()) {
		case true:
		{
			int n_yes, n_no, n_space;
			int n_spaces = 0;
			char tmp_value[16] = { 0 };

			memcpy(tmp_value, pTranInfo->billId, strlen(pTranInfo->billId));
			strcpy(s_tmp, TR_CP1256("شماره خطا", "Print Billid"));
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_value);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);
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
			char tmp_value[16] = { 0 };

			memcpy(tmp_value, pTranInfo->payId, strlen(pTranInfo->payId));
			strcpy(s_tmp, TR_CP1256("شماره تلفن پشتیبانی", "Print Billamount"));
			n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_value);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);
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
				switch (deviceModel) {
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
					char tmp_value[16] = { 0 };

					sprintf(tmp_value, "%d", pTranInfo->trace_number);
					strcpy(s_tmp, TR_CP1256("ش پیگیری", "Trace No"));
					/* already CP1256 */
					n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
					n_no = screen_arabic_font_get_string_width((uchar*)tmp_value);
					n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

					while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
						strcat(s_tmp, "\x20");
						n_spaces++;
					}
					strcat(s_tmp, tmp_value);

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
			char tmp_value[32] = { 0 };
			char sz_temp[17] = { 0 };
			char sz_temp2[256] = { 0 };


			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
			strncat(tmp_value, pTranInfo->track2 + 12, 4);
			strcat(tmp_value, "**");
			strncat(tmp_value, pTranInfo->track2, 6);

			strcpy(sz_temp2, card_get_issuer_bank_name_cp1256(pTranInfo->track2));

			n_yes = screen_arabic_font_get_string_width((uchar*)sz_temp2);
			n_no = screen_arabic_font_get_string_width((uchar*)tmp_value);
			n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

			while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
				strcat(sz_temp2, "\x20");
				n_spaces++;
			}

			strcat(sz_temp2, tmp_value);
			screen_show_string_on_center(line, sz_temp2);
			line++;
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));

		}
		break;
		case false:
			break;
		}
	}
	//6.Amount---------------------------------------------------------------------------------------------------------------------
	switch (deviceModel) {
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
		char tmp_value[16] = { 0 };
		char sz_temp[25] = { 0 };
		char sz_thousands_number[40] = { 0 };

		char* p = pTranInfo->amount;
		while (*p == '0') p++;
		strcpy(sz_temp, *p ? p : "0");

		common_thousands_group(sz_temp, sz_thousands_number);
		strcpy(tmp_value, sz_thousands_number);
		if (!screen_is_color() && strlen(sz_temp) > 9) {
			strcpy(s_tmp, "");
		}
		else {
			strcpy(s_tmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
		}
		n_yes = screen_arabic_font_get_string_width((unsigned char *)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char *)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char *)"\x20");

		while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
			strcat(s_tmp, "\x20");
			n_spaces++;
		}
		strcat(s_tmp, tmp_value);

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
		char tmp[16];

		strcpy(tmp, TR_CP1256("عدم تایید", "Not Verified"));
		strcpy(s_tmp,     TR_CP1256("تایید", "Verified"));
		/* already CP1256 */
		/* already CP1256 */

		n_yes = screen_arabic_font_get_string_width((uchar*)s_tmp);
		n_no = screen_arabic_font_get_string_width((uchar*)tmp);
		n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

		while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
			strcat(s_tmp, "\x20");
			n_spaces++;
		}
		strcat(s_tmp, tmp);

		switch (screen_is_color()) {
		case true:
			screen_show_string_on_center(4, s_tmp);
			break;
		case false:
			screen_show_string_on_center(3, s_tmp);
		
			if (font_special_device_model()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	timer_start(&menuTimer);
	//-----------------------------------------------------------------------------------------------------------------------------
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return 1;
		case KBD_CANCEL:
			return 0;
		}
	}
	return ret;
}
void merchant_show_transaction_column(unsigned char b_by_ref) {
	LOG_DBG(LOG_MOD_TERMINAL, "bByRef: %d", b_by_ref);
	file_management* pFs;
	int n_counter[5];
	char amttotal[32];
	char amttotal_oil[32] = { 0 };
	bool b_check = false;
	int ret;
	 Transaction tran_info;
	char sz_last_date[9] = { 0 };
	int b_summary;

	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	//strcpy(amttotalOil, "000000000000");
	memset(amttotal_oil, 0, sizeof(amttotal_oil));

	tran_info.b_secondary_print = false;
	screen_clear();
	if (0 >= (b_summary = terminal_shifts_show_transaction_summary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 1, reportTerminalID))) {
		return;
	}

	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(reportTerminalID));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	if (!b_by_ref) {
		printform_PrintReportDateHeader2(&tran_info, TR("تایید میشود", "Print Summary Report Header"));
	}
	else {
		printform_PrintReportDateHeader2(&tran_info, TR("ارتباط برقرار نمی باشد", "Print Summary Report Header Ref"));
	}
	{
		DateTime dt1;
		DateTime dt2;
		char s_date_pr[64] = { 0 };
		char s_time_pr[64] = { 0 };
		printer_arabic_set_reverse_mode_printing(1, 1);
		sprintf(s_date_pr, "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(s_date_pr, -1, 0);
		printer_print_line(s_date_pr, 'C');

		sprintf(s_time_pr, "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
		fontManagement_arabic_convertStringToPaxPS(s_time_pr, -1, 0);
		printer_print_line(s_time_pr, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);

		terminal_get_date_time(&dt1);
		date_time_convert_date_from_gregorian_to_persian(&dt2,&dt1);

		sprintf(s_date_pr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_print_field(TR("را فشار دهید", "Print Current Date"), s_date_pr);
	}

	while ((ret = pv_merchant_receive_transaction_date_time(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSalewID:
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
				if (false == b_check && b_summary == 0x01) {
					if (b_by_ref)
						printform_print_trans_col_reference(0);
					else
						printform_print_trans_col(0);
				}
				b_check = true;
				if (b_summary == 0x01) {
					char sz_date[9];
					date_time_convert_date_to_string(&tran_info.gregorianDateTime, sz_date);
					if ((*sz_last_date == '\0') || (strcmp(sz_date, sz_last_date) != 0)) {
						char s_date_pr[64];
						DateTime dt;
						date_time_convert_date_from_gregorian_to_persian(&dt, &tran_info.gregorianDateTime);

						sprintf(s_date_pr, "%02d/%02d/%04d", dt.day, dt.month, dt.year);
						fontManagement_arabic_convertStringToPaxPS(s_date_pr, -1, 0);
						printer_arabic_set_reverse_mode_printing(1, 1);
						printer_print_line(s_date_pr, 'C');
						printer_arabic_set_reverse_mode_printing(0, 0);
					}
					strcpy(sz_last_date, sz_date);
				}
				if (b_summary == 0x01) {
					if (b_by_ref)
						printform_print_trans_col_reference(&tran_info);
					else
						printform_print_trans_col(&tran_info);
				}
				n_counter[0]++;
				if (tran_info.c_iso_msg_type == isoSale || tran_info.c_iso_msg_type == isoSale) {
					char amttemp_oil[32];
					n_counter[4]++;
					strcpy(amttemp_oil, amttotal_oil);
					//common_AddAmounts(tran_info.amount, amttempOil, amttotalOil);
					common_add_amounts_report(tran_info.amount, amttemp_oil, amttotal_oil);
				}
				else {
					char amttemp[32];
					n_counter[1]++;
					strcpy(amttemp, amttotal);
					//common_AddAmounts(tran_info.amount, amttemp, amttotal);
					common_add_amounts_report(tran_info.amount, amttemp, amttotal);
				}
				break;
			}
		}

		if (!file_management_seek_in_file(pFs, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

		if (b_check && (n_counter[0] % 20 == 0) && (b_summary == 0x01)) {
			if (!printform_print_force(false, false))
				break;
		}
	}
	if (b_check) {
		char s_tmp[32];
		sprintf(s_tmp, "%u", n_counter[1]);
		printform_print_amount(TR("تعداد کل تراکنشها", "Reports All Sales"), s_tmp, 0);
		printform_print_amount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);

		if (n_counter[4] > 0) {
			printform_print_solid_line();
			sprintf(s_tmp, "%u", n_counter[4]);
			printform_print_amount(TR("مبلغ کل سوخت", "Reports All Oil"), s_tmp, 0);
			printform_print_amount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotal_oil, 0);
		}

		printform_print_serialand_version();


		printer_print_shaparak_logo(0);
		printform_print_force(true, false);

		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
Cleanup:
	file_management_close_file(pFs);
	PrnInit();
	return;
}
int pv_find_transaction_refound(int n_factor_number, DateTime* dtDate,  Transaction* result) {
	int b_ret = 0;
	file_management* fs = file_management_open_file(terminal_config_get_main_all_transactions_file_name());
	if (fs) {
		while (file_management_read_from_file(fs, result, sizeof( Transaction)) == sizeof( Transaction)) {
			if (pv_check_transaction(result, dtDate, n_factor_number)) {
				if (result->message_type_id == 400) {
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
	Transaction tran_info;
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

