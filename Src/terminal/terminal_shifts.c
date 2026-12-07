#include "app/terminal.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "pal/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "protocol/monitor_ecd_bridge.h"

void merchant_ChangeShift(void) {
	int nCounter[5];
	char amttotal[32];
	char amttotalOil[32] = { 0 };
	bool bCheck = false;
	FileManagement* fileManagement;
	 Transaction tran_info;
	int ret;
	bool bPrn = true;
	int nNumber = 0;
	MAX_FILE_COUNT/*ui_GetNumberofReport(false)*/;
	char szLastDate[9] = { 0 };
	int bSummary;
	char szTerminalID[9];
	char szMerchantID[16];
	short nShift;
	//send reverasal 
	if (terminal_checkIsThereAnyTransactionForSending()) {
		terminal_sendTheRemainingTransaction(false);
		screen_icon_set(SCREEN_ICON_LOCK, terminal_checkIsThereAnyTransactionForSending() ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
	}
	if (terminalConfig_getShiftStatus() == false) {
		ui_showShiftNotActive();
		screen_clear();
		return ;
	
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}
	if (!cust_CheckShiftLimit(szTerminalID)) {
		return;
	}

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0) {
	//	merchant_LoadCurrentShift(szTerminalID);
	//}
	nShift = terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber;

	if (0 >= (bSummary = terminal_showTransactionSummary(nNumber, 0, 0, 0, 0, 1, szTerminalID, nShift))) {
		if (bSummary <= 0) {
			if (!uiShowDialog(DIALOG_CANCEL_OK, 1, TR("ادامه میدهید", "Show Proceed With Shift Change"))) {
				return;
			}
		}

		if (merchant_AddNewShift(szTerminalID))
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("تغییر شیفت", "Change Shift Done"));
		return;
	}
	tran_info.bSecondaryPrint = false;
	//fileManagement = fileManagement_openFile(BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS);
	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!fileManagement) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	//Check if the shift has any transaction
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) > 0) {
			if (ret == 2)
			{
				if (tran_info.nShift == nShift)
					break;
			}
			fileManagement_seekInFile(fileManagement, -(int)sizeof(Transaction), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.nShift != nShift) {
			fileManagement_closeFile(fileManagement);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
			return;
		}
		memset(&tran_info, 0, sizeof(Transaction));
		fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("آیا رسید انعام", "While Printing Transactions"));

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("گزارش ستونی خریدها", "Print Change Shift Report Header"));
	printform_PrintCurrentDateTime();
	{
		char buffer[32];
		char user[32] = { 0 };
		DateTime dt;
		char szTime[64];
		char szDate[64];

		snprintf(buffer, sizeof(buffer), "%s %u", TR_CP1256("شماره شیفت:", "Shift Number:"), nShift);
		/* already CP1256 */
		printer_PrintLine(buffer, 'C');


		sprintf(szTime, "%2.2d:%2.2d", terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.hour, terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.minutes);
		dateTime_convertDateFromGregorianToPersian(&dt, &terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime);
		sprintf(szDate, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

		strcpy(buffer, szTime);
		strcat(buffer, "\x20\x20\x20");
		strcat(buffer, szDate);

		printform_PrintField(TR("تعداد کل شیفتها", "Shift Date Start"), buffer);
	}


	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		if (tran_info.nShift == nShift) {
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				if (false == bCheck) {
					bCheck = true;
				}
				nCounter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoSale:
			case isoSale:
				nCounter[4]++;
				{
					char amttmpOil[13] = { 0 };
					strcpy(amttmpOil, amttotalOil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_AddAmounts_Report(tran_info.amount, amttmpOil, amttotalOil);
				}
				break;
			case isoNormalCharge:
			case isoDirectCharge:
				nCounter[2]++;
				break;
			case isoBillPayment:
				nCounter[3]++;
				break;
			}
			if (nCounter[0] >= nNumber)
				break;
		}
		if (!fileManagement_seekInFile(fileManagement, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
		if (bCheck && (nCounter[0] % 20 == 0) && (bSummary == 0x01)) {
			if (!printform_printForce(false, false))
				break;
		}
	}
	fileManagement_closeFile(fileManagement);
	{
		char sTmp[32];

		printer_PrintLineRev(TR_CP1256("عدم پاسخ از صادر کننده", "Merchant Date & Time Totalreport"));

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(TR("جستجو با شماره مرجع", "Reports All Transactions"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(TR("تعداد کل تراکنشها", "Reports All Sales"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(TR("مبلغ کل سوخت", "Reports All Oil"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(TR("تراکنشهای خرید", "Reports All Charges"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), sTmp, 0);
		printform_PrintSolidLine();


		printform_PrintAmount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);
		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			printform_PrintAmount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotalOil, 0);
		}

		printer_printShaparakLogo(0);
		if (bPrn = printform_printForce(true, false)) {

		}
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}

	if (nCounter[0] > 0) {
		if (!uiShowDialog(DIALOG_CANCEL_OK, 1, TR("ادامه میدهید", "Show Proceed With Shift Change"))) {
			return;
		}
	}

	if (merchant_AddNewShift(szTerminalID))
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("تغییر شیفت", "Change Shift Done"));
}
void merchant_ResetCurrentShiftReport(void) {
	int nCounter[5];
	char amttotal[32];
	char amttotalOil[32] = { 0 };
	bool bCheck = false;
	FileManagement* fileManagement;
	Transaction tran_info;
	int ret;
	bool bPrn = true;
	int nNumber = 0;
	 MAX_FILE_COUNT/*ui_GetNumberofReport(false)*/;
	char szLastDate[9] = { 0 };
	int bSummary;
	char szTerminalID[8+1];
	char szMerchantID[15+1];
	short nShift;

	if (terminalConfig_getShiftStatus() == false) {
		ui_showShiftNotActive();
		screen_clear();
		return ;

	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}

	//send reverasal 
	if (terminal_checkIsThereAnyTransactionForSending()) {
		terminal_sendTheRemainingTransaction(false);
		screen_icon_set(SCREEN_ICON_LOCK, terminal_checkIsThereAnyTransactionForSending() ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
	}

	//if (0 == terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber)
	//	merchant_LoadCurrentShift(szTerminalID);
	nShift = terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber;

	if (0 >= (bSummary = terminal_showTransactionSummary(nNumber, 0, 0, 0, 0, 1, szTerminalID, nShift))) {


		if (bSummary < 0) { //No Transaction Found
			if (!uiShowDialog(DIALOG_CANCEL_OK, 1, TR("حذف همه شیفتها", "Show Proceed With Shift Reset"))) {
				return;
			}
		}
		else if (bSummary == 0) { //cancel Print
			if (!uiShowDialog(DIALOG_CANCEL_OK, 3, TR("آغاز شد", "Show Continue Reset Current Shift"), TR("تمام تراکنش های", "Show Continue Reset Current Shift"), TR("و شیفتها را پاک میکند", "Show Continue Reset Shifts"))) {
				return;
			}
			goto Reset;
		}
	}

	tran_info.bSecondaryPrint = false;
	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));

	if (!fileManagement) {


		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	//Check if the shift has any transaction
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) > 0) {
			if (ret == 2) {
				if (tran_info.nShift == nShift)
					break;
			}
			fileManagement_seekInFile(fileManagement, -(int)sizeof( Transaction), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.nShift != nShift) {
			fileManagement_closeFile(fileManagement);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
			return;
		}
		memset(&tran_info, 0, sizeof( Transaction));
		fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("آیا رسید انعام", "While Printing Transactions"));

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("گزارش ستونی خریدها", "Print Change Shift Report Header"));
	printform_PrintCurrentDateTime();
	{
		char buffer[32];
		char user[32] = { 0 };
		DateTime dt;
		char szTime[64], szDate[64];

		snprintf(buffer, sizeof(buffer), "%s %u", TR_CP1256("شماره شیفت:", "Shift Number:"), nShift);
		/* already CP1256 */
		printer_PrintLine(buffer, 'C');

		sprintf(szTime, "%2.2d:%2.2d", terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.hour, terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.minutes);
		dateTime_convertDateFromGregorianToPersian(&dt,&terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime);
		sprintf(szDate, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

		strcpy(buffer, szTime);
		strcat(buffer, "\x20\x20\x20");
		strcat(buffer, szDate);

		printform_PrintField(TR("تعداد کل شیفتها", "Shift Date Start"), buffer);
	}


	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		if (tran_info.nShift == nShift) {
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				if (false == bCheck) {
					bCheck = true;
				}
				nCounter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoSale:
			case isoSale:
				nCounter[4]++;
				{
					char amttmpOil[32] = { 0 };
					strcpy(amttmpOil, amttotalOil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_AddAmounts_Report(tran_info.amount, amttmpOil, amttotalOil);
				}
				break;
			case isoNormalCharge:
			case isoDirectCharge:
				nCounter[2]++;
				break;
			case isoBillPayment:
				nCounter[3]++;
				break;
			}
			if (nCounter[0] >= nNumber)
				break;
		}
		if (!fileManagement_seekInFile(fileManagement, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
		if (bCheck && (nCounter[0] % 20 == 0) && (bSummary == 0x01)) {
			if (!printform_printForce(false, false))
				break;
		}
	}
	fileManagement_closeFile(fileManagement);
	{
		char sTmp[32];

		printer_PrintLineRev(TR_CP1256("عدم پاسخ از صادر کننده", "Merchant Date & Time Totalreport"));

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(TR("جستجو با شماره مرجع", "Reports All Transactions"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(TR("تعداد کل تراکنشها", "Reports All Sales"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(TR("مبلغ کل سوخت", "Reports All Oil"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(TR("تراکنشهای خرید", "Reports All Charges"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), sTmp, 0);
		printform_PrintSolidLine();

		printform_PrintAmount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);
		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			printform_PrintAmount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotalOil, 0);
		}

		printer_printShaparakLogo(0);
		if (bPrn = printform_printForce(true, false)) {
		}
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}

	if (nCounter[0] > 0) {
		if (!uiShowDialog(DIALOG_CANCEL_OK, 3, TR("آغاز شد", "Show Continue Reset Current Shift"), TR("تمام تراکنش های", "Show Continue Reset Current Shift"), TR("و شیفتها را پاک میکند", "Show Continue Reset Shifts"))) {
			return;
		}
	}
Reset:
	if (merchant_ResetCurrentShift(szTerminalID)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("شیفت جاری ریست شود", "Reset Shift Done"), TR("شیفت جاری از نو", "Reset Shift Done"));
	}
}
//==================================================================================================
#include "protocol/tms.h"
//main function

int pv_merchant_ReceiveShift_AllUsers(FileManagement* fs,   Shift* shift, DateTime* sDate, DateTime* eDate,  Shift* Currshift){
	int bRet = 0;
    int nsizeFS = 0;
    char sdate[9]={0};
    char edate[9]={0};
    char dateSt[9]={0}, dateFn[9]={0};
    int nLenghtTran = 0;

    nLenghtTran = sizeof(Shift);
    if (fs) {
		if (!fileManagement_seekInFile(fs, -nLenghtTran, FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
        nsizeFS = fileManagement_readFromFile(fs, shift, nLenghtTran);
        if (nsizeFS == nLenghtTran) {
			bRet = 1;
            if (sDate == NULL && eDate == NULL){
                bRet = 2;
            } else {
				DateTime dt1;
				DateTime dt2;
				memset(&dt1 , 0 , sizeof(dt1));
				memset(&dt2 , 0 , sizeof(dt2));
				memset(edate , 0 , sizeof(edate));
				memset(sdate , 0 , sizeof(sdate));
				memset(dateFn , 0 , sizeof(dateFn));
				memset(dateSt , 0 , sizeof(dateSt));
				dateTime_convertDateFromGregorianToPersian(&dt1,&shift->startGregorianDateTime);
				dateTime_convertDateFromGregorianToPersian(&dt2,&shift->endGregorianDateTime);
				dateTime_convertDateToString(&dt1, dateSt);
				dateTime_convertDateToString(&dt2, dateFn);
				dateTime_convertDateToString(sDate, sdate);
				dateTime_convertDateToString(eDate, edate);

                if (shift->shiftNumber != Currshift->shiftNumber) {
                	if (strncmp(dateFn, sdate, 8) >= 0 && strncmp(edate, dateSt, 8) >= 0){
                  		bRet = 2;
                  	}
                } else {
					char ____________________szTemp[5];												
					sprintf(____________________szTemp,"%d",__LINE__);		

                	if (strncmp(edate, dateSt, 8) >= 0){
                  		bRet = 2;
                  	}
                }

            }
        }
    }
	return bRet;

}
int pv_merchant_ReceiveShift_OneShift(FileManagement* fs, Shift* shift, char * i_ShiftId) {
	int bRet = 0;
	int nsizeFS;
	int nLenghtTran, shiftID;



	shiftID = atoi(i_ShiftId);

	nLenghtTran = sizeof(Shift);
	if (fs) {
		if (!fileManagement_seekInFile(fs, -nLenghtTran, FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		nsizeFS = fileManagement_readFromFile(fs, shift, nLenghtTran);
		LOG_DBG(LOG_MOD_TERMINAL, "shift_size%d", (int)(sizeof(shift)));
		LOG_DBG(LOG_MOD_TERMINAL, "shift_num%d", (int)(shift->shiftNumber));
		LOG_DBG(LOG_MOD_TERMINAL, "shiftID%d", (int)(shiftID));
		if (nsizeFS == nLenghtTran) {
			bRet = 1;
			if (shiftID == (int)shift->shiftNumber) {
				LOG_DBG(LOG_MOD_TERMINAL, "here%d", (int)(""));
				bRet = 2;
			}
		}
	}
	return bRet;
}
void merchant_ShowShiftsbyDate(void) {
	int nCounter;
	char amttotal[13];
	bool bCheck = false;
	int ret;
	DateTime startDate;
	DateTime endDate;
	FileManagement* pFs;
	Shift Shift_info;
	char shiftUser[10 + 1] = { 0 };
	char sdate[9] = { 0 };
	char edate[9] = { 0 };
	char szTerminalID[9], szMerchantID[16];
	 Transaction tran_info;

	 if (!terminal_checkShift()) {
		 ui_showTerminalHasNoShift();
		 return;
	 }

	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}

	//if ((terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber) == 0) {
	//	merchant_LoadCurrentShift(szTerminalID);
	//}

	if (!ui_GetShamsiDate(&startDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش", "Merchant Reportsartdate")))
		return;

	if (!ui_GetShamsiDate(&endDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از تاریخ", "Merchant Reportenddate")))
		return;

	dateTime_convertDateToString(&startDate, sdate);
	dateTime_convertDateToString(&endDate, edate);
	if (strncmp(sdate, edate, 8) > 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("آیا دستگاه خاموش شود", "Wrong Date"));
		return;
	}

	pFs = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	if (!pFs) {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_1");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		return;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_2");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		return;
	}
	nCounter = 0;
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("فایل شیفت یافت نشد", "Merchant Shift Report"));
	{
		char sDatePr[64], sUserPr[64] = { 0 };
		DateTime dt1, dt2;

		sprintf(sDatePr, "%02d/%02d/%04d - %02d/%02d/%04d", startDate.day, startDate.month, startDate.year, endDate.day, endDate.month, endDate.year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2,&dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_PrintField(TR("را فشار دهید", "Print Current Date"), sDatePr);
	}
	strcpy(amttotal, "000000000000");
	while ((ret = pv_merchant_ReceiveShift_AllUsers(pFs, &Shift_info, &startDate, &endDate, terminalConfig_getMerchantCurrentShift(szTerminalID))) > 0) {
		if (ret == 2) {
			bCheck = true;
			printform_PrintShift(&Shift_info, terminalConfig_getMerchantCurrentShift(szTerminalID));
			nCounter++;
			if (!printform_printForce(false, false))
				break;
		}
		if (!fileManagement_seekInFile(pFs, (int)((int)0 - (int)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (bCheck) {
		char sTmp[13];
		sprintf(sTmp, "%u", nCounter);
		printform_PrintAmount(TR("مبلغ کل شارژ", "Reports All Shifts"), sTmp, 0);

		printer_printShaparakLogo(0);

		printform_printForce(true, false);
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
		// uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_3");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
	PrnInit();
	fileManagement_closeFile(pFs);
}
void merchant_ShowShiftsbyNumber(int flag, const char* szTerminal, const char* szMerchant) {
	int nCounter;
	char amttotal[13];
	bool bCheck = false;
	int ret;
	int title = -1;
	FileManagement* fileManagement;
	Shift Shift_info;
	char buffer[13] = { 0 };
	char szTerminalID[9], szMerchantID[16];
	Transaction tran_info;

	if (!terminal_checkShift()) {
		ui_showTerminalHasNoShift();
		return;
	}


	memset(buffer, 0, sizeof(buffer));
	if (flag == 0) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
			return;
		}
		if (!ui_GetNumberofShift(buffer))
			return;
	}
	else if (flag == 1) {
		strcpy(szTerminalID, szTerminal);
		strcpy(szMerchantID, szMerchant);

		LOG_DBG(LOG_MOD_TERMINAL, "shiftNumber_1%d", (int)(terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber));

		sprintf(buffer, "%d", terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber);

		LOG_DBG(LOG_MOD_TERMINAL, "shiftNumber_2%s", (const char*)(buffer));
	}
	merchant_LoadCurrentShift_v2(szTerminalID);
	fileManagement = fileManagement_openFile((char*)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	if (!fileManagement) {
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_4");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		LOG_DBG(LOG_MOD_TERMINAL, "shift_by_num_5");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		return;
	}
	nCounter = 0;
	if (flag == 0)
		title = TR("گزارش شیفت جاری", "Merchant Shift Numb Report");
	else if (flag == 1)
		title = TR("شیفت های قبلی", "Merchant Current Shift Report");



	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	strcpy(amttotal, "000000000000");
	while ((ret = pv_merchant_ReceiveShift_OneShift(fileManagement, &Shift_info, buffer)) > 0) {

		if (ret == 2) {
			if (!bCheck) {
				char sPr[64];
				DateTime dt1, dt2;
				printform_PrintReportDateHeader2(&tran_info, title);

				terminal_getDateTime(&dt1);
				dateTime_convertDateFromGregorianToPersian(&dt2, &dt1);

				sprintf(sPr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
				printform_PrintField(TR("را فشار دهید", "Print Current Date"), sPr);

			}
			bCheck = true;
			printform_PrintShift(&Shift_info, terminalConfig_getMerchantCurrentShift(szTerminalID));
			nCounter++;
			if (!printform_printForce(false, false))
				break;
		}
		if (!fileManagement_seekInFile(fileManagement, (long)((long)0 - (long)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (bCheck) {
		char sTmp[13];
		sprintf(sTmp, "%u", nCounter);
		printform_PrintAmount(TR("مبلغ کل شارژ", "Reports All Shifts"), sTmp, 0);
		printer_printShaparakLogo(0);

		printform_printForce(true, false);
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
		//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
    }
	PrnInit();
	fileManagement_closeFile(fileManagement);
}
bool merchant_LoadCurrentShift(const char* szTerminalID) {//terminalConfig_loadShift
	FileManagement* fs;
	bool bRead = false;
	int nShiftSize = sizeof(Shift);

	if (0 != (fs = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID)))) {
		fileManagement_seekInFile(fs, 0, FILE_SEEK_FROM_END);
		fileManagement_seekInFile(fs, -nShiftSize, FILE_SEEK_FROM_CURRENT);
		if (fileManagement_readFromFile(fs, terminalConfig_getMerchantCurrentShift(szTerminalID), nShiftSize) == nShiftSize) {
			bRead = true;
		}
		fileManagement_closeFile(fs);
	}

	if (false == bRead) {
		memset(terminalConfig_getMerchantCurrentShift(szTerminalID), 0, nShiftSize);
		strncpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftCode, "SHFT", 4);

		terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber = 1;

		terminal_getDateTime(&terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime);
		strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfBillTransactions, "000000000000");
		strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfChargeTransactions, "000000000000");
		strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfPurchaseTransactions, "000000000000");

		if (0 != (fs = fileManagement_createFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID)))) {
			fileManagement_writeInFile(fs, terminalConfig_getMerchantCurrentShift(szTerminalID), nShiftSize);
			fileManagement_closeFile(fs);
		}
	}
	return bRead;
}
void merchant_ShowShiftsAll(void) {
	int nCounter;
	int ret;
	bool bCheck = false;
	char amttotal[13];
	Shift Shift_info;
	Shift sh;
	DateTime startDate, endDate, dt1, dt2;
	FileManagement* pFs;
	Transaction tran_info;
	char shiftUser[10 + 1] = { 0 };
	char sDatePr[64];
	char szTerminalID[9];
	char szMerchantID[16];


	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}
	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("پایانه/شیفت/زمان", "Calculating"), NULL, BOTTOM, NULL);
	if (!merchant_LoadShift(szTerminalID, 1, &sh))  //load first shift into sh //BUG: if called after open file, somehow this function affects file position!
		goto Reset;

	//Check for any Transcaction
	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}
	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}
	fileManagement_closeFile(pFs);

	pFs = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		goto Reset;
	}
	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		goto Reset;
	}


	nCounter = 0;
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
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
		dateTime_convertDateFromGregorianToPersian(&dt1, &startDate);
		startDate.year = dt1.year;
		startDate.month = dt1.month;
		startDate.day = dt1.day;
		//End
		terminal_getDateTime(&endDate);
		dateTime_convertDateFromGregorianToPersian(&dt2, &endDate);
		endDate.year = dt2.year;
		endDate.month = dt2.month;
		endDate.day = dt2.day;

		//sprintf(sDatePr, "%04d/%02d/%02d - %04d/%02d/%02d", startDate.Year, startDate.Month, startDate.Day, endDate.Year, endDate.Month, endDate.Day);
		sprintf(sDatePr, "%02d:%02d  %02d/%02d/%02d     %02d:%02d  %02d/%02d/%02d", startDate.hour, startDate.minutes, startDate.day,
			startDate.month, startDate.year % 100, endDate.hour, endDate.minutes, endDate.day, endDate.month, endDate.year % 100);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		//printer_PrintLine(sDatePr, 'C');
		printer_PrintLine(sDatePr, 'C');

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
	while ((ret = pv_merchant_ReceiveShift_AllUsers(pFs, &Shift_info, &dt1, &dt2, terminalConfig_getMerchantCurrentShift(szTerminalID))) > 0) {

		if (ret == 2) {
			bCheck = true;
			printform_PrintShift(&Shift_info, terminalConfig_getMerchantCurrentShift(szTerminalID));
			nCounter++;
			if (!printform_printForce(false, false))
				break;
		}
		if (!fileManagement_seekInFile(pFs, 0 - ((int)sizeof(Shift_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (bCheck) {
		char sTmp[13];
		sprintf(sTmp, "%u", nCounter);
		printform_PrintAmount(TR("مبلغ کل شارژ", "Reports All Shifts"), sTmp, 0);

		printer_printShaparakLogo(0);

		printform_printForce(true, false);
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
		// uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("گزارش شیفتها", "Error Shift File Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
	fileManagement_closeFile(pFs);
Reset:
	PrnInit();
	return;
}
void merchant_ShowCurrentShift(void) {
	char msg_ShiftType[32] = { 0 };
	char msg_ShiftNo[32] = { 0 };
	char msg_ShiftStart[32] = { 0 };
	char buffer[256];
	char szTime[64], szDate[64];
	DateTime dt;
	
	char szTerminalID[9];
	char szMerchantID[16];

	if (terminalConfig_getShiftStatus() == false) {
		ui_showShiftNotActive();
		screen_clear();
		return false;

	}

	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}
	sprintf(szTime,
		"%2.2d:%2.2d",
		terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.hour,
		terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.minutes);

	dateTime_convertDateFromGregorianToPersian(&dt,&terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime);
	sprintf(szDate, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

	strcpy(buffer, szTime);

	switch (screen_isColor()) {
	case true:
		strcat(buffer, "\x20\x20\x20");
		break;
	case false:
		strcat(buffer, "\x20\x20\x20\x20");
		break;
	}

	strcat(buffer, szDate);

	memset(msg_ShiftType, 0, sizeof(msg_ShiftType));
	memset(msg_ShiftNo, 0, sizeof(msg_ShiftNo));


	screen_clear();

	strcpy(msg_ShiftType, TR_CP1256("عدم ارسال پاسخ تراکنش", "Merchant Shift"));
	strcat(msg_ShiftType, "\x20");

	strcat(msg_ShiftType, TR_CP1256("ارتباط وای فای یافت نشد", "Shift Normal"));
	sprintf(msg_ShiftNo, "%s : %d", TR_CP1256("شیفت جاری", "Shift No"), terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber);

	switch (screen_isColor()) {
	case true:
		sprintf(msg_ShiftStart, "%s : %s", TR_CP1256("تعداد کل شیفتها", "Shift Date Start"), buffer);
		break;
	case false:
		sprintf(msg_ShiftStart, "%s", buffer);
		break;
	}




	displayShowTextTitle(TR_CP1256("پرداخت قبض", "Current Shift"));
	//screen_showStringOnCenter(2 , msg_ShiftType);
	screen_showStringOnCenter(1, msg_ShiftNo);
	screen_showStringOnCenter(2, msg_ShiftStart);
	screen_showStringOnCenter(3, TR_CP1256("آیا رسید فروشگاه", "Print Merchant Receipt"));

	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
	{
		char yes[8];
		char no[8];
		char buffer[256];
		int nYes, nNo, nSpace;
		int nWidth = 0;
		int nHeight;
		int nSpaces = 0;
	
	
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
	
		strcpy(yes, TR_CP1256("بله", "Yes"));
		strcpy(no, TR_CP1256("خیر", "No"));
	
		fontManagement_arabic_convertStringToPaxPS(yes, -1, 1);
		fontManagement_arabic_convertStringToPaxPS(no, -1, 1);
	
		nYes = screen_arabicFont_getStringWidth((uchar*)yes);
		nNo = screen_arabicFont_getStringWidth((uchar*)no);
		nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

		switch (screen_isColor()) {
		case true:
			nWidth = 300;
			break;
		case false:
			ScrGetLcdSize(&nWidth, &nHeight);
			break;
		}

		
		strcpy(buffer, yes);
		while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
			strcat(buffer, "\x20");
			nSpaces++;
		}
		strcat(buffer, no);
		

		screen_showStringOnCenter(((screen_isColor() == true) ? 4 : 3), buffer);
	}
	break;
	}

	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			merchant_ShowShiftsbyNumber(1, szTerminalID, szMerchantID);
			screen_clear();
			return;// true;
		case KBD_CANCEL:
			screen_clear();
			return;// false;
		}
		timer_createDelay(100);
	}
	screen_clear();
	return;// true;
}
bool merchant_LoadShift(const char* szTerminalID, int nShift,   Shift* pShift) {
	FileManagement* fs;
	bool bRead = false;

	if (0 != (fs = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID)))) {
		int res = fileManagement_seekInFile(fs, 0, FILE_SEEK_FROM_START);
		while (res && (0 < --nShift))
			res = fileManagement_seekInFile(fs, sizeof(Shift), FILE_SEEK_FROM_CURRENT);
		if (res) {
			if (fileManagement_readFromFile(fs, pShift, sizeof(  Shift))
				== sizeof(  Shift))
				bRead = true;
		}
		fileManagement_closeFile(fs);
	}
	return bRead;
}
bool merchant_SaveCurrentShift(const char* szTerminalID) {
	FileManagement* fileManagement = NULL;
	int nShiftSize = sizeof(Shift);

	if (NULL != (fileManagement = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID)))) {
		fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
		fileManagement_seekInFile(fileManagement, -nShiftSize, FILE_SEEK_FROM_CURRENT);

		fileManagement_writeInFile(fileManagement, terminalConfig_getMerchantCurrentShift(szTerminalID), nShiftSize);
		fileManagement_closeFile(fileManagement);

		return true;
	}
	return false;
}
bool merchant_ResetShift(const char* szTerminalID) {

	FileManagement* fileManagement;
	Transaction transaction;


	// Second implementation //Better Memory management
	{
		FileManagement* pFsTemp;
		pFsTemp = fileManagement_createFile(FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS);

		if ((fileManagement = fileManagement_openFile((char*)terminalConfig_getAllTransactionsFileName(szTerminalID))) != 0 ) {
				fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_START);
				while (fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction))) {
						if (transaction.nShift) {
								break;
						}
					fileManagement_writeInFile(pFsTemp, &transaction, sizeof(Transaction));
				}
			fileManagement_deleteFile(fileManagement);
			fileManagement_renameFile((char*)FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS, (char*)terminalConfig_getAllTransactionsFileName(szTerminalID)); //old name, New name
		}
		fileManagement_closeFile(pFsTemp);
	}
	//---------------------------------------------------------------------------------------------------------
	return true;
}
bool merchant_ResetCurrentShift(const char* szTerminalID) {
	short nShift;
	FileManagement* fileManagement;
	Transaction transaction;

	char shiftUser[10 + 1] = { 0 };

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0)
	//	merchant_LoadCurrentShift(szTerminalID);
	nShift = terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber;



	// Second implementation //Better Memory management
	{
		FileManagement* pFsTemp;
		pFsTemp = fileManagement_createFile(FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS);

		fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
		fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_START);

		while (fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction)) == sizeof(Transaction)) {
			if (transaction.nShift == nShift) {
				break;
			}
			fileManagement_writeInFile(pFsTemp, &transaction, sizeof(Transaction));
		}

		fileManagement_deleteFile(fileManagement);
		fileManagement_renameFile((char *)FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS, (char *)terminalConfig_getAllTransactionsFileName(szTerminalID)); //old name, New name
		fileManagement_closeFile(pFsTemp);
	}
	//---------------------------------------------------------------------------------------------------------
	memset(terminalConfig_getMerchantCurrentShift(szTerminalID), 0, sizeof(Shift));
	strncpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftCode, "SHFT",4);

	terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber = (nShift) % 3000;

	terminal_getDateTime(&terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime);


	strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfBillTransactions, "000000000000");
	strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfChargeTransactions, "000000000000");
	strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfPurchaseTransactions, "000000000000");

	if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0) {
		fileManagement_deleteFileByName((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
		terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber = 1;
		fileManagement = fileManagement_createFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	}
	else {
		fileManagement = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	}
	fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
	fileManagement_seekInFile(fileManagement, -(int)sizeof(Shift), FILE_SEEK_FROM_CURRENT);  //SEEK_CUR //was a BUG: "SEEK_CUR" 's value is different from ProlinOs
	fileManagement_writeInFile(fileManagement, terminalConfig_getMerchantCurrentShift(szTerminalID), sizeof(Shift));
	fileManagement_closeFile(fileManagement);
	return true;
}
bool merchant_AddNewShift(const char* szTerminalID) {
	int nTemp;
	FileManagement* fs;
	char shiftUser[10 + 1] = { 0 };

	//if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0)
	//	merchant_LoadCurrentShift(szTerminalID);
	nTemp = terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber;
	terminal_getDateTime(&terminalConfig_getMerchantCurrentShift(szTerminalID)->endGregorianDateTime);
	merchant_SaveCurrentShift(szTerminalID);

	memset(terminalConfig_getMerchantCurrentShift(szTerminalID), 0, sizeof( Shift));
	strncpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftCode, "SHFT", 4);

	terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber = (nTemp + 1) % 3000;

	terminal_getDateTime(&terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime);
	strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfBillTransactions, "000000000000");
	strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfChargeTransactions, "000000000000");
	strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfPurchaseTransactions, "000000000000");

	if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber == 0) {
		fileManagement_deleteFileByName((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
		terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber = 1;
		fs = fileManagement_createFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	}
	else {
		fs = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	}
	fileManagement_seekInFile(fs, 0, FILE_SEEK_FROM_END);
	fileManagement_writeInFile(fs, terminalConfig_getMerchantCurrentShift(szTerminalID), sizeof( Shift));
	fileManagement_closeFile(fs);

	return true;
}
void merchant_AddTrans2Shift(const Transaction* pTrans) {
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_AddTrans2Shift");
	switch (pTrans->cIsoMsgType) {
	case isoSale:
	case isoSale:
	case isoSalewID:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
		terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->numberOfPurchaseTransactions++;
		common_AddAmounts(pTrans->amount, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfPurchaseTransactions, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfPurchaseTransactions);
		break;
	case isoSale:
	case isoSale:
			break;
	case isoNormalCharge:
	case isoDirectCharge:
		terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->numberOfChargeTransactions++;
		common_AddAmounts(pTrans->amount, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfChargeTransactions, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfChargeTransactions);
		break;
	case isoBillPayment:
		terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->numberOfBillTransactions++;
		common_AddAmounts(pTrans->amount, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfBillTransactions, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfBillTransactions);
		break;
	default:
		return;
	}
	terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->numberOfTotalTransactions++;

	merchant_SaveCurrentShift(pTrans->terminalId);
}

void terminal_shifts_reset(bool bWrnng, const char* terminalID) {
	bool bContinue = true;
	Transaction tran_info;
	int ret;

	if (*terminalID == '\0')
		return;
	if (bWrnng)
		bContinue = uiShowDialog(DIALOG_CANCEL_OK, 3, TR("ریست شیفت", "Show Continue Reset Shifts"), TR("حذف شیفتها تمامی تراکنش", "Show Continue Reset Shifts"), TR("و شیفتها را پاک میکند", "Show Continue Reset Shifts"));
	if (bContinue == true) {
		FileManagement* fileManagement;		
		FileManagement* transFile;		
		//fileManagement_deleteFileByName(FILE_NAME_OF_ISACO_LAST_TRANSACTION);
		//fileManagement_deleteFileByName(FILE_NAME_OF_ALL_FUEL_TRANSACTION);
		

		//fileManagement_deleteFileByName((char *)terminalConfig_getAllTransactionsFileName(terminalID));
		merchant_ResetShift(terminalID);

		//shift_section//////
		if (terminalConfig_getShiftStatus() == true) {
			fileManagement_deleteFileByName((char*)terminalConfig_getMerchantShiftsFileName(terminalID));

			memset(terminalConfig_getMerchantCurrentShift(terminalID), 0, sizeof(Shift));
			terminalConfig_getMerchantCurrentShift(terminalID)->shiftNumber = 1;
			strncpy(terminalConfig_getMerchantCurrentShift(terminalID)->shiftCode, "SHFT", 4);

			terminal_getDateTime(&terminalConfig_getMerchantCurrentShift(terminalID)->startGregorianDateTime);
			strcpy(terminalConfig_getMerchantCurrentShift(terminalID)->amountOfBillTransactions, "000000000000");
			strcpy(terminalConfig_getMerchantCurrentShift(terminalID)->amountOfChargeTransactions, "000000000000");
			strcpy(terminalConfig_getMerchantCurrentShift(terminalID)->amountOfPurchaseTransactions, "000000000000");

			fileManagement = fileManagement_createFile((char*)terminalConfig_getMerchantShiftsFileName(terminalID));
			fileManagement_writeInFile(fileManagement, terminalConfig_getMerchantCurrentShift(terminalID), sizeof(Shift));
			fileManagement_closeFile(fileManagement);
			if (bWrnng)
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("تغییر شیفت", "Change Shift Done"));
		}
		//////////////////////////////////////////////////////////////////
	}
}
void terminal_shifts_resetShiftsReports(bool inputboolean) {
	bool reportStatus;
	char szTerminalID[8 + 1];
	char szMerchantID[15 + 1];
	char keyPressedByUser = -1;
	if (!terminal_checkShift()) {
		ui_showTerminalHasNoShift();

		return;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}

	if (inputboolean == true)
		reportStatus = uiShowDialog(DIALOG_CANCEL_OK, 2, TR("چاپ رسید از گزارشات", "Transactions Report"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"));
	else
		reportStatus = uiShowDialog(DIALOG_CANCEL_OK, 2, TR("فایل شیفت یافت نشد", "Merchant Shift Report"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"));
	//if (reportStatus) {
	//	if (!inputboolean)
	//		merchant_ShowShiftsAll();
	//	else
	//		terminal_showTransactionsAll(true);
	//}

	switch (reportStatus) {
	case true:
		switch (inputboolean) {
		case true:
			terminal_showTransactionsAll(true);
			break;
		case false:
			merchant_ShowShiftsAll();
			break;
		}
		break;
	case false:
		break;
	}



	//Reset:
	PrnInit();
	if (!uiShowDialog(DIALOG_CANCEL_OK,
		3,
		inputboolean ? TR("بازه زمانی وارد شده", "Show Continue Reset Transactions") : TR("ریست شیفت", "Show Continue Reset Shifts"), terminalConfig_getShiftStatus() ? TR("حذف شیفتها تمامی تراکنش", "Show Continue Reset Shifts") : -1, TR("و شیفتها را پاک میکند", "Show Continue Reset Shifts"))) {
		;
		////This added by Moslehi for testing
		//return;
	}
	else {
		terminal_shifts_reset(false, szTerminalID);
		if (terminalConfig_getShiftStatus() == true) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("تغییر شیفت", "Change Shift Done"));
		}

	}
	return;
}


void terminal_startAllshifts() {
	Shift* p;
	p = terminalConfig_getMerchantCurrentShift(terminalConfig_getMainTerminalId());
	if (p && p->shiftNumber == 0) {

		merchant_LoadCurrentShift(terminalConfig_getMainTerminalId());
	}				
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		p = terminalConfig_getMerchantCurrentShift(terminalConfig_getSubTerminalId(i));
		if (p && p->shiftNumber == 0) {
			merchant_LoadCurrentShift(terminalConfig_getSubTerminalId(i));
		}
	}
}
bool terminal_checkShift() {
	Shift* p;
	p = terminalConfig_getMerchantCurrentShift(terminalConfig_getMainTerminalId());
	if (p && p->shiftNumber == 0) {
		return false;
	}				
	return true;

}
bool merchant_LoadCurrentShift_v2(const char* szTerminalID) {//terminalConfig_loadShift
	FileManagement* fs;
	bool bRead = false;
	int nShiftSize = sizeof(Shift);

	if (0 != (fs = fileManagement_openFile((char*)terminalConfig_getMerchantShiftsFileName(szTerminalID)))) {
		fileManagement_seekInFile(fs, 0, FILE_SEEK_FROM_END);
		fileManagement_seekInFile(fs, -nShiftSize, FILE_SEEK_FROM_CURRENT);
		if (fileManagement_readFromFile(fs, terminalConfig_getMerchantCurrentShift(szTerminalID), nShiftSize) == nShiftSize) {
			bRead = true;
		}
		fileManagement_closeFile(fs);
	}

	return bRead;
}









