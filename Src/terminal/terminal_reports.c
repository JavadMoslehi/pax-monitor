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

void merchant_SaveSecondaryReceipt(Transaction* lpTranInfo) {
	FileManagement* fSecondaryPrint;
	if (lpTranInfo->messageTypeId == 200 && lpTranInfo->processCode == 0) {
		lpTranInfo->bSecondaryPrint = true;
		fileManagement_deleteFileByName(FILE_NAME_OF_SECONDARY_PRINT);
		fSecondaryPrint = fileManagement_createFile(FILE_NAME_OF_SECONDARY_PRINT);
		if (fSecondaryPrint) {
			fileManagement_saveTransactionObjectWithoutPassword(fSecondaryPrint, lpTranInfo);
			fileManagement_closeFile(fSecondaryPrint);
		}
	}
}
bool merchant_PrintSecondaryReceipt(void) {
	FileManagement* fSecondaryPrint = fileManagement_openFile(FILE_NAME_OF_SECONDARY_PRINT);
	if (fSecondaryPrint) {
		Transaction TranInfo;
		if (fileManagement_readFromFile(fSecondaryPrint, &TranInfo, sizeof(Transaction)) == sizeof(Transaction)) {
			fileManagement_closeFile(fSecondaryPrint);
			TranInfo.bSecondaryPrint = true;
			TranInfo.nPrintType = PRINT_TYPE_FULL;
			if (TranInfo.processCode == 0 && TranInfo.messageTypeId == 200) {
				reciept_paper_printTransaction(&TranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
				return true;
			}
			else {
				ui_ShowSecondaryReceiptError();
				return false;
			}
		}
		else {
			ui_ShowSecondaryReceiptError();
			return false;
		}
	}
	ui_ShowSecondaryReceiptError();
	return false;
}
bool terminal_isExistTransactionInFileNameByReferenceNumber(Transaction* inputTransaction, char* terminalId) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	Transaction transaction;
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 1 ");


	if (!(fileManagement = fileManagement_openFile((char*)terminalConfig_getAllTransactionsFileName(terminalId)))) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 2 ");
		return false;
	}
	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 3 ");
		fileManagement_closeFile(fileManagement);
		return false;
	}
	while (pv_merchant_ReceiveTransaction2(fileManagement, &transaction, 0, 0)) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 4 ");
		if (strcmp(transaction.referenceNumber, inputTransaction->referenceNumber) == 0) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 5 ");
			fileManagement_closeFile(fileManagement);
			return true;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 6 ");

		if (!fileManagement_seekInFile(fileManagement, 0 - ((int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 7 ");
			break;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 8 ");
		transaction_reset(&transaction);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 9 ");
			}
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_isExistTransactionInFileNameByReferenceNumber() 10 ");
	fileManagement_closeFile(fileManagement);
	return false;
}
bool merchant_detectIsDuplicateTransactionByReferenceNumber(Transaction* inputTransaction) {
	int i;
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 1 ");
	for (i = 0; i < (1 /*main and charge*/ + terminalConfig_getSubLengthBusinessId()); i++) {
		char* p;

		switch (i) {
		case 0:
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 2 ");
		p = terminalConfig_getMainTerminalId();
			break;
		default:
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 3 ");
			p = terminalConfig_getSubTerminalId(i - 1);
			break;
		}
		if (terminal_isExistTransactionInFileNameByReferenceNumber(inputTransaction, p) == true) {
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_detectIsDuplicateTransactionByReferenceNumber() 4 ");
			return true;
		}

		LOG_DBG(LOG_MOD_TERMINAL, "----------------------------------------------------------");
	}
	return false;
}
//This is main function in 2.3.33



//This is main function in version 2.3.34

bool merchant_SaveAllTransaction(Transaction* transaction) {
	bool mustBeChangedFromIsoIsacoVerifyToIsacoFinancial = false;
	bool mustBeChangedFromIsoFuelVerifyToIsoFuel = false;
	bool savingStatus = false;
	bool bRes = false;
	char szAmt[12 + 1];
	const char* fileName = terminalConfig_getAllTransactionsFileName(transaction->terminalId);
	LOG_DBG(LOG_MOD_FILE, "fileName: %s", fileName);
	//=========================================================================================================
	switch (transaction->cIsoMsgType) {
}
	//=========================================================================================================	
	if (merchant_detectIsDuplicateTransactionByReferenceNumber(transaction) == true) {
		LOG_MARK(LOG_MOD_FILE);
		return true;
	}
	LOG_MARK(LOG_MOD_FILE);
	//=========================================================================================================
	if (transaction->cIsoMsgType == (-999)) {
		transaction->cIsoMsgType = (-999);
		mustBeChangedFromIsoIsacoVerifyToIsacoFinancial = true;
	}
	if (transaction->cIsoMsgType == (-999)) {
		transaction->cIsoMsgType = (-999);
		mustBeChangedFromIsoFuelVerifyToIsoFuel = true;
	}
	//====================================================================================================
	switch (transaction->cIsoMsgType) {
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

		savingStatus = true;

		break;
	default:

		break;
	}
	LOG_DBG(LOG_MOD_FILE, "savingStatus: %s", string_boolalpha(savingStatus));

	if (savingStatus) {
		if (0) {}
		if (transaction_writeAtTheEndOfFile(transaction, fileName) > 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_SaveAllTransaction() 9");
#endif
			if (terminalConfig_getShiftStatus()) {
				merchant_AddTrans2Shift(transaction);
			}
			bRes = true;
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
			bRes = false;
		}
		if (0) {}
	}


	if (mustBeChangedFromIsoIsacoVerifyToIsacoFinancial == true
		&&
		transaction->cIsoMsgType == (-999)) {
		transaction->cIsoMsgType = (-999);
		mustBeChangedFromIsoIsacoVerifyToIsacoFinancial = false;
	}
	if (mustBeChangedFromIsoFuelVerifyToIsoFuel == true
		&&
		transaction->cIsoMsgType == (-999)) {
		transaction->cIsoMsgType = (-999);
		mustBeChangedFromIsoFuelVerifyToIsoFuel = false;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_SaveAllTransaction() 12");
#endif
	return bRes;
}

void merchant_ShowTransactionByFactorNumber(void) {
	DateTime dtGerg;
	Transaction tran_info;
	int FactorNum = ui_GetFactorNumber();
	if (pv_FindTransactionByFactorNumber(FactorNum, &tran_info)) {
		if (FactorNum != -1 && ui_GetShamsiDate(&dtGerg, TR("سرویس غیر فعال", "Please Enter Invoice Date"), TR("تاریخ فاکتور را", "Please Enter Invoice Date"))) {
			if (pv_FindTransaction(FactorNum, &dtGerg, &tran_info)) {
				if (tran_info.processCode == 0 && tran_info.messageTypeId == 200) {
					tran_info.nPrintType = PRINT_TYPE_FULL;
					tran_info.bSecondaryPrint = true;
					reciept_paper_printTransaction(&tran_info, RECIEPT_PAPER_IS_FOR_CUSTOMER);
				}
			}
			else {
				ui_TransactionNotFound();
			}
		}
	}
	else {
		ui_TransactionNotFound();
	}
}
bool pv_CheckTransaction( Transaction* strTran, DateTime* dtGreg, int factorNum) {
	return factorNum == strTran->traceNumber &&
		dtGreg->year == strTran->gregorianDateTime.year &&
		dtGreg->month == strTran->gregorianDateTime.month &&
		dtGreg->day == strTran->gregorianDateTime.day;
}
bool pv_CheckTransactionByFactor( Transaction* strTran, int factorNum) {
	if (factorNum == strTran->traceNumber) {
		return true;
	}
	else {
		return false;
	}
}
bool pv_FindTransaction(int nFactorNumber, DateTime* dtDate,  Transaction* result) {
	bool bRet = false;
	
	FileManagement* fs = fileManagement_openFile(terminalConfig_getMainAllTransactionsFileName());
	if (fs) {
		while (fileManagement_readFromFile(fs, result, sizeof( Transaction)) == sizeof( Transaction)) {
			if (pv_CheckTransaction(result, dtDate, nFactorNumber)) {
				bRet = true;
				break;
			}
		}
		fileManagement_closeFile(fs);
	} else {
		;
	}
	return bRet;
}
bool pv_FindTransactionByFactorNumber(int nFactorNumber,  Transaction* result) {
	bool bRet = false;
	FileManagement* fs = fileManagement_openFile(terminalConfig_getMainAllTransactionsFileName());
	if (fs) {
		while (fileManagement_readFromFile(fs, result, sizeof( Transaction)) == sizeof( Transaction)) {
			if (pv_CheckTransactionByFactor(result, nFactorNumber)) {

				bRet = true;
				break;
			}
		}
		fileManagement_closeFile(fs);
	}
	else {
		;
	}
	return bRet;
}






bool pv_merchant_ReceiveTransaction(FileManagement* fs, Transaction* tran, DateTime* sDate, DateTime* eDate) {
	bool bRet = false;
	int nsizeFS;
	char sdate[9] = { 0 };
	char edate[9] = { 0 };
	char datetran[9] = { 0 };
	int nLenghtTran;

	nLenghtTran = sizeof( Transaction);
	if (fs) {
		nsizeFS = fileManagement_readFromFile(fs, tran, nLenghtTran);
		if (nsizeFS == nLenghtTran) {
			if (sDate == NULL && eDate == NULL) {
				bRet = true;
			}
			else {
				dateTime_convertDateToString(&tran->gregorianDateTime, datetran);
				dateTime_convertDateToString(sDate, sdate);
				dateTime_convertDateToString(eDate, edate);
				if (strncmp(datetran, sdate, 8) >= 0 && strncmp(edate, datetran, 8) >= 0) {
					bRet = true;
				}

			}
		}
		else {
			bRet = false;
		}
	}
	else {
		bRet = false;
	}
	return bRet;
}
int pv_merchant_ReceiveTransaction2(FileManagement* fileManagement, Transaction* transaction, DateTime* startDateTime, DateTime* endDateTime) {
	int bRet = 0;
	char startDateString[8 + 1] = { 0 };
	char endDateString[8 + 1] = { 0 };
	char transactionDateString[8 + 1] = { 0 };

	if (fileManagement) {
		if (!fileManagement_seekInFile(fileManagement, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, sizeof(Transaction)), FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		if (fileManagement_readFromFile(fileManagement, transaction, sizeof(Transaction)) == sizeof(Transaction)) {
			bRet = 1;
			if ((startDateTime == (DateTime*)NULL) && (endDateTime == (DateTime*)NULL)) {
				bRet = 2;
			}
			else {
				DateTime dt;
				dateTime_convertDateFromGregorianToPersian(&dt, &transaction->gregorianDateTime);
				dateTime_convertDateToString(&dt, transactionDateString);
				dateTime_convertDateToString(startDateTime, startDateString);
				dateTime_convertDateToString(endDateTime, endDateString);
				if ((strncmp(transactionDateString, startDateString, 8) >= 0) && (strncmp(endDateString, transactionDateString, 8) >= 0)) {
					bRet = 2;
				}
			}
		}
	}
	return bRet;
}
int pv_merchant_ReceiveTransactionDateTime(FileManagement* fs, Transaction* tran, DateTime* sDate, DateTime* eDate, DateTime* sTime, DateTime* eTime) {
	int bRet = 0;
	int nsizeFS;
	char sdate[9] = { 0 };
	char edate[9] = { 0 };
	char stime[5] = { 0 };
	char etime[5] = { 0 };
	char datetran[9] = { 0 };
	char timetran[5] = { 0 };
	int nLenghtTran;


	nLenghtTran = sizeof(Transaction);
	if (fs) {
		if (!fileManagement_seekInFile(fs, -nLenghtTran, FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		nsizeFS = fileManagement_readFromFile(fs, tran, nLenghtTran);
		if (nsizeFS == nLenghtTran) {
			bRet = 1;
			if (sDate == NULL && eDate == NULL) {
				bRet = 2;
			}
			else {
				DateTime dt;
				dateTime_convertDateFromGregorianToPersian(&dt, &tran->gregorianDateTime);
				dateTime_convertDateToString(&dt, datetran);
				dateTime_convertDateToString(sDate, sdate);
				dateTime_convertDateToString(eDate, edate);

				dateTime_convertTimeToString(&tran->gregorianDateTime, timetran);
				dateTime_convertTimeToString(sTime, stime);
				dateTime_convertTimeToString(eTime, etime);

				//FARROKHI
				if (strncmp(datetran, sdate, 8) > 0 && strncmp(edate, datetran, 8) > 0) {
					bRet = 2;
				}
				else if (strncmp(datetran, sdate, 8) == 0 && strncmp(edate, datetran, 8) == 0) {
					if (strncmp(timetran, stime, 4) >= 0 && strncmp(etime, timetran, 4) >= 0)
						bRet = 2;
				}
				else if (strncmp(datetran, sdate, 8) == 0 && strncmp(edate, datetran, 8) > 0) {
					if (strncmp(timetran, stime, 4) >= 0)
						bRet = 2;
				}
				else if (strncmp(datetran, sdate, 8) > 0 && strncmp(edate, datetran, 8) == 0) {
					if (strncmp(etime, timetran, 4) >= 0)
						bRet = 2;
				}
			}
		}
	}
	return bRet;
}

void terminal_showTransactionsbyNumber(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	FileManagement* fileManagement = (FileManagement*)NULL;

	int nCounter[5];
	char amttotal[32];
	char amttotalOil[32] = { 0 };
	char volumeTotal[32] = { 0 };
	char weighTotal_C[32] = { 0 };
	char weighTotal_B[32] = { 0 };
	bool bCheck = false;
	Transaction tran_info;
	int nNumber;
	int ret;
	int bSummary;
	char szTerminalID[9];
	char szMerchantID[16];


	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}
	LOG_MARK(LOG_MOD_TERMINAL);
	nNumber = ui_GetNumberofReport(true);
	LOG_MARK(LOG_MOD_TERMINAL);

	tran_info.bSecondaryPrint = false;
	if (nNumber <= 0) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}


	if (nNumber > MAX_FILE_COUNT) { // BUGGY: check later
		LOG_MARK(LOG_MOD_TERMINAL);
		nNumber = MAX_FILE_COUNT;
	}

	screen_clear();
	if (0 >= (bSummary = terminal_shifts_showTransactionSummary(nNumber, 0, 0, 0, 0, 0, szTerminalID))) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!fileManagement) {
		LOG_MARK(LOG_MOD_TERMINAL);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		fileManagement_closeFile(fileManagement);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("تعداد تراکنشها", "Merchant Reportnumber"));
	{
		char sDatePr[64];
		DateTime dt1;
		DateTime dt2;

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2, &dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_PrintField(TR("را فشار دهید", "Print Current Date"), sDatePr);
	}

	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotalOil, 0, sizeof(amttotalOil));
	memset(volumeTotal, 0, sizeof(volumeTotal));
	memset(weighTotal_C, 0, sizeof(weighTotal_C));
	memset(weighTotal_B, 0, sizeof(weighTotal_B));
	LOG_MARK(LOG_MOD_TERMINAL);

	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		bCheck = true;
		if (bSummary == 0x01) {
			printform_PrintPrintSettlemnet2(&tran_info);
		}
		nCounter[0]++;
		switch (tran_info.cIsoMsgType) {
		case isoSale:
		case isoSalewID:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
			nCounter[1]++;
			{
				char amttmp[32];
				strcpy(amttmp, amttotal);
				//common_AddAmounts(tran_info.Amount, amttmp, amttotal);
				common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
			}
			break;
		case isoSale:
		case isoSale:
			nCounter[4]++;
			{
				char amttmpOil[32] = { 0 };
				char weighTmp[32] = { 0 };

				if (tran_info.cIsoMsgType == isoSale) {//Gas 
					if (atoi(tran_info.billId) == 1) {	//cylinder
						long calWeight;
						char weighTmp2[32];

						memset(weighTmp, 0, sizeof(weighTmp));
						memset(weighTmp2, 0, sizeof(weighTmp2));
						strcpy(weighTmp, weighTotal_C);
						calWeight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
						sprintf(weighTmp2, "%d", calWeight);
						//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
						common_AddAmounts_Report(weighTmp2, weighTmp, weighTotal_C);
					}
					else if (atoi(tran_info.billId) == 2) { //Bulk
						memset(weighTmp, 0, sizeof(weighTmp));
						strcpy(weighTmp, weighTotal_B);
						//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
						common_AddAmounts_Report(tran_info.saleId, weighTmp, weighTotal_B);
					}
				}
				else if (tran_info.cIsoMsgType == isoSale) {//Oil
					memset(weighTmp, 0, sizeof(weighTmp));
					strcpy(weighTmp, volumeTotal);
					//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
					common_AddAmounts_Report(tran_info.saleId, weighTmp, volumeTotal);
				}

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
		if (bSummary == 0x01) {
			if (!printform_printForce(true, false)) {
				goto Cleanup;
			}
		}
		if (--nNumber == 0)
			break;

		if (!fileManagement_seekInFile(fileManagement, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (bCheck) {
		LOG_MARK(LOG_MOD_TERMINAL);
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

			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weighTotal_B, 0);
		}

		printform_PrintSerialandVersion();

		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);

	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}

	LOG_MARK(LOG_MOD_TERMINAL);


Cleanup:
	LOG_MARK(LOG_MOD_TERMINAL);
	fileManagement_closeFile(fileManagement);
	PrnInit();
	return;
}
void terminal_showTransactionTotally_CurrentDate(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	FileManagement* fileManagement;
	int nCounter[5];
	char amttotal[32] = { 0 };
	char amttotal_charge[32] = { 0 };
	char amttotal_bill[32] = { 0 };
	char amttotalOil[32] = { 0 };
	char volumeTotal[32] = { 0 };
	char weighTotal_C[32] = { 0 };
	char weighTotal_B[32] = { 0 };
	bool bCheck = false;
	Transaction transaction;
	int nNumber = 0;
	int ret;
	int bSummary;
	char szTerminalID[8 + 1];
	char szMerchantID[15 + 1];

	DateTime GregDate;
	DateTime shamsiDate;
	DateTime startTime;
	DateTime endTime;

	transaction.bSecondaryPrint = false;
	nNumber = MAX_FILE_COUNT;

	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	terminal_getDateTime(&GregDate);
	dateTime_convertDateFromGregorianToPersian(&shamsiDate,&GregDate);
	startTime.hour = atoi("00");
	startTime.minutes = atoi("00");
	endTime.hour = atoi("23");
	endTime.minutes = atoi("59");


	screen_clear();
	if (0 >= (bSummary = terminal_shifts_showTransactionSummary(0, &shamsiDate, &shamsiDate, &startTime, &endTime, 0, szTerminalID))) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}

	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!fileManagement) {
		LOG_MARK(LOG_MOD_TERMINAL);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		fileManagement_closeFile(fileManagement);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//print header
	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(transaction.terminalId, szTerminalID);
	strcpy(transaction.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&transaction, TR("گزارش سرجمع کل", "Merchant Reporttotally Currentdate"));

	printform_PrintCurrentDateTime();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotalOil, 0, sizeof(amttotalOil));
	memset(volumeTotal, 0, sizeof(volumeTotal));
	memset(weighTotal_C, 0, sizeof(weighTotal_C));
	memset(weighTotal_B, 0, sizeof(weighTotal_B));
	memset(amttotal_charge, 0, sizeof(amttotal_charge));
	memset(amttotal_bill, 0, sizeof(amttotal_bill));

	while ((ret = pv_merchant_ReceiveTransactionDateTime(fileManagement, &transaction, &shamsiDate, &shamsiDate, &startTime, &endTime)) > 0) {
		if (ret == 2) {
			bCheck = true;
			nCounter[0]++;
			switch (transaction.cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
				nCounter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(transaction.amount, amttmp, amttotal);
					common_AddAmounts_Report(transaction.amount, amttmp, amttotal);

				}
				break;
			case isoSale:
			case isoSale:
				nCounter[4]++;
				{
					char amttmpOil[32] = { 0 };
					char weighTmp[32] = { 0 };

					if (transaction.cIsoMsgType == isoSale) {//Gas 
						if (atoi(transaction.billId) == 1) {//cylinder
							long calWeight;
							char weighTmp2[32];

							memset(weighTmp, 0, sizeof(weighTmp));
							memset(weighTmp2, 0, sizeof(weighTmp2));
							strcpy(weighTmp, weighTotal_C);
							calWeight = atol(transaction.saleId) * atol(transaction.payId); //numOfCylinder * KG
							sprintf(weighTmp2, "%d", calWeight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_AddAmounts_Report(weighTmp2, weighTmp, weighTotal_C);
						}
						else if (atoi(transaction.billId) == 2) {	 //Bulk
							memset(weighTmp, 0, sizeof(weighTmp));
							strcpy(weighTmp, weighTotal_B);
							//common_AddAmounts(transaction.saleId, weighTmp, weighTotal_B);
							common_AddAmounts_Report(transaction.saleId, weighTmp, weighTotal_B);
						}
					}
					else if (transaction.cIsoMsgType == isoSale) {//Oil
						memset(weighTmp, 0, sizeof(weighTmp));
						strcpy(weighTmp, volumeTotal);
						//common_AddAmounts(transaction.saleId, weighTmp, volumeTotal);
						common_AddAmounts_Report(transaction.saleId, weighTmp, volumeTotal);
					}

					strcpy(amttmpOil, amttotalOil);
					//common_AddAmounts(transaction.amount, amttmpOil, amttotalOil);
					common_AddAmounts_Report(transaction.amount, amttmpOil, amttotalOil);
				}
				break;
			case isoNormalCharge:
			case isoDirectCharge:
				nCounter[2]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_charge);
					//common_AddAmounts(transaction.amount, amttmp, amttotal_charge);
					common_AddAmounts_Report(transaction.amount, amttmp, amttotal_charge);
				}
				break;
			case isoBillPayment:
				nCounter[3]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_bill);
					//common_AddAmounts(transaction.amount, amttmp, amttotal_bill);
					common_AddAmounts_Report(transaction.amount, amttmp, amttotal_bill);
				}
				break;
			}
		}
		if (--nNumber == 0) {
			break;
		}
		if (!fileManagement_seekInFile(fileManagement, 0 -((int) sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	if (bCheck) {
		LOG_MARK(LOG_MOD_TERMINAL);
		char sTmp[32];

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(TR("جستجو با شماره مرجع", "Reports All Transactions"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(TR("تعداد کل تراکنشها", "Reports All Sales"), sTmp, 0);
		printform_PrintAmount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(TR("مبلغ کل سوخت", "Reports All Oil"), sTmp, 0);
		printform_PrintAmount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotalOil, 0);

		if (nCounter[4] > 0) {
			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weighTotal_B, 0);
		}
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(TR("تراکنشهای خرید", "Reports All Charges"), sTmp, 0);
		printform_PrintAmount(TR("مبلغ کل قبض", "Reports All Charge Amounts"), amttotal_charge, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), sTmp, 0);
		printform_PrintAmount(TR("گزارش شیفتها", "Reports All Bill Amounts"), amttotal_bill, 0);

		printform_PrintSerialandVersion();

		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
	LOG_MARK(LOG_MOD_TERMINAL);
Cleanup:
	LOG_MARK(LOG_MOD_TERMINAL);
	fileManagement_closeFile(fileManagement);
	PrnInit();
	return;
}
void terminal_showTransactionTotally(void) { //in Date Time report
	LOG_MARK(LOG_MOD_TERMINAL);
	FileManagement* pFs;
	int nCounter[5];
	char amttotal[32] = { 0 };
	char amttotal_charge[32] = { 0 };
	char amttotal_bill[32] = { 0 };
	char amttotalOil[32] = { 0 };
	char volumeTotal[32] = { 0 };
	char weighTotal_C[32] = { 0 };
	char weighTotal_B[32] = { 0 };
	bool bCheck = false;
	Transaction tran_info;
	int nNumber = 0;
	int ret;
	int bSummary;

	tran_info.bSecondaryPrint = false;
	nNumber = MAX_FILE_COUNT;

	screen_clear();
	if (0 >= (bSummary = terminal_shifts_showTransactionSummary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 0, reportTerminalID))) {
		return;
	}

	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(reportTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	//print header
	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("لغو توسط کاربر", "Merchant Reporttotally"));
	{
		char sDatePr[64] = { 0 };
		char sTimePr[64] = { 0 };
		printer_arabic_setReverseModePrinting(1, 1);
		sprintf(sDatePr, "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		sprintf(sTimePr, "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
		fontManagement_arabic_convertStringToPaxPS(sTimePr, -1, 0);
		printer_PrintLine(sTimePr, 'C');
		printer_arabic_setReverseModePrinting(0, 0);
	}
	printform_PrintCurrentDateTime();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotalOil, 0, sizeof(amttotalOil));
	memset(volumeTotal, 0, sizeof(volumeTotal));
	memset(weighTotal_C, 0, sizeof(weighTotal_C));
	memset(weighTotal_B, 0, sizeof(weighTotal_B));
	memset(amttotal_charge, 0, sizeof(amttotal_charge));
	memset(amttotal_bill, 0, sizeof(amttotal_bill));

	while ((ret = pv_merchant_ReceiveTransactionDateTime(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			bCheck = true;
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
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
					char weighTmp[32] = { 0 };

					if (tran_info.cIsoMsgType == isoSale) {//Gas
						if (atoi(tran_info.billId) == 1) {//cylinder
							long calWeight;
							char weighTmp2[32];

							memset(weighTmp, 0, sizeof(weighTmp));
							memset(weighTmp2, 0, sizeof(weighTmp2));
							strcpy(weighTmp, weighTotal_C);
							calWeight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
							sprintf(weighTmp2, "%d", calWeight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_AddAmounts_Report(weighTmp2, weighTmp, weighTotal_C);
						}
						else if (atoi(tran_info.billId) == 2) {//Bulk
							memset(weighTmp, 0, sizeof(weighTmp));
							strcpy(weighTmp, weighTotal_B);
							//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
							common_AddAmounts_Report(tran_info.saleId, weighTmp, weighTotal_B);
						}
					}
					else if (tran_info.cIsoMsgType == isoSale) {//Oil
						memset(weighTmp, 0, sizeof(weighTmp));
						strcpy(weighTmp, volumeTotal);
						//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
						common_AddAmounts_Report(tran_info.saleId, weighTmp, volumeTotal);
					}

					strcpy(amttmpOil, amttotalOil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_AddAmounts_Report(tran_info.amount, amttmpOil, amttotalOil);
				}
				break;
			case isoNormalCharge:
			case isoDirectCharge:
				nCounter[2]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_charge);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_charge);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal_charge);
				}
				break;
			case isoBillPayment:
				nCounter[3]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_bill);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_bill);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal_bill);
				}
				break;
			}
		}
		if (--nNumber == 0)
			break;

		if (!fileManagement_seekInFile(pFs, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (bCheck) {
		char sTmp[32];

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(TR("جستجو با شماره مرجع", "Reports All Transactions"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(TR("تعداد کل تراکنشها", "Reports All Sales"), sTmp, 0);
		printform_PrintAmount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(TR("مبلغ کل سوخت", "Reports All Oil"), sTmp, 0);
		printform_PrintAmount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotalOil, 0);

		if (nCounter[4] > 0) {
			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weighTotal_B, 0);
		}
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(TR("تراکنشهای خرید", "Reports All Charges"), sTmp, 0);
		printform_PrintAmount(TR("مبلغ کل قبض", "Reports All Charge Amounts"), amttotal_charge, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), sTmp, 0);
		printform_PrintAmount(TR("گزارش شیفتها", "Reports All Bill Amounts"), amttotal_bill, 0);

		printform_PrintSerialandVersion();


		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);

	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
	

//Cleanup:
	fileManagement_closeFile(pFs);
	PrnInit();

	return;
}
void terminal_showTransactionsAll(bool bJustPrint) {
	FileManagement* pFs;
	int nCounter[5];
	char amttotal[32] = { 0 };
	char amttotal_charge[32] = { 0 };
	char amttotal_bill[32] = { 0 };
	char amttotalOil[32] = { 0 };
	char volumeTotal[32] = { 0 };
	char weighTotal_C[32] = { 0 };
	char weighTotal_B[32] = { 0 };
	bool bCheck = false;
	 Transaction tran_info;
	int nNumber = 0;
	int ret;
	int bSummary;
	char szTerminalID[8+1];
	char szMerchantID[15+1];

	//for MERCHANT_Current_Shift Function while changing merchant
	if (!terminal_hasBusinessId()) {
		return;
	}

	tran_info.bSecondaryPrint = false;
	nNumber = MAX_FILE_COUNT;

	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}

	if (!bJustPrint) {
		screen_clear();
		if (0 >= (bSummary = terminal_shifts_showTransactionSummary(0, 0, 0, 0, 0, 0, szTerminalID))) {
			return;
		}
	}

	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//print header
	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("چاپ تراکنش ها", "Reports Transactions All"));

	printform_PrintCurrentDateTime();

	//strcpy(amttotal, "000000000000");
	//strcpy(amttotal_charge, "000000000000");
	//strcpy(amttotal_bill, "000000000000");

	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotalOil, 0, sizeof(amttotalOil));
	memset(volumeTotal, 0, sizeof(volumeTotal));
	memset(weighTotal_C, 0, sizeof(weighTotal_C));
	memset(weighTotal_B, 0, sizeof(weighTotal_B));
	memset(amttotal_charge, 0, sizeof(amttotal_charge));
	memset(amttotal_bill, 0, sizeof(amttotal_bill));

	while ((ret = pv_merchant_ReceiveTransaction2(pFs, &tran_info, 0, 0)) > 0) {
		if (ret == 2) {
			bCheck = true;
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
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
					char weighTmp[32] = { 0 };

					if (tran_info.cIsoMsgType == isoSale) {//Gas 
						if (atoi(tran_info.billId) == 1) {	//cylinder
							long calWeight;
							char weighTmp2[32];

							memset(weighTmp, 0, sizeof(weighTmp));
							memset(weighTmp2, 0, sizeof(weighTmp2));
							strcpy(weighTmp, weighTotal_C);
							calWeight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
							sprintf(weighTmp2, "%d", calWeight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_AddAmounts_Report(weighTmp2, weighTmp, weighTotal_C);
						}
						else if (atoi(tran_info.billId) == 2) { //Bulk
							memset(weighTmp, 0, sizeof(weighTmp));
							strcpy(weighTmp, weighTotal_B);
							//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
							common_AddAmounts_Report(tran_info.saleId, weighTmp, weighTotal_B);
						}
					}
					else if (tran_info.cIsoMsgType == isoSale) {//Oil
						memset(weighTmp, 0, sizeof(weighTmp));
						strcpy(weighTmp, volumeTotal);
						//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
						common_AddAmounts_Report(tran_info.saleId, weighTmp, volumeTotal);
					}

					strcpy(amttmpOil, amttotalOil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_AddAmounts_Report(tran_info.amount, amttmpOil, amttotalOil);
				}
				break;

			case isoNormalCharge:
			case isoDirectCharge:
				nCounter[2]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_charge);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_charge);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal_charge);
				}
				break;

			case isoBillPayment:
				nCounter[3]++;
				{
					char amttmp[32] = { 0 };
					strcpy(amttmp, amttotal_bill);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal_bill);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal_bill);
				}
				break;
			}
		}
		if (--nNumber == 0)
			break;

		if (!fileManagement_seekInFile(pFs, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (bCheck) {
		char sTmp[32];

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(TR("جستجو با شماره مرجع", "Reports All Transactions"), sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(TR("تعداد کل تراکنشها", "Reports All Sales"), sTmp, 0);
		printform_PrintAmount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(TR("مبلغ کل سوخت", "Reports All Oil"), sTmp, 0);
		printform_PrintAmount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotalOil, 0);

		if (nCounter[4] > 0) {
			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weighTotal_B, 0);
		}
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(TR("تراکنشهای خرید", "Reports All Charges"), sTmp, 0);
		printform_PrintAmount(TR("مبلغ کل قبض", "Reports All Charge Amounts"), amttotal_charge, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), sTmp, 0);
		printform_PrintAmount(TR("گزارش شیفتها", "Reports All Bill Amounts"), amttotal_bill, 0);

		printform_PrintSerialandVersion();

		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);

	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	fileManagement_closeFile(pFs);
	PrnInit();

	return;
}
int terminal_checkTransactionbySaleID(char* szSaleID) {
	FileManagement* pFs;
	Transaction tran_info;
	char sendBuff[1024] = { 0 };  //was 256
	char szCardNo[17];
	char snBuff[64];
	int len;
	char key[8 + 1] = "9ps)h#EH";
	char sendData[256] = { 0 };
	char sendData_enc[1024] = { 0 };
	char szid[31] = { 0 };
	char *p = sendBuff;
	char saleID[31];
	char szTerminalID[9];
	char szMerchantID[16];

	memset(saleID, 0, sizeof(saleID));
	memcpy(saleID, szSaleID, 31);

	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return -2;
	}

	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}

	while (pv_merchant_ReceiveTransaction2(pFs, &tran_info, 0, 0)) {
		if (strcmp(saleID, tran_info.saleId) == 0) {
			break;
		}

		if (!fileManagement_seekInFile(pFs, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}

	if (strcmp(szSaleID, tran_info.saleId) == 0) {
		if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_RAHAN) {
			memset(snBuff, 0, 64);
			strcpy(snBuff, "0000");
			pal_system_read_sn((uchar*)(snBuff + 4));
			if (8 != strlen(snBuff + 4))
				strcpy(snBuff + 4, "22222222"); //_TEMP_SERIAL_NO

			strncpy(szCardNo, tran_info.track2, 16);
			szCardNo[16] = '\0';
			strcpy(szid, tran_info.saleId);
			common_PadLeft(szid, 30, '0');
			//common_get

			sprintf(sendData,
				"%06d|%s|%02d|%s|%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d|%s|%s|%s|%s|%s",
				tran_info.traceNumber, tran_info.referenceNumber, tran_info.actionCode,
				snBuff, tran_info.solarDateTime.year,
				tran_info.solarDateTime.month, tran_info.solarDateTime.day,
				tran_info.gregorianDateTime.hour, tran_info.gregorianDateTime.minutes,
				tran_info.gregorianDateTime.seconds, tran_info.amount, tran_info.merchantId,
				tran_info.terminalId, szCardNo,
				szid);
			des_encrypt_pf_full(sendData, key, sendData_enc, true);
			len = strlen(sendData_enc);

			memcpy(p, "\x02", 1);
			p += 1;

			memcpy(p, sendData_enc, len);
			p += len;

			DEBUG("SENDDATA LEN");
			DEBUGDWORD(len);

			memcpy(p, "\x04", 1);
		}
		else {
			sprintf(sendBuff,
				"\x02%06d|%s|%02d|%s|%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d|%s|%s|%s|%s|%s\x04",
				tran_info.traceNumber, tran_info.referenceNumber, tran_info.actionCode,
				snBuff, tran_info.solarDateTime.year,
				tran_info.solarDateTime.month, tran_info.solarDateTime.day,
				tran_info.gregorianDateTime.hour, tran_info.gregorianDateTime.minutes,
				tran_info.gregorianDateTime.seconds, tran_info.amount, tran_info.merchantId,
				tran_info.terminalId, szCardNo,
				szid);
		}
		if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) {
			pal_serial_send((unsigned char)terminalConfig.uECRPort, (unsigned char*)sendBuff, (unsigned short)strlen(sendBuff));
		}
		else if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN) {
			NetSend(newSocket, &sendBuff, strlen(sendBuff), 0);
		}

		return 1;
	}
	else {
		return 0;
	}
	fileManagement_closeFile(pFs);
	return 0;
}
void terminal_showTransactionbyTrace(void) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	Transaction transaction = { 0 };
	char buffer[6 + 1];
	int traceNo;
	int i;

	

	if (!ui_GetTraceNumberforRep(buffer)) {
		return;
	}

	traceNo = atoi(buffer);
	transaction.bSecondaryPrint = false;

	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	//for (i = 0; i < (1/*Main and charge*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT); i++) {
	
	for (i = 0; i < 1/*Main and Charge*/ + terminalConfig_getSubLengthBusinessId(); i++) {
		char* p;
		if (
			((*(p = terminalConfig_getMainTerminalId()) == '\0') && (i == 0))
			||
			(((p = terminalConfig_getSubTerminalId(i - 1)) == 0) && (i > 1))
			) {
			break;
		}
		switch (i) {
		case 0:
			p = terminalConfig_getMainTerminalId();
			break;
		default:
			p = terminalConfig_getSubTerminalId(i - 1);
			break;
		}

		fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(p));
		if (!fileManagement) {
			continue;
		}

		if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
			fileManagement_closeFile(fileManagement);
			continue;
		}

		while (pv_merchant_ReceiveTransaction2(fileManagement, &transaction, 0, 0)) {
			if (transaction.traceNumber == traceNo) {
				break;
			}
			if (!fileManagement_seekInFile(fileManagement, 0 -((int) sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}

		if (transaction.traceNumber == traceNo) {
			reciept_paper_printTransactionAgain(&transaction);

			fileManagement_closeFile(fileManagement);
			return;
		}
		fileManagement_closeFile(fileManagement);
	}
	screen_clear();
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
	return;
}
void terminal_showTransactionbyReference(void) {
	FileManagement* fileManagment=(FileManagement*)NULL;
	Transaction tran_info;
	char buffer[13];
	int i;

	if (!ui_GetRerefenceNumberforRep(buffer)) {
		return;
	}

	tran_info.bSecondaryPrint = false;


	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	for (i = 0; i < 1/*Main and Charge*/ + terminalConfig_getSubLengthBusinessId(); i++) {
		char* p;
		if (
			((*(p = terminalConfig_getMainTerminalId()) == '\0') && (i == 0))
			||
			(((p = terminalConfig_getSubTerminalId(i - 1)) == 0) && (i > 1))
			) {
			break;
		}
		switch (i) {
		case 0:
			p = terminalConfig_getMainTerminalId();
			break;
		default:
			p = terminalConfig_getSubTerminalId(i - 1);
			break;
		}



		fileManagment = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(p));
		if (!fileManagment) {
			continue;
		}

		if (!fileManagement_seekInFile(fileManagment, 0, FILE_SEEK_FROM_END)) {
			//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
			fileManagement_closeFile(fileManagment);
			continue;
		}

		while (pv_merchant_ReceiveTransaction2(fileManagment, &tran_info, 0, 0)) {
			if (strcmp(tran_info.referenceNumber, buffer) == 0) {
				break;
			}
			if (!fileManagement_seekInFile(fileManagment, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}

		if (strcmp(tran_info.referenceNumber, buffer) == 0) {
			reciept_paper_printTransactionAgain(&tran_info);

			fileManagement_closeFile(fileManagment);
			return;
		}
		fileManagement_closeFile(fileManagment);
	}
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
	return;
}

Transaction* terminal_getLastTransactionFromFileByTerminalId(Transaction* outputTransaction, char* inputTerminalId) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	Transaction transaction = { 0 };
	if (!(fileManagement = fileManagement_openFile((char*)terminalConfig_getAllTransactionsFileName(inputTerminalId)))) {
		memset(outputTransaction, 0, sizeof(Transaction));
		return (Transaction*)NULL;
	}
	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		memset(outputTransaction, 0, sizeof(Transaction));
		fileManagement_closeFile(fileManagement);
		return (Transaction*)NULL;
	}
	if (pv_merchant_ReceiveTransaction2(fileManagement, &transaction, 0, 0)) {
		memcpy(outputTransaction, &transaction, sizeof(transaction));
		fileManagement_closeFile(fileManagement);
		return outputTransaction;
	}
	fileManagement_closeFile(fileManagement);
	return (Transaction*)NULL;
}
void terminal_showTransactionLast(void) {
	Transaction transaction = { 0 };
	char terminalId[8 + 1];
	char merchantId[15 + 1];
	LOG_MARK(LOG_MOD_TERMINAL);


	if (!ui_getMerchantIdAndTerminalIdFromUser(terminalId, merchantId, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return;
	}
	LOG_DBG(LOG_MOD_TERMINAL, "terminalId: %s", terminalId);
	LOG_DBG(LOG_MOD_TERMINAL, "merchantId: %s", merchantId);


	if (terminal_getLastTransactionFromFileByTerminalId(&transaction, terminalId)) {
		LOG_MARK(LOG_MOD_TERMINAL);

		transaction_debug(&transaction);
		if (merchant_ShowLastTransactionSummary(&transaction)) {
			LOG_MARK(LOG_MOD_TERMINAL);
			reciept_paper_printTransactionAgain(&transaction);
		}
	}
	else {
		LOG_MARK(LOG_MOD_TERMINAL);

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
	}
	LOG_MARK(LOG_MOD_TERMINAL);

	return;
}
void terminal_showTransactionbyDate(void) {
	FileManagement* pFs;
	int nCounter[5];
	char amttotal[32];
	char amttotalOil[32] = { 0 };
	char volumeTotal[32] = { 0 };
	char weighTotal_C[32] = { 0 };
	char weighTotal_B[32] = { 0 };
	bool bCheck = false;
	int ret;
	DateTime startDate;
	DateTime endDate;
	 Transaction tran_info;
	int bSummary = 0;
	char szTerminalID[9], szMerchantID[16];

	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}

	tran_info.bSecondaryPrint = false;
	if (!ui_GetShamsiDate(&startDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش", "Merchant Reportsartdate")))
		return;
	if (!ui_GetShamsiDate(&endDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از تاریخ", "Merchant Reportenddate")))
		return;

	screen_clear();
	bSummary = terminal_shifts_showTransactionSummary(0, &startDate, &endDate, NULL, NULL, 0, szTerminalID);
	if (0 >= bSummary) {
		return;
	}


	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		fileManagement_closeFile(pFs);
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("گزارش تا تاریخ", "Merchant Reportdate"));
	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotalOil, 0, sizeof(amttotalOil));
	memset(volumeTotal, 0, sizeof(volumeTotal));
	memset(weighTotal_C, 0, sizeof(weighTotal_C));
	memset(weighTotal_B, 0, sizeof(weighTotal_B));
	{
		char sDatePr[64];
		DateTime dt1, dt2;

		sprintf(sDatePr, "%02d/%02d/%04d - %02d/%02d/%04d", startDate.day, startDate.month, startDate.year, endDate.day, endDate.month, endDate.year);
		printer_arabic_setReverseModePrinting(1, 1);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');
		printer_arabic_setReverseModePrinting(0, 0);

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2,&dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_PrintField(TR("را فشار دهید", "Print Current Date"), sDatePr);
	}

	while ((ret = pv_merchant_ReceiveTransaction2(pFs, &tran_info, &startDate, &endDate)) > 0) {
		if (ret == 2) {
			bCheck = true;
			if (bSummary == 0x01)
				printform_PrintPrintSettlemnet2(&tran_info);
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoSale:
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
					char weighTmp[32] = { 0 };

					if (tran_info.cIsoMsgType == isoSale) {//Gas 
						if (atoi(tran_info.billId) == 1) {	//cylinder
							long calWeight;
							char weighTmp2[32];

							memset(weighTmp, 0, sizeof(weighTmp));
							memset(weighTmp2, 0, sizeof(weighTmp2));
							strcpy(weighTmp, weighTotal_C);
							calWeight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
							sprintf(weighTmp2, "%d", calWeight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_AddAmounts_Report(weighTmp2, weighTmp, weighTotal_C);
						}
						else if (atoi(tran_info.billId) == 2) {//Bulk
							memset(weighTmp, 0, sizeof(weighTmp));
							strcpy(weighTmp, weighTotal_B);
							//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
							common_AddAmounts_Report(tran_info.saleId, weighTmp, weighTotal_B);
						}
					}
					else if (tran_info.cIsoMsgType == isoSale) {//Oil
						memset(weighTmp, 0, sizeof(weighTmp));
						strcpy(weighTmp, volumeTotal);
						//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
						common_AddAmounts_Report(tran_info.saleId, weighTmp, volumeTotal);
					}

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
			if (bSummary == 0x01) {
				if (!printform_printForce(true, false)) {
					goto Cleanup;
				}
			}
		}

		if (!fileManagement_seekInFile(pFs, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}
	if (bCheck) {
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

			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weighTotal_B, 0);
		}

		printer_printShaparakLogo(0);

		printform_printForce(true, false);
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	fileManagement_closeFile(pFs);
	PrnInit();

	return;
}
void terminal_showDateTimeTransaction(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	FileManagement* pFs;
	int nCounter[5];
	char amttotal[32];
	char amttotalOil[32] = { 0 };
	char volumeTotal[32] = { 0 };
	char weighTotal_C[32] = { 0 };
	char weighTotal_B[32] = { 0 };
	bool bCheck = false;
	int ret;

	 Transaction tran_info;
	int bSummary = 0;
	char tmpp[256] = { 0 };

	tran_info.bSecondaryPrint = false;

	memset(tmpp, 0, sizeof(tmpp));
	sprintf(tmpp, "%02d%02d---%02d%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);

	screen_clear();
	bSummary = terminal_shifts_showTransactionSummary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 0, reportTerminalID);
	if (0 >= bSummary) {
		return;
	}

	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(reportTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	printform_PrintReportDateHeader2(&tran_info, TR("بر اساس تاریخ-ساعت", "Merchant Reportdatetime"));

	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotalOil, 0, sizeof(amttotalOil));
	memset(volumeTotal, 0, sizeof(volumeTotal));
	memset(weighTotal_C, 0, sizeof(weighTotal_C));
	memset(weighTotal_B, 0, sizeof(weighTotal_B));
	{
		char sDatePr[64] = { 0 };
		char sTimePr[64] = { 0 };
		printer_arabic_setReverseModePrinting(1, 1);
		sprintf(sDatePr, "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		sprintf(sTimePr, "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
		fontManagement_arabic_convertStringToPaxPS(sTimePr, -1, 0);
		printer_PrintLine(sTimePr, 'C');
		printer_arabic_setReverseModePrinting(0, 0);

		printform_PrintCurrentDateTime();
	}

	while ((ret = pv_merchant_ReceiveTransactionDateTime(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			bCheck = true;
			if (bSummary == 0x01)
				printform_PrintPrintSettlemnet2(&tran_info);
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoSale:
				//this case has been added by Moslehi for getting report from 0220 successfull (-999)
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
			case isoSale:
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
					char weighTmp[32] = { 0 };

					if (tran_info.cIsoMsgType == isoSale) {//Gas 
						if (atoi(tran_info.billId) == 1) {	//cylinder
							long calWeight;
							char weighTmp2[32];

							memset(weighTmp, 0, sizeof(weighTmp));
							memset(weighTmp2, 0, sizeof(weighTmp2));
							strcpy(weighTmp, weighTotal_C);
							calWeight = atol(tran_info.saleId) * atol(tran_info.payId); //numOfCylinder * KG
							sprintf(weighTmp2, "%d", calWeight);
							//common_AddAmounts(weighTmp2, weighTmp, weighTotal_C);
							common_AddAmounts_Report(weighTmp2, weighTmp, weighTotal_C);
						}
						else if (atoi(tran_info.billId) == 2) {//Bulk
							memset(weighTmp, 0, sizeof(weighTmp));
							strcpy(weighTmp, weighTotal_B);
							//common_AddAmounts(tran_info.saleId, weighTmp, weighTotal_B);
							common_AddAmounts_Report(tran_info.saleId, weighTmp, weighTotal_B);
						}
					}
					else if (tran_info.cIsoMsgType == isoSale) {//Oil
						memset(weighTmp, 0, sizeof(weighTmp));
						strcpy(weighTmp, volumeTotal);
						//common_AddAmounts(tran_info.saleId, weighTmp, volumeTotal);
						common_AddAmounts_Report(tran_info.saleId, weighTmp, volumeTotal);
					}

					strcpy(amttmpOil, amttotalOil);
					//common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
					common_AddAmounts(tran_info.amount, amttmpOil, amttotalOil);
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
			if (bSummary == 0x01) {
				if (!printform_printForce(true, false)) {
					goto Cleanup;
				}
			}
		}

		if (!fileManagement_seekInFile(pFs, 0 -((int) sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

	}

	if (bCheck) {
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

			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(TR("مبلغ صحیح نمی باشد", "Reports All Volume"), volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(TR("حجم کل سوخت (لیتر)", "Reports All Weight Cylinder"), weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(TR("وزن کل سیلندری (کیلوگرم)", "Reports All Weight Bulk"), weighTotal_B, 0);
		}

		printform_PrintSerialandVersion();


		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);

	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	fileManagement_closeFile(pFs);
	PrnInit();

	return;
}






// if nNumber = 0 then sDate & eDate is valid
int terminal_showTransactionSummary(int nNumber, DateTime* sDate, DateTime* eDate, DateTime* sTime, DateTime* eTime, bool bOnlySale, const char* szTerminalID, short nShift) {
	int nCounter[4];
	char amttotal[32];
	int ret;

	DateTime* startDate = (nNumber == 0) ? sDate : 0;
	DateTime* endDate = (nNumber == 0) ? eDate : 0;
	DateTime* startTime = (nNumber == 0) ? sTime : 0;
	DateTime* endTime = (nNumber == 0) ? eTime : 0;
	FileManagement* pFs;
	Transaction tran_info;

	tran_info.bSecondaryPrint = false;
	screen_clear();

	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));

	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	{
		//fileManagement_seekInFile(pFs, 0 - sizeof(struct Transaction), FILE_SEEK_FROM_CURRENT);
		while ((ret = pv_merchant_ReceiveTransaction2(pFs, &tran_info, 0, 0)) > 0) {
			if (ret == 2) {
				if (tran_info.nShift == nShift)
					break;
			}
			fileManagement_seekInFile(pFs, -(int)sizeof(Transaction), FILE_SEEK_FROM_CURRENT);
		}
		if (tran_info.nShift != nShift) {
			fileManagement_closeFile(pFs);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
			return -2;
		}
		memset(&tran_info, 0, sizeof( Transaction));
		fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END);
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	if (sTime == NULL && eTime == NULL) {
		while ((ret = pv_merchant_ReceiveTransaction2(pFs, &tran_info, startDate, endDate)) > 0) {
			if (ret == 2) {
				if (tran_info.nShift == nShift) {
					nCounter[0]++;
					switch (tran_info.cIsoMsgType) {
					case isoSale:
					case isoSalewID:
					case isoSale:
					case isoSale: //Put back
					case isoSale:
						nCounter[1]++;
						{
							char amttmp[32];
							strcpy(amttmp, amttotal);
							//common_AddAmounts(tran_info.amount, amttmp, amttotal);
							common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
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
				}
			}
			if (nNumber > 0 && nCounter[0] >= nNumber)
				break;
			if (!fileManagement_seekInFile(pFs, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	else {
		while ((ret = pv_merchant_ReceiveTransactionDateTime(pFs, &tran_info, startDate, endDate, startTime, endTime)) > 0) {
			if (ret == 2) {
				if (tran_info.nShift == nShift) {
					nCounter[0]++;
					switch (tran_info.cIsoMsgType) {
					case isoSale:
					case isoSalewID:
					case isoSale:
					case isoSale: //Put back
					case isoSale:
						nCounter[1]++;
						{
							char amttmp[32];
							strcpy(amttmp, amttotal);
							//common_AddAmounts(tran_info.amount, amttmp, amttotal);
							common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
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
				}
			}
			if (nNumber > 0 && nCounter[0] >= nNumber)
				break;
			if (!fileManagement_seekInFile(pFs, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	//------------------------------------------------------------------------------------------------------------
	fileManagement_closeFile(pFs);
	//------------------------------------------------------------------------------------------------------------
	if (nCounter[0] > 0) {
		char sTmp[256];
		char* p = amttotal;
		int nWidth, nHeight;

		switch (screen_isColor()) {
		case true:
			break;
		case false:
			//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
			if (font_specialDeviceModel()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}


		switch (screen_isColor()) {
		case true:
			nWidth = 300;
			break;
		case false:
			ScrGetLcdSize(&nWidth, &nHeight);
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
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			char tmpCount[16];

			sprintf(tmpCount, "% 4u", nCounter[1]);
			strcpy(sTmp, TR_CP1256("خرید", "Purchase"));
			/* already CP1256 */
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpCount);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpCount);

			screen_showStringOnCenter(0, sTmp);
		}
		break;
		}
		//------------------------------------------------------------------------------------------------------------
		//2- bill
		switch (screen_isColor()) {
		case true:
		{
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			char tmpCount[16];

			sprintf(tmpCount, "% 4u", nCounter[3]);
			strcpy(sTmp, TR_CP1256("قبض", "Bill"));
			/* already CP1256 */
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpCount);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpCount);

			screen_showStringOnCenter(1, sTmp);
		}
			break;
		case false:
			break;
		}
		//------------------------------------------------------------------------------------------------------------
		//3- charge
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpCount[16];

			sprintf(tmpCount, "% 4u", nCounter[2]);
			strcpy(sTmp, TR_CP1256("شارژ", "Charge"));
			/* already CP1256 */
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpCount);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpCount);


			switch (screen_isColor()) {
			case true:
				screen_showStringOnCenter(2, sTmp);
				break;
			case false:
				screen_showStringOnCenter(1, sTmp);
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
			char bufferAmt[32] = { 0 };
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			while (*p == '0') {
				p++;
			}
			strcpy(bufferAmt, ((*p) ? p : "0"));

			common_ThousandsGroup(bufferAmt, tmp);
			if (!screen_isColor() && strlen(bufferAmt) > 9) {
				strcpy(sTmp, "");
			}
			else {
				strcpy(sTmp, TR_CP1256("جمع خریدها", "Total Purchases"));
			}
			/* already CP1256 */

			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmp);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmp);

			switch (screen_isColor()) {
			case true:
				screen_showStringOnCenter(3, sTmp);
				break;
			case false:
				screen_showStringOnCenter(2, sTmp);
				break;
			}

			if (nYes + nNo + nSpace < nWidth) {
				nYes = 0;
				nNo = 0;
				nSpace = 0;
				nSpaces = 0;
				memset(tmp, 0, sizeof(tmp));

				strcpy(tmp, TR_CP1256("عدم چاپ", "Not Printed"));
				strcpy(sTmp, TR_CP1256("چاپ", "Printed"));
				/* already CP1256 */
				/* already CP1256 */

				nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
				nNo = screen_arabicFont_getStringWidth((uchar*)tmp);
				nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

				while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
					strcat(sTmp, "\x20");
					nSpaces++;
				}
				strcat(sTmp, tmp);

				switch (screen_isColor()) {
				case true:
					screen_showStringOnCenter(4, sTmp);
					break;
				case false:
					screen_showStringOnCenter(3, sTmp);
					break;
				}
			}
		}
		}
		//------------------------------------------------------------------------------------------------------------
		switch (screen_isColor()) {
		case true:
			break;
		case false:


			if (font_specialDeviceModel()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}
		//------------------------------------------------------------------------------------------------------------
		timer_start(&menuTimer);
		while (!timer_isTimedOut(&menuTimer)) {
			switch (keyboard_getKey()) {
			case KBD_ENTER:
				return 1;
			case KEYALPHA:
				return 2;
			case KBD_CANCEL:
				return 0;
			}
			timer_createDelay(100);
		}
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	return 0;
}
int terminal_shifts_showTransactionSummary(int nNumber, DateTime* sDate, DateTime* eDate, DateTime* sTime, DateTime* eTime, bool bOnlySale, const char* szTerminalID) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	int nCounter[4];
	char amttotal[32];
	int ret;




	DateTime* startDate = (nNumber == 0) ? sDate : 0;
	DateTime* endDate = (nNumber == 0) ? eDate : 0;
	DateTime* startTime = (nNumber == 0) ? sTime : 0;
	DateTime* endTime = (nNumber == 0) ? eTime : 0;
	Transaction transaction;
	transaction_reset(&transaction);



	transaction.bSecondaryPrint = false;
	screen_clear();
	//=============================================================================================================================
	fileManagement = fileManagement_openFile((char*)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!fileManagement) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	//=============================================================================================================================
	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	//=============================================================================================================================

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("پایانه/شیفت/زمان", "Calculating"), NULL, BOTTOM, NULL);
	//=============================================================================================================================
	if (sTime == NULL && eTime == NULL) {
		while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &transaction, 0, 0)) > 0) {
			if (ret == 2) {
				nCounter[0]++;
				switch (transaction.cIsoMsgType) {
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
					nCounter[1]++;
					{
						char amttmp[32];
						strcpy(amttmp, amttotal);
						//common_AddAmounts(transaction.amount, amttmp, amttotal);
						common_AddAmounts_Report(transaction.amount, amttmp, amttotal);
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
			}
			if (nNumber > 0 && nCounter[0] >= nNumber)
				break;

			if (!fileManagement_seekInFile(fileManagement, 0 - ((int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	else {
		while ((ret = pv_merchant_ReceiveTransactionDateTime(fileManagement, &transaction, startDate, endDate, startTime, endTime)) > 0) {
			if (ret == 2) {
				nCounter[0]++;
				switch (transaction.cIsoMsgType) {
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
					nCounter[1]++;
					{
						char amttmp[32];
						strcpy(amttmp, amttotal);
						//common_AddAmounts(transaction.amount, amttmp, amttotal);
						common_AddAmounts_Report(transaction.amount, amttmp, amttotal);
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
			}
			if (nNumber > 0 && nCounter[0] >= nNumber)
				break;

			if (!fileManagement_seekInFile(fileManagement, 0 - ((int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
	}
	fileManagement_closeFile(fileManagement);
	screen_clear();
	//=============================================================================================================================
	if (nCounter[0] > 0) {
		char sTmp[256];
		char* p = amttotal;
		int nWidth;
		int nHeight;
		switch (screen_isColor()) {
		case true:
			break;
		case false:
			//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
			if (font_specialDeviceModel()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}

		switch (screen_isColor()) {
		case true:
			nWidth = 300;
			break;
		case false:
			ScrGetLcdSize(&nWidth, &nHeight);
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
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			char tmpCount[16];

			sprintf(tmpCount, "% 4u", nCounter[1]);
			strcpy(sTmp, TR_CP1256("خرید", "Purchase"));
			/* already CP1256 */
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpCount);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpCount);

			screen_showStringOnCenter(0, sTmp);
		}
		break;
		}
		//2- bill------------------------------------------------------------------------------------------------------------------
		switch (screen_isColor()) {
		case true:
		{
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			char tmpCount[16];

			sprintf(tmpCount, "% 4u", nCounter[3]);
			strcpy(sTmp, TR_CP1256("قبض", "Bill"));
			/* already CP1256 */
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpCount);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpCount);

			screen_showStringOnCenter(1, sTmp);
		}
		break;
		case false:
			break;
		}
		//3- charge----------------------------------------------------------------------------------------------------------------
		{
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			char tmpCount[16];

			sprintf(tmpCount, "% 4u", nCounter[2]);
			strcpy(sTmp, TR_CP1256("شارژ", "Charge"));
			/* already CP1256 */
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpCount);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpCount);




			switch (screen_isColor()) {
			case true:
				screen_showStringOnCenter(2, sTmp);
				break;
			case false:
				screen_showStringOnCenter(1, sTmp);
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
			char bufferAmt[12] = { 0 };
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			while (*p == '0') p++;
			strcpy(bufferAmt, ((*p) ? p : "0"));
			common_ThousandsGroup(bufferAmt, tmp);
			if(!screen_isColor() && strlen(bufferAmt) > 9){
				strcpy(sTmp, "");
			}
			else {
			    strcpy(sTmp, TR_CP1256("جمع خریدها", "Total Purchases"));
			}
			/* already CP1256 */

			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmp);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmp);

			switch (screen_isColor()) {
			case true:
				screen_showStringOnCenter(3, sTmp);
				break;
			case false:
				screen_showStringOnCenter(2, sTmp);
				break;
			}
		}
		break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmp[16];

			strcpy(tmp, TR_CP1256("عدم چاپ", "Not Printed"));
			strcpy(sTmp, TR_CP1256("چاپ", "Printed"));
			/* already CP1256 */
			/* already CP1256 */

			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmp);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmp);


			switch (screen_isColor()) {
			case true:
				screen_showStringOnCenter(4, sTmp);
				break;
			case false:
				screen_showStringOnCenter(3, sTmp);
				break;
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------
		switch (screen_isColor()) {
		case true:
			break;
		case false:


			if (font_specialDeviceModel()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		timer_start(&menuTimer);
		while (!timer_isTimedOut(&menuTimer)) {
			switch (keyboard_getKey()) {
			case KBD_ENTER:
				return 1;
			case KEYALPHA:
				return 2;
			case KBD_CANCEL:
				return 0;
			}
			timer_createDelay(100);
		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return -2;
	}
	return 0;
}

int merchant_ShowLastTransactionSummary(Transaction* transaction) {//terminal_showLastTransaction(Transaction* transaction)
	char sTmp[256] = { 0 };
	int nWidth;
	int nHeight;
	char title[64] = { 0 };
	int line = 0;
	int ret = 0;

	if (transaction->cIsoMsgType == NULL) {
		return false;
	}
	//=============================================================================================================================

	screen_clear();
	//=============================================================================================================================
	switch (screen_isColor()) {
	case true:
		break;
	case false:
		if (font_specialDeviceModel()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
		//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		break;
	}
	//=============================================================================================================================
	screen_isColor() ? 	(nWidth = 300) : (ScrGetLcdSize(&nWidth, &nHeight));	
	//1. Title=====================================================================================================================
	switch (transaction->cIsoMsgType) {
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
			strcpy(title, fontManagement_utf8ToPaxPSRing(transaction->cIsoMsgType == isoDirectCharge ? TR("رمز تغییر نیافت", "Print Direct Charge Purchase") : TR("نحوه شارژ:   #رمز*141*", "Print Charge Purchase")));
			screen_showStringOnCenter(line, title);
			line++;
			break;
		}



		switch (screen_isColor()) {
		case true:
			//mobile no - serial
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[20] = { 0 };


			if (transaction->cIsoMsgType == isoDirectCharge) {
				memcpy(tmpValue, transaction->saleId, 11);
				strcpy(sTmp, TR_CP1256("خرید شارژ مستقیم", "Charge Mobile No"));
			}
			else if (transaction->cIsoMsgType == isoNormalCharge) {
				memcpy(tmpValue, transaction->serialCode, strlen(transaction->serialCode));
				strcpy(sTmp, TR_CP1256("رمز شارژ", "Print Charge Serial"));
			}

			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			if (transaction->cIsoMsgType == isoNormalCharge) {

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
				screen_showStringOnCenter(line, sTmp);
			
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			else {
				screen_showStringOnCenter(line, sTmp);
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
		if (transaction->cIsoMsgType != isoSale) {
			if (0) {}
			else {
				strcpy(title, fontManagement_utf8ToPaxPSRing(transaction->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			}
		}
		else {
			strcpy(title, TR_CP1256("عدم ارتباط با مرکز", "Customer Purchase Parmiss"));
		}
		screen_showStringOnCenter(line, title);
		line++;
		if (transaction->cIsoMsgType == isoSalewID) {
			switch (screen_isColor()) {
			case true:
			{
				int nYes = 0;
				int nNo = 0;
				int nSpace;
				int nSpaces = 0;
				char tmpValue[31] = { 0 };

				//TODO: If sale with Id is for Zanjan, saleId must not be displayed
				if (0) {}
				else {
					memcpy(tmpValue, transaction->saleId, strlen(transaction->saleId));
				}

				strcpy(sTmp, TR_CP1256("خرید با شناسه", "Print Sale ID Number"));

				if (strlen(tmpValue) <= 15) {
					nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
					nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
					nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

					while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
						strcat(sTmp, "\x20");
						nSpaces++;
					}
					strcat(sTmp, tmpValue);
					screen_showStringOnCenter(line, sTmp);
				}
				else {
					char temporary1Value[16] = { 0 };
					char temporary2Value[16] = { 0 };

					displayShowText(line, 1, sTmp);

					strncpy(temporary1Value, tmpValue + 0, 15);
					strncpy(temporary2Value, tmpValue + 15, 15);

					screen_arabicFont_setAlign(AR_ALIGN_LEFT);
					screen_arabicFont_displayStringAtCoordinate((unsigned char*)temporary1Value, 1 * screen_getCharacterWidth(), (line * screen_getRowHeight()) - (screen_getRowHeight() / 4));
					screen_arabicFont_displayStringAtCoordinate((unsigned char*)temporary2Value, 1 * screen_getCharacterWidth(), (line * screen_getRowHeight()) + (screen_getRowHeight() / 4));
					screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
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
		screen_showStringOnCenter(line, title);
		line++;

		//bill id			
		switch (screen_isColor()) {
		case true:
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			memcpy(tmpValue, transaction->billId, strlen(transaction->billId));
			strcpy(sTmp, TR_CP1256("شماره خطا", "Print Billid"));
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);
			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		break;
		case false:
			break;
		}

		//pay id
		{
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			memcpy(tmpValue, transaction->payId, strlen(transaction->payId));
			strcpy(sTmp, TR_CP1256("شماره تلفن پشتیبانی", "Print Billamount"));
			int nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			int nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			int nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);
			screen_showStringOnCenter(line, sTmp);
			line++;
		}
	}
	break;

	case isoSale:
	case isoSale:
		strcpy(title, TR_CP1256("مشتری", "Customer Purchase"));
		screen_showStringOnCenter(line, title);
		line++;
		break;

	case isoSale:		
		strcpy(title, TR_CP1256("ارتباط با مرکز مقدور نمیباشد", "Purchase With Emv"));
		screen_showStringOnCenter(line, title);
		line++;
		break;
	}
	//3.auditNumber================================================================================================================
	switch (transaction->cIsoMsgType) {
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
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			sprintf(tmpValue, "%d", transaction->traceNumber);
			strcpy(sTmp, TR_CP1256("ش پیگیری", "Trace No"));
			/* already CP1256 */
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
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
	switch (transaction->cIsoMsgType) {
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:

		switch (screen_isColor()) {
		case true:
		{
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			char tmpValue[32] = { 0 };
			char szTemp[17] = { 0 };
			char szTemp2[256] = { 0 };

			if (transaction->cIsoMsgType == isoSale) {
				
				strncat(tmpValue, transaction_kahroba_getLast4DigitsOfPan(transaction), 4);
				strcat(tmpValue, "**");
				strncat(tmpValue, transaction_kahroba_getBin(transaction), 6);
				strcpy(szTemp2, card_getIssuerBankNameCp1256(transaction_kahroba_getBin(transaction)));
			}
			else {
				strncat(tmpValue, transaction->track2 + 12, 4);
				strcat(tmpValue, "**");
				strncat(tmpValue, transaction->track2, 6);
				strcpy(szTemp2, card_getIssuerBankNameCp1256(transaction->track2));
			}

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));



			nYes = screen_arabicFont_getStringWidth((unsigned char*)szTemp2);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(szTemp2, "\x20");
				nSpaces++;
			}

			strcat(szTemp2, tmpValue);
			screen_showStringOnCenter(line, szTemp2);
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
		int nYes, nNo, nSpace;
		int nSpaces = 0;
		char tmpValue[16] = { 0 };
		char szTemp[25] = { 0 };
		char szThousandsNumber[40] = { 0 };

		char* p = transaction->amount;
		while (*p == '0') p++;
		strcpy(szTemp, *p ? p : "0");

		common_ThousandsGroup(szTemp, szThousandsNumber);
		strcpy(tmpValue, szThousandsNumber);
		if (!screen_isColor() && strlen(szTemp) > 9) {
			strcpy(sTmp, "");
		}
		else {
			strcpy(sTmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
		}
		
		nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
		nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
		nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
			strcat(sTmp, "\x20");
			nSpaces++;
		}
		strcat(sTmp, tmpValue);

		screen_showStringOnCenter(line, sTmp);
		line++;
	}
	break;
	}
	//7.yes or no==================================================================================================================
	{
		int nYes, nNo, nSpace;
		int nSpaces = 0;
		char tmp[16];

		strcpy(tmp, TR_CP1256("عدم چاپ", "Not Printed"));
		strcpy(sTmp, TR_CP1256("چاپ", "Printed"));
		/* already CP1256 */
		/* already CP1256 */

		nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
		nNo = screen_arabicFont_getStringWidth((unsigned char*)tmp);
		nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
			strcat(sTmp, "\x20");
			nSpaces++;
		}
		strcat(sTmp, tmp);

		switch (screen_isColor()) {
		case true:
			screen_showStringOnCenter(4, sTmp);
			break;
		case false:
			screen_showStringOnCenter(3, sTmp);

			if (font_specialDeviceModel()) {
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
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
	}
	//=============================================================================================================================
	return ret;
}
int merchant_ShowLastTransactionSummaryAndGetConfirm(Transaction* pTranInfo) {
	char sTmp[256] = { 0 };
	int nWidth;
	int nHeight;
	char title[64] = { 0 };
	int line = 0;
	int ret = 0;

	if (pTranInfo->cIsoMsgType == 0) {
		return false;
	}

	screen_clear();

	switch (screen_isColor()) {
	case true:
		break;
	case false:

		if (font_specialDeviceModel()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
		//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		break;
	}
	switch (screen_isColor()) {
	case true:
		nWidth = 300;
		break;
	case false:
		ScrGetLcdSize(&nWidth, &nHeight);
		break;
	}
	//1. Title---------------------------------------------------------------------------------------------------------------------
	switch (pTranInfo->cIsoMsgType) {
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
			strcpy(title, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoDirectCharge ? TR("رمز تغییر نیافت", "Print Direct Charge Purchase") : TR("نحوه شارژ:   #رمز*141*", "Print Charge Purchase")));
			screen_showStringOnCenter(line, title);
			line++;
			break;
		}

		switch (screen_isColor()) {
		case true:
			//mobile no - serial
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[20] = { 0 };


			if (pTranInfo->cIsoMsgType == isoDirectCharge) {
				memcpy(tmpValue, pTranInfo->saleId, 11);
				strcpy(sTmp, TR_CP1256("خرید شارژ مستقیم", "Charge Mobile No"));
			}
			else if (pTranInfo->cIsoMsgType == isoNormalCharge) {
				memcpy(tmpValue, pTranInfo->serialCode, strlen(pTranInfo->serialCode));
				strcpy(sTmp, TR_CP1256("رمز شارژ", "Print Charge Serial"));
			}

			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			if (pTranInfo->cIsoMsgType == isoNormalCharge) {

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
				screen_showStringOnCenter(line, sTmp);

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}
			else {
				screen_showStringOnCenter(line, sTmp);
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
		screen_showStringOnCenter(line, title);
		line++;

		//bill id			
		switch (screen_isColor()) {
		case true:
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			memcpy(tmpValue, pTranInfo->billId, strlen(pTranInfo->billId));
			strcpy(sTmp, TR_CP1256("شماره خطا", "Print Billid"));
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);
			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		break;
		case false:
			break;
		}

		//pay id
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			memcpy(tmpValue, pTranInfo->payId, strlen(pTranInfo->payId));
			strcpy(sTmp, TR_CP1256("شماره تلفن پشتیبانی", "Print Billamount"));
			nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);
			screen_showStringOnCenter(line, sTmp);
			line++;
		}
	}
	break;
	
}
	//3.auditNumber----------------------------------------------------------------------------------------------------------------
	if (pTranInfo->cIsoMsgType != isoBillPayment) {
		if (pTranInfo->cIsoMsgType != (-999)) {
			if (pTranInfo->cIsoMsgType != (-999)) {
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
					int nYes, nNo, nSpace;
					int nSpaces = 0;
					char tmpValue[16] = { 0 };

					sprintf(tmpValue, "%d", pTranInfo->traceNumber);
					strcpy(sTmp, TR_CP1256("ش پیگیری", "Trace No"));
					/* already CP1256 */
					nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
					nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
					nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

					while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
						strcat(sTmp, "\x20");
						nSpaces++;
					}
					strcat(sTmp, tmpValue);

					screen_showStringOnCenter(line, sTmp);
					line++;
				}
				break;
				}
			}

		}
	}
	//4.szTrack2Data---------------------------------------------------------------------------------------------------------------
	if (pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoSale) {
		switch (screen_isColor()) {
		case true:
		{
			int nYes;
			int nNo;
			int nSpace;
			int nSpaces = 0;
			char tmpValue[32] = { 0 };
			char szTemp[17] = { 0 };
			char szTemp2[256] = { 0 };


			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
			strncat(tmpValue, pTranInfo->track2 + 12, 4);
			strcat(tmpValue, "**");
			strncat(tmpValue, pTranInfo->track2, 6);

			strcpy(szTemp2, card_getIssuerBankNameCp1256(pTranInfo->track2));

			nYes = screen_arabicFont_getStringWidth((uchar*)szTemp2);
			nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

			while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
				strcat(szTemp2, "\x20");
				nSpaces++;
			}

			strcat(szTemp2, tmpValue);
			screen_showStringOnCenter(line, szTemp2);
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
		int nYes;
		int nNo;
		int nSpace;
		int nSpaces = 0;
		char tmpValue[16] = { 0 };
		char szTemp[25] = { 0 };
		char szThousandsNumber[40] = { 0 };

		char* p = pTranInfo->amount;
		while (*p == '0') p++;
		strcpy(szTemp, *p ? p : "0");

		common_ThousandsGroup(szTemp, szThousandsNumber);
		strcpy(tmpValue, szThousandsNumber);
		if (!screen_isColor() && strlen(szTemp) > 9) {
			strcpy(sTmp, "");
		}
		else {
			strcpy(sTmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
		}
		nYes = screen_arabicFont_getStringWidth((unsigned char *)sTmp);
		nNo = screen_arabicFont_getStringWidth((unsigned char *)tmpValue);
		nSpace = screen_arabicFont_getStringWidth((unsigned char *)"\x20");

		while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
			strcat(sTmp, "\x20");
			nSpaces++;
		}
		strcat(sTmp, tmpValue);

		screen_showStringOnCenter(line, sTmp);
		line++;
	}
	break;
	}
	//7.yes or no------------------------------------------------------------------------------------------------------------------
	{
		int nYes;
		int nNo;
		int nSpace;
		int nSpaces = 0;
		char tmp[16];

		strcpy(tmp, TR_CP1256("عدم تایید", "Not Verified"));
		strcpy(sTmp,     TR_CP1256("تایید", "Verified"));
		/* already CP1256 */
		/* already CP1256 */

		nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
		nNo = screen_arabicFont_getStringWidth((uchar*)tmp);
		nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

		while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
			strcat(sTmp, "\x20");
			nSpaces++;
		}
		strcat(sTmp, tmp);

		switch (screen_isColor()) {
		case true:
			screen_showStringOnCenter(4, sTmp);
			break;
		case false:
			screen_showStringOnCenter(3, sTmp);
		
			if (font_specialDeviceModel()) {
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
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return 1;
		case KBD_CANCEL:
			return 0;
		}
	}
	return ret;
}
void merchant_ShowTransactionColumn(unsigned char bByRef) {
	LOG_DBG(LOG_MOD_TERMINAL, "bByRef: %d", bByRef);
	FileManagement* pFs;
	int nCounter[5];
	char amttotal[32];
	char amttotalOil[32] = { 0 };
	bool bCheck = false;
	int ret;
	 Transaction tran_info;
	char szLastDate[9] = { 0 };
	int bSummary;

	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	//strcpy(amttotalOil, "000000000000");
	memset(amttotalOil, 0, sizeof(amttotalOil));

	tran_info.bSecondaryPrint = false;
	screen_clear();
	if (0 >= (bSummary = terminal_shifts_showTransactionSummary(0, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime, 1, reportTerminalID))) {
		return;
	}

	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(reportTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال محاسبه", "In In Progress"), NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	if (!bByRef) {
		printform_PrintReportDateHeader2(&tran_info, TR("تایید میشود", "Print Summary Report Header"));
	}
	else {
		printform_PrintReportDateHeader2(&tran_info, TR("ارتباط برقرار نمی باشد", "Print Summary Report Header Ref"));
	}
	{
		DateTime dt1;
		DateTime dt2;
		char sDatePr[64] = { 0 };
		char sTimePr[64] = { 0 };
		printer_arabic_setReverseModePrinting(1, 1);
		sprintf(sDatePr, "%02d/%02d/%04d   %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		sprintf(sTimePr, "%02d:%02d   %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
		fontManagement_arabic_convertStringToPaxPS(sTimePr, -1, 0);
		printer_PrintLine(sTimePr, 'C');
		printer_arabic_setReverseModePrinting(0, 0);

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2,&dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_PrintField(TR("را فشار دهید", "Print Current Date"), sDatePr);
	}

	while ((ret = pv_merchant_ReceiveTransactionDateTime(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			switch (tran_info.cIsoMsgType) {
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
				if (false == bCheck && bSummary == 0x01) {
					if (bByRef)
						printform_PrintTransColReference(0);
					else
						printform_PrintTransCol(0);
				}
				bCheck = true;
				if (bSummary == 0x01) {
					char szDate[9];
					dateTime_convertDateToString(&tran_info.gregorianDateTime, szDate);
					if ((*szLastDate == '\0') || (strcmp(szDate, szLastDate) != 0)) {
						char sDatePr[64];
						DateTime dt;
						dateTime_convertDateFromGregorianToPersian(&dt, &tran_info.gregorianDateTime);

						sprintf(sDatePr, "%02d/%02d/%04d", dt.day, dt.month, dt.year);
						fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
						printer_arabic_setReverseModePrinting(1, 1);
						printer_PrintLine(sDatePr, 'C');
						printer_arabic_setReverseModePrinting(0, 0);
					}
					strcpy(szLastDate, szDate);
				}
				if (bSummary == 0x01) {
					if (bByRef)
						printform_PrintTransColReference(&tran_info);
					else
						printform_PrintTransCol(&tran_info);
				}
				nCounter[0]++;
				if (tran_info.cIsoMsgType == isoSale || tran_info.cIsoMsgType == isoSale) {
					char amttempOil[32];
					nCounter[4]++;
					strcpy(amttempOil, amttotalOil);
					//common_AddAmounts(tran_info.amount, amttempOil, amttotalOil);
					common_AddAmounts_Report(tran_info.amount, amttempOil, amttotalOil);
				}
				else {
					char amttemp[32];
					nCounter[1]++;
					strcpy(amttemp, amttotal);
					//common_AddAmounts(tran_info.amount, amttemp, amttotal);
					common_AddAmounts_Report(tran_info.amount, amttemp, amttotal);
				}
				break;
			}
		}

		if (!fileManagement_seekInFile(pFs, 0 - ((int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}

		if (bCheck && (nCounter[0] % 20 == 0) && (bSummary == 0x01)) {
			if (!printform_printForce(false, false))
				break;
		}
	}
	if (bCheck) {
		char sTmp[32];
		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(TR("تعداد کل تراکنشها", "Reports All Sales"), sTmp, 0);
		printform_PrintAmount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), amttotal, 0);

		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			sprintf(sTmp, "%u", nCounter[4]);
			printform_PrintAmount(TR("مبلغ کل سوخت", "Reports All Oil"), sTmp, 0);
			printform_PrintAmount(TR("وزن کل بالکی (کیلوگرم)", "Reports All Oilsale Amounts"), amttotalOil, 0);
		}

		printform_PrintSerialandVersion();


		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		printform_PrintLineResource(TR("انجام گردید", "Merchant Reportdate Notfound"), 'C');
		//printform_printForce(true,true);
	}
Cleanup:
	fileManagement_closeFile(pFs);
	PrnInit();
	return;
}
int pv_FindTransactionRefound(int nFactorNumber, DateTime* dtDate,  Transaction* result) {
	int bRet = 0;
	FileManagement* fs = fileManagement_openFile(terminalConfig_getMainAllTransactionsFileName());
	if (fs) {
		while (fileManagement_readFromFile(fs, result, sizeof( Transaction)) == sizeof( Transaction)) {
			if (pv_CheckTransaction(result, dtDate, nFactorNumber)) {
				if (result->messageTypeId == 400) {
					bRet = 2;
				}
				else {
					bRet = 1;
				}
			}
		}
		fileManagement_closeFile(fs);
	}
	return bRet;
}
bool merchant_CheckFileCount(void) {
	bool bRet = false;
	int FileCount = 0;
	Transaction tran_info;
	FileManagement* fs = fileManagement_openFile(terminalConfig_getMainAllTransactionsFileName());
	if (fs) {
		while (pv_merchant_ReceiveTransaction(fs, &tran_info, NULL, NULL)) {
			FileCount = FileCount + 1;
			if (FileCount == MAX_FILE_COUNT) {
				fileManagement_closeFile(fs);
				bRet = true;
				break;
			}
		}
		fileManagement_closeFile(fs);
	}
	else {
		fileManagement_closeFile(fs);
		bRet = false;
	}
	return bRet;
}

