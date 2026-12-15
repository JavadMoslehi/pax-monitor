#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_storage.h"
#include "app/terminal/terminal.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/monitor/pal_system.h"
#include "pal/monitor/pal_serial.h"
#include "pal/monitor/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "app/protocol/monitor_ecd_bridge.h"

void merchant_change_shift(void) {
	hps_vec_storage(n_counter, int, 5);
	hps_cstr_field(amttotal, 31);
	hps_cstr_define(amttotal_oil, 31);
	bool b_check = false;
	file_management* storage_file;
	 transaction_t tran_info;
	int ret;
	bool b_prn = true;
	int n_number = 0;
	MAX_FILE_COUNT/*ui_GetNumberofReport(false)*/;
	hps_cstr_define(sz_last_date, 8);
	int b_summary;
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);
	short n_shift;
	//send reverasal 
	if (terminal_has_pending_transactions()) {
		terminal_send_the_remaining_transaction(false);
		screen_icon_set(SCREEN_ICON_LOCK, terminal_has_pending_transactions() ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
	}
	if (terminal_config_get_shift_status() == false) {
		ui_show_shift_not_active();
		screen_clear();
		return ;
	
	}
	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}
	if (!cust_check_shift_limit(terminal_id_text)) {
		return;
	}

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0) {
	//	merchant_LoadCurrentShift(szTerminalID);
	//}
	n_shift = terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number;

	if (0 >= (b_summary = terminal_show_transaction_summary(n_number, 0, 0, 0, 0, 1, terminal_id_text, n_shift))) {
		if (b_summary <= 0) {
			if (!ui_show_dialog(DIALOG_CANCEL_OK, 1, TR("شیفت تغییر کند؟", "Change shift?"))) {
				return;
			}
		}

		if (merchant_add_new_shift(terminal_id_text))
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("شیفت تغییر کرد", "Shift changed"));
		return;
	}
	tran_info.receipt.secondary_print = false;
	//fileManagement = fileManagement_openFile(BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS);
	storage_file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!storage_file) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}

	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(storage_file);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}

	//Check if the shift has any transaction
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_receive_transaction2(storage_file, &tran_info, 0, 0)) > 0) {
			if (ret == 2)
			{
				if (tran_info.receipt.shift_number == n_shift)
					break;
			}
			file_management_seek_in_file(storage_file, -(int)transaction_storage_size(), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.receipt.shift_number != n_shift) {
			file_management_close_file(storage_file);
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
			return;
		}
		hps_memset(&tran_info, 0, sizeof(transaction_t));
		file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END);
	}

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال چاپ تراکنش ها", "Printing transactions"));

	//memset(nCounter, 0, sizeof(int) * 4);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(tran_info.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(tran_info.merchant_id, merchant_id_text);
	printform_print_report_date_header2_1(&tran_info, TR("گزارش تغییر شیفت", "Shift change report"));
	printform_print_current_date_time_legacy();
	{
		hps_cstr_field(buffer, 31);
		hps_cstr_define(user, 31);
		hps_datetime_t dt;
		hps_cstr_field(time_text, 63);
		hps_cstr_field(date_text, 63);

		hps_cstr_format(buffer, sizeof(buffer), "%s %u", TR("شماره شیفت:", "Shift Number:"), n_shift);

		printer_print_line(buffer, 'C');


		hps_cstr_format(time_text, sizeof(time_text), "%2.2d:%2.2d", terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime.hour, terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime.minute);
		date_time_convert_date_from_gregorian_to_persian(&dt, &terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime);
		hps_cstr_format(date_text, sizeof(date_text), "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

		hps_cstr_copy(buffer, sizeof(buffer), time_text);
		hps_cstr_append(buffer, sizeof(buffer), "\x20\x20\x20");
		hps_cstr_append(buffer, sizeof(buffer), date_text);

		printform_print_field(TR("شروع", "Start"), buffer);
	}


	//strcpy(amttotal, "000000000000");
	hps_zero_obj(amttotal);
	while ((ret = pv_merchant_receive_transaction2(storage_file, &tran_info, 0, 0)) > 0) {
		if (tran_info.receipt.shift_number == n_shift) {
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
				if (false == b_check) {
					b_check = true;
				}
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
			if (n_counter[0] >= n_number)
				break;
		}
		if (!file_management_seek_in_file(storage_file, (int)((int)0 - (int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
		if (b_check && (n_counter[0] % 20 == 0) && (b_summary == 0x01)) {
			if (!printform_print_force(false, false))
				break;
		}
	}
	file_management_close_file(storage_file);
	{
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
		}

		printer_print_shaparak_logo(0);
		if (b_prn = printform_print_force(true, false)) {

		}
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}

	if (n_counter[0] > 0) {
		if (!ui_show_dialog(DIALOG_CANCEL_OK, 1, TR("شیفت تغییر کند؟", "Change shift?"))) {
			return;
		}
	}

	if (merchant_add_new_shift(terminal_id_text))
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("شیفت تغییر کرد", "Shift changed"));
}
void merchant_reset_current_shift_report(void) {
	hps_vec_storage(n_counter, int, 5);
	hps_cstr_field(amttotal, 31);
	hps_cstr_define(amttotal_oil, 31);
	bool b_check = false;
	file_management* storage_file;
	transaction_t tran_info;
	int ret;
	bool b_prn = true;
	int n_number = 0;
	 MAX_FILE_COUNT/*ui_GetNumberofReport(false)*/;
	hps_cstr_define(sz_last_date, 8);
	int b_summary;
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);
	short n_shift;

	if (terminal_config_get_shift_status() == false) {
		ui_show_shift_not_active();
		screen_clear();
		return ;

	}
	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}

	//send reverasal 
	if (terminal_has_pending_transactions()) {
		terminal_send_the_remaining_transaction(false);
		screen_icon_set(SCREEN_ICON_LOCK, terminal_has_pending_transactions() ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
	}

	//if (0 == terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber)
	//	merchant_LoadCurrentShift(szTerminalID);
	n_shift = terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number;

	if (0 >= (b_summary = terminal_show_transaction_summary(n_number, 0, 0, 0, 0, 1, terminal_id_text, n_shift))) {


		if (b_summary < 0) { //No Transaction Found
			if (!ui_show_dialog(DIALOG_CANCEL_OK, 1, TR("شیفت بازنشانی شود؟", "Reset shift?"))) {
				return;
			}
		}
		else if (b_summary == 0) { //cancel Print
			if (!ui_show_dialog(DIALOG_CANCEL_OK, 3, TR("بازنشانی شیفت جاری", "Reset current shift"), TR("تراکنش های شیفت جاری", "Transactions in this shift"), TR("حذف می شوند", "Will be deleted"))) {
				return;
			}
			goto Reset;
		}
	}

	tran_info.receipt.secondary_print = false;
	storage_file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));

	if (!storage_file) {


		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}

	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(storage_file);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}

	//Check if the shift has any transaction
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_receive_transaction2(storage_file, &tran_info, 0, 0)) > 0) {
			if (ret == 2) {
				if (tran_info.receipt.shift_number == n_shift)
					break;
			}
			file_management_seek_in_file(storage_file, -(int)transaction_storage_size(), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.receipt.shift_number != n_shift) {
			file_management_close_file(storage_file);
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
			return;
		}
		hps_memset(&tran_info, 0, sizeof( transaction_t));
		file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END);
	}

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال چاپ تراکنش ها", "Printing transactions"));

	//memset(nCounter, 0, sizeof(int) * 4);
	hps_zero_obj(n_counter);
	hps_cstr_copy_unbounded(tran_info.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(tran_info.merchant_id, merchant_id_text);
	printform_print_report_date_header2_1(&tran_info, TR("گزارش تغییر شیفت", "Shift change report"));
	printform_print_current_date_time_legacy();
	{
		hps_cstr_field(buffer, 31);
		hps_cstr_define(user, 31);
		hps_datetime_t dt;
		hps_cstr_field(time_text, 63);
		hps_cstr_field(date_text, 63);

		hps_cstr_format(buffer, sizeof(buffer), "%s %u", TR("شماره شیفت:", "Shift Number:"), n_shift);

		printer_print_line(buffer, 'C');

		hps_cstr_format(time_text, sizeof(time_text), "%2.2d:%2.2d", terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime.hour, terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime.minute);
		date_time_convert_date_from_gregorian_to_persian(&dt,&terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime);
		hps_cstr_format_unbounded(date_text, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

		hps_cstr_copy(buffer, sizeof(buffer), time_text);
		hps_cstr_append(buffer, sizeof(buffer), "\x20\x20\x20");
		hps_cstr_append(buffer, sizeof(buffer), date_text);

		printform_print_field(TR("شروع", "Start"), buffer);
	}


	//strcpy(amttotal, "000000000000");
	hps_zero_obj(amttotal);
	while ((ret = pv_merchant_receive_transaction2(storage_file, &tran_info, 0, 0)) > 0) {
		if (tran_info.receipt.shift_number == n_shift) {
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
				if (false == b_check) {
					b_check = true;
				}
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
			if (n_counter[0] >= n_number)
				break;
		}
		if (!file_management_seek_in_file(storage_file, (int)((int)0 - (int)transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
		if (b_check && (n_counter[0] % 20 == 0) && (b_summary == 0x01)) {
			if (!printform_print_force(false, false))
				break;
		}
	}
	file_management_close_file(storage_file);
	{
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
		}

		printer_print_shaparak_logo(0);
		if (b_prn = printform_print_force(true, false)) {
		}
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}

	if (n_counter[0] > 0) {
		if (!ui_show_dialog(DIALOG_CANCEL_OK, 3, TR("بازنشانی شیفت جاری", "Reset current shift"), TR("تراکنش های شیفت جاری", "Transactions in this shift"), TR("حذف می شوند", "Will be deleted"))) {
			return;
		}
	}
Reset:
	if (merchant_reset_current_shift(terminal_id_text)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("بازنشانی شیفت جاری", "Current shift reset"), TR("انجام شد", "Completed"));
	}
}
//==================================================================================================
#include "app/protocol/tms.h"
//main function

int pv_merchant_receive_shift_all_users(file_management* fs,   terminal_shift_t* shift, hps_datetime_t* s_date, hps_datetime_t* e_date,  terminal_shift_t* Currshift){
	int b_ret = 0;
    int nsize_fs = 0;
    hps_cstr_define(sdate, 8);
    hps_cstr_define(edate, 8);
    hps_cstr_define(start_date_text, 8);
    hps_cstr_define(end_date_text, 8);
    int n_lenght_tran = 0;

    n_lenght_tran = sizeof(terminal_shift_t);
    if (fs) {
		if (!file_management_seek_in_file(fs, -n_lenght_tran, FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
        nsize_fs = file_management_read_from_file(fs, shift, n_lenght_tran);
        if (nsize_fs == n_lenght_tran) {
			b_ret = 1;
            if (s_date == NULL && e_date == NULL){
                b_ret = 2;
            } else {
				hps_datetime_t dt1;
				hps_datetime_t dt2;
				hps_zero_obj(dt1);
				hps_zero_obj(dt2);
				hps_zero_obj(edate);
				hps_zero_obj(sdate);
				hps_memset(end_date_text , 0 , sizeof(end_date_text));
				hps_zero_obj(start_date_text);
				date_time_convert_date_from_gregorian_to_persian(&dt1,&shift->startGregorianDateTime);
				date_time_convert_date_from_gregorian_to_persian(&dt2,&shift->endGregorianDateTime);
				date_time_convert_date_to_string(&dt1, start_date_text);
				date_time_convert_date_to_string(&dt2, end_date_text);
				date_time_convert_date_to_string(s_date, sdate);
				date_time_convert_date_to_string(e_date, edate);

                if (shift->shift_number != Currshift->shift_number) {
                	if (hps_cstr_compare_n(end_date_text, sdate, 8) >= 0 && hps_cstr_compare_n(edate, start_date_text, 8) >= 0){
                  		b_ret = 2;
                  	}
                } else {
					hps_cstr_field(____________________sz_temp, 4);												
					hps_cstr_format(____________________sz_temp, sizeof(____________________sz_temp),"%d",__LINE__);		

                	if (hps_cstr_compare_n(edate, start_date_text, 8) >= 0){
                  		b_ret = 2;
                  	}
                }

            }
        }
    }
	return b_ret;

}
int pv_merchant_receive_shift_one_shift(file_management* fs, terminal_shift_t* shift, char * i_shift_id) {
	int b_ret = 0;
	int nsize_fs;
	int n_lenght_tran, shiftID;



	shiftID = hps_cstr_to_int(i_shift_id);

	n_lenght_tran = sizeof(terminal_shift_t);
	if (fs) {
		if (!file_management_seek_in_file(fs, -n_lenght_tran, FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		nsize_fs = file_management_read_from_file(fs, shift, n_lenght_tran);
		LOG_DBG(LOG_MOD_TERMINAL, "shift_size%d", (int)(sizeof(shift)));
		LOG_DBG(LOG_MOD_TERMINAL, "shift_num%d", (int)(shift->shift_number));
		LOG_DBG(LOG_MOD_TERMINAL, "shiftID%d", (int)(shiftID));
		if (nsize_fs == n_lenght_tran) {
			b_ret = 1;
			if (shiftID == (int)shift->shift_number) {
				LOG_DBG(LOG_MOD_TERMINAL, "here%d", (int)(""));
				b_ret = 2;
			}
		}
	}
	return b_ret;
}
void merchant_show_shiftsby_date(void) {
	int n_counter;
	hps_cstr_field(amttotal, 12);
	bool b_check = false;
	int ret;
	hps_datetime_t startDate;
	hps_datetime_t endDate;
	file_management* pFs;
	terminal_shift_t Shift_info;
	hps_cstr_define(shift_user, 10);
	hps_cstr_define(sdate, 8);
	hps_cstr_define(edate, 8);
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);
	 transaction_t tran_info;

	 if (!terminal_check_shift()) {
		 ui_show_terminal_has_no_shift();
		 return;
	 }

	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}

	//if ((terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber) == 0) {
	//	merchant_LoadCurrentShift(szTerminalID);
	//}

	if (!ui_get_shamsi_date(&startDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از تاریخ", "Report start date")))
		return;

	if (!ui_get_shamsi_date(&endDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش تا تاریخ", "Report end date")))
		return;

	date_time_convert_date_to_string(&startDate, sdate);
	date_time_convert_date_to_string(&endDate, edate);
	if (hps_cstr_compare_n(sdate, edate, 8) > 0) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("تاریخ نامعتبر است", "Invalid date"));
		return;
	}

	pFs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
	if (!pFs) {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_1");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
		return;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_2");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
		return;
	}
	n_counter = 0;
	hps_cstr_copy_unbounded(tran_info.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(tran_info.merchant_id, merchant_id_text);
	printform_print_report_date_header2_1(&tran_info, TR("گزارش شیفت", "Shift report"));
	{
		hps_cstr_field(s_date_pr, 63);
		hps_cstr_define(printed_user, 63);
		hps_datetime_t dt1, dt2;

		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d - %02d/%02d/%04d", startDate.day, startDate.month, startDate.year, endDate.day, endDate.month, endDate.year);
		font_convert_legacy_text(s_date_pr, -1, false);
		printer_print_line(s_date_pr, 'C');

		terminal_get_date_time(&dt1);
		date_time_convert_date_from_gregorian_to_persian(&dt2,&dt1);

		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_print_field(TR("تاریخ چاپ", "Print date"), s_date_pr);
	}
	hps_cstr_copy(amttotal, sizeof(amttotal), "000000000000");
	while ((ret = pv_merchant_receive_shift_all_users(pFs, &Shift_info, &startDate, &endDate, terminal_config_get_merchant_current_shift(terminal_id_text))) > 0) {
		if (ret == 2) {
			b_check = true;
			printform_print_shift(&Shift_info, terminal_config_get_merchant_current_shift(terminal_id_text));
			n_counter++;
			if (!printform_print_force(false, false))
				break;
		}
		if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (b_check) {
		hps_cstr_field(s_tmp, 12);
		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter);
		printform_print_amount(TR("همه شیفت ها", "All shifts"), s_tmp, 0);

		printer_print_shaparak_logo(0);

		printform_print_force(true, false);
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
		// uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_3");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}
	printer_initialize();
	file_management_close_file(pFs);
}
void merchant_show_shiftsby_number(int flag, const char* szTerminal, const char* szMerchant) {
	int n_counter;
	hps_cstr_field(amttotal, 12);
	bool b_check = false;
	int ret;
	int title = -1;
	file_management* storage_file;
	terminal_shift_t Shift_info;
	hps_cstr_define(buffer, 12);
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);
	transaction_t tran_info;

	if (!terminal_check_shift()) {
		ui_show_terminal_has_no_shift();
		return;
	}


	hps_zero_obj(buffer);
	if (flag == 0) {
		if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
			return;
		}
		if (!ui_get_numberof_shift(buffer))
			return;
	}
	else if (flag == 1) {
		hps_cstr_copy(terminal_id_text, sizeof(terminal_id_text), szTerminal);
		hps_cstr_copy_unbounded(merchant_id_text, szMerchant);

		LOG_DBG(LOG_MOD_TERMINAL, "shiftNumber_1%d", (int)(terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number));

		hps_cstr_format(buffer, sizeof(buffer), "%d", terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number);

		LOG_DBG(LOG_MOD_TERMINAL, "shiftNumber_2%s", (const char*)(buffer));
	}
	merchant_load_current_shift_v2(terminal_id_text);
	storage_file = file_management_open_file((char*)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
	if (!storage_file) {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_4");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
		return;
	}

	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(storage_file);
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_5");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
		return;
	}
	n_counter = 0;
	if (flag == 0)
		title = TR("گزارش بر اساس شماره شیفت", "Report by shift number");
	else if (flag == 1)
		title = TR("گزارش شیفت جاری", "Current shift report");



	hps_cstr_copy_unbounded(tran_info.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(tran_info.merchant_id, merchant_id_text);
	hps_cstr_copy(amttotal, sizeof(amttotal), "000000000000");
	while ((ret = pv_merchant_receive_shift_one_shift(storage_file, &Shift_info, buffer)) > 0) {

		if (ret == 2) {
			if (!b_check) {
				hps_cstr_field(s_pr, 63);
				hps_datetime_t dt1, dt2;
				printform_print_report_date_header2_1(&tran_info, title);

				terminal_get_date_time(&dt1);
				date_time_convert_date_from_gregorian_to_persian(&dt2, &dt1);

				hps_cstr_format(s_pr, sizeof(s_pr), "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
				printform_print_field(TR("تاریخ چاپ", "Print date"), s_pr);

			}
			b_check = true;
			printform_print_shift(&Shift_info, terminal_config_get_merchant_current_shift(terminal_id_text));
			n_counter++;
			if (!printform_print_force(false, false))
				break;
		}
		if (!file_management_seek_in_file(storage_file, (long)((long)0 - (long)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (b_check) {
		hps_cstr_field(s_tmp, 12);
		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter);
		printform_print_amount(TR("همه شیفت ها", "All shifts"), s_tmp, 0);
		printer_print_shaparak_logo(0);

		printform_print_force(true, false);
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
		//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
    }
	printer_initialize();
	file_management_close_file(storage_file);
}
bool merchant_load_current_shift(const char* terminal_id_text) {//terminalConfig_loadShift
	file_management* fs;
	bool b_read = false;
	int n_shift_size = sizeof(terminal_shift_t);

	if (0 != (fs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text)))) {
		file_management_seek_in_file(fs, 0, FILE_SEEK_FROM_END);
		file_management_seek_in_file(fs, -n_shift_size, FILE_SEEK_FROM_CURRENT);
		if (file_management_read_from_file(fs, terminal_config_get_merchant_current_shift(terminal_id_text), n_shift_size) == n_shift_size) {
			b_read = true;
		}
		file_management_close_file(fs);
	}

	if (false == b_read) {
		hps_memset(terminal_config_get_merchant_current_shift(terminal_id_text), 0, n_shift_size);
		hps_cstr_copy_padded(terminal_config_get_merchant_current_shift(terminal_id_text)->shift_code, "SHFT", 4);

		terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number = 1;

		terminal_get_date_time(&terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime);
		hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_bill_transactions, "000000000000");
		hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_charge_transactions, "000000000000");
		hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_purchase_transactions, "000000000000");

		if (0 != (fs = file_management_create_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text)))) {
			file_management_write_in_file(fs, terminal_config_get_merchant_current_shift(terminal_id_text), n_shift_size);
			file_management_close_file(fs);
		}
	}
	return b_read;
}
void merchant_show_shifts_all(void) {
	int n_counter;
	int ret;
	bool b_check = false;
	hps_cstr_field(amttotal, 12);
	terminal_shift_t Shift_info;
	terminal_shift_t sh;
	hps_datetime_t startDate, endDate, dt1, dt2;
	file_management* pFs;
	transaction_t tran_info;
	hps_cstr_define(shift_user, 10);
	hps_cstr_field(s_date_pr, 63);
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);


	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "Calculating"), NULL, BOTTOM, NULL);
	if (!merchant_load_shift(terminal_id_text, 1, &sh))  //load first shift into sh //BUG: if called after open file, somehow this function affects file position!
		goto Reset;

	//Check for any Transcaction
	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}
	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return;
	}
	file_management_close_file(pFs);

	pFs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
		goto Reset;
	}
	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
		goto Reset;
	}


	n_counter = 0;
	hps_cstr_copy_unbounded(tran_info.terminal_id, terminal_id_text);
	hps_cstr_copy_unbounded(tran_info.merchant_id, merchant_id_text);
	printform_print_report_date_header2_1(&tran_info, TR("گزارش شیفت", "Shift report"));
	{

		/////////////////////
		/*
		if (!fileManagement_seekInFile(pFs, -sizeof( Shift), FILE_SEEK_FROM_CURRENT)) { //test
			DEBUG("FAILED!");
		}
		else {
			DEBUG("SUCCESSFUL");
		}
		*/
		/////////////////////

		//Start
		startDate = sh.startGregorianDateTime;
		date_time_convert_date_from_gregorian_to_persian(&dt1, &startDate);
		startDate.year = dt1.year;
		startDate.month = dt1.month;
		startDate.day = dt1.day;
		//End
		terminal_get_date_time(&endDate);
		date_time_convert_date_from_gregorian_to_persian(&dt2, &endDate);
		endDate.year = dt2.year;
		endDate.month = dt2.month;
		endDate.day = dt2.day;

		//sprintf(sDatePr, "%04d/%02d/%02d - %04d/%02d/%02d", startDate.Year, startDate.Month, startDate.Day, endDate.Year, endDate.Month, endDate.Day);
		hps_cstr_format(s_date_pr, sizeof(s_date_pr), "%02d:%02d  %02d/%02d/%02d     %02d:%02d  %02d/%02d/%02d", startDate.hour, startDate.minute, startDate.day,
			startDate.month, startDate.year % 100, endDate.hour, endDate.minute, endDate.day, endDate.month, endDate.year % 100);
		font_convert_legacy_text(s_date_pr, -1, false);
		//printer_PrintLine(sDatePr, 'C');
		printer_print_line(s_date_pr, 'C');

		/*
		sprintf(sDatePr, "%02d/%02d/%04d - %02d/%02d/%04d", startDate.Day, startDate.Month, startDate.Year, endDate.Day, endDate.Month, endDate.Year);
		font_convert_legacy_text(sDatePr, -1, false);
		printer_PrintLine(sDatePr, 'C');

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2, &dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.Day, dt2.Month, dt2.Year);
		printform_PrintField(TR("را فشار دهید", "Print Current Date"), sDatePr);
		*/
	}
	hps_cstr_copy(amttotal, sizeof(amttotal), "000000000000");
	while ((ret = pv_merchant_receive_shift_all_users(pFs, &Shift_info, &dt1, &dt2, terminal_config_get_merchant_current_shift(terminal_id_text))) > 0) {

		if (ret == 2) {
			b_check = true;
			printform_print_shift(&Shift_info, terminal_config_get_merchant_current_shift(terminal_id_text));
			n_counter++;
			if (!printform_print_force(false, false))
				break;
		}
		if (!file_management_seek_in_file(pFs, 0 - ((int)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (b_check) {
		hps_cstr_field(s_tmp, 12);
		hps_cstr_format(s_tmp, sizeof(s_tmp), "%u", n_counter);
		printform_print_amount(TR("همه شیفت ها", "All shifts"), s_tmp, 0);

		printer_print_shaparak_logo(0);

		printform_print_force(true, false);
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
		// uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("فایل شیفت یافت نشد", "Shift file not found"));
		printform_print_line_resource(TR("گزارشی برای این تاریخ یافت نشد", "No report for this date"), 'C');
		//printform_printForce(true,true);
	}
	file_management_close_file(pFs);
Reset:
	printer_initialize();
	return;
}
void merchant_show_current_shift(void) {
	hps_cstr_define(msg_shift_no, 63);
	hps_cstr_define(msg_shift_start, 63);
	hps_cstr_field(buffer, 255);
	hps_cstr_field(time_text, 63);
	hps_cstr_field(date_text, 63);
	hps_datetime_t dt;
	
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);

	if (terminal_config_get_shift_status() == false) {
		ui_show_shift_not_active();
		screen_clear();
		return false;

	}

	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}
	hps_cstr_format(time_text, sizeof(time_text),
		"%2.2d:%2.2d",
		terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime.hour,
		terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime.minute);

	date_time_convert_date_from_gregorian_to_persian(&dt,&terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime);
	hps_cstr_format_unbounded(date_text, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

	hps_cstr_copy(buffer, sizeof(buffer), time_text);

	switch (screen_is_color()) {
	case true:
		hps_cstr_append(buffer, sizeof(buffer), "\x20\x20\x20");
		break;
	case false:
		hps_cstr_append(buffer, sizeof(buffer), "\x20\x20\x20\x20");
		break;
	}

	hps_cstr_append(buffer, sizeof(buffer), date_text);

	hps_zero_obj(msg_shift_no);


	screen_clear();


	hps_cstr_format(msg_shift_no, sizeof(msg_shift_no), "%s : %d", TR("شماره شیفت", "Shift number"), terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number);

	switch (screen_is_color()) {
	case true:
		hps_cstr_format(msg_shift_start, sizeof(msg_shift_start), "%s : %s", TR("شروع", "Start"), buffer);
		break;
	case false:
		hps_cstr_format(msg_shift_start, sizeof(msg_shift_start), "%s", buffer);
		break;
	}




	display_show_text_title(TR("شیفت جاری", "Current shift"));
	screen_show_string_on_center(1, msg_shift_no);
	screen_show_string_on_center(2, msg_shift_start);
	screen_show_string_on_center(3, TR("آیا رسید فروشگاه", "Print Merchant Receipt"));

	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
	{
		hps_cstr_field(yes, 7);
		hps_cstr_field(no, 7);
		hps_cstr_field(buffer, 255);
		int n_yes, n_no, n_space;
		int n_width = 0;
		int n_height;
		int n_spaces = 0;
	
	
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR("توجه", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
	
		hps_cstr_copy(yes, sizeof(yes), TR("بله", "Yes"));
		hps_cstr_copy(no, sizeof(no), TR("خیر", "No"));


		n_yes = screen_arabic_font_get_string_width((unsigned char*)yes);
		n_no = screen_arabic_font_get_string_width((unsigned char*)no);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		switch (screen_is_color()) {
		case true:
			n_width = 300;
			break;
		case false:
			screen_get_size(&n_width, &n_height);
			break;
		}

		
		hps_cstr_copy(buffer, sizeof(buffer), yes);
		while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
			hps_cstr_append(buffer, sizeof(buffer), "\x20");
			n_spaces++;
		}
		hps_cstr_append(buffer, sizeof(buffer), no);
		

		screen_show_string_on_center(((screen_is_color() == true) ? 4 : 3), buffer);
	}
	break;
	}

	if (keyboard_get_confirm_with_timer(&g_menu_timer)) {
		merchant_show_shiftsby_number(1, terminal_id_text, merchant_id_text);
	}
	screen_clear();
}
bool merchant_load_shift(const char* terminal_id_text, int n_shift,   terminal_shift_t* pShift) {
	file_management* fs;
	bool b_read = false;

	if (0 != (fs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text)))) {
		int res = file_management_seek_in_file(fs, 0, FILE_SEEK_FROM_START);
		while (res && (0 < --n_shift))
			res = file_management_seek_in_file(fs, sizeof(terminal_shift_t), FILE_SEEK_FROM_CURRENT);
		if (res) {
			if (file_management_read_from_file(fs, pShift, sizeof(  terminal_shift_t))
				== sizeof(  terminal_shift_t))
				b_read = true;
		}
		file_management_close_file(fs);
	}
	return b_read;
}
bool merchant_save_current_shift(const char* terminal_id_text) {
	file_management* storage_file = NULL;
	int n_shift_size = sizeof(terminal_shift_t);

	if (NULL != (storage_file = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text)))) {
		file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END);
		file_management_seek_in_file(storage_file, -n_shift_size, FILE_SEEK_FROM_CURRENT);

		file_management_write_in_file(storage_file, terminal_config_get_merchant_current_shift(terminal_id_text), n_shift_size);
		file_management_close_file(storage_file);

		return true;
	}
	return false;
}
bool merchant_reset_shift(const char* terminal_id_text) {

	file_management* storage_file;
	transaction_t transaction;


	// Second implementation //Better Memory management
	{
		 file_management* pFsTemp = file_management_create_file(FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS);

		if ((storage_file = file_management_open_file((char*)terminal_config_get_all_transactions_file_name(terminal_id_text))) != 0 ) {
				file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_START);
				while (transaction_storage_read(storage_file, &transaction) == transaction_storage_size()) {
						if (transaction.receipt.shift_number) {
								break;
						}
					transaction_storage_write(pFsTemp, &transaction);
				}
			file_management_delete_file(storage_file);
			file_management_rename_file((char*)FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS, (char*)terminal_config_get_all_transactions_file_name(terminal_id_text)); //old name, New name
		}
		file_management_close_file(pFsTemp);
	}
	//---------------------------------------------------------------------------------------------------------
	return true;
}
bool merchant_reset_current_shift(const char* terminal_id_text) {
	short n_shift;
	file_management* storage_file;
	transaction_t transaction;

	hps_cstr_define(shift_user, 10);

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0)
	//	merchant_LoadCurrentShift(szTerminalID);
	n_shift = terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number;



	// Second implementation //Better Memory management
	{
		file_management* pFsTemp;
		pFsTemp = file_management_create_file(FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS);

		storage_file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
		file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_START);

		while (transaction_storage_read(storage_file, &transaction) == transaction_storage_size()) {
			if (transaction.receipt.shift_number == n_shift) {
				break;
			}
			transaction_storage_write(pFsTemp, &transaction);
		}

		file_management_delete_file(storage_file);
		file_management_rename_file((char *)FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS, (char *)terminal_config_get_all_transactions_file_name(terminal_id_text)); //old name, New name
		file_management_close_file(pFsTemp);
	}
	//---------------------------------------------------------------------------------------------------------
	hps_memset(terminal_config_get_merchant_current_shift(terminal_id_text), 0, sizeof(terminal_shift_t));
	hps_cstr_copy_padded(terminal_config_get_merchant_current_shift(terminal_id_text)->shift_code, "SHFT",4);

	terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number = (n_shift) % 3000;

	terminal_get_date_time(&terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime);


	hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_bill_transactions, "000000000000");
	hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_charge_transactions, "000000000000");
	hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_purchase_transactions, "000000000000");

	if (terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number == 0) {
		file_management_delete_file_by_name((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
		terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number = 1;
		storage_file = file_management_create_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
	}
	else {
		storage_file = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
	}
	file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END);
	file_management_seek_in_file(storage_file, -(int)sizeof(terminal_shift_t), FILE_SEEK_FROM_CURRENT);  //SEEK_CUR //was a BUG: "SEEK_CUR" 's value is different from ProlinOs
	file_management_write_in_file(storage_file, terminal_config_get_merchant_current_shift(terminal_id_text), sizeof(terminal_shift_t));
	file_management_close_file(storage_file);
	return true;
}
bool merchant_add_new_shift(const char* terminal_id_text) {
	int n_temp;
	file_management* fs;
	hps_cstr_define(shift_user, 10);

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0)
	//	merchant_LoadCurrentShift(szTerminalID);
	n_temp = terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number;
	terminal_get_date_time(&terminal_config_get_merchant_current_shift(terminal_id_text)->endGregorianDateTime);
	merchant_save_current_shift(terminal_id_text);

	hps_memset(terminal_config_get_merchant_current_shift(terminal_id_text), 0, sizeof( terminal_shift_t));
	hps_cstr_copy_padded(terminal_config_get_merchant_current_shift(terminal_id_text)->shift_code, "SHFT", 4);

	terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number = (n_temp + 1) % 3000;

	terminal_get_date_time(&terminal_config_get_merchant_current_shift(terminal_id_text)->startGregorianDateTime);
	hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_bill_transactions, "000000000000");
	hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_charge_transactions, "000000000000");
	hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminal_id_text)->amount_of_purchase_transactions, "000000000000");

	if (terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number == 0) {
		file_management_delete_file_by_name((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
		terminal_config_get_merchant_current_shift(terminal_id_text)->shift_number = 1;
		fs = file_management_create_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
	}
	else {
		fs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(terminal_id_text));
	}
	file_management_seek_in_file(fs, 0, FILE_SEEK_FROM_END);
	file_management_write_in_file(fs, terminal_config_get_merchant_current_shift(terminal_id_text), sizeof( terminal_shift_t));
	file_management_close_file(fs);

	return true;
}
void merchant_add_trans2_shift(const transaction_t* pTrans) {
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_AddTrans2Shift");
	switch (pTrans->c_iso_msg_type) {
	case isoSale:
	case isoSalewID:
		terminal_config_get_merchant_current_shift(pTrans->terminal_id)->number_of_purchase_transactions++;
		common_add_amounts(pTrans->amount, terminal_config_get_merchant_current_shift(pTrans->terminal_id)->amount_of_purchase_transactions, terminal_config_get_merchant_current_shift(pTrans->terminal_id)->amount_of_purchase_transactions);
		break;
	case isoNormalCharge:
	case isoDirectCharge:
		terminal_config_get_merchant_current_shift(pTrans->terminal_id)->number_of_charge_transactions++;
		common_add_amounts(pTrans->amount, terminal_config_get_merchant_current_shift(pTrans->terminal_id)->amount_of_charge_transactions, terminal_config_get_merchant_current_shift(pTrans->terminal_id)->amount_of_charge_transactions);
		break;
	case isoBillPayment:
		terminal_config_get_merchant_current_shift(pTrans->terminal_id)->number_of_bill_transactions++;
		common_add_amounts(pTrans->amount, terminal_config_get_merchant_current_shift(pTrans->terminal_id)->amount_of_bill_transactions, terminal_config_get_merchant_current_shift(pTrans->terminal_id)->amount_of_bill_transactions);
		break;
	default:
		return;
	}
	terminal_config_get_merchant_current_shift(pTrans->terminal_id)->number_of_total_transactions++;

	merchant_save_current_shift(pTrans->terminal_id);
}

void terminal_shifts_reset(bool b_wrnng, const char* terminalID) {
	bool b_continue = true;
	transaction_t tran_info;
	int ret;

	if (*terminalID == '\0')
		return;
	if (b_wrnng)
		b_continue = ui_show_dialog(DIALOG_CANCEL_OK, 3, TR("بازنشانی شیفت ها", "Reset shifts"), TR("تراکنش ها و شیفت ها", "Transactions and shifts"), TR("حذف می شوند", "Will be deleted"));
	if (b_continue == true) {
		file_management* storage_file;		
		file_management* transFile;		
		//fileManagement_deleteFileByName(FILE_NAME_OF_ISACO_LAST_TRANSACTION);
		//fileManagement_deleteFileByName(FILE_NAME_OF_ALL_FUEL_TRANSACTION);
		

		//fileManagement_deleteFileByName((char *)terminalConfig_getAllTransactionsFileName(terminalID));
		merchant_reset_shift(terminalID);

		//shift_section//////
		if (terminal_config_get_shift_status() == true) {
			file_management_delete_file_by_name((char*)terminal_config_get_merchant_shifts_file_name(terminalID));

			hps_memset(terminal_config_get_merchant_current_shift(terminalID), 0, sizeof(terminal_shift_t));
			terminal_config_get_merchant_current_shift(terminalID)->shift_number = 1;
			hps_cstr_copy_padded(terminal_config_get_merchant_current_shift(terminalID)->shift_code, "SHFT", 4);

			terminal_get_date_time(&terminal_config_get_merchant_current_shift(terminalID)->startGregorianDateTime);
			hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminalID)->amount_of_bill_transactions, "000000000000");
			hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminalID)->amount_of_charge_transactions, "000000000000");
			hps_cstr_copy_unbounded(terminal_config_get_merchant_current_shift(terminalID)->amount_of_purchase_transactions, "000000000000");

			storage_file = file_management_create_file((char*)terminal_config_get_merchant_shifts_file_name(terminalID));
			file_management_write_in_file(storage_file, terminal_config_get_merchant_current_shift(terminalID), sizeof(terminal_shift_t));
			file_management_close_file(storage_file);
			if (b_wrnng)
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("شیفت تغییر کرد", "Shift changed"));
		}
		//////////////////////////////////////////////////////////////////
	}
}
void terminal_shifts_reset_shifts_reports(bool inputboolean) {
	bool report_status;
	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);
	char key_pressed_by_user = -1;
	if (!terminal_check_shift()) {
		ui_show_terminal_has_no_shift();

		return;
	}
	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return;
	}

	if (inputboolean == true)
		report_status = ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش تراکنش ها", "Transactions report"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"));
	else
		report_status = ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("گزارش شیفت", "Shift report"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"));
	//if (reportStatus) {
	//	if (!inputboolean)
	//		merchant_ShowShiftsAll();
	//	else
	//		terminal_showTransactionsAll(true);
	//}

	switch (report_status) {
	case true:
		switch (inputboolean) {
		case true:
			terminal_show_transactions_all(true);
			break;
		case false:
			merchant_show_shifts_all();
			break;
		}
		break;
	case false:
		break;
	}



	//Reset:
	printer_initialize();
	if (!ui_show_dialog(DIALOG_CANCEL_OK,
		3,
		inputboolean ? TR("تراکنش ها حذف می شوند", "Transactions will be deleted") : TR("بازنشانی شیفت ها", "Reset shifts"), terminal_config_get_shift_status() ? TR("تراکنش ها و شیفت ها", "Transactions and shifts") : -1, TR("حذف می شوند", "Will be deleted"))) {
		;
		////This added by Moslehi for testing
		//return;
	}
	else {
		terminal_shifts_reset(false, terminal_id_text);
		if (terminal_config_get_shift_status() == true) {
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("شیفت تغییر کرد", "Shift changed"));
		}

	}
	return;
}


void terminal_start_allshifts() {
	terminal_shift_t* p;
	p = terminal_config_get_merchant_current_shift(terminal_config_get_main_terminal_id());
	if (p && p->shift_number == 0) {

		merchant_load_current_shift(terminal_config_get_main_terminal_id());
	}				
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		p = terminal_config_get_merchant_current_shift(terminal_config_get_sub_terminal_id(i));
		if (p && p->shift_number == 0) {
			merchant_load_current_shift(terminal_config_get_sub_terminal_id(i));
		}
	}
}
bool terminal_check_shift() {
	terminal_shift_t* p;
	p = terminal_config_get_merchant_current_shift(terminal_config_get_main_terminal_id());
	if (p && p->shift_number == 0) {
		return false;
	}				
	return true;

}
bool merchant_load_current_shift_v2(const char* terminal_id_text) {//terminalConfig_loadShift
	file_management* fs;
	bool b_read = false;
	int n_shift_size = sizeof(terminal_shift_t);

	if (0 != (fs = file_management_open_file((char*)terminal_config_get_merchant_shifts_file_name(terminal_id_text)))) {
		file_management_seek_in_file(fs, 0, FILE_SEEK_FROM_END);
		file_management_seek_in_file(fs, -n_shift_size, FILE_SEEK_FROM_CURRENT);
		if (file_management_read_from_file(fs, terminal_config_get_merchant_current_shift(terminal_id_text), n_shift_size) == n_shift_size) {
			b_read = true;
		}
		file_management_close_file(fs);
	}

	return b_read;
}









