#include "app/terminal.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "pal/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "protocol/monitor_ecd_bridge.h"

void merchant_change_shift(void) {
	int n_counter[5];
	char amttotal[32];
	char amttotal_oil[32] = { 0 };
	bool b_check = false;
	file_management* fileManagement;
	 Transaction tran_info;
	int ret;
	bool b_prn = true;
	int n_number = 0;
	MAX_FILE_COUNT/*ui_GetNumberofReport(false)*/;
	char sz_last_date[9] = { 0 };
	int b_summary;
	char sz_terminal_id[9];
	char sz_merchant_id[16];
	short n_shift;
	//send reverasal 
	if (terminal_check_is_there_any_transaction_for_sending()) {
		terminal_send_the_remaining_transaction(false);
		screen_icon_set(SCREEN_ICON_LOCK, terminal_check_is_there_any_transaction_for_sending() ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
	}
	if (terminal_config_get_shift_status() == false) {
		ui_show_shift_not_active();
		screen_clear();
		return ;
	
	}
	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}
	if (!cust_check_shift_limit(sz_terminal_id)) {
		return;
	}

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0) {
	//	merchant_LoadCurrentShift(szTerminalID);
	//}
	n_shift = terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number;

	if (0 >= (b_summary = terminal_show_transaction_summary(n_number, 0, 0, 0, 0, 1, sz_terminal_id, n_shift))) {
		if (b_summary <= 0) {
			if (!ui_show_dialog(DIALOG_CANCEL_OK, 1, TR("ادامه میدهید", "Show Proceed With Shift Change"))) {
				return;
			}
		}

		if (merchant_add_new_shift(sz_terminal_id))
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("تغییر شیفت", "Change Shift Done"));
		return;
	}
	tran_info.b_secondary_print = false;
	//fileManagement = fileManagement_openFile(BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS);
	fileManagement = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!fileManagement) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(fileManagement);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	//Check if the shift has any transaction
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_receive_transaction2(fileManagement, &tran_info, 0, 0)) > 0) {
			if (ret == 2)
			{
				if (tran_info.n_shift == n_shift)
					break;
			}
			file_management_seek_in_file(fileManagement, -(int)sizeof(Transaction), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.n_shift != n_shift) {
			file_management_close_file(fileManagement);
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
			return;
		}
		memset(&tran_info, 0, sizeof(Transaction));
		file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END);
	}

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("آیا رسید انعام", "While Printing Transactions"));

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(tran_info.terminalId, sz_terminal_id);
	strcpy(tran_info.merchantId, sz_merchant_id);
	printform_PrintReportDateHeader2(&tran_info, TR("گزارش ستونی خریدها", "Print Change Shift Report Header"));
	printform_print_current_date_time_legacy();
	{
		char buffer[32];
		char user[32] = { 0 };
		DateTime dt;
		char sz_time[64];
		char sz_date[64];

		snprintf(buffer, sizeof(buffer), "%s %u", TR_CP1256("شماره شیفت:", "Shift Number:"), n_shift);
		/* already CP1256 */
		printer_print_line(buffer, 'C');


		sprintf(sz_time, "%2.2d:%2.2d", terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime.hour, terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime.minutes);
		date_time_convert_date_from_gregorian_to_persian(&dt, &terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime);
		sprintf(sz_date, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

		strcpy(buffer, sz_time);
		strcat(buffer, "\x20\x20\x20");
		strcat(buffer, sz_date);

		printform_print_field(TR("تعداد کل شیفتها", "Shift Date Start"), buffer);
	}


	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	while ((ret = pv_merchant_receive_transaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		if (tran_info.n_shift == n_shift) {
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				if (false == b_check) {
					b_check = true;
				}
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
					char amttmp_oil[13] = { 0 };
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
			if (n_counter[0] >= n_number)
				break;
		}
		if (!file_management_seek_in_file(fileManagement, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
		if (b_check && (n_counter[0] % 20 == 0) && (b_summary == 0x01)) {
			if (!printform_print_force(false, false))
				break;
		}
	}
	file_management_close_file(fileManagement);
	{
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
		}

		printer_print_shaparak_logo(0);
		if (b_prn = printform_print_force(true, false)) {

		}
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}

	if (n_counter[0] > 0) {
		if (!ui_show_dialog(DIALOG_CANCEL_OK, 1, TR("ادامه میدهید", "Show Proceed With Shift Change"))) {
			return;
		}
	}

	if (merchant_add_new_shift(sz_terminal_id))
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("تغییر شیفت", "Change Shift Done"));
}
void merchant_reset_current_shift_report(void) {
	int n_counter[5];
	char amttotal[32];
	char amttotal_oil[32] = { 0 };
	bool b_check = false;
	file_management* fileManagement;
	Transaction tran_info;
	int ret;
	bool b_prn = true;
	int n_number = 0;
	 MAX_FILE_COUNT/*ui_GetNumberofReport(false)*/;
	char sz_last_date[9] = { 0 };
	int b_summary;
	char sz_terminal_id[8+1];
	char sz_merchant_id[15+1];
	short n_shift;

	if (terminal_config_get_shift_status() == false) {
		ui_show_shift_not_active();
		screen_clear();
		return ;

	}
	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}

	//send reverasal 
	if (terminal_check_is_there_any_transaction_for_sending()) {
		terminal_send_the_remaining_transaction(false);
		screen_icon_set(SCREEN_ICON_LOCK, terminal_check_is_there_any_transaction_for_sending() ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
	}

	//if (0 == terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber)
	//	merchant_LoadCurrentShift(szTerminalID);
	n_shift = terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number;

	if (0 >= (b_summary = terminal_show_transaction_summary(n_number, 0, 0, 0, 0, 1, sz_terminal_id, n_shift))) {


		if (b_summary < 0) { //No Transaction Found
			if (!ui_show_dialog(DIALOG_CANCEL_OK, 1, TR("حذف همه شیفتها", "Show Proceed With Shift Reset"))) {
				return;
			}
		}
		else if (b_summary == 0) { //cancel Print
			if (!ui_show_dialog(DIALOG_CANCEL_OK, 3, TR("آغاز شد", "Show Continue Reset Current Shift"), TR("تمام تراکنش های", "Show Continue Reset Current Shift"), TR("و شیفتها را پاک میکند", "Show Continue Reset Shifts"))) {
				return;
			}
			goto Reset;
		}
	}

	tran_info.b_secondary_print = false;
	fileManagement = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));

	if (!fileManagement) {


		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(fileManagement);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	//Check if the shift has any transaction
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_receive_transaction2(fileManagement, &tran_info, 0, 0)) > 0) {
			if (ret == 2) {
				if (tran_info.n_shift == n_shift)
					break;
			}
			file_management_seek_in_file(fileManagement, -(int)sizeof( Transaction), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.n_shift != n_shift) {
			file_management_close_file(fileManagement);
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
			return;
		}
		memset(&tran_info, 0, sizeof( Transaction));
		file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END);
	}

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("آیا رسید انعام", "While Printing Transactions"));

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(n_counter, 0, sizeof(n_counter));
	strcpy(tran_info.terminalId, sz_terminal_id);
	strcpy(tran_info.merchantId, sz_merchant_id);
	printform_PrintReportDateHeader2(&tran_info, TR("گزارش ستونی خریدها", "Print Change Shift Report Header"));
	printform_print_current_date_time_legacy();
	{
		char buffer[32];
		char user[32] = { 0 };
		DateTime dt;
		char sz_time[64], sz_date[64];

		snprintf(buffer, sizeof(buffer), "%s %u", TR_CP1256("شماره شیفت:", "Shift Number:"), n_shift);
		/* already CP1256 */
		printer_print_line(buffer, 'C');

		sprintf(sz_time, "%2.2d:%2.2d", terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime.hour, terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime.minutes);
		date_time_convert_date_from_gregorian_to_persian(&dt,&terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime);
		sprintf(sz_date, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

		strcpy(buffer, sz_time);
		strcat(buffer, "\x20\x20\x20");
		strcat(buffer, sz_date);

		printform_print_field(TR("تعداد کل شیفتها", "Shift Date Start"), buffer);
	}


	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	while ((ret = pv_merchant_receive_transaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		if (tran_info.n_shift == n_shift) {
			n_counter[0]++;
			switch (tran_info.c_iso_msg_type) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				if (false == b_check) {
					b_check = true;
				}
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
			if (n_counter[0] >= n_number)
				break;
		}
		if (!file_management_seek_in_file(fileManagement, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
		if (b_check && (n_counter[0] % 20 == 0) && (b_summary == 0x01)) {
			if (!printform_print_force(false, false))
				break;
		}
	}
	file_management_close_file(fileManagement);
	{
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
		}

		printer_print_shaparak_logo(0);
		if (b_prn = printform_print_force(true, false)) {
		}
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
	}

	if (n_counter[0] > 0) {
		if (!ui_show_dialog(DIALOG_CANCEL_OK, 3, TR("آغاز شد", "Show Continue Reset Current Shift"), TR("تمام تراکنش های", "Show Continue Reset Current Shift"), TR("و شیفتها را پاک میکند", "Show Continue Reset Shifts"))) {
			return;
		}
	}
Reset:
	if (merchant_reset_current_shift(sz_terminal_id)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("شیفت جاری ریست شود", "Reset Shift Done"), TR("شیفت جاری از نو", "Reset Shift Done"));
	}
}
//==================================================================================================
#include "protocol/tms.h"
//main function

int pv_merchant_receive_shift_all_users(file_management* fs,   Shift* shift, DateTime* s_date, DateTime* e_date,  Shift* Currshift){
	int b_ret = 0;
    int nsize_fs = 0;
    char sdate[9]={0};
    char edate[9]={0};
    char date_st[9]={0}, dateFn[9]={0};
    int n_lenght_tran = 0;

    n_lenght_tran = sizeof(Shift);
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
				DateTime dt1;
				DateTime dt2;
				memset(&dt1 , 0 , sizeof(dt1));
				memset(&dt2 , 0 , sizeof(dt2));
				memset(edate , 0 , sizeof(edate));
				memset(sdate , 0 , sizeof(sdate));
				memset(dateFn , 0 , sizeof(dateFn));
				memset(date_st , 0 , sizeof(date_st));
				date_time_convert_date_from_gregorian_to_persian(&dt1,&shift->startGregorianDateTime);
				date_time_convert_date_from_gregorian_to_persian(&dt2,&shift->endGregorianDateTime);
				date_time_convert_date_to_string(&dt1, date_st);
				date_time_convert_date_to_string(&dt2, dateFn);
				date_time_convert_date_to_string(s_date, sdate);
				date_time_convert_date_to_string(e_date, edate);

                if (shift->shift_number != Currshift->shift_number) {
                	if (strncmp(dateFn, sdate, 8) >= 0 && strncmp(edate, date_st, 8) >= 0){
                  		b_ret = 2;
                  	}
                } else {
					char ____________________sz_temp[5];												
					sprintf(____________________sz_temp,"%d",__LINE__);		

                	if (strncmp(edate, date_st, 8) >= 0){
                  		b_ret = 2;
                  	}
                }

            }
        }
    }
	return b_ret;

}
int pv_merchant_receive_shift_one_shift(file_management* fs, Shift* shift, char * i_shift_id) {
	int b_ret = 0;
	int nsize_fs;
	int n_lenght_tran, shiftID;



	shiftID = atoi(i_shift_id);

	n_lenght_tran = sizeof(Shift);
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
	char amttotal[13];
	bool b_check = false;
	int ret;
	DateTime startDate;
	DateTime endDate;
	file_management* pFs;
	Shift Shift_info;
	char shift_user[10 + 1] = { 0 };
	char sdate[9] = { 0 };
	char edate[9] = { 0 };
	char sz_terminal_id[9], sz_merchant_id[16];
	 Transaction tran_info;

	 if (!terminal_check_shift()) {
		 ui_show_terminal_has_no_shift();
		 return;
	 }

	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}

	//if ((terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber) == 0) {
	//	merchant_LoadCurrentShift(szTerminalID);
	//}

	if (!ui_get_shamsi_date(&startDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش", "Merchant Reportsartdate")))
		return;

	if (!ui_get_shamsi_date(&endDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از تاریخ", "Merchant Reportenddate")))
		return;

	date_time_convert_date_to_string(&startDate, sdate);
	date_time_convert_date_to_string(&endDate, edate);
	if (strncmp(sdate, edate, 8) > 0) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("آیا دستگاه خاموش شود", "Wrong Date"));
		return;
	}

	pFs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
	if (!pFs) {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_1");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		return;
	}

	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_2");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		return;
	}
	n_counter = 0;
	strcpy(tran_info.terminalId, sz_terminal_id);
	strcpy(tran_info.merchantId, sz_merchant_id);
	printform_PrintReportDateHeader2(&tran_info, TR("فایل شیفت یافت نشد", "Merchant Shift Report"));
	{
		char s_date_pr[64], sUserPr[64] = { 0 };
		DateTime dt1, dt2;

		sprintf(s_date_pr, "%02d/%02d/%04d - %02d/%02d/%04d", startDate.day, startDate.month, startDate.year, endDate.day, endDate.month, endDate.year);
		fontManagement_arabic_convertStringToPaxPS(s_date_pr, -1, 0);
		printer_print_line(s_date_pr, 'C');

		terminal_get_date_time(&dt1);
		date_time_convert_date_from_gregorian_to_persian(&dt2,&dt1);

		sprintf(s_date_pr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_print_field(TR("را فشار دهید", "Print Current Date"), s_date_pr);
	}
	strcpy(amttotal, "000000000000");
	while ((ret = pv_merchant_receive_shift_all_users(pFs, &Shift_info, &startDate, &endDate, terminal_config_get_merchant_current_shift(sz_terminal_id))) > 0) {
		if (ret == 2) {
			b_check = true;
			printform_print_shift(&Shift_info, terminal_config_get_merchant_current_shift(sz_terminal_id));
			n_counter++;
			if (!printform_print_force(false, false))
				break;
		}
		if (!file_management_seek_in_file(pFs, (int)((int)0 - (int)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (b_check) {
		char s_tmp[13];
		sprintf(s_tmp, "%u", n_counter);
		printform_print_amount(TR("مبلغ کل شارژ", "Reports All Shifts"), s_tmp, 0);

		printer_print_shaparak_logo(0);

		printform_print_force(true, false);
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
		// uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_3");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
	PrnInit();
	file_management_close_file(pFs);
}
void merchant_show_shiftsby_number(int flag, const char* szTerminal, const char* szMerchant) {
	int n_counter;
	char amttotal[13];
	bool b_check = false;
	int ret;
	int title = -1;
	file_management* fileManagement;
	Shift Shift_info;
	char buffer[13] = { 0 };
	char sz_terminal_id[9], sz_merchant_id[16];
	Transaction tran_info;

	if (!terminal_check_shift()) {
		ui_show_terminal_has_no_shift();
		return;
	}


	memset(buffer, 0, sizeof(buffer));
	if (flag == 0) {
		if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
			return;
		}
		if (!ui_get_numberof_shift(buffer))
			return;
	}
	else if (flag == 1) {
		strcpy(sz_terminal_id, szTerminal);
		strcpy(sz_merchant_id, szMerchant);

		LOG_DBG(LOG_MOD_TERMINAL, "shiftNumber_1%d", (int)(terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number));

		sprintf(buffer, "%d", terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number);

		LOG_DBG(LOG_MOD_TERMINAL, "shiftNumber_2%s", (const char*)(buffer));
	}
	merchant_load_current_shift_v2(sz_terminal_id);
	fileManagement = file_management_open_file((char*)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
	if (!fileManagement) {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_4");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		return;
	}

	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(fileManagement);
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_5");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		return;
	}
	n_counter = 0;
	if (flag == 0)
		title = TR("گزارش شیفت جاری", "Merchant Shift Numb Report");
	else if (flag == 1)
		title = TR("شیفت های قبلی", "Merchant Current Shift Report");



	strcpy(tran_info.terminalId, sz_terminal_id);
	strcpy(tran_info.merchantId, sz_merchant_id);
	strcpy(amttotal, "000000000000");
	while ((ret = pv_merchant_receive_shift_one_shift(fileManagement, &Shift_info, buffer)) > 0) {

		if (ret == 2) {
			if (!b_check) {
				char s_pr[64];
				DateTime dt1, dt2;
				printform_PrintReportDateHeader2(&tran_info, title);

				terminal_get_date_time(&dt1);
				date_time_convert_date_from_gregorian_to_persian(&dt2, &dt1);

				sprintf(s_pr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
				printform_print_field(TR("را فشار دهید", "Print Current Date"), s_pr);

			}
			b_check = true;
			printform_print_shift(&Shift_info, terminal_config_get_merchant_current_shift(sz_terminal_id));
			n_counter++;
			if (!printform_print_force(false, false))
				break;
		}
		if (!file_management_seek_in_file(fileManagement, (long)((long)0 - (long)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (b_check) {
		char s_tmp[13];
		sprintf(s_tmp, "%u", n_counter);
		printform_print_amount(TR("مبلغ کل شارژ", "Reports All Shifts"), s_tmp, 0);
		printer_print_shaparak_logo(0);

		printform_print_force(true, false);
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
		//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
    }
	PrnInit();
	file_management_close_file(fileManagement);
}
bool merchant_load_current_shift(const char* sz_terminal_id) {//terminalConfig_loadShift
	file_management* fs;
	bool b_read = false;
	int n_shift_size = sizeof(Shift);

	if (0 != (fs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id)))) {
		file_management_seek_in_file(fs, 0, FILE_SEEK_FROM_END);
		file_management_seek_in_file(fs, -n_shift_size, FILE_SEEK_FROM_CURRENT);
		if (file_management_read_from_file(fs, terminal_config_get_merchant_current_shift(sz_terminal_id), n_shift_size) == n_shift_size) {
			b_read = true;
		}
		file_management_close_file(fs);
	}

	if (false == b_read) {
		memset(terminal_config_get_merchant_current_shift(sz_terminal_id), 0, n_shift_size);
		strncpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_code, "SHFT", 4);

		terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number = 1;

		terminal_get_date_time(&terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime);
		strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_bill_transactions, "000000000000");
		strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_charge_transactions, "000000000000");
		strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_purchase_transactions, "000000000000");

		if (0 != (fs = file_management_create_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id)))) {
			file_management_write_in_file(fs, terminal_config_get_merchant_current_shift(sz_terminal_id), n_shift_size);
			file_management_close_file(fs);
		}
	}
	return b_read;
}
void merchant_show_shifts_all(void) {
	int n_counter;
	int ret;
	bool b_check = false;
	char amttotal[13];
	Shift Shift_info;
	Shift sh;
	DateTime startDate, endDate, dt1, dt2;
	file_management* pFs;
	Transaction tran_info;
	char shift_user[10 + 1] = { 0 };
	char s_date_pr[64];
	char sz_terminal_id[9];
	char sz_merchant_id[16];


	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}
	show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("پایانه/شیفت/زمان", "Calculating"), NULL, BOTTOM, NULL);
	if (!merchant_load_shift(sz_terminal_id, 1, &sh))  //load first shift into sh //BUG: if called after open file, somehow this function affects file position!
		goto Reset;

	//Check for any Transcaction
	pFs = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}
	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}
	file_management_close_file(pFs);

	pFs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
	if (!pFs) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		goto Reset;
	}
	if (!file_management_seek_in_file(pFs, 0, FILE_SEEK_FROM_END)) {
		file_management_close_file(pFs);
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		goto Reset;
	}


	n_counter = 0;
	strcpy(tran_info.terminalId, sz_terminal_id);
	strcpy(tran_info.merchantId, sz_merchant_id);
	printform_PrintReportDateHeader2(&tran_info, TR("فایل شیفت یافت نشد", "Merchant Shift Report"));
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
		sprintf(s_date_pr, "%02d:%02d  %02d/%02d/%02d     %02d:%02d  %02d/%02d/%02d", startDate.hour, startDate.minutes, startDate.day,
			startDate.month, startDate.year % 100, endDate.hour, endDate.minutes, endDate.day, endDate.month, endDate.year % 100);
		fontManagement_arabic_convertStringToPaxPS(s_date_pr, -1, 0);
		//printer_PrintLine(sDatePr, 'C');
		printer_print_line(s_date_pr, 'C');

		/*
		sprintf(sDatePr, "%02d/%02d/%04d - %02d/%02d/%04d", startDate.Day, startDate.Month, startDate.Year, endDate.Day, endDate.Month, endDate.Year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2, &dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.Day, dt2.Month, dt2.Year);
		printform_PrintField(TR("را فشار دهید", "Print Current Date"), sDatePr);
		*/
	}
	strcpy(amttotal, "000000000000");
	while ((ret = pv_merchant_receive_shift_all_users(pFs, &Shift_info, &dt1, &dt2, terminal_config_get_merchant_current_shift(sz_terminal_id))) > 0) {

		if (ret == 2) {
			b_check = true;
			printform_print_shift(&Shift_info, terminal_config_get_merchant_current_shift(sz_terminal_id));
			n_counter++;
			if (!printform_print_force(false, false))
				break;
		}
		if (!file_management_seek_in_file(pFs, 0 - ((int)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (b_check) {
		char s_tmp[13];
		sprintf(s_tmp, "%u", n_counter);
		printform_print_amount(TR("مبلغ کل شارژ", "Reports All Shifts"), s_tmp, 0);

		printer_print_shaparak_logo(0);

		printform_print_force(true, false);
		printer_print_shaparak_logo(true);
		printform_print_force(false, false);
		// uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		printform_print_line_resource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
	file_management_close_file(pFs);
Reset:
	PrnInit();
	return;
}
void merchant_show_current_shift(void) {
	char msg_shift_type[32] = { 0 };
	char msg_shift_no[32] = { 0 };
	char msg_shift_start[32] = { 0 };
	char buffer[256];
	char sz_time[64], sz_date[64];
	DateTime dt;
	
	char sz_terminal_id[9];
	char sz_merchant_id[16];

	if (terminal_config_get_shift_status() == false) {
		ui_show_shift_not_active();
		screen_clear();
		return false;

	}

	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}
	sprintf(sz_time,
		"%2.2d:%2.2d",
		terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime.hour,
		terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime.minutes);

	date_time_convert_date_from_gregorian_to_persian(&dt,&terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime);
	sprintf(sz_date, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

	strcpy(buffer, sz_time);

	switch (screen_is_color()) {
	case true:
		strcat(buffer, "\x20\x20\x20");
		break;
	case false:
		strcat(buffer, "\x20\x20\x20\x20");
		break;
	}

	strcat(buffer, sz_date);

	memset(msg_shift_type, 0, sizeof(msg_shift_type));
	memset(msg_shift_no, 0, sizeof(msg_shift_no));


	screen_clear();

	strcpy(msg_shift_type, TR_CP1256("عدم ارسال پاسخ تراکنش", "Merchant Shift"));
	strcat(msg_shift_type, "\x20");

	strcat(msg_shift_type, TR_CP1256("ارتباط وای فای یافت نشد", "Shift Normal"));
	sprintf(msg_shift_no, "%s : %d", TR_CP1256("شیفت جاری", "Shift No"), terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number);

	switch (screen_is_color()) {
	case true:
		sprintf(msg_shift_start, "%s : %s", TR_CP1256("تعداد کل شیفتها", "Shift Date Start"), buffer);
		break;
	case false:
		sprintf(msg_shift_start, "%s", buffer);
		break;
	}




	display_show_text_title(TR_CP1256("پرداخت قبض", "Current Shift"));
	//screen_showStringOnCenter(2 , msg_ShiftType);
	screen_show_string_on_center(1, msg_shift_no);
	screen_show_string_on_center(2, msg_shift_start);
	screen_show_string_on_center(3, TR_CP1256("آیا رسید فروشگاه", "Print Merchant Receipt"));

	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
	{
		char yes[8];
		char no[8];
		char buffer[256];
		int n_yes, n_no, n_space;
		int n_width = 0;
		int n_height;
		int n_spaces = 0;
	
	
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
	
		strcpy(yes, TR_CP1256("بله", "Yes"));
		strcpy(no, TR_CP1256("خیر", "No"));
	
		fontManagement_arabic_convertStringToPaxPS(yes, -1, 1);
		fontManagement_arabic_convertStringToPaxPS(no, -1, 1);
	
		n_yes = screen_arabic_font_get_string_width((uchar*)yes);
		n_no = screen_arabic_font_get_string_width((uchar*)no);
		n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

		switch (screen_is_color()) {
		case true:
			n_width = 300;
			break;
		case false:
			ScrGetLcdSize(&n_width, &n_height);
			break;
		}

		
		strcpy(buffer, yes);
		while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
			strcat(buffer, "\x20");
			n_spaces++;
		}
		strcat(buffer, no);
		

		screen_show_string_on_center(((screen_is_color() == true) ? 4 : 3), buffer);
	}
	break;
	}

	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			merchant_show_shiftsby_number(1, sz_terminal_id, sz_merchant_id);
			screen_clear();
			return;// true;
		case KBD_CANCEL:
			screen_clear();
			return;// false;
		}
		timer_create_delay(100);
	}
	screen_clear();
	return;// true;
}
bool merchant_load_shift(const char* sz_terminal_id, int n_shift,   Shift* pShift) {
	file_management* fs;
	bool b_read = false;

	if (0 != (fs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id)))) {
		int res = file_management_seek_in_file(fs, 0, FILE_SEEK_FROM_START);
		while (res && (0 < --n_shift))
			res = file_management_seek_in_file(fs, sizeof(Shift), FILE_SEEK_FROM_CURRENT);
		if (res) {
			if (file_management_read_from_file(fs, pShift, sizeof(  Shift))
				== sizeof(  Shift))
				b_read = true;
		}
		file_management_close_file(fs);
	}
	return b_read;
}
bool merchant_save_current_shift(const char* sz_terminal_id) {
	file_management* fileManagement = NULL;
	int n_shift_size = sizeof(Shift);

	if (NULL != (fileManagement = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id)))) {
		file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END);
		file_management_seek_in_file(fileManagement, -n_shift_size, FILE_SEEK_FROM_CURRENT);

		file_management_write_in_file(fileManagement, terminal_config_get_merchant_current_shift(sz_terminal_id), n_shift_size);
		file_management_close_file(fileManagement);

		return true;
	}
	return false;
}
bool merchant_reset_shift(const char* sz_terminal_id) {

	file_management* fileManagement;
	Transaction transaction;


	// Second implementation //Better Memory management
	{
		file_management* pFsTemp;
		pFsTemp = file_management_create_file(FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS);

		if ((fileManagement = file_management_open_file((char*)terminal_config_get_all_transactions_file_name(sz_terminal_id))) != 0 ) {
				file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_START);
				while (file_management_read_from_file(fileManagement, &transaction, sizeof(Transaction))) {
						if (transaction.n_shift) {
								break;
						}
					file_management_write_in_file(pFsTemp, &transaction, sizeof(Transaction));
				}
			file_management_delete_file(fileManagement);
			file_management_rename_file((char*)FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS, (char*)terminal_config_get_all_transactions_file_name(sz_terminal_id)); //old name, New name
		}
		file_management_close_file(pFsTemp);
	}
	//---------------------------------------------------------------------------------------------------------
	return true;
}
bool merchant_reset_current_shift(const char* sz_terminal_id) {
	short n_shift;
	file_management* fileManagement;
	Transaction transaction;

	char shift_user[10 + 1] = { 0 };

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0)
	//	merchant_LoadCurrentShift(szTerminalID);
	n_shift = terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number;



	// Second implementation //Better Memory management
	{
		file_management* pFsTemp;
		pFsTemp = file_management_create_file(FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS);

		fileManagement = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
		file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_START);

		while (file_management_read_from_file(fileManagement, &transaction, sizeof(Transaction)) == sizeof(Transaction)) {
			if (transaction.n_shift == n_shift) {
				break;
			}
			file_management_write_in_file(pFsTemp, &transaction, sizeof(Transaction));
		}

		file_management_delete_file(fileManagement);
		file_management_rename_file((char *)FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS, (char *)terminal_config_get_all_transactions_file_name(sz_terminal_id)); //old name, New name
		file_management_close_file(pFsTemp);
	}
	//---------------------------------------------------------------------------------------------------------
	memset(terminal_config_get_merchant_current_shift(sz_terminal_id), 0, sizeof(Shift));
	strncpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_code, "SHFT",4);

	terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number = (n_shift) % 3000;

	terminal_get_date_time(&terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime);


	strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_bill_transactions, "000000000000");
	strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_charge_transactions, "000000000000");
	strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_purchase_transactions, "000000000000");

	if (terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number == 0) {
		file_management_delete_file_by_name((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
		terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number = 1;
		fileManagement = file_management_create_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
	}
	else {
		fileManagement = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
	}
	file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END);
	file_management_seek_in_file(fileManagement, -(int)sizeof(Shift), FILE_SEEK_FROM_CURRENT);  //SEEK_CUR //was a BUG: "SEEK_CUR" 's value is different from ProlinOs
	file_management_write_in_file(fileManagement, terminal_config_get_merchant_current_shift(sz_terminal_id), sizeof(Shift));
	file_management_close_file(fileManagement);
	return true;
}
bool merchant_add_new_shift(const char* sz_terminal_id) {
	int n_temp;
	file_management* fs;
	char shift_user[10 + 1] = { 0 };

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0)
	//	merchant_LoadCurrentShift(szTerminalID);
	n_temp = terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number;
	terminal_get_date_time(&terminal_config_get_merchant_current_shift(sz_terminal_id)->endGregorianDateTime);
	merchant_save_current_shift(sz_terminal_id);

	memset(terminal_config_get_merchant_current_shift(sz_terminal_id), 0, sizeof( Shift));
	strncpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_code, "SHFT", 4);

	terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number = (n_temp + 1) % 3000;

	terminal_get_date_time(&terminal_config_get_merchant_current_shift(sz_terminal_id)->startGregorianDateTime);
	strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_bill_transactions, "000000000000");
	strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_charge_transactions, "000000000000");
	strcpy(terminal_config_get_merchant_current_shift(sz_terminal_id)->amount_of_purchase_transactions, "000000000000");

	if (terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number == 0) {
		file_management_delete_file_by_name((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
		terminal_config_get_merchant_current_shift(sz_terminal_id)->shift_number = 1;
		fs = file_management_create_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
	}
	else {
		fs = file_management_open_file((char *)terminal_config_get_merchant_shifts_file_name(sz_terminal_id));
	}
	file_management_seek_in_file(fs, 0, FILE_SEEK_FROM_END);
	file_management_write_in_file(fs, terminal_config_get_merchant_current_shift(sz_terminal_id), sizeof( Shift));
	file_management_close_file(fs);

	return true;
}
void merchant_add_trans2_shift(const Transaction* pTrans) {
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_AddTrans2Shift");
	switch (pTrans->c_iso_msg_type) {
	case isoSale:
	case isoSale:
	case isoSalewID:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
		terminal_config_get_merchant_current_shift(pTrans->terminalId)->number_of_purchase_transactions++;
		common_add_amounts(pTrans->amount, terminal_config_get_merchant_current_shift(pTrans->terminalId)->amount_of_purchase_transactions, terminal_config_get_merchant_current_shift(pTrans->terminalId)->amount_of_purchase_transactions);
		break;
	case isoSale:
	case isoSale:
			break;
	case isoNormalCharge:
	case isoDirectCharge:
		terminal_config_get_merchant_current_shift(pTrans->terminalId)->number_of_charge_transactions++;
		common_add_amounts(pTrans->amount, terminal_config_get_merchant_current_shift(pTrans->terminalId)->amount_of_charge_transactions, terminal_config_get_merchant_current_shift(pTrans->terminalId)->amount_of_charge_transactions);
		break;
	case isoBillPayment:
		terminal_config_get_merchant_current_shift(pTrans->terminalId)->number_of_bill_transactions++;
		common_add_amounts(pTrans->amount, terminal_config_get_merchant_current_shift(pTrans->terminalId)->amount_of_bill_transactions, terminal_config_get_merchant_current_shift(pTrans->terminalId)->amount_of_bill_transactions);
		break;
	default:
		return;
	}
	terminal_config_get_merchant_current_shift(pTrans->terminalId)->number_of_total_transactions++;

	merchant_save_current_shift(pTrans->terminalId);
}

void terminal_shifts_reset(bool b_wrnng, const char* terminalID) {
	bool b_continue = true;
	Transaction tran_info;
	int ret;

	if (*terminalID == '\0')
		return;
	if (b_wrnng)
		b_continue = ui_show_dialog(DIALOG_CANCEL_OK, 3, TR("ریست شیفت", "Show Continue Reset Shifts"), TR("حذف شیفتها تمامی تراکنش", "Show Continue Reset Shifts"), TR("و شیفتها را پاک میکند", "Show Continue Reset Shifts"));
	if (b_continue == true) {
		file_management* fileManagement;		
		file_management* transFile;		
		//fileManagement_deleteFileByName(FILE_NAME_OF_ISACO_LAST_TRANSACTION);
		//fileManagement_deleteFileByName(FILE_NAME_OF_ALL_FUEL_TRANSACTION);
		

		//fileManagement_deleteFileByName((char *)terminalConfig_getAllTransactionsFileName(terminalID));
		merchant_reset_shift(terminalID);

		//shift_section//////
		if (terminal_config_get_shift_status() == true) {
			file_management_delete_file_by_name((char*)terminal_config_get_merchant_shifts_file_name(terminalID));

			memset(terminal_config_get_merchant_current_shift(terminalID), 0, sizeof(Shift));
			terminal_config_get_merchant_current_shift(terminalID)->shift_number = 1;
			strncpy(terminal_config_get_merchant_current_shift(terminalID)->shift_code, "SHFT", 4);

			terminal_get_date_time(&terminal_config_get_merchant_current_shift(terminalID)->startGregorianDateTime);
			strcpy(terminal_config_get_merchant_current_shift(terminalID)->amount_of_bill_transactions, "000000000000");
			strcpy(terminal_config_get_merchant_current_shift(terminalID)->amount_of_charge_transactions, "000000000000");
			strcpy(terminal_config_get_merchant_current_shift(terminalID)->amount_of_purchase_transactions, "000000000000");

			fileManagement = file_management_create_file((char*)terminal_config_get_merchant_shifts_file_name(terminalID));
			file_management_write_in_file(fileManagement, terminal_config_get_merchant_current_shift(terminalID), sizeof(Shift));
			file_management_close_file(fileManagement);
			if (b_wrnng)
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("تغییر شیفت", "Change Shift Done"));
		}
		//////////////////////////////////////////////////////////////////
	}
}
void terminal_shifts_reset_shifts_reports(bool inputboolean) {
	bool report_status;
	char sz_terminal_id[8 + 1];
	char sz_merchant_id[15 + 1];
	char key_pressed_by_user = -1;
	if (!terminal_check_shift()) {
		ui_show_terminal_has_no_shift();

		return;
	}
	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return;
	}

	if (inputboolean == true)
		report_status = ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("چاپ رسید از گزارشات", "Transactions Report"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"));
	else
		report_status = ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("فایل شیفت یافت نشد", "Merchant Shift Report"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"));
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
	PrnInit();
	if (!ui_show_dialog(DIALOG_CANCEL_OK,
		3,
		inputboolean ? TR("بازه زمانی وارد شده", "Show Continue Reset Transactions") : TR("ریست شیفت", "Show Continue Reset Shifts"), terminal_config_get_shift_status() ? TR("حذف شیفتها تمامی تراکنش", "Show Continue Reset Shifts") : -1, TR("و شیفتها را پاک میکند", "Show Continue Reset Shifts"))) {
		;
		////This added by Moslehi for testing
		//return;
	}
	else {
		terminal_shifts_reset(false, sz_terminal_id);
		if (terminal_config_get_shift_status() == true) {
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("تغییر شیفت", "Change Shift Done"));
		}

	}
	return;
}


void terminal_start_allshifts() {
	Shift* p;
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
	Shift* p;
	p = terminal_config_get_merchant_current_shift(terminal_config_get_main_terminal_id());
	if (p && p->shift_number == 0) {
		return false;
	}				
	return true;

}
bool merchant_load_current_shift_v2(const char* sz_terminal_id) {//terminalConfig_loadShift
	file_management* fs;
	bool b_read = false;
	int n_shift_size = sizeof(Shift);

	if (0 != (fs = file_management_open_file((char*)terminal_config_get_merchant_shifts_file_name(sz_terminal_id)))) {
		file_management_seek_in_file(fs, 0, FILE_SEEK_FROM_END);
		file_management_seek_in_file(fs, -n_shift_size, FILE_SEEK_FROM_CURRENT);
		if (file_management_read_from_file(fs, terminal_config_get_merchant_current_shift(sz_terminal_id), n_shift_size) == n_shift_size) {
			b_read = true;
		}
		file_management_close_file(fs);
	}

	return b_read;
}









