#include "../Inc/Terminal.h"
//===============================================================================================================================================
#include "../Inc/Encoding.h"
//===============================================================================================================================================
void merchant_Format(void) {
	//   baseinfo_WaitForInformation();
}
void terminal_terminalConfig_changeHdlcTel1(void) {
	if (ui_netSetting_hdlc_changeTelNumber(1)) {
		terminalConfig_saveFile();
	}
}
void terminal_terminalConfig_changeHdlcTel2(void) {

	if (ui_netSetting_hdlc_changeTelNumber(2)) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeHdlcNii(void) {
	if (ui_netSetting_hdlc_changeNii()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeHdlcTone(void) {
	if (ui_netSetting_hdlc_changeTone()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanHostIP(void) {
	if (ui_netSetting_lan_changeHostIp()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanPortNo(void) {
	if (ui_netSetting_lan_changePortNumber()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanLocalPortNo(void) {
	if (ui_netSetting_lan_changeLocalPortNumber()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanDHCP(void) {
	if (ui_netSetting_lan_changeDhcp())
		terminalConfig_saveFile();
}
void merchant_ChangeWifiDHCP(void) {
	if (ui_netSetting_wifi_changeDhcp())
		terminalConfig_saveFile();
}
void merchant_WifiSearch(void) {


	unsigned char signalLevel = -1;
	unsigned char isEmptyParam = true;
	unsigned char firstTimeFlag= true;
	WifiConnectionConfig wifiConnectionConfig;
	memset(&wifiConnectionConfig, 0, sizeof(wifiConnectionConfig));


	screen_clear();
	showMessageBox(IDS_PLEASE_WAIT, IDS_MENU2_CONNECTING_WIFI, NULL/*MB_LOADING*/, BOTTOM, NULL);
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);


	if (strlen(terminalConfig.netSetting.wifi.ssid) == 0) {
		isEmptyParam = true;
	}
	else {
		isEmptyParam = false;
		wifi_getWifiConnectionConfig(&wifiConnectionConfig);
	}

	if (!isEmptyParam) {
		unsigned char userPessedKey = NONE_KEY;
		if (uiShowDialog(DIALOG_OK_CANCEL, 2, IDS_MENU2_WIFI_SEARCH_AGAIN1, IDS_MENU2_WIFI_SEARCH_AGAIN2)) {
			firstTimeFlag = true;
		}
		else {
			firstTimeFlag = false;
		}
	}
	else {
		firstTimeFlag = true;
	}
	wifi_searchNetwork(&wifiConnectionConfig, terminalConfig.netSetting.wifi.dhcpFlag, &signalLevel, firstTimeFlag, false, false);


	screen_color_gif_stop(0);
}
void merchant_WifiOff(void) {
	int fRet = FAIL;

	fRet = wifi_closeWifi();
	if (fRet != SUCCESSFULL)
		fRet = 0;
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
}
void merchant_WifiOn(void) {
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
	wifi_powerOnWifi(false, false, false);
}
void merchant_ChangeLanLocalIP(void) {
	if (ui_netSetting_lan_changeLocalIp()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(terminalConfig.netSetting.lan.localIP, 0, 0, 0))) {
			DEBUGDWORD(ret);
		}
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanGateway(void) {
	if (ui_netSetting_lan_changeGatewayIp()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(0, 0, terminalConfig.netSetting.lan.broadcastIpAddress, 0))) {
			DEBUGDWORD(ret);
		}
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanSubnetMask(void) {
	if (ui_netSetting_lan_changeSubnetMaskIp()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(0, terminalConfig.netSetting.lan.subNetworkMask, 0, 0))) {
			DEBUGDWORD(ret);
		}
		terminalConfig_saveFile();
    }
}
void merchant_ChangeHostIP(void) {
	if (ui_GetMerchantHostIP())
		terminalConfig_saveFile();
}
void merchant_ChangeSubNetworkMask(void) {
	if (ui_GetMerchantSubNetworkMask()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeBroadcastIpAddress(void) {
	if (ui_GetMerchantBroadcastIpIP()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeHostPort(void) {
	if (ui_GetMerchantHostPort()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLocalIP(void) {
	if (ui_GetMerchantLocalIP())
		terminalConfig_saveFile();
}
void merchant_ChangeWifiIP(void) {
	if (ui_GetMerchantWifiIP())
		terminalConfig_saveFile();
}
void merchant_ChangeWifiMask(void) {
	if (ui_GetMerchantWifiMask())
		terminalConfig_saveFile();
}
void merchant_ChangeWifiGat(void) {
	if (ui_GetMerchantWifiGat())
		terminalConfig_saveFile();
}
//=========================================================================================================================
void merchant_ShowTerminalInfo(void) {
	ui_ShowTerminalInfo();
}
//=========================================================================================================================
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
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 1 ", "", "");
#endif


	if (!(fileManagement = fileManagement_openFile((char*)terminalConfig_getAllTransactionsFileName(terminalId)))) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 2 ", "", "");
#endif
		return false;
	}
	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 3 ", "", "");
#endif
		fileManagement_closeFile(fileManagement);
		return false;
	}
	while (pv_merchant_ReceiveTransaction2(fileManagement, &transaction, 0, 0)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 4 ", "", "");
#endif
		if (strcmp(transaction.referenceNumber, inputTransaction->referenceNumber) == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 5 ", "", "");
#endif
			fileManagement_closeFile(fileManagement);
			return true;
		}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 6 ", "", "");
#endif
		if (!fileManagement_seekInFile(fileManagement, 0 - ((int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 7 ", "", "");
#endif
			break;
		}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 8 ", "", "");
#endif
		transaction_reset(&transaction);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 9 ", "", "");
#endif
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("terminal_isExistTransactionInFileNameByReferenceNumber() 10 ", "", "");
#endif
	fileManagement_closeFile(fileManagement);
	return false;
}
bool merchant_detectIsDuplicateTransactionByReferenceNumber(Transaction* inputTransaction) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("merchant_detectIsDuplicateTransactionByReferenceNumber() 1 ", "", "");
#endif
	int i;

	for (i = 0; i < (1 /*main and charge*/ + terminalConfig_getSubLengthBusinessId()); i++) {
		char* p;

		switch (i) {
		case 0:
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("merchant_detectIsDuplicateTransactionByReferenceNumber() 2 ", "", "");
#endif
			p = terminalConfig_getMainTerminalId();
			break;
		default:
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("merchant_detectIsDuplicateTransactionByReferenceNumber() 3 ", "", "");
#endif
			p = terminalConfig_getSubTerminalId(i - 1);
			break;
		}
		if (terminal_isExistTransactionInFileNameByReferenceNumber(inputTransaction, p) == true) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("merchant_detectIsDuplicateTransactionByReferenceNumber() 4 ", "", "");
#endif
			return true;
		}

#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("----------------------------------------------------------", "", "");
#endif
	}
	return false;
}
//This is main function in 2.3.33
bool merchant_detectIsDuplicateFuelTransactionByTrraceNumber(Transaction* inputTransaction) {
	FileManagement* fileManagent = (FileManagement*)NULL;
	Transaction tran_info;
	//char buffer[12+1];
	int i;

	//if (!ui_GetRerefenceNumberforRep(buffer)) {
	//	return;
	//}

	//tran_info.bSecondaryPrint = false;

	for (i = 0; i < (1 /*main and charge*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT); i++) {
		char* p;

		if (
			((*(p = terminalConfig_getMainTerminalId()) == '\0') && i == 0)
			||
			(((p = terminalConfig_getSubTerminalId(i - 1)) == 0) && i > 0)) {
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


		fileManagent = fileManagement_openFile((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
		if (!fileManagent) {
			continue;
		}

		if (!fileManagement_seekInFile(fileManagent, 0, FILE_SEEK_FROM_END)) {
			//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
			fileManagement_closeFile(fileManagent);
			continue;
		}

		while (pv_merchant_ReceiveTransaction2(fileManagent, &tran_info, 0, 0)) {
			//if (strcmp(tran_info.referenceNumber, inputTransaction->referenceNumber) == 0) {
			//	break;
			//}
			if (tran_info.traceNumber == inputTransaction->traceNumber) {
				break;
			}
			if (!fileManagement_seekInFile(fileManagent, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
				break;
			}
		}
		if (tran_info.traceNumber == inputTransaction->traceNumber) {
			fileManagement_closeFile(fileManagent);
			return true;
		}
		fileManagement_closeFile(fileManagent);
	}


	//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);

	//if (fileManagent != NULL) {
	//	fileManagement_closeFile(fileManagent);
	//}
	return false;
}

bool merchant_detectIsDuplicateFuelTransactionByTrraceNumber1(Transaction* inputTransaction) {
	FileManagement* fileManagement;
	Transaction tran_info;
	//=========================================================================================================
	fileManagement = fileManagement_openFile((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
	if (!fileManagement == NULL) {
		return false;
	}
	//=========================================================================================================
	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		return false;
	}
	//=========================================================================================================
	while (pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) {

		if (tran_info.traceNumber == inputTransaction->traceNumber) {
			fileManagement_closeFile(fileManagement);
			return true;
		}

		if (!fileManagement_seekInFile(fileManagement, (int)((int)0 - (int)sizeof(tran_info)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}
	//=========================================================================================================
	fileManagement_closeFile(fileManagement);
	return false;
}

bool terminal_saveAllFuelTransaction(Transaction* transaction) {



	bool mustBeChangedFromIsoFuelVerifyToisoFuel= false;

	bool savingStatus = false;
	bool bRes = false;
	FileManagement* fileManagement;

	if (merchant_detectIsDuplicateFuelTransactionByTrraceNumber(transaction) == true) {		
		return true;
	}




	fileManagement = fileManagement_openFile((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
	if (fileManagement == NULL) {
		fileManagement = fileManagement_createFile((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
	}
	if (fileManagement) {
		fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
		//====================================================================================================
		switch (transaction->cIsoMsgType) {
		case isoFuelFinancial:
			savingStatus = true;
			break;
		default:
			fileManagement_closeFile(fileManagement);
			return false;
		}
		//====================================================================================================
		if (savingStatus ==true) {
			if (fileManagement_saveTransactionObjectWithoutPassword(fileManagement, transaction)) {


				bRes = true;
			}
			else {
				bRes = false;
			}
			fileManagement_closeFile(fileManagement);
		}
		else {
			fileManagement_closeFile(fileManagement);
		}
	}
	else {
		fileManagement_closeFile(fileManagement);
	}
	if (mustBeChangedFromIsoFuelVerifyToisoFuel == true
		&&
		transaction->cIsoMsgType == isoFuelFinancial) {
		transaction->cIsoMsgType = isoFuelVerify;
		mustBeChangedFromIsoFuelVerifyToisoFuel = false;
	}
	return bRes;
}

//This is main function in version 2.3.34
bool terminal_updateAllFuelTransaction(Transaction* inputTransaction) {


	FileManagement* fileManagement;
	Transaction transaction;
	int readObject;
	//Transaction temporaryTransaction;
	//int readDataFromFile;
	//int i;
	//int outputDataLength;
	int inputDataLengthMustBeRead = sizeof(Transaction);
	//=========================================================================================================
	fileManagement = fileManagement_openFile((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
	if (!fileManagement) {
		return false;
	}
	//=========================================================================================================
	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		return false;
	}
	//=========================================================================================================

	////This block is for reading all file objects
	//while (fileManagement_seekInFile(fileManagement, -sizeof(transaction), FILE_SEEK_FROM_CURRENT) == true) {
	//	readObject = fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction));
	//	transaction_debug(&transaction);
	//	if (fileManagement_seekInFile(fileManagement, -sizeof(Transaction), FILE_SEEK_FROM_CURRENT) == false) {
	//		break;
	//	}
	//}

	//=========================================================================================================
	while (fileManagement_seekInFile(fileManagement, (int)((int)0 -(int) sizeof(transaction)), FILE_SEEK_FROM_CURRENT) == true) {
		readObject = fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction));
		if (transaction.traceNumber == inputTransaction->traceNumber && (transaction.actionCode != inputTransaction->actionCode)) {

			{
				transaction.actionCode = inputTransaction->actionCode;
				transaction.communicationError = inputTransaction->communicationError;
				strcpy(transaction.referenceNumber, inputTransaction->referenceNumber);
			}





			fileManagement_seekInFile(fileManagement, (int)((int)0 - (int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT);

			switch (inputTransaction->actionCode) {
			case isoFuelVerify:
				transaction.cIsoMsgType = isoFuelFinancial;
				break;
			}
			fileManagement_writeInFile(fileManagement, &transaction, sizeof(Transaction));
			fileManagement_closeFile(fileManagement);
			return true;
		}
		if (fileManagement_seekInFile(fileManagement, (int)((int)0 - (int)sizeof(Transaction)), FILE_SEEK_FROM_CURRENT) == false) {
			break;
		}
	}
	//=========================================================================================================
	fileManagement_closeFile(fileManagement);
	return false;
}

bool merchant_SaveAllTransaction(Transaction* transaction) {
	bool mustBeChangedFromIsoIsacoVerifyToIsacoFinancial = false;
	bool mustBeChangedFromIsoFuelVerifyToIsoFuel = false;
	bool savingStatus = false;
	bool bRes = false;
	char szAmt[12 + 1];
	const char* fileName = terminalConfig_getAllTransactionsFileName(transaction->terminalId);
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "fileName: %s", fileName);
	//=========================================================================================================
	switch (transaction->cIsoMsgType) {
	case isoFuelFinancial:
		break;//return true;
	}
	//=========================================================================================================	
	if (merchant_detectIsDuplicateTransactionByReferenceNumber(transaction) == true) {
		debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return true;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	//=========================================================================================================
	if (transaction->cIsoMsgType == isoIsacoVerify) {
		transaction->cIsoMsgType = isoIsacoFinancial;
		mustBeChangedFromIsoIsacoVerifyToIsacoFinancial = true;
	}
	if (transaction->cIsoMsgType == isoFuelVerify) {
		transaction->cIsoMsgType = isoFuelFinancial;
		mustBeChangedFromIsoFuelVerifyToIsoFuel = true;
	}
	//====================================================================================================
	switch (transaction->cIsoMsgType) {
	case isoSale:
	case isoEmvFinancial:
	case isoFuelFinancial:
	case isoIsacoFinancial:
	case isoTermeCardFinancial:
	case isoSubsidy:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:

	case isoOilSale:
	case isoGasSale:

	case isoSalewID:

	case isoParmissSale:

	case isoBillPayment:

	case isoNormalCharge:
	case isoDirectCharge:

		savingStatus = true;

		break;
	default:

		break;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "savingStatus: %s",string_boolalpha(savingStatus));

	if (savingStatus) {
		if (
			((_discountIndex > 0) && (_nMerchantAmt > 0) && (!project_jahadKala_isActive()))
			&&
			(transaction->cIsoMsgType == isoSale || transaction->cIsoMsgType == isoOilSale || transaction->cIsoMsgType == isoGasSale || transaction->cIsoMsgType == isoFuelFinancial)) {

			memcpy(szAmt, transaction->amount, sizeof(transaction->amount));
			sprintf(transaction->amount, "%012d", atoi(szAmt) - _nMerchantAmt);
			debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
		if (transaction_writeAtTheEndOfFile(transaction, fileName) > 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("merchant_SaveAllTransaction() 9", "", "");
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
			communicationPort_usb_string_send("merchant_SaveAllTransaction() 10", "", "");
#endif
			bRes = false;
		}
		if (
			((_discountIndex > 0) && (_nMerchantAmt > 0) && (!project_jahadKala_isActive()))
			&&
			(transaction->cIsoMsgType == isoSale
				||
				transaction->cIsoMsgType == isoOilSale
				||
				transaction->cIsoMsgType == isoGasSale
				||
				transaction->cIsoMsgType == isoFuelFinancial)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("merchant_SaveAllTransaction() 11", "", "");
#endif
			memcpy(transaction->amount, szAmt, sizeof(szAmt));
		}
	}


	if (mustBeChangedFromIsoIsacoVerifyToIsacoFinancial == true
		&&
		transaction->cIsoMsgType == isoIsacoFinancial) {
		transaction->cIsoMsgType = isoIsacoVerify;
		mustBeChangedFromIsoIsacoVerifyToIsacoFinancial = false;
	}
	if (mustBeChangedFromIsoFuelVerifyToIsoFuel == true
		&&
		transaction->cIsoMsgType == isoFuelFinancial) {
		transaction->cIsoMsgType = isoFuelVerify;
		mustBeChangedFromIsoFuelVerifyToIsoFuel = false;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("merchant_SaveAllTransaction() 12", "", "");
#endif
	return bRes;
}

void merchant_ShowTransactionByFactorNumber(void) {
	DateTime dtGerg;
	Transaction tran_info;
	int FactorNum = ui_GetFactorNumber();
	if (pv_FindTransactionByFactorNumber(FactorNum, &tran_info)) {
		if (FactorNum != -1 && ui_GetShamsiDate(&dtGerg, IDS_PLEASE_ENTER_INVOICE_DATE1, IDS_PLEASE_ENTER_INVOICE_DATE2)) {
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
void merchant_ChangeManagerPassword(void) {
	char szPassword[5] = { 0 };
	char szNewPassword1[5] = { 0 };
	char szNewPassword2[5] = { 0 };
	if (ui_GetPin(szPassword, false, 0)) {
		if (atol(szPassword) == terminalConfig.supportSetting.staticPassword) {
			if (ui_GetNewPin(szNewPassword1)) {
				if (ui_RegetNewPin(szNewPassword2)) {
					if (strcmp(szNewPassword1, szNewPassword2) == 0) {
						terminalConfig.supportSetting.staticPassword = atol(szNewPassword1);
						terminalConfig_saveFile();
						ui_ShowPasswordChanged();
					}
					else {
						ui_ShowPasswordDoesNotMatch();
					}
				}
			}
		}
		else {
			ui_ShowInvalidPin();
		}
	}
	else {
	}
}
void terminal_showTransactionsbyNumber(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	nNumber = ui_GetNumberofReport(true);
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

	tran_info.bSecondaryPrint = false;
	if (nNumber <= 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return;
	}


	if (nNumber > MAX_FILE_COUNT) { // BUGGY: check later
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		nNumber = MAX_FILE_COUNT;
	}

	screen_clear();
	if (0 >= (bSummary = terminal_shifts_showTransactionSummary(nNumber, 0, 0, 0, 0, 0, szTerminalID))) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return;
	}

	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!fileManagement) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		fileManagement_closeFile(fileManagement);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_MERCHANT_REPORTNUMBER);
	{
		char sDatePr[64];
		DateTime dt1;
		DateTime dt2;

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2, &dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_PrintField(IDS_PRINT_CURRENT_DATE, sDatePr);
	}

	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotalOil, 0, sizeof(amttotalOil));
	memset(volumeTotal, 0, sizeof(volumeTotal));
	memset(weighTotal_C, 0, sizeof(weighTotal_C));
	memset(weighTotal_B, 0, sizeof(weighTotal_B));
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

	showMessageBox(IDS_PLEASE_WAIT, IDS_IN_PROGRESS, NULL, BOTTOM, NULL);
	while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		bCheck = true;
		if (bSummary == 0x01) {
			printform_PrintPrintSettlemnet2(&tran_info);
		}
		nCounter[0]++;
		switch (tran_info.cIsoMsgType) {
		case isoSale:
		case isoIsacoFinancial:
		case isoSalewID:
		case isoParmissSale:
		case isoIsacoVerify:
		case isoTermeCardFinancial:
		case isoSubsidy:
		case isoKishLoverFirstMarketFinancial:
		case isoKishLoverSecondMarketFinancial:
		case isoEmvFinancial:
			nCounter[1]++;
			{
				char amttmp[32];
				strcpy(amttmp, amttotal);
				//common_AddAmounts(tran_info.Amount, amttmp, amttotal);
				common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
			}
			break;
		case isoFuelFinancial:
		case isoOilSale:
		case isoGasSale:
			nCounter[4]++;
			{
				char amttmpOil[32] = { 0 };
				char weighTmp[32] = { 0 };

				if (tran_info.cIsoMsgType == isoGasSale) {//Gas 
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
				else if (tran_info.cIsoMsgType == isoOilSale) {//Oil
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
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		char sTmp[32];

		printer_PrintLineRev(stringsResource_getStringContent(IDS_MERCHANT_DATETIME_TOTALREPORT));

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
		printform_PrintSolidLine();

		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);

		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);

			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_VOLUME, volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_CYLINDER, weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_BULK, weighTotal_B, 0);
		}

		printform_PrintSerialandVersion();

		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);

	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
		//printform_printForce(true,true);
	}

	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);


Cleanup:
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	fileManagement_closeFile(fileManagement);
	PrnInit();
	return;
}
void terminal_showTransactionTotally_CurrentDate(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return;
	}

	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!fileManagement) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		fileManagement_closeFile(fileManagement);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	//print header
	showMessageBox(IDS_PLEASE_WAIT, IDS_IN_PROGRESS, NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(transaction.terminalId, szTerminalID);
	strcpy(transaction.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&transaction, IDS_MERCHANT_REPORTTOTALLY_CURRENTDATE);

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
			case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
				//this case has been added by Moslehi for getting report from 0220 successfull isoIsacoVerify
			case isoIsacoVerify:
			case isoTermeCardFinancial:
			case isoSubsidy:
			case isoKishLoverFirstMarketFinancial:
			case isoKishLoverSecondMarketFinancial:
			case isoEmvFinancial:
				nCounter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(transaction.amount, amttmp, amttotal);
					common_AddAmounts_Report(transaction.amount, amttmp, amttotal);

				}
				break;
			case isoFuelFinancial:
			case isoOilSale:
			case isoGasSale:
				nCounter[4]++;
				{
					char amttmpOil[32] = { 0 };
					char weighTmp[32] = { 0 };

					if (transaction.cIsoMsgType == isoGasSale) {//Gas 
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
					else if (transaction.cIsoMsgType == isoOilSale) {//Oil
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
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		char sTmp[32];

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);

		if (nCounter[4] > 0) {
			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_VOLUME, volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_CYLINDER, weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_BULK, weighTotal_B, 0);
		}
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGE_AMOUNTS, amttotal_charge, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_BILL_AMOUNTS, amttotal_bill, 0);

		printform_PrintSerialandVersion();

		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
		//printform_printForce(true,true);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
Cleanup:
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	fileManagement_closeFile(fileManagement);
	PrnInit();
	return;
}
void terminal_showTransactionTotally(void) { //in Date Time report
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return;
	}

	//print header
	showMessageBox(IDS_PLEASE_WAIT, IDS_IN_PROGRESS, NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_MERCHANT_REPORTTOTALLY);
	{
		char sDatePr[64] = { 0 };
		char sTimePr[64] = { 0 };
		printer_arabic_setReverseModePrinting(1, 1);
		sprintf(sDatePr, "%02d/%02d/%04d \x20\x97\x91\x20 %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		sprintf(sTimePr, "%02d:%02d \x20\x97\x91\x20 %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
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
			case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
				//this case has been added by Moslehi for getting report from 0220 successfull isoIsacoVerify
			case isoIsacoVerify:
			case isoTermeCardFinancial:
			case isoSubsidy:
			case isoKishLoverFirstMarketFinancial:
			case isoKishLoverSecondMarketFinancial:
			case isoEmvFinancial:
				nCounter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoFuelFinancial:
			case isoOilSale:
			case isoGasSale:
				nCounter[4]++;
				{
					char amttmpOil[32] = { 0 };
					char weighTmp[32] = { 0 };

					if (tran_info.cIsoMsgType == isoGasSale) {//Gas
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
					else if (tran_info.cIsoMsgType == isoOilSale) {//Oil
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
		printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);

		if (nCounter[4] > 0) {
			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_VOLUME, volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_CYLINDER, weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_BULK, weighTotal_B, 0);
		}
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGE_AMOUNTS, amttotal_charge, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_BILL_AMOUNTS, amttotal_bill, 0);

		printform_PrintSerialandVersion();


		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);

	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	//print header
	showMessageBox(IDS_PLEASE_WAIT, IDS_IN_PROGRESS, NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_MENU2_REPORTS_TRANSACTIONS_ALL);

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
			case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
				//this case has been added by Moslehi for getting report from 0220 successfull isoIsacoVerify
			case isoIsacoVerify:
			case isoTermeCardFinancial:
			case isoSubsidy:
			case isoKishLoverFirstMarketFinancial:
			case isoKishLoverSecondMarketFinancial:
			case isoEmvFinancial:
				nCounter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoFuelFinancial:
			case isoOilSale:
			case isoGasSale:
				nCounter[4]++;
				{
					char amttmpOil[32] = { 0 };
					char weighTmp[32] = { 0 };

					if (tran_info.cIsoMsgType == isoGasSale) {//Gas 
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
					else if (tran_info.cIsoMsgType == isoOilSale) {//Oil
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
		printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);

		if (nCounter[4] > 0) {
			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_VOLUME, volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_CYLINDER, weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_BULK, weighTotal_B, 0);
		}
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGE_AMOUNTS, amttotal_charge, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_BILL_AMOUNTS, amttotal_bill, 0);

		printform_PrintSerialandVersion();

		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);

	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return -2;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
			ReadSN((uchar*)(snBuff + 4));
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
			PortSends((unsigned char)terminalConfig.uECRPort, (unsigned char*)sendBuff, (unsigned short)strlen(sendBuff));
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
void terminal_displayAllFuelTransactions(void) {
	FileManagement* fileManagement;
	Transaction transaction;




	transaction.bSecondaryPrint = false;



	fileManagement = fileManagement_openFile((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
	if (!fileManagement) {
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		return;
	}

	while (pv_merchant_ReceiveTransaction2(fileManagement, &transaction, 0, 0)) {
		if (!fileManagement_seekInFile(fileManagement, (int)((int)0 - (int)sizeof(transaction)), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}

	fileManagement_closeFile(fileManagement);


	uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
	return;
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

	showMessageBox(IDS_PLEASE_WAIT, IDS_IN_PROGRESS, NULL, BOTTOM, NULL);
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
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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


	showMessageBox(IDS_PLEASE_WAIT, IDS_IN_PROGRESS, NULL, BOTTOM, NULL);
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
			//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);


	if (!ui_getMerchantIdAndTerminalIdFromUser(terminalId, merchantId, 0x00)) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalId: %s", terminalId);
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, "merchantId: %s", merchantId);


	if (terminal_getLastTransactionFromFileByTerminalId(&transaction, terminalId)) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		transaction_debug(&transaction);
		if (merchant_ShowLastTransactionSummary(&transaction)) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			reciept_paper_printTransactionAgain(&transaction);
		}
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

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
	if (!ui_GetShamsiDate(&startDate, IDS_NULL, IDS_MERCHANT_REPORTSARTDATE))
		return;
	if (!ui_GetShamsiDate(&endDate, IDS_NULL, IDS_MERCHANT_REPORTENDDATE))
		return;

	screen_clear();
	bSummary = terminal_shifts_showTransactionSummary(0, &startDate, &endDate, NULL, NULL, 0, szTerminalID);
	if (0 >= bSummary) {
		return;
	}


	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		fileManagement_closeFile(pFs);
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_MERCHANT_REPORTDATE);
	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	memset(amttotalOil, 0, sizeof(amttotalOil));
	memset(volumeTotal, 0, sizeof(volumeTotal));
	memset(weighTotal_C, 0, sizeof(weighTotal_C));
	memset(weighTotal_B, 0, sizeof(weighTotal_B));
	{
		char sDatePr[64];
		DateTime dt1, dt2;

		sprintf(sDatePr, "%02d/%02d/%04d \x97\x91 %02d/%02d/%04d", startDate.day, startDate.month, startDate.year, endDate.day, endDate.month, endDate.year);
		printer_arabic_setReverseModePrinting(1, 1);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');
		printer_arabic_setReverseModePrinting(0, 0);

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2,&dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_PrintField(IDS_PRINT_CURRENT_DATE, sDatePr);
	}

	while ((ret = pv_merchant_ReceiveTransaction2(pFs, &tran_info, &startDate, &endDate)) > 0) {
		if (ret == 2) {
			bCheck = true;
			if (bSummary == 0x01)
				printform_PrintPrintSettlemnet2(&tran_info);
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
				nCounter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoOilSale:
			case isoGasSale:
				nCounter[4]++;
				{
					char amttmpOil[32] = { 0 };
					char weighTmp[32] = { 0 };

					if (tran_info.cIsoMsgType == isoGasSale) {//Gas 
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
					else if (tran_info.cIsoMsgType == isoOilSale) {//Oil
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

		printer_PrintLineRev(stringsResource_getStringContent(IDS_MERCHANT_DATETIME_TOTALREPORT));

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
		printform_PrintSolidLine();

		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);

		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);

			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_VOLUME, volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_CYLINDER, weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_BULK, weighTotal_B, 0);
		}

		printer_printShaparakLogo(0);

		printform_printForce(true, false);
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	fileManagement_closeFile(pFs);
	PrnInit();

	return;
}
void terminal_showDateTimeTransaction(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	showMessageBox(IDS_PLEASE_WAIT, IDS_IN_PROGRESS, NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_MERCHANT_REPORTDATETIME);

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
		sprintf(sDatePr, "%02d/%02d/%04d \x20\x97\x91\x20 %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		sprintf(sTimePr, "%02d:%02d \x20\x97\x91\x20 %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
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
			case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
				//this case has been added by Moslehi for getting report from 0220 successfull isoIsacoVerify
			case isoIsacoVerify:
			case isoTermeCardFinancial:
			case isoSubsidy:
			case isoKishLoverFirstMarketFinancial:
			case isoKishLoverSecondMarketFinancial:
			case isoEmvFinancial:
				nCounter[1]++;
				{
					char amttmp[32];
					strcpy(amttmp, amttotal);
					//common_AddAmounts(tran_info.amount, amttmp, amttotal);
					common_AddAmounts_Report(tran_info.amount, amttmp, amttotal);
				}
				break;
			case isoFuelFinancial:
			case isoOilSale:
			case isoGasSale:
				nCounter[4]++;
				{
					char amttmpOil[32] = { 0 };
					char weighTmp[32] = { 0 };

					if (tran_info.cIsoMsgType == isoGasSale) {//Gas 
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
					else if (tran_info.cIsoMsgType == isoOilSale) {//Oil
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

		printer_PrintLineRev(stringsResource_getStringContent(IDS_MERCHANT_DATETIME_TOTALREPORT));

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
		printform_PrintSolidLine();

		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);


		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);

			if (strlen(volumeTotal) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_VOLUME, volumeTotal, 0);
			if (strlen(weighTotal_C) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_CYLINDER, weighTotal_C, 0);
			if (strlen(weighTotal_B) > 0)
				printform_PrintVolum(IDS_REPORTS_ALL_WEIGHT_BULK, weighTotal_B, 0);
		}

		printform_PrintSerialandVersion();


		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);

	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
		//printform_printForce(true,true);
	}

Cleanup:
	fileManagement_closeFile(pFs);
	PrnInit();

	return;
}




bool terminal_showAllFuelTransactionsAndGetOne(Transaction *outputTransaction) {
	////This block is for reading all file objects
	//while (fileManagement_seekInFile(fileManager, -sizeof(transaction), FILE_SEEK_FROM_CURRENT) == true) {
	//	readObject = fileManagement_readFromFile(fileManager, &transaction, sizeof(Transaction));
	//	transaction_debug(&transaction);
	//	if (fileManagement_seekInFile(fileManager, -sizeof(Transaction), FILE_SEEK_FROM_CURRENT) == false) {
	//		break;
	//	}
	//}
	int i = 0;
	unsigned char keyPressedByUser = '\0';
	int amountValue = 0;
	//========================================================================================================
	int fileSize;
	int transactionsCount;
	int transactionCounter;
	//========================================================================================================
	//int seeker;
	long offset;
	//int whence;
	//========================================================================================================
	Timer timer;
	FileManagement* fileManager;
	//int ret;
	bool bCheck = false;

	Transaction transaction;
	char tmpp[256] = { 0 };
	bool bRet = 0;
	//=====================================================================================================================
	int numberOfbytesRead;
	DirectionOfMoveInFile directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_BACKWARD;
	offset = fileManagement_getOffset(directionOfMoveInFile, sizeof(Transaction));
	//=========================================================================================================
	memset(outputTransaction, NULL, sizeof(Transaction));
	//=========================================================================================================

	timer_setTimerNumber(&timer, 3);
	timer_setTimeOut(&timer, 3 SECONDS);
	timer_start(&timer);
	//=========================================================================================================
	screen_clear();
	//=========================================================================================================
	fileManager = fileManagement_openFile((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
	if (!fileManager) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}
	//=========================================================================================================

	//	//if (!fileManagement_seekInFile(fileManager, 0, FILE_SEEK_FROM_END)) {
	//if (!fileManagement_seekInFile(fileManager, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_STOP, sizeof(Transaction)), FILE_SEEK_FROM_END)) {
	//	fileManagement_closeFile(fileManager);
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
	//	goto Cleanup;
	//}
	//==========================================================================================================
	fileSize = fileManagement_getFileSizeOnBytes(fileManager);
	transactionsCount = fileSize / sizeof(Transaction);
	transactionCounter = transactionsCount;
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	communicationPort_usb_int_sendAsDecimal("transaction_getTransactionFromFile 0, transactionsCount: ", transactionsCount, "");
#endif

	////This block is for reading all file objects
	//while (fileManagement_seekInFile(fileManager, -sizeof(transaction), FILE_SEEK_FROM_CURRENT) == true) {
	//	numberOfbytesRead = fileManagement_readFromFile(fileManager, &transaction, sizeof(Transaction));
	//	if (numberOfbytesRead == sizeof(Transaction)) {
	//			ui_fueltransaction_display(&transaction);
	//			
	//			timer_start(&timer);
	//			while (!timer_isTimedOut(&timer)) {
	//				keyPressedByUser = keyboard_getKey();
	//				switch (keyPressedByUser) {
	//				case KBD_ENTER:
	//					memcpy(outputTransaction, &transaction, sizeof(transaction));
	//					return true;
	//				case KBD_CANCEL:
	//					//This is for detecting out of from this function which transaction is not empty and cancelled by user
	//					memcpy(outputTransaction, &transaction, sizeof(transaction));
	//					return false;
	//				case KEYUP://Next Record(Positive)....
	//					directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_FORWARD;
	//					communicationPort_usb_string_send("KEYUP", "", "");
	//					break;
	//					//goto continueForFilingOperation;
	//
	//				case KEYDOWN://Previous Record(Negative)...
	//					directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_BACKWARD;
	//					communicationPort_usb_string_send("KEYDOWN", "", "");
	//					break;
	//					//goto continueForFilingOperation;
	//				}
	//				if (keyPressedByUser == KEYUP || keyPressedByUser == KEYDOWN) {
	//					break;
	//				}
	//			}
	//	
	//	}
	//	else {
	//		continue;
	//	}
	////continueForFilingOperation:;
	//
	//	if (fileManagement_seekInFile(fileManager, -sizeof(Transaction), FILE_SEEK_FROM_CURRENT) == false) {
	//		break;
	//	}
	//}

	//=========================================================================================================

	//=========================================================================================================


	////This block is for reading all file objects
	//directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_BACKWARD;
	//offset = fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, sizeof(Transaction));
	//communicationPort_usb_int_sendAsDecimal("before while, directionOfMoveInFile: ", directionOfMoveInFile, "");
	//communicationPort_usb_int_sendAsDecimal("before while, offset: ", offset, "");
	//
	//
	////while (fileManagement_seekInFile(fileManager, -sizeof(transaction), FILE_SEEK_FROM_CURRENT) == true) {
	//while (fileManagement_seekInFile(fileManager, offset, FILE_SEEK_FROM_CURRENT) == true) {
	//	communicationPort_usb_string_send("-------------------------------------------", "", "");
	//	numberOfbytesRead = fileManagement_readFromFile(fileManager, &transaction, sizeof(Transaction));
	//	if (numberOfbytesRead == sizeof(Transaction)) {
	//		ui_fueltransaction_display(&transaction);
	//
	//		timer_start(&timer);
	//		while (!timer_isTimedOut(&timer)) {
	//			keyPressedByUser = keyboard_getKey();
	//			switch (keyPressedByUser) {
	//			case KBD_ENTER:
	//				memcpy(outputTransaction, &transaction, sizeof(transaction));
	//				return true;
	//			case KBD_CANCEL:
	//				//This is for detecting out of from this function which transaction is not empty and cancelled by user
	//				memcpy(outputTransaction, &transaction, sizeof(transaction));
	//				return false;
	//			case KEYUP://Next Record(Positive)....
	//				//directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_FORWARD;
	//				communicationPort_usb_string_send("KEYUP", "", "");
	//				break;
	//
	//
	//			case KEYDOWN://Previous Record(Negative)...
	//				//directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_BACKWARD;
	//				communicationPort_usb_string_send("KEYDOWN", "", "");
	//				break;
	//			}
	//			if (keyPressedByUser == KEYUP || keyPressedByUser == KEYDOWN) {
	//				break;
	//			}
	//		}
	//
	//	}
	//	else {
	//		continue;
	//	}
	//
	//	offset = fileManagement_getOffset(directionOfMoveInFile, sizeof(Transaction));
	//	communicationPort_usb_int_sendAsDecimal("In while, directionOfMoveInFile: ", directionOfMoveInFile, ", ");
	//	communicationPort_usb_int_sendAsDecimal("In while, offset: ", offset, ", ");
	//
	//	if (fileManagement_seekInFile(fileManager, offset, FILE_SEEK_FROM_CURRENT) == false) {
	//		if (fileManagement_seekInFile(fileManager, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_STOP, sizeof(Transaction)), FILE_SEEK_FROM_START) == true) {
	//			directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_FORWARD;
	//			offset = fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_FORWARD, sizeof(Transaction));
	//			communicationPort_usb_int_sendAsDecimal("In if, directionOfMoveInFile: ", directionOfMoveInFile, "");
	//			communicationPort_usb_int_sendAsDecimal("In if, offset: ", offset, "");
	//			if (fileManagement_seekInFile(fileManager, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_FORWARD, sizeof(Transaction)), FILE_SEEK_FROM_CURRENT) == true) {
	//				continue;
	//				communicationPort_usb_string_send("change direction", "", "");
	//			}
	//			else {
	//				communicationPort_usb_string_send("not change direction", "", "");
	//			}
	//		} 
	//		break;
	//	}
	//	communicationPort_usb_string_send("-------------------------------------------", "", "");
	//}
	//
	//communicationPort_usb_string_send("out of while", "", "");










	//=========================================================================================================



traverseFromEndToBegin:
;
	{
		if (!fileManagement_seekInFile(fileManager, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_STOP, sizeof(Transaction)), FILE_SEEK_FROM_END)) {
			fileManagement_closeFile(fileManager);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
			goto Cleanup;
		}
		directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_BACKWARD;
		offset = fileManagement_getOffset(directionOfMoveInFile, sizeof(Transaction));
		while (fileManagement_seekInFile(fileManager, offset, FILE_SEEK_FROM_CURRENT) == true) {
			numberOfbytesRead = fileManagement_readFromFile(fileManager, &transaction, sizeof(Transaction));
			if (numberOfbytesRead == sizeof(Transaction)) {
				ui_fueltransaction_display(&transaction);
				timer_start(&timer);
				while (!timer_isTimedOut(&timer)) {
					keyPressedByUser = keyboard_getKey();
					switch (keyPressedByUser) {
					case KBD_ENTER:
						memcpy(outputTransaction, &transaction, sizeof(transaction));
						return true;
					case KBD_CANCEL:
						//This is for detecting out of from this function which transaction is not empty and cancelled by user
						memcpy(outputTransaction, &transaction, sizeof(transaction));
						return false;
					case KEYUP://Next Record(Positive)....
						directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_FORWARD;
						goto traverseFromBeginToEnd;//goto keyUpOperationLable1;
					case KEYDOWN://Previous Record(Negative)...
						directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_BACKWARD;
						goto keyDownOperationLable1;
					}
					if (keyPressedByUser == KEYUP || keyPressedByUser == KEYDOWN) {
						break;
					}
				}

			}
			else {
				break;
			}
			//=====================================================================================================
		//keyUpOperationLable1:;
			offset = 0;
			continue;
			//=====================================================================================================
		keyDownOperationLable1:;
			offset = fileManagement_getOffset(directionOfMoveInFile, sizeof(Transaction));
			if (fileManagement_seekInFile(fileManager, offset, FILE_SEEK_FROM_CURRENT) == false) {
				continue;
			}
			continue;
		}
		goto traverseFromEndToBegin;

	}

traverseFromBeginToEnd:
	;
	{
		if (!fileManagement_seekInFile(fileManager, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_STOP, sizeof(Transaction)), FILE_SEEK_FROM_START)) {
			fileManagement_closeFile(fileManager);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
			goto Cleanup;
		}
		directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_FORWARD;
		offset = 0;
		while (fileManagement_seekInFile(fileManager, offset, FILE_SEEK_FROM_CURRENT) == true) {
			numberOfbytesRead = fileManagement_readFromFile(fileManager, &transaction, sizeof(Transaction));
			if (numberOfbytesRead == sizeof(Transaction)) {
				ui_fueltransaction_display(&transaction);
				timer_start(&timer);
				while (!timer_isTimedOut(&timer)) {
					keyPressedByUser = keyboard_getKey();
					switch (keyPressedByUser) {
					case KBD_ENTER:
						memcpy(outputTransaction, &transaction, sizeof(transaction));
						return true;
					case KBD_CANCEL:
						//This is for detecting out of from this function which transaction is not empty and cancelled by user
						memcpy(outputTransaction, &transaction, sizeof(transaction));
						return false;
					case KEYUP://Next Record(Positive)....
						directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_FORWARD;
						goto keyUpOperationLable2;
					case KEYDOWN://Previous Record(Negative)...
						directionOfMoveInFile = DIRECTION_OF_MOVE_IN_FILE_BACKWARD;
						goto traverseFromEndToBegin;//goto keyDownOperationLable2;
					}
					if (keyPressedByUser == KEYUP || keyPressedByUser == KEYDOWN) {
						break;
					}
				}
			}
			else {
				break;
			}
			//=====================================================================================================
		keyUpOperationLable2:;
			offset = 0;
			if (fileManagement_seekInFile(fileManager, offset, FILE_SEEK_FROM_CURRENT) == false) {
				continue;
			}
			continue;
			//=====================================================================================================
		//keyDownOperationLable2:;
			offset = fileManagement_getOffset(directionOfMoveInFile, sizeof(Transaction));
			if (fileManagement_seekInFile(fileManager, offset, FILE_SEEK_FROM_CURRENT) == false) {
				continue;
			}
			continue;
		}
		goto traverseFromBeginToEnd;
	}
	

	//=====================================================================================================================

	goto Cleanup;
Cleanup:
	fileManagement_closeFile(fileManager);
	PrnInit();

	return false;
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return -2;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
					case isoIsacoFinancial:
					case isoSalewID:
					case isoParmissSale:
					case isoFuelFinancial:
					case isoOilSale: //Put back
					case isoGasSale:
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
					case isoParmissSale:
					case isoOilSale: //Put back
					case isoGasSale:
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
			strcpy(sTmp, "\xa1\xa4\xfe\xa2");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
			strcpy(sTmp, "\xec\x93\xad");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
			strcpy(sTmp, "\xaa\x91\xa4\xa6");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
				strcpy(sTmp, "\x9b\xf5\xe2\x20\xa1\xa4\xfe\xa2\xfb\x91");
			}
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);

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

				strcpy(tmp, "\xe4\xa2\xf4\x20\x9d\x91\x94");
				strcpy(sTmp, "\x9d\x91\x94");
				fontManagement_arabic_convertStringToPaxPS(tmp, -1, 0);
				fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);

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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return -2;
	}
	//=============================================================================================================================
	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return -2;
	}
	//=============================================================================================================================

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	showMessageBox(IDS_PLEASE_WAIT, IDS_CALCULATING, NULL, BOTTOM, NULL);
	//=============================================================================================================================
	if (sTime == NULL && eTime == NULL) {
		while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &transaction, 0, 0)) > 0) {
			if (ret == 2) {
				nCounter[0]++;
				switch (transaction.cIsoMsgType) {
				case isoSale:
				case isoIsacoFinancial:
				case isoSalewID:
				case isoParmissSale:
				case isoFuelFinancial:
				case isoSubsidy:
				case isoOilSale: //Put back
				case isoGasSale:
					//this case has been added by Moslehi for getting report from 0220 successfull isoIsacoVerify
				case isoIsacoVerify:
				case isoTermeCardFinancial:
				case isoKishLoverFirstMarketFinancial:
				case isoKishLoverSecondMarketFinancial:
				case isoEmvFinancial:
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
				case isoFuelFinancial:
				case isoIsacoFinancial:
				case isoSalewID:
				case isoParmissSale:
				case isoSubsidy:
				case isoOilSale: //Put back
				case isoGasSale:
					//this case has been added by Moslehi for getting report from 0220 successfull isoIsacoVerify
				case isoIsacoVerify:
				case isoTermeCardFinancial:
				case isoKishLoverFirstMarketFinancial:
				case isoKishLoverSecondMarketFinancial:
				case isoEmvFinancial:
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
			strcpy(sTmp, "\xa1\xa4\xfe\xa2");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
			strcpy(sTmp, "\xec\x93\xad");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
			strcpy(sTmp, "\xaa\x91\xa4\xa6");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
			    strcpy(sTmp, "\x9b\xf5\xe2\x20\xa1\xa4\xfe\xa2\xfb\x91");
			}
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);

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

			strcpy(tmp, "\xe4\xa2\xf4\x20\x9d\x91\x94");
			strcpy(sTmp, "\x9d\x91\x94");
			fontManagement_arabic_convertStringToPaxPS(tmp, -1, 0);
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);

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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
			strcpy(title, stringsResource_getStringContent(transaction->cIsoMsgType == isoDirectCharge ? IDS_PRINT_DIRECT_CHARGE_PURCHASE : IDS_PRINT_CHARGE_PURCHASE));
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
				strcpy(sTmp, stringsResource_getStringContent(IDS_CHARGE_MOBILE_NO_2));
			}
			else if (transaction->cIsoMsgType == isoNormalCharge) {
				memcpy(tmpValue, transaction->serialCode, strlen(transaction->serialCode));
				strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_CHARGE_SERIAL));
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

	case isoOilSale:
	case isoGasSale:
	{
		strcpy(title, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
	}
	break;

	case isoTermeCardFinancial:
	{
		strcpy(title, stringsResource_getStringContent(IDS_PURCHASE_TERME));
	}
	break;

	case isoSale:
	case isoSalewID:
	case isoParmissSale:
	case isoSubsidy:
	{
		if (transaction->cIsoMsgType != isoParmissSale) {
			if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
				strcpy(title, stringsResource_getStringContent(transaction->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
			}
			else {
				strcpy(title, stringsResource_getStringContent(transaction->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
			}
		}
		else {
			strcpy(title, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE_PARMISS));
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
				if (transaction->cIsoMsgType == isoSalewID && projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST) {
					;
				}
				else {
					memcpy(tmpValue, transaction->saleId, strlen(transaction->saleId));
				}

				strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_SALEID_NUMBER));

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
		strcpy(title, stringsResource_getStringContent(IDS_MENU_CUSTOMER_BILLPAYMENT));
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
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_BILLID));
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
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_BILLAMOUNT));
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

	case isoIsacoFinancial:
	{
		strcpy(title, stringsResource_getStringContent(IDS_SALE_ISACO));
		screen_showStringOnCenter(line, title);
		line++;

		//Factor Number		
		switch (screen_isColor()) {
		case true:
		{
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			memcpy(tmpValue, transaction->isaco.factorNumber, strlen(transaction->isaco.factorNumber));
			strcpy(sTmp, stringsResource_getStringContent(IDS_ISACO_FACTOR_NUMBER));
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
		break;
		case false:
			break;
		}

		//service Code
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			memcpy(tmpValue, transaction->isaco.serviceCode, strlen(transaction->isaco.serviceCode));
			strcpy(sTmp, stringsResource_getStringContent(IDS_ISACO_SERVICE_CODE));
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
	}
	break;
	case isoFuelFinancial:
	{
		strcpy(title, stringsResource_getStringContent(IDS_PURCHASE_FUEL));
		screen_showStringOnCenter(line, title);
		line++;
	}
	break;

	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
		strcpy(title, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
		screen_showStringOnCenter(line, title);
		line++;
		break;

	case isoEmvFinancial:		
		strcpy(title, stringsResource_getStringContent(IDS_PURCHASE_WITH_EMV));
		screen_showStringOnCenter(line, title);
		line++;
		break;
	}
	//3.auditNumber================================================================================================================
	switch (transaction->cIsoMsgType) {
	case isoBillPayment:
	case isoIsacoFinancial:
		break;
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
			strcpy(sTmp, "\xa9\x20\x95\xfe\xf0\xfe\xa4\xfd");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
	//	if (transaction->cIsoMsgType != isoIsacoFinancial) {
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
	//			strcpy(sTmp, "\xa9\x20\x95\xfe\xf0\xfe\xa4\xfd");
	//			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
	case isoSubsidy:
	case isoOilSale:
	case isoGasSale:
	case isoFuelFinancial:
	case isoTermeCardFinancial:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
	case isoEmvFinancial:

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

			if (transaction->cIsoMsgType == isoEmvFinancial) {
				
				strncat(tmpValue, transaction_kahroba_getLast4DigitsOfPan(transaction), 4);
				strcat(tmpValue, "**");
				strncat(tmpValue, transaction_kahroba_getBin(transaction), 6);
				strcpy(szTemp2, stringsResource_getCardIssuerBankStringContent(transaction_kahroba_getBin(transaction)));
			}
			else {
				strncat(tmpValue, transaction->track2 + 12, 4);
				strcat(tmpValue, "**");
				strncat(tmpValue, transaction->track2, 6);
				strcpy(szTemp2, stringsResource_getCardIssuerBankStringContent(transaction->track2));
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
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_AMOUNT_RIAL));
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

		strcpy(tmp, "\xe4\xa2\xf4\x20\x9d\x91\x94");
		strcpy(sTmp, "\x9d\x91\x94");
		fontManagement_arabic_convertStringToPaxPS(tmp, -1, 0);
		fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);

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
			strcpy(title, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoDirectCharge ? IDS_PRINT_DIRECT_CHARGE_PURCHASE : IDS_PRINT_CHARGE_PURCHASE));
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
				strcpy(sTmp, stringsResource_getStringContent(IDS_CHARGE_MOBILE_NO_2));
			}
			else if (pTranInfo->cIsoMsgType == isoNormalCharge) {
				memcpy(tmpValue, pTranInfo->serialCode, strlen(pTranInfo->serialCode));
				strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_CHARGE_SERIAL));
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

	case isoOilSale:
	case isoGasSale:
	{
		strcpy(title, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
	}
	break;

	case isoSale:
	case isoSalewID:
	case isoParmissSale:

	case isoFuelFinancial:
	{
		if (pTranInfo->cIsoMsgType != isoParmissSale) {
			if (projectOfPurchaseWithId.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)
				strcpy(title, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
			else
				strcpy(title, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
		}
		else {
			strcpy(title, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE_PARMISS));
		}
		screen_showStringOnCenter(line, title);
		line++;
		if (pTranInfo->cIsoMsgType == isoSalewID) {

			switch (screen_isColor()) {
			case true:
			{
				int nYes, nNo, nSpace;
				int nSpaces = 0;
				char tmpValue[31] = { 0 };

				//TODO: If sale with Id is for Zanjan, saleId must not be displayed
				if (pTranInfo->cIsoMsgType == isoSalewID && projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST) {
					;
				}
				else {
					memcpy(tmpValue, pTranInfo->saleId, strlen(pTranInfo->saleId));
				}

				strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_SALEID_NUMBER));

				if (strlen(tmpValue) <= 15) {
					nYes = screen_arabicFont_getStringWidth((uchar*)sTmp);
					nNo = screen_arabicFont_getStringWidth((uchar*)tmpValue);
					nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

					while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
						strcat(sTmp, "\x20");
						nSpaces++;
					}
					strcat(sTmp, tmpValue);
					screen_showStringOnCenter(line, sTmp);
				}
				else {
					char tmpVal1[16] = { 0 };
					char tmpVal2[16] = { 0 };

					displayShowText(line, 1, sTmp);

					strncpy(tmpVal1, tmpValue + 0, 15);
					strncpy(tmpVal2, tmpValue + 15, 15);

					screen_arabicFont_setAlign(AR_ALIGN_LEFT);
					screen_arabicFont_displayStringAtCoordinate((unsigned char*)tmpVal1, 1 * screen_getCharacterWidth(), (line* screen_getRowHeight()) - (screen_getRowHeight() / 4));
					screen_arabicFont_displayStringAtCoordinate((unsigned char*)tmpVal2,1 * screen_getCharacterWidth(), (line* screen_getRowHeight()) + (screen_getRowHeight() / 4));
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
		strcpy(title, stringsResource_getStringContent(IDS_MENU_CUSTOMER_BILLPAYMENT));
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
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_BILLID));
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
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_BILLAMOUNT));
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
	
	case isoIsacoVerify:
	case isoIsacoFinancial:
	{
		strcpy(title, stringsResource_getStringContent(IDS_SALE_ISACO));
		screen_showStringOnCenter(line, title);
		line++;

		//Factor Number		
		switch (screen_isColor()) {
		case true:
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			memcpy(tmpValue, pTranInfo->isaco.factorNumber, strlen(pTranInfo->isaco.factorNumber));
			strcpy(sTmp, stringsResource_getStringContent(IDS_ISACO_FACTOR_NUMBER));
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
		case false:
			break;
		}

		//service Code
		{
			int nYes, nNo, nSpace;
			int nSpaces = 0;
			char tmpValue[16] = { 0 };

			memcpy(tmpValue, pTranInfo->isaco.serviceCode, strlen(pTranInfo->isaco.serviceCode));
			strcpy(sTmp, stringsResource_getStringContent(IDS_ISACO_SERVICE_CODE));
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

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
		if (pTranInfo->cIsoMsgType != isoIsacoFinancial) {
			if (pTranInfo->cIsoMsgType != isoIsacoVerify) {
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
					strcpy(sTmp, "\xa9\x20\x95\xfe\xf0\xfe\xa4\xfd");
					fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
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
	if (pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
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

			strcpy(szTemp2, stringsResource_getCardIssuerBankStringContent(pTranInfo->track2));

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
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_AMOUNT_RIAL));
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

		strcpy(tmp, "\xe4\xa2\xf4\x20\x97\x91\xfe\xfe\xa2");
		strcpy(sTmp,     "\x97\x91\xfe\xfe\xa2");
		fontManagement_arabic_convertStringToPaxPS(tmp, -1, 0);
		fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);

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
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, "bByRef: %d", bByRef);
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	//memset(nCounter, 0, sizeof(int) * 4);
	showMessageBox(IDS_PLEASE_WAIT, IDS_IN_PROGRESS, NULL, BOTTOM, NULL);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, reportTerminalID);
	strcpy(tran_info.merchantId, reportMerchantID);
	if (!bByRef) {
		printform_PrintReportDateHeader2(&tran_info, IDS_PRINT_COLUMN_REPORT_HEADER);
	}
	else {
		printform_PrintReportDateHeader2(&tran_info, IDS_PRINT_COLUMN_REPORT_HEADER_REF);
	}
	{
		DateTime dt1;
		DateTime dt2;
		char sDatePr[64] = { 0 };
		char sTimePr[64] = { 0 };
		printer_arabic_setReverseModePrinting(1, 1);
		sprintf(sDatePr, "%02d/%02d/%04d \x20\x97\x91\x20 %02d/%02d/%04d", reportStartDate.day, reportStartDate.month, reportStartDate.year, reportEndDate.day, reportEndDate.month, reportEndDate.year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		sprintf(sTimePr, "%02d:%02d \x20\x97\x91\x20 %02d:%02d", reportStartTime.hour, reportStartTime.minutes, reportEndTime.hour, reportEndTime.minutes);
		fontManagement_arabic_convertStringToPaxPS(sTimePr, -1, 0);
		printer_PrintLine(sTimePr, 'C');
		printer_arabic_setReverseModePrinting(0, 0);

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2,&dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_PrintField(IDS_PRINT_CURRENT_DATE, sDatePr);
	}

	while ((ret = pv_merchant_ReceiveTransactionDateTime(pFs, &tran_info, &reportStartDate, &reportEndDate, &reportStartTime, &reportEndTime)) > 0) {
		if (ret == 2) {
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoFuelFinancial:
			case isoIsacoFinancial:
			case isoOilSale:
			case isoGasSale:
			case isoSalewID:
			case isoParmissSale:
				//this case has been added by Moslehi for getting report from 0220 successfull isoIsacoVerify
			case isoIsacoVerify:
			case isoTermeCardFinancial:
			case isoSubsidy:
			case isoKishLoverFirstMarketFinancial:
			case isoKishLoverSecondMarketFinancial:
			case isoEmvFinancial:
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
				if (tran_info.cIsoMsgType == isoOilSale || tran_info.cIsoMsgType == isoGasSale) {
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
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);

		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			sprintf(sTmp, "%u", nCounter[4]);
			printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
			printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);
		}

		printform_PrintSerialandVersion();


		printer_printShaparakLogo(0);
		printform_printForce(true, false);

		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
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

bool terminal_hasBusinessId() {
#ifndef _CFG_TST
	if ((strlen(terminalConfig_getMainTerminalId()) == 0)  ||
		(strlen(terminalConfig_getMainMerchantId()) == 0)  ||
		(strlen(terminalConfig_getChargeTerminalId()) == 0)||
		(strlen(terminalConfig_getChargeMerchantId()) == 0)) {
		return false;
	}
	else {
		return true;
	}
#else
	if (*terminalConfig.voucherId == '\0' || *terminalConfig.merchantBusinessId.voucherId== '\0') {
		return false;
	}
	else {
		return true;
	}
#endif

}










void terminal_changeMerchantTel(void) {
	if (ui_ChangeMerchantTelNumber()) {
		terminalConfig_saveFile();
	}
}
void terminal_changeMerchantZip(void) {
    if (ui_merchantInformation_changeZip()) {
		terminalConfig_saveFile();
    }
}
void terminal_changeMerchantNumber(void) {
    if (ui_ChangeMerchantNumber()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeVouchMerchantNumber(void) {
	if (ui_ChangeVouchMerchantNumber()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeVoucherNumber(void) {
    if (ui_ChangeVoucherNumber()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeTerminalNumber(void) {
    if (ui_ChangeTerminalNumber()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeMerchantName(void) {
	if (ui_ChangeMerchantName()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeMerchantAddress(void) {
	if (ui_ChangeMerchantAddress()) {
		terminalConfig_saveFile();
    }
}
void terminal_changeConnectionAPN(void) {
	if (ui_ChangeConnectionAPN()) {
		terminalConfig_saveFile();
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
		net_cleanup();
		net_init();
	}
}
void merchant_ChangeConnectionSSL(void) {
	if (ui_ChangeConnectionSSL()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeKeyboardBeep(void) {
	if (ui_ChangeKeyboardBeep()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeTwoLine(void) {
	if (ui_ChangeTwoLine()) {
		terminalConfig_saveFile();
	}
}
void terminal_changeSleep(void) {
	if (ui_ChangeSleep()) {
		terminalConfig_saveFile();
	}
}
void terminal_autoChangeConnection(void) {
	if (ui_AutoChangeConnection()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeConnectionLocalPort(void) {
	if (ui_ChangeConnectionLocalPort()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeShowTransaction(int index) {
	int id;

	switch (index) {
	case 0:
		id = IDS_MENU_CUSTOMER_PURCHASE;
		break;
	case 1:
		id = IDS_MENU_CUSTOMER_BALANCE;
		break;
	case 2:
		id = IDS_MENU_CUSTOMER_BILLPAYMENT;
		break;
	case 3:
		id = IDS_MENU_CUSTOMER_MOBILE_TOPUP;
		break;
	case 4:
		if(projectOfPurchaseWithId.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)
			id = IDS_MENU2_CUSTOMER_PAYMENT_SERVICE;
		else
			id = IDS_MENU2_CUSTOMER_SALEWID;
		break;
	default:
		return;
	}
	if (ui_ChangeShowTransaction(id, index)) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeActiveSIM(void) {
	if (ui_ShowChangeActiveSIM()) {
		terminalConfig_saveFile();


		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
		net_cleanup();
		net_init();
	}
}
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
			if (!uiShowDialog(DIALOG_CANCEL_OK, 1, IDS_SHOW_PROCEED_WITH_SHIFT_CHANGE)) {
				return;
			}
		}

		if (merchant_AddNewShift(szTerminalID))
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CHANGE_SHIFT_DONE);
		return;
	}
	tran_info.bSecondaryPrint = false;
	//fileManagement = fileManagement_openFile(BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS);
	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!fileManagement) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
			return;
		}
		memset(&tran_info, 0, sizeof(Transaction));
		fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_WHILE_PRINTING_TRANSACTIONS);

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_PRINT_CHANGE_SHIFT_REPORT_HEADER);
	printform_PrintCurrentDateTime();
	{
		char buffer[32];
		char user[32] = { 0 };
		DateTime dt;
		char szTime[64];
		char szDate[64];

		sprintf(buffer, "\xaa\xf5\x91\xa4\xf9\x20\xaa\xfe\xea\x96\x3a %u", nShift);
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
		printer_PrintLine(buffer, 'C');


		sprintf(szTime, "%2.2d:%2.2d", terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.hour, terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.minutes);
		dateTime_convertDateFromGregorianToPersian(&dt, &terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime);
		sprintf(szDate, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

		strcpy(buffer, szTime);
		strcat(buffer, "\x20\x20\x20");
		strcat(buffer, szDate);

		printform_PrintField(IDS_SHIFT_DATE_START, buffer);
	}


	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		if (tran_info.nShift == nShift) {
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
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
			case isoFuelFinancial:
			case isoOilSale:
			case isoGasSale:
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

		printer_PrintLineRev(stringsResource_getStringContent(IDS_MERCHANT_DATETIME_TOTALREPORT));

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
		printform_PrintSolidLine();


		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);
		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);
		}

		printer_printShaparakLogo(0);
		if (bPrn = printform_printForce(true, false)) {

		}
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}

	if (nCounter[0] > 0) {
		if (!uiShowDialog(DIALOG_CANCEL_OK, 1, IDS_SHOW_PROCEED_WITH_SHIFT_CHANGE)) {
			return;
		}
	}

	if (merchant_AddNewShift(szTerminalID))
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CHANGE_SHIFT_DONE);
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
			if (!uiShowDialog(DIALOG_CANCEL_OK, 1, IDS_SHOW_PROCEED_WITH_SHIFT_RESET)) {
				return;
			}
		}
		else if (bSummary == 0) { //cancel Print
			if (!uiShowDialog(DIALOG_CANCEL_OK, 3, IDS_SHOW_CONTINUE_RESET_CURRENT_SHIFT_1, IDS_SHOW_CONTINUE_RESET_CURRENT_SHIFT_2, IDS_SHOW_CONTINUE_RESET_SHIFTS_3)) {
				return;
			}
			goto Reset;
		}
	}

	tran_info.bSecondaryPrint = false;
	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));

	if (!fileManagement) {


		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
			return;
		}
		memset(&tran_info, 0, sizeof( Transaction));
		fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_WHILE_PRINTING_TRANSACTIONS);

	//memset(nCounter, 0, sizeof(int) * 4);
	memset(nCounter, 0, sizeof(nCounter));
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_PRINT_CHANGE_SHIFT_REPORT_HEADER);
	printform_PrintCurrentDateTime();
	{
		char buffer[32];
		char user[32] = { 0 };
		DateTime dt;
		char szTime[64], szDate[64];

		sprintf(buffer, "\xaa\xf5\x91\xa4\xf9\x20\xaa\xfe\xea\x96\x3a %u", nShift);
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
		printer_PrintLine(buffer, 'C');

		sprintf(szTime, "%2.2d:%2.2d", terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.hour, terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime.minutes);
		dateTime_convertDateFromGregorianToPersian(&dt,&terminalConfig_getMerchantCurrentShift(szTerminalID)->startGregorianDateTime);
		sprintf(szDate, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);

		strcpy(buffer, szTime);
		strcat(buffer, "\x20\x20\x20");
		strcat(buffer, szDate);

		printform_PrintField(IDS_SHIFT_DATE_START, buffer);
	}


	//strcpy(amttotal, "000000000000");
	memset(amttotal, 0, sizeof(amttotal));
	while ((ret = pv_merchant_ReceiveTransaction2(fileManagement, &tran_info, 0, 0)) > 0) {
		if (tran_info.nShift == nShift) {
			nCounter[0]++;
			switch (tran_info.cIsoMsgType) {
			case isoSale:
			case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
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
			case isoFuelFinancial:
			case isoOilSale:
			case isoGasSale:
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

		printer_PrintLineRev(stringsResource_getStringContent(IDS_MERCHANT_DATETIME_TOTALREPORT));

		sprintf(sTmp, "%u", nCounter[0]);
		printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[1]);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[4]);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[2]);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
		printform_PrintSolidLine();

		sprintf(sTmp, "%u", nCounter[3]);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
		printform_PrintSolidLine();

		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);
		if (nCounter[4] > 0) {
			printform_PrintSolidLine();
			printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, amttotalOil, 0);
		}

		printer_printShaparakLogo(0);
		if (bPrn = printform_printForce(true, false)) {
		}
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
	}

	if (nCounter[0] > 0) {
		if (!uiShowDialog(DIALOG_CANCEL_OK, 3, IDS_SHOW_CONTINUE_RESET_CURRENT_SHIFT_1, IDS_SHOW_CONTINUE_RESET_CURRENT_SHIFT_2, IDS_SHOW_CONTINUE_RESET_SHIFTS_3)) {
			return;
		}
	}
Reset:
	if (merchant_ResetCurrentShift(szTerminalID)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_RESET_SHIFT_DONE_1, IDS_RESET_SHIFT_DONE_2);
	}
}
//==================================================================================================
#include "../Inc/tms.h"
//main function
bool terminal_connectToTms(void) {	
	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "Go to Tms", NULL);
	int nRet;
	while (true) {
		if ((nRet = tms_remoteDownload()) == 0) {
			m_managementCenter.updateStatus = false;
			terminal_saveManagement();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_TMS_OPERATION_SUCCEEDED);
			Reboot();
		}
		else if (!uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_TMS_OPERATION_FAILED, IDS_TRYAGAIN)) {
			break;
		}
	}
	return (0 == nRet);
}
bool terminal_connectToTmsAndDownloadingAndInstalling(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
	int32_t result = false;
	//uint8_t tryNumber = 3;
	uint8_t tryNumber = (terminalConfig_configurationServer_getTodayTryCount() > 0) ? terminalConfig_configurationServer_getTodayTryCount() : 0;
	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "tryNumber: %hhu", tryNumber);
	//while (tryNumber--/*true*/) {
	while (tryNumber--/*true*/) {
		result = tms_download();
		debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "tms_download() result: %d", result);
		switch (result) {
		case TMS_RESULT_DOWNLOAD_SUCCESS:
			debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
			m_managementCenter.updateStatus = false;
			debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
			terminal_saveManagement();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_TMS_OPERATION_SUCCEEDED);
			debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "tryNumber: %hhu", tryNumber);
			Reboot();
			break;

		case TMS_RESULT_USER_CANCELED:
			debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "Canceled by user for continuting, ", "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
			debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "tryNumber: %hhu", tryNumber);
			tryNumber = 0;
			debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "tryNumber: %hhu", tryNumber);
			terminalConfig_configurationServer_setTodayTryCount(0);
			terminalConfig_saveFile();
			break;

		default:
			if (!uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_TMS_OPERATION_FAILED, IDS_TRYAGAIN)) {
				debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "tryNumber: %hhu", tryNumber);
				tryNumber = 0;
				debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "tryNumber: %hhu", tryNumber);
				return result;
			}
			break;
		}
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "tms_download() result: %d", result);
	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
	return result;
}
void merchant_ChangeReceiptSignLines(int ids) {
	switch (ids) {
	case IDS_MENU2_RECEIPT_SIGN_4LINE:
		if (terminalConfig.ReceiptSignLines == 4)
			return;

		terminalConfig.ReceiptSignLines = 4;
		terminalConfig_saveFile();
		break;
	case IDS_MENU2_RECEIPT_SIGN_8LINE:
		if (terminalConfig.ReceiptSignLines == 8)
			return;

		terminalConfig.ReceiptSignLines = 8;
		break;
	case IDS_MENU2_RECEIPT_SIGN_12LINE:
		if (terminalConfig.ReceiptSignLines == 12)
			return;

		terminalConfig.ReceiptSignLines = 12;
		break;

	default:
		terminalConfig.ReceiptSignLines = 12;
		break;
	}

	terminalConfig_saveFile();
}
int merchant_ChangeConnectionType(int ids) {
	int ret = -1;
	switch (ids) {
	//==============================================================================================================
	case IDS_MENU2_CONNECTION_TYPE_MODEM:
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC)
			return ret;
		terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED1, ids, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
		terminalConfig_saveFile();

		net_init();
		break;
	//==============================================================================================================
	case IDS_MENU2_CONNECTION_TYPE_LAN:
	{
		int returnValue;
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN)
			return ret;

		terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED1, ids, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
		terminalConfig_saveFile();
		returnValue = net_init();
	}
	break;
	//==============================================================================================================
	case IDS_MENU2_CONNECTION_TYPE_WIFI:
	{
		int ret1 = -1;
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
			return ret;
		}
		terminalConfig_setConnectionType(CONNECTION_TYPE_WIFI);

		ret1 = net_init();
		if (ret1 == -1) {
			terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
			terminalConfig_saveFile();
			return ret1;
		}
		else {
			m_ForceDisconnect = true;
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED1, ids, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
		}
	}
	break;
	//==============================================================================================================
	case IDS_MENU2_CONNECTION_TYPE_GPRS:
	{
		int ret1 = -1;
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS)
			return ret;

		if (uiShowDialog(DIALOG_CANCEL_OK, 1, IDS_ASK_POWEROFF)) {
			terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
			screen_showStringOnCenter(2, stringsResource_getStringContent(IDS_PLEASE_WAIT));
			terminalConfig_saveFile();
			m_ForceDisconnect = true;
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED1, ids, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
			Reboot();//PowerOff();
		}
		else {
			return ret;
		}
	}
	break;
	//==============================================================================================================
	default:
		switch (deviceModel) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			ids = IDS_MENU2_CONNECTION_TYPE_GPRS;
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				return ret;
			}
			terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
			break;
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			ids = IDS_MENU2_CONNECTION_TYPE_LAN;
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				return ret;
			}
			terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
			break;
		}
		break;
	//==============================================================================================================
	}
	terminalConfig_saveFile();
	return ret;
}
void merchant_ChangeECR_ConnectionType(int ids) {
	switch (ids) {
	case IDS_PRINT_SERIAL_USB:
		if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL  &&  terminalConfig.uECRPort == COM_USB)
			return;

		terminalConfig.uECRPort = COM_USB;

		net_ECR_pcposReset();

		if (terminalConfig.pcPosConnectionType != PC_POS_CONNECTION_TYPE_IS_SERIAL) {
			terminalConfig.pcPosConnectionType = PC_POS_CONNECTION_TYPE_IS_SERIAL;

			uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED1, IDS_PRINT_SERIAL2, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_SERIAL_CONNECTION_TYPE, ids, NULL, NULL);
		}

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SERIAL_SUCCEEDED1, ids, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
		break;


	case IDS_PRINT_SERIAL_RS232:
		if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL  &&  terminalConfig.uECRPort == COM1)
			return;

		terminalConfig.uECRPort = COM1;

		net_ECR_pcposReset();

		if (terminalConfig.pcPosConnectionType != PC_POS_CONNECTION_TYPE_IS_SERIAL) {
			terminalConfig.pcPosConnectionType = PC_POS_CONNECTION_TYPE_IS_SERIAL;

			uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED1, IDS_PRINT_SERIAL2, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_SERIAL_CONNECTION_TYPE, ids, NULL, NULL);
		}

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SERIAL_SUCCEEDED1, ids, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
		break;


	case IDS_MENU2_CONNECTION_TYPE_LAN:
		if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN)
			return;

		net_ECR_pcposResetLan();

		DEBUG("\nIT's LAN:");

		terminalConfig.pcPosConnectionType = PC_POS_CONNECTION_TYPE_IS_LAN;

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED1, ids, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
		break;


	default:
		ids = IDS_PRINT_SERIAL2;
		if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL)
			return;
		terminalConfig.uECRPort = COM_USB;
		net_ECR_pcposReset();
		terminalConfig.pcPosConnectionType = PC_POS_CONNECTION_TYPE_IS_SERIAL;
		break;
	}
	terminalConfig_saveFile();
}
void merchant_ChangeECR_EXT_Device(int ids) {
	switch (ids) {
	case IDS_MENU2_DEVICE_TYPE_PAND:
	{
		if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_PAND)
			return;
		terminalConfig.externalDevice = _MI2_ECR_EXT_DEVICE_TYPE_PAND;

		terminalConfig.uECRPort = COM1;

		if (terminalConfig.pcPosConnectionType != PC_POS_CONNECTION_TYPE_IS_LAN)
			net_ECR_pcposReset();
		else
			net_ECR_pcposResetLan();

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_DEVICE_TYPE_SUCCEEDED1, IDS_MENU2_DEVICE_TYPE_PAND, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
	}
	break;

	case IDS_MENU2_DEVICE_TYPE_SAMAN:
	{
		if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_SAMAN)
			return;
		terminalConfig.externalDevice = _MI2_ECR_EXT_DEVICE_TYPE_SAMAN;

		terminalConfig.uECRPort = COM1;

		if (terminalConfig.pcPosConnectionType != PC_POS_CONNECTION_TYPE_IS_LAN)
			net_ECR_pcposReset();
		else
			net_ECR_pcposResetLan();
		
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_DEVICE_TYPE_SUCCEEDED1, IDS_MENU2_DEVICE_TYPE_SAMAN, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
	}
	break;

	case IDS_MENU2_DEVICE_TYPE_KICCC:
	{
		if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_KICCC)
			return;
		terminalConfig.externalDevice = _MI2_ECR_EXT_DEVICE_TYPE_KICCC;

		terminalConfig.uECRPort = COM_USB;//default

		if (terminalConfig.pcPosConnectionType != PC_POS_CONNECTION_TYPE_IS_LAN)
			net_ECR_pcposReset();
		else
			net_ECR_pcposResetLan();

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_DEVICE_TYPE_SUCCEEDED1, IDS_MENU2_DEVICE_TYPE_KICCC, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
	}
	break;

	case IDS_MENU2_DEVICE_TYPE_RAHAN:
	{
		if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_RAHAN)
			return;
		terminalConfig.externalDevice = _MI2_ECR_EXT_DEVICE_TYPE_RAHAN;

		//terminalConfig.uECRPort = COM_USB;//default
		if (terminalConfig.pcPosConnectionType != PC_POS_CONNECTION_TYPE_IS_LAN)
			net_ECR_pcposResetLan();

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_DEVICE_TYPE_SUCCEEDED1, IDS_MENU2_DEVICE_TYPE_RAHAN, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
	}
	break;
	
	case IDS_MENU2_DEVICE_TYPE_CALC:
	{
		if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC)
			return;
		terminalConfig.externalDevice = _MI2_ECR_EXT_DEVICE_TYPE_CALC;
		terminalConfig.pcPosConnectionType = PC_POS_CONNECTION_TYPE_IS_SERIAL;

		terminalConfig.uECRPort = COM1;
		net_ECR_pcposReset();

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_DEVICE_TYPE_SUCCEEDED1, IDS_MENU2_DEVICE_TYPE_CALC, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
	}
	break;

	default:
	{
		ids = IDS_MENU2_DEVICE_TYPE_KICCC;
		terminalConfig.externalDevice = _MI2_ECR_EXT_DEVICE_TYPE_KICCC;
		terminalConfig.uECRPort = COM_USB;
		net_ECR_pcposReset();
	}
	break;
	}

	terminalConfig_saveFile();
}
char* pv_readParam(char* p, int index, char* buffer) {
	char *p1;
	char *p2;
	int i;

	p1 = p;

	for (i = 0; i < index; i++) {
		if ((p2 = strchr(p1, '\\')) == 0) {
			return 0;
		}
		p1 = p2 + 1;
	}

	if ((p2 = strchr(p1, '\\')) == 0) {
		strcpy(buffer, p1);
	}
	else {
		int len = (int)(p2 - p1);
		strncpy(buffer, p1, len);
		buffer[len] = '\0';
	}
	return buffer;
}
char* pv_readParam3(char* inputString, int index, char* outputString, char sepratorCharacter) {
	char	*p1;
	char	*p2;
	int i;

	p1 = inputString;

	for (i = 0; i < index; i++) {
		if ((p2 = strchr(p1, sepratorCharacter)) == 0) {
			return 0;
		}
		p1 = p2 + 1;
	}

	if ((p2 = strchr(p1, sepratorCharacter)) == 0) {
		strcpy(outputString, p1);
	}
	else {
		int len = (int)(p2 - p1);
		strncpy(outputString, p1, len);
		outputString[len] = '\0';
	}


	return outputString;
}
char* pv_readParam4(char* inputString, int index, char* outputString, char* separatorString) {
	char* p1;
	char* p2;
	int i;

	p1 = inputString;

	for (i = 0; i < index; i++) {
		if ((p2 = strstr(p1, separatorString)) == NULL) {
			communicationPort_usb_string_send("Separator not found", "", "");
			return NULL;
		}
		p1 = p2 + strlen(separatorString);
	}

	if ((p2 = strstr(p1, separatorString)) == NULL) {
		strcpy(outputString, p1);
	}
	else {
		int len = (int)(p2 - p1);
		strncpy(outputString, p1, len);
		outputString[len] = '\0';
	}

	return outputString;
}
bool pv_hex2bin(char* pHex, char* pBin) {
	int i;
	int len = strlen(pHex);
	char ch;

	for (i = 0; i < len; i++) {
		ch = -1;
		if ('0' <= pHex[i] && pHex[i] <= '9')
			ch = pHex[i] - '0';
		else if ('A' <= pHex[i] && pHex[i] <= 'F')
			ch = 10 + (pHex[i] - 'A');
		else if ('a' <= pHex[i] && pHex[i] <= 'f')
			ch = 10 + (pHex[i] - 'a');
		else
			return false;

		if (0 == (i % 2)) {
			pBin[i / 2] = ch * 16;
		}
		else {
			pBin[i / 2] += ch;
		}
	}
	return true;
}
char* pv_readParam2(char* p, char* buffer) {
	char* p1, *p2;

	if (!p)
		return 0;
	p1 = p;


	if ((p2 = strchr(p1, '|'))) {
		int len = (int)(p2 - p1);
		strncpy(buffer, p1, len);
		buffer[len] = '\0';
		return p2 + 1;
	}
	else {
		strcpy(buffer, p1);
		return 0;
	}
}


//=============================================================================================================
bool terminal_parseAdditionalData() {
	//=============================================================================================================================
	char algorithmType[10];
	char algorithmData[100] = { 0 };
	//=============================================================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		strcpy(algorithmType, algorithmTypeString);
		//=========================================================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//=============================================================================================================================
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING	
	communicationPort_usb_string_send("terminal_parseAdditionalData() terminalConfig.additionalData: ", terminalConfig.additionalData, "");
	communicationPort_usb_string_send("terminal_parseAdditionalData() algorithmType: ", algorithmType, "");
	communicationPort_usb_string_send("terminal_parseAdditionalData() algorithmData: ", algorithmData, "");
#endif
	//=============================================================================================================================
	terminalConfig_deleteAllProjects();
	//=============================================================================================================================
	if (strcmp(algorithmType, PROJECT_FIXED_AMOUNT_ALGORITHM_TYPE_VALUE) == 0) {
		return project_fixedAmount_parse();
	}
	if (strcmp(algorithmType, PROJECT_SPECIAL_SERVICES_ISACO_ALGORITHM_TYPE_VALUE) == 0) {
		return project_isaco_parse();
	}
	if (strcmp(algorithmType, PROJECT_PURCHASE_WITH_ID_WITHOUT_PRINTING_PURCHASE_ID_ALGORITHM_TYPE_VALUE) == 0) {
		return project_purchaseWithId_parse();
	}
	if (strcmp(algorithmType, PROJECT_NOOR_INSTITUTE_ALGORITHM_TYPE_VALUE) == 0) {
		return project_noorInstitute_parse();
	}
	if (strcmp(algorithmType, PROJECT_BAKERY_ALGORITHM_TYPE_VALUE) == 0) {
		return project_bakery_parse();
	}
	if (strcmp(algorithmType, PROJECT_FUEL_ALGORITHM_TYPE_VALUE) == 0) {
		return project_fuel_parse();
	}
	if (strcmp(algorithmType, PROJECT_MAHAN_PURCHASE_WITH_ID_ALGORITHM_TYPE_VALUE) == 0) {
		return project_mahanPurchaseWithId_parse();
	}
	if (strcmp(algorithmType, PROJECT_SOBHAN_PURCHASE_WITH_ID_ALGORITHM_TYPE_VALUE) == 0) {
		return project_sobhanPurchaseWithId_parse();
	}
	if (strcmp(algorithmType, PROJECT_PURCHASE_WTIH_CONSTANT_LENGTH_ID_ALGORITHM_TYPE_VALUE) == 0) {
		return project_purchaseWithConstantLengthId_parse();
	}
	if (strcmp(algorithmType, PROJECT_TERME_CARD_ALGORITHM_TYPE_VALUE) == 0) {
		return project_termeCard_parse();
	}
	if (strcmp(algorithmType, PROJECT_PAYMENT_SERVICE_PURCHASE_WTIH_ID_ALGORITHM_TYPE_VALUE) == 0) {
		return project_paymentService_parse();
	}
	if (strcmp(algorithmType, PROJECT_SUBSIDY_ALGORTIHM_TYPE_VALUE) == 0) {
		return project_subsidy_parse();
	}
	if (strcmp(algorithmType, PROJECT_JAHAD_KALA_ALGORTIHM_TYPE_VALUE) == 0) {
		return project_jahadKala_parse();
	}
	if (strcmp(algorithmType, PROJECT_KISH_LOVER_FIRST_MARKET_ALGORTIHM_TYPE_VALUE) == 0) {
		return project_kishLoverFirstMarket_parse();
	}
	if (strcmp(algorithmType, PROJECT_KISH_LOVER_SECOND_MARKET_ALGORTIHM_TYPE_VALUE) == 0) {
		return project_kishLoverSecondMarket_parse();
	}
	return true;
}
//=========================================================================================================================

void terminal_eraseAllServicesAndTransactions(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	transaction_setOkLastTransaction();
	memset(&terminalConfig.reserved, 0, sizeof(terminalConfig.reserved));

	terminalConfig.merchantPassword = 0;
	terminalConfig_setShiftPrintingStatus(false); //print shift number on receipt
	terminalConfig_setKeyBeepStatus(false);
	terminalConfig.sleepStatus = true;
	terminalConfig.twoLineStatus = false;
	terminalConfig.receiptSignStatus = false;
	terminalConfig.ReceiptSignLines = 12;
	terminalConfig_setAutoChangeConnectionTypeStatus(false);
	terminalConfig.qr.generationReceiptKind = SETTING_OF_QR_GENERATION_RECIEPT_KIND_MANUAL;
	terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
	terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);

	char minimumAmountToPrint[12 + 1] = { 0 };
	sprintf(minimumAmountToPrint, "%d", MINIMUM_AMOUNT_TO_PRINT);
	terminalConfig_setMinimumAmountForPrint(minimumAmountToPrint);
	terminalConfig_setShiftStatus(false);
	//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	terminalConfig.reserved[9] = 0x00;
	terminalConfig.reserved[8] = 0x00;
	terminalConfig.reserved[7] = 0x00;
	//v2.2.30-PF990624
	terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
	terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;
	terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;
	terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus = false;

	switch (screen_isColor()) {
	case true:
		break;
	case false:
		terminalConfig.reserved[11] = 0x01;
		break;
	}
	//=========================================================================================================
	memset(&terminalConfig.menuStatus, 0, sizeof(terminalConfig.menuStatus));
	//=========================================================================================================
	//terminalConfig_resetPosId();
	//=========================================================================================================
	project_sharing_delete();
	project_charity_delete();
	terminalConfig_deleteAllProjects();
	//=========================================================================================================
	terminal_shifts_reset(false, terminalConfig_getMainTerminalId());
	if ((terminalConfig_getSubLengthBusinessId() > 0)) {
		int i;
		for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
			if (terminalConfig_getSubTerminalId(i)) {
				terminal_shifts_reset(false, terminalConfig_getSubTerminalId(i));
			}
		}
	}
	//=========================================================================================================
	{
		fileManagement_deleteFileByName((char*)terminalConfig_getAllTransactionsFileName(terminalConfig_getMainTerminalId()));
		int i;
		for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
			if (terminalConfig_getSubTerminalId(i)) {
				fileManagement_deleteFileByName((char*)terminalConfig_getAllTransactionsFileName(terminalConfig_getSubTerminalId(i)));
			}
		}
	}
	//=========================================================================================================
	{
		terminalConfig_resetMainTerminalId();
		terminalConfig_resetChargeTerminalId();
		int i;
		for (i = 0; i < terminalConfig_getTotalSubLengthBusinessId(); i++) {
			terminalConfig_resetSubTerminalId(i);
		}
	}
	//=========================================================================================================
	{
		////Is it true????
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_ISACO_LAST_TRANSACTION);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_LAST_TRANSACTION);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_SECONDARY_PRINT);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS);
		////fileManagement_deleteFileByName((char *)FILE_NAME_OF_MANAGEMENT_CENTER);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_QR_LAST_TRANSACTION);
	}
	//=========================================================================================================
}
//=========================================================================================================================
bool merchant_doManagement_checkTerminalChange(bool* hasChangedMerchantId, bool* hasChangedTerminalId) {
	char* p;
	char* buffer;
	char tmp[192];
	int i;
	int nCmd[2];
	char* posId;
	char mainTerminalId[8 + 1];
	*hasChangedMerchantId = false;
	*hasChangedTerminalId = false;

	buffer = m_managementCenter.response;



	if ((p = pv_readParam(buffer, 0, tmp)) == 0) {
		//free(posId);
		return false;
	}
	nCmd[0] = atoi(p);
	if (0 == (p = pv_readParam(buffer, 1, tmp))) {
		nCmd[1] = 99;
	}
	else {
		nCmd[1] = atoi(p);
	}

	if (nCmd[0] == nCmd[1]) {
		nCmd[1] = 99;
	}

	for (i = 0; i < 2; i++) {
		if (nCmd[i] == 11) {

			if (0 == (p = pv_readParam(buffer, 12, tmp))) {
				//free(posId);
				return false;
			}
			if (strcmp(terminalConfig_getMainMerchantId(), p)) {
				*hasChangedMerchantId = true;
			}

			


			if (0 == (p = pv_readParam(buffer, 13, tmp))) {
				//free(posId);
				return false;
			}
			posId = pv_readParam2(p, mainTerminalId);

			if (strcmp(terminalConfig_getMainTerminalId(), mainTerminalId)) {
				*hasChangedTerminalId = true;
			}

			//if (posId) {
			//	communicationPort_usb_string_send("here 1", posId, "");
			//	if (strcmp(terminalConfig_getPosId(), posId) != 0) {
			//		*hasChangedTerminalId = true;
			//	}
			//}
			//else {
			//	char currentPosId[9 + 1];
			//	strcpy(currentPosId, terminalConfig_getPosId());
			//	communicationPort_usb_string_send("here 2", "", "");
			//	if (strlen(currentPosId) != 0) {
			//		communicationPort_usb_string_send("here 2.2", "", "");
			//		*hasChangedTerminalId = true;
			//	}
			//}

		}
	}

	//free(posId);
	return true;
}
bool merchant_doManagement_Adv_MinAmt(unsigned char updateStatus) {
	switch (updateStatus)	{
	case 0x00:
	case 0x01:
		break;
	default:
		return true;
	}



#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	communicationPort_usb_int_sendAsDecimal("merchant_doManagement_Adv_MinAmt() 1, updateStatus: ", updateStatus, "");
#endif
	char* p;
	char* buffer;
	char tmp[192];
	int i;
	int nCmd[2];
	int tmpMinAmount[30 + 1];

	buffer = m_managementCenter.response;
	//DEBUG(buffer);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	communicationPort_usb_string_send("merchant_doManagement_Adv_MinAmt() 2, m_managementCenter.response: ", m_managementCenter.response, "");
#endif

	if (0 == (p = pv_readParam(buffer, 0, tmp))) {
		return false;
	}
	nCmd[0] = atoi(p);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	communicationPort_usb_string_send("merchant_doManagement_Adv_MinAmt() 3, p: ", p, "");
#endif
	if (0 == (p = pv_readParam(buffer, 1, tmp))) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("merchant_doManagement_Adv_MinAmt() 4, p: ", p, "");
#endif
		nCmd[1] = 99;
	}
	else {
		nCmd[1] = atoi(p);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("merchant_doManagement_Adv_MinAmt() 5, p: ", p, "");
#endif
	}

	if (nCmd[0] == nCmd[1]) {
		nCmd[1] = 99;
	}

	
	
	for (i = 0; i < 2; i++) {
		if (nCmd[i] == 11) { //temp
			if (0 == (p = pv_readParam(buffer, 34, tmp))) {  //34
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
				communicationPort_usb_string_send("merchant_doManagement_Adv_MinAmt() 6, p: ", p, "");
#endif
				return false;
			}
			strcpy(m_managementCenter.advertisingText, p);
			strcpy(terminalConfig.advertisingText, p);

			{//parsing Adv to get MinAmount
				pv_readParam3(p, 4, tmpMinAmount, '|');
				fontManagement_arabic_convertStringToPaxPS(tmpMinAmount, -1, 1);
				strcpy(m_managementCenter.tmpMinAmount, tmpMinAmount);
			}

#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			communicationPort_usb_string_send("merchant_doManagement_Adv_MinAmt() 7, p: ", p, "");
			communicationPort_usb_string_send("merchant_doManagement_Adv_MinAmt() 8, m_managementCenter.advertisingText: ", m_managementCenter.advertisingText, "");
			communicationPort_usb_string_send("merchant_doManagement_Adv_MinAmt() 8, terminalConfig.advertisingText: ", terminalConfig.advertisingText, "");
#endif
		}
	}
	return true;
}
void asciiToHex(const char* input, char* hexstring) {
	size_t inputLength = strlen(input);
	size_t i = 0;
	char* hexString = (char*)malloc(sizeof(char) * (inputLength * 2 + 1));
	if (hexString == NULL) {
		printf("Memory allocation failed.\n");
		return NULL;
	}

	for (i ; i < inputLength; i++) {
		sprintf(hexString + (i * 2), "%02X", (unsigned int)input[i]);
	}
	hexString[inputLength * 2] = '\0';

	//return hexString;
}



bool merchant_doManagement(bool* pbMerchantChanged, bool pbForceUpdateTermId) {//terminal_getBusinessIdFromManagement
	debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "pbMerchantChanged: %s", string_boolalpha(*pbMerchantChanged));
	debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "pbForceUpdateTermId: %s", string_boolalpha(pbForceUpdateTermId));
	char* p;
	char buffer[512];
	char tmp[256];
	char szDateTime[16];
	int index = 0;
	int i;
	int nCmd[2] = { 0 };
	bool changed = false;
	//=====================================================================================================================
	//Today on 1400/07/14, this field must not be recieved from Switch, because of this field is for user and must be
	//recieved from user, only saving place is in merchant struct. If terminal has no config, this field get garbage value
	//and for 1st time show garbage, therefore it must be set to 0 here.
	memset(terminalConfig.businessSetting.fuelStationSetting.nozzleNumber, 0, sizeof(terminalConfig.businessSetting.fuelStationSetting.nozzleNumber));
	//=====================================================================================================================
	if (*pbMerchantChanged) {
		changed = true; //not currently used
		*pbMerchantChanged = false;
		debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	//*pbMerchantChanged = 0x00; 
	strcpy(buffer, m_managementCenter.response);
	//==================================================================================================================
	if ((p = pv_readParam(buffer, 0, tmp)) == 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return false;
	}
	//==================================================================================================================
	nCmd[0] = atoi(p);
	//==================================================================================================================
	if ((p = pv_readParam(buffer, 1, tmp)) == 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		nCmd[1] = 99;
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		nCmd[1] = atoi(p);
	}
	//==================================================================================================================
	if (nCmd[0] == nCmd[1]) {
		debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		nCmd[1] = 99;
	}
	//==================================================================================================================
	if ((p = pv_readParam(buffer, 2, tmp)) == 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return false;
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		strcpy(szDateTime, tmp);
	}
	//==================================================================================================================
	if ((p = pv_readParam(buffer, 3, tmp)) == 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return false;
	}
	else {
		DateTime dt;
		char t[5];

		strcat(szDateTime, tmp);

		memset(t, 0, 5);
		strncpy(t, szDateTime + 0, 4);
		dt.year = atoi(t);
		memset(t, 0, 5);
		strncpy(t, szDateTime + 4, 2);
		dt.month = atoi(t);
		strncpy(t, szDateTime + 6, 2);
		dt.day = atoi(t);
		strncpy(t, szDateTime + 8, 2);
		dt.hour = atoi(t);
		strncpy(t, szDateTime + 10, 2);
		dt.minutes = atoi(t);
		strncpy(t, szDateTime + 12, 2);
		dt.seconds = atoi(t);
		terminal_setDateTime(&dt);
		dateTime_debug(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "Setting system time to ", &dt);
	}
	//==================================================================================================================
	index = 4;
	debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
	//==================================================================================================================
	for (i = 0; i < 2; i++) {
		//==============================================================================================================
		if (nCmd[i] == 11) {
			//----------------------------------------------------------------------------------------------------------
			int cMerchants = 0;
			char mainTerminalId[8 + 1] = { 0 };
			char* posId;
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			//if (((cMerchants = atoi(p)) > 1)) {
			//	terminalConfig_setSubLengthBusinessId(cMerchants - 1);
			//}



			cMerchants = atoi(p);
			terminalConfig_setSubLengthBusinessId(cMerchants - 1);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "cMerchants: %d", cMerchants);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig_getSubLengthBusinessId(): %d", terminalConfig_getSubLengthBusinessId());
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			if (strcmp(terminalConfig_getMainMerchantId(), p) != 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				changed = true;
			}
			if (pbForceUpdateTermId) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (changed) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminal_eraseAllServicesAndTransactions();
					*pbMerchantChanged = true;
				}
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				changed = false;
				terminalConfig_setMainMerchantId(p);
			}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.businessId.main.merchant.id: %s", p);
#ifdef _CFG_TST
			strcpy(terminalConfig.merchant1Id, "000000000000");
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			posId = pv_readParam2(p, mainTerminalId);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (posId) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (strcmp(terminalConfig_getPosId(), posId) != 0) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig_setPosId(posId);
				}
			}
			else {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				terminalConfig_resetPosId();
			}
			if (strcmp(terminalConfig_getMainTerminalId(), mainTerminalId) != 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				changed = true;
			}
			if (pbForceUpdateTermId) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (changed) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminal_eraseAllServicesAndTransactions();
					*pbMerchantChanged = true;
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				changed = false;
				terminalConfig_setMainTerminalId(mainTerminalId);
			}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.businessId.main.terminalId: %s", p);

#ifdef _CFG_TST
			strcpy(terminalConfig.terminal1Id, "00000000");
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			//if (pbForceUpdateTermId) {			
			terminalConfig_resetMainMerchantName();
			terminalConfig_setMainMerchantName(p);
			//}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.businessId.main.merchant.name: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			if (pbForceUpdateTermId) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				terminalConfig_resetMainMerchantAddress();
				terminalConfig_setMainMerchantAddress(p);
			}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.businessId.main.merchant.address: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminalConfig_resetMainMerchantPhoneNumber();
			terminalConfig_setMainMerchantPhoneNumber(p);
			//}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.businessId.main.merchant.phoneNumber: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			if (pbForceUpdateTermId) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				terminalConfig_resetMainMerchantPostalCode();
				terminalConfig_setMainMerchantPostalCode(p);
			}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.businessId.main.merchant.postalCode: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminalConfig_setChargeMerchantId(p);
			//}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.businessId.charge.merchant.id: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminalConfig_setChargeTerminalId(p);
			//}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.businessId.charge.terminalId: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				strcpy(terminalConfig.netSetting.gprs.hostIP, p);
#ifdef _CFG_TST
				//strcpy(terminalConfig.gprs.hostIP, "212.80.31.132");
				//terminalConfig.sslStatus = 0x00;
#endif
				//terminalConfig.sslStatus = 0x01;



				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.gprs.hostIp: %s", p);
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				strcpy(terminalConfig.netSetting.wifi.localIP, p);
				//terminalConfig.sslStatus = 0x01;
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.netSetting.wifi.localIP: %s", p);
			}
			else {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				strcpy(terminalConfig.netSetting.lan.hostIP, p);
#ifdef _CFG_TST
				strcpy(terminalConfig.netSetting.lan.hostIP, "212.80.31.132");
				terminalConfig.sslStatus = 0x00;
#endif
				//strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
				//terminalConfig.sslStatus = 0x01;

				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.netSetting.lan.hostIP: %s", p);
			}
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				terminalConfig.netSetting.gprs.hostPort = (unsigned short)atoi(p);
#ifdef _CFG_TST
				//terminalConfig.gprs.hostPort = 8020;
#endif
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);


			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				terminalConfig.netSetting.wifi.localPort = (unsigned short)atoi(p);
			}
			else {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				terminalConfig.netSetting.lan.hostPort = (unsigned short)atoi(p);
#ifdef _CFG_TST
				terminalConfig.netSetting.lan.hostPort = 8020;
#endif
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			}
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, p);
#ifdef _CFG_TST
			strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, "81094000");
#endif
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			strcpy(terminalConfig.netSetting.hdlc.telephoneNumber2, p);
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			//----------------------------------------------------------------------------------------------------------
			//change for updating managment
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			else {
				char tmpVer[256] = { 0 };
				p = pv_readParam2(p, tmpVer);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "app apn: %s, switch apn: %s", VERSION_APN, tmpVer);
				if (strcmp(VERSION_APN, tmpVer) != 0) {// Version
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					m_managementCenter.updateStatus = true;
					*terminalConfig.configUpdateDateTime = '\0';// Update immediately
					terminalConfig_configurationServer_setTodayTryCount(3);
					DateTime dt = { 0 };
					terminalConfig_tmsServer_setLastConnectingDateTime(&dt);
					terminalConfig_tmsServer_setTodayTryCount(3);
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "Need to be update", NULL);
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					m_managementCenter.updateStatus = false;
					*terminalConfig.configUpdateDateTime = '\0';
					//strncpy(terminalConfig.configUpdateDateTime, szDateTime + 2, sizeof(terminalConfig.configUpdateDateTime) - 1);
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "No need to be update", NULL);
				}
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.configUpdateDateTime: %s", terminalConfig.configUpdateDateTime);
				//----------------------------------------------------------------------------------------------------------
				//change for nikookari managment
				memset(projectOfCharity, 0, sizeof(ProjectOfCharity) * 5);
				if (p) {// go for charity menu items
					int nIdx;
					int nCharities;
					p = pv_readParam2(p, tmpVer);
					nCharities = atoi(tmpVer);

					for (nIdx = 0; nIdx < nCharities; nIdx++) {
						int nIdx2;
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						if (!p) {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							return false;
						}
						p = pv_readParam2(p, tmpVer);
						hex2bin(projectOfCharity[nIdx].uName, tmpVer, strlen(tmpVer) / 2);
						//DEBUG((char *)charity[nIdx].uName);
						if (!p) {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							return false;
						}
						p = pv_readParam2(p, tmpVer);
						projectOfCharity[nIdx].cCharity = atoi(tmpVer);
						for (nIdx2 = 0; nIdx2 < projectOfCharity[nIdx].cCharity; nIdx2++) {
							if (!p) {
								debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
								return false;
							}
							p = pv_readParam2(p, tmpVer);
							hex2bin(projectOfCharity[nIdx].c[nIdx2].uName, tmpVer, strlen(tmpVer) / 2);
							if (!p) {
								debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
								return false;
							}
							p = pv_readParam2(p, tmpVer);
							strcpy(projectOfCharity[nIdx].c[nIdx2].szTerminalID, tmpVer);
							if (!p) {
								debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
								return false;
							}
							p = pv_readParam2(p, tmpVer);
							strcpy(projectOfCharity[nIdx].c[nIdx2].szMerchantID, tmpVer);
							if (!p) {
								debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
								return false;
							}
							p = pv_readParam2(p, tmpVer);
							strcpy(projectOfCharity[nIdx].c[nIdx2].szDefAmount, tmpVer);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						}
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					}
				}
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				project_charity_saveFile();
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			if (p) {
				char tmpVer[128] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.saleAndBalance, tmpVer, strlen(tmpVer) / 2);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.tpdu.saleAndBalance: %s", tmpVer);
			}
			if (p) {
				char tmpVer[128] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.vas, tmpVer, strlen(tmpVer) / 2);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.tpdu.vas: %s", tmpVer);
			}
			if (p) {
				char tmpVer[64] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.billPayment, tmpVer, strlen(tmpVer) / 2);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.tpdu.billPayment: %s", tmpVer);
			}
#ifdef _CFG_TST
			memcpy(terminalConfig.tpduForSaleAndBalance, "\x60\x00\x19\x00\x01", 5);
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
			if (p) {
				char tmpVer[64] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.charge, tmpVer, strlen(tmpVer) / 2);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.tpdu.charge: %s", tmpVer);
			}
			if (p) {
				char tmpVer[64] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.topup, tmpVer, strlen(tmpVer) / 2);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.tpdu.topup: %s", tmpVer);
			}
			//---------------------------------------------------------------------------------------
#ifdef _CFG_TST
			memcpy(terminalConfig.tpduForCharge, "\x60\x00\x19\x00\x01", 5);
#endif
			//---------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			else {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				int lc = 0;
				while (lc < (int)strlen(tmp)) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig.menuStatus[lc] = ((tmp[lc] == '1') ? 1 : 0);
					lc++;
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
					communicationPort_usb_characterArray_sendElementAsCharacter("MenuPrivilege[", lc, "]:", tmp[lc], ", ");
					//communicationPort_usb_integerArray_sendElementAsDecimal("MenuPrivilege[", lc, "]:", tmp[lc], ", ");
#endif
				}
				if (tmp[0] == '2') {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig.reserved[17] = 0x01;//anaam
				}
				else if (tmp[0] == '3') {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig.reserved[17] = 0x02;//Up50
				}
				else if (tmp[0] == '4') {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig.reserved[17] = 0x03;//market fixamount
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig.reserved[17] = 0x00;
				}
				if (tmp[4] == '2') {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig.reserved[10] = 0x01;
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig.reserved[10] = 0x00;
				}
			}
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "menuStatus: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (nCmd[0] != 11) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				else if (deviceModel == DEVICE_MODEL_S80_COLOR || deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S58_COLOR || deviceModel == DEVICE_MODEL_S58_MONO) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					if (pbForceUpdateTermId) {
						switch (atoi(p)) {
						case 0://0 from Switch means GPRS
							//terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);//for these device if gprs connection set, ti will be crashed
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						case 1://1 from Switch means HDLC
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						case 2://2 from Switch means LAN
							terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						default:
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						}
					}
				}
				else if (deviceModel == DEVICE_MODEL_S80_COLOR_GPRS || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
					if (pbForceUpdateTermId) {
						switch (atoi(p)) {
						case 0://0 from Switch means GPRS
							terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						case 1://1 from Switch means HDLC
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						case 2://2 from Switch means LAN
							terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						default:
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						}
					}
				}
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "connectionType from switch: %s", p);
				//------------------------------------------------------------------------------------
				if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalConfig_setSslStatus((strcmp(p, "0") != 0));
				}
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "sslStatus: %s", p);
				//------------------------------------------------------------------------------------
				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				else {
					bool bDHCP = (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0);
					if (strcmp(p, "0") != 0) {
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "p: %s", p);
						if (!bDHCP) {
							strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
							DhcpStart();
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						}
						index += 3;
					}
					else {
						if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							return false;
						}
						else {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							strcpy(terminalConfig.netSetting.lan.localIP, p);
						}
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.netSetting.lan.localIP: %s", p);
						//----------------------------------------------------------------------------
						if (0 == (p = pv_readParam(buffer, index++, tmp))) {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							return false;
						}
						else {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							strcpy(terminalConfig.netSetting.lan.broadcastIpAddress, p);
						}
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.netSetting.lan.broadcastIpAddress: %s", p);
						//----------------------------------------------------------------------------
						if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							return false;
						}
						else {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							strcpy(terminalConfig.netSetting.lan.subNetworkMask, p);
						}

						if (bDHCP) {
							debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							DhcpStop();
						}
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
						debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.netSetting.lan.subNetworkMask: %s", p);
					}
				}
				//------------------------------------------------------------------------------------
				if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				strcpy(m_managementCenter.advertisingText, p);
				strcpy(terminalConfig.advertisingText, p);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.advertisingText: %s", m_managementCenter.advertisingText);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.advertisingText: %s", terminalConfig.advertisingText);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "p: %s", p);
			}
			//----------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
			else {
				strcpy(terminalConfig.additionalData, p);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.additionalData: %s", terminalConfig.additionalData);
				if (terminal_parseAdditionalData() == false) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "index: %d", index);
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig.additionalData: %s", p);
			}
			//----------------------------------------------------------------------------------------------------------
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			terminal_saveManagement();
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//----------------------------------------------------------------------------------------------------------			
		}
		//============================================================================================
		else if (nCmd[i] == 12) {
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				index += 2;
				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				strcpy(m_managementCenter.tmsTelephone, p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				strcpy(m_managementCenter.tmsIp, p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				m_managementCenter.tmsPort = atoi(p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				strcpy(m_managementCenter.tmsUsername, p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				strcpy(m_managementCenter.tmsPassword, p);
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
				||
				terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI
				||
				terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				strcpy(m_managementCenter.tmsIp, p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return false;
				}
				m_managementCenter.tmsPort = atoi(p);
				index += 5;
			}
		}
		else if (nCmd[i] == 13) {
			debug_sendToPort(DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
	}
	return true;
}
void managementCenter_initialize() {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	strcpy(m_managementCenter.transactionIp, "185.79.60.4");
	strcpy(m_managementCenter.transactionPort, "11112");
	
	
	strcpy(m_managementCenter.transactionTelephone, "81094000");//danger
	//strcpy(m_managementCenter.transactionTelephone, "43685000");//danger
	//memcpy(m_managementCenter.tpdu, "\x60\x00\x19\x00\x01", 5);
	memcpy(m_managementCenter.tpdu, "\x60\x08\x00\x00\x01", 5); //danger
}
bool terminal_minimumAmountForPrint_change(unsigned char updateStatus) {
	char defaultMinAmount[12 + 1] = { 0 };
	char tmp[12 + 1] = { 0 };
	switch (updateStatus) {
	case 0x00:
	case 0x01:
		break;
	default:
		return false;
	}

	if (terminalConfig.advertisingText) {

		if (strlen(m_managementCenter.tmpMinAmount) == 0 || strcmp(m_managementCenter.tmpMinAmount, "0") == 0 || atoi(m_managementCenter.tmpMinAmount) < 1) {
	        sprintf(defaultMinAmount, "%d", MINIMUM_AMOUNT_TO_PRINT);
			//communicationPort_usb_string_send("terminal_minimumAmountForPrint_change() 1: ", defaultMinAmount, "");
			terminalConfig_setMinimumAmountForPrint(defaultMinAmount);
			return false;
		}

		else {
			//communicationPort_usb_string_send("terminal_minimumAmountForPrint_change() 2: ", m_managementCenter.tmpMinAmount, "");
			terminalConfig_setMinimumAmountForPrint(m_managementCenter.tmpMinAmount);
			return true;
		}
	}
	else {
		return false;
	}

}
int terminal_connectToManagement(unsigned char updatingMode, bool bDoPrint) {
	bool firstBusinessId = terminal_hasBusinessId();
	//bool firstBusinessId = false;
	//if (!terminal_hasBusinessId()) {
	//	firstBusinessId = true;
	//}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "updatingMode: %hhd", updatingMode);
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "bDoPrint: %s", string_boolalpha(bDoPrint));
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "firstBusinessId: %s", string_boolalpha(firstBusinessId));
	bool bRead = false;
	Transaction transaction = { 0 };
	bool bUpdated = false;
	bool bRes = false;
	//bool ret = true;
	int32_t ret = true;

	//char szMerchantID[16] = { 0 };
	//char szTerminalID[9] = { 0 };
	bool hasChangedMerchantId = false;
	bool hasChangedTerminalId = false;
	uint8_t retVal = 0;

	m_ForceDisconnect = true;

	if (!terminal_loadManagement()) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		managementCenter_initialize();
		terminal_saveManagement();
	}
	//------------------------------------------------------------------------------------------------------------------
	transaction.cIsoMsgType = isoManagement;
	//------------------------------------------------------------------------------------------------------------------
		
	//transaction.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
	
	//------------------------------------------------------------------------------------------------------------------
	transaction.actionCode = -1;
	//------------------------------------------------------------------------------------------------------------------
	switch (updatingMode) {
	case TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID:
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		transaction.processCode = 999998;
		break;
	case TERMINAL_CONFIG_GET_CONFIG_SHARING:
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		transaction.processCode = 999995;
		break;
	case TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID:
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		transaction.processCode = 999994;
		break;
	case TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID:
	default:
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		transaction.processCode = 999999;
		break;
	}
	//==================================================================================================================
	strcpy(transaction.track2, "6273531111111111=11111111111111111111");
	//==================================================================================================================
	strcpy(transaction.encryptedPin1, "0000");
	//==================================================================================================================
	terminal_getDateTime(&transaction.gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&transaction.solarDateTime, &transaction.gregorianDateTime);
	//==================================================================================================================
	_netConnect2Management = 1;
	//==================================================================================================================
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_CONNECTING_DATA1, IDS_COM_CONNECTING_DATA2);
	//==================================================================================================================
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	if (!net_preconnect(false)) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		_netConnect2Management = 0;
		{
			DateTime dt = { 0 };
			terminal_getDateTime(&dt);
			sprintf(m_managementCenter.monthDayHourMinuteStringOfLastConnection,
				"%02d%02d%02d%02d",
				dateTime_getMonth(&dt),
				dateTime_getDay(&dt),
				dateTime_getHours(&dt),
				dateTime_getMinutes(&dt));
		}
		terminal_saveManagement();		
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			showMessageBox(IDS_MENU2_CAN_NOT_CONNECT, 0, MB_WARRNING, TOP, NULL);
			timer_start(&menuTimer);
			while (!(keyboard_getKey())) {
				if (timer_isTimedOut(&menuTimer)) {
					ret = false;
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
					return ret;
				}
				timer_createDelay(100);
				continue;
			}
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			ret = false;
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
			return ret;
		}
		else if (terminalConfig_getConnectionType() != CONNECTION_TYPE_WIFI) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
		}
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		ret = false;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
		return ret;
	}
	//=============================================================================================================================
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	if (!net_connect()) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_MENU2_CAN_NOT_CONNECT);
		}
		m_ForceDisconnect = true;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		ret = false;
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
		return ret;
	}
	else {
		//=======================================================================================================================================
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		//=======================================================================================================================================
		net_send(&transaction);
		//=======================================================================================================================================
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		//=======================================================================================================================================
		switch (transaction.actionCode) {
		case 0:
		{
			//---------------------------------------------------------------------------------------------------------------------
			switch (updatingMode) {
			case TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID:
			{
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s",string_boolalpha(m_managementCenter.updateStatus));
				m_managementCenter.updateStatus = false;
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
				bRes = merchant_doManagement(&bUpdated, false);
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "bRes: %s",string_boolalpha(bRes));
				if (!bRes) {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					showMessageBox(IDS_ERR_ADD_DATA, 0, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					net_disconnect();
					_netConnect2Management = 0;
					net_postDisconnect();
					m_ForceDisconnect = true;
					ret = false;
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
					return ret;
				}
			}
			break;
			case TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID:
			{
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "hasChangedTerminalId: %s", string_boolalpha(hasChangedTerminalId));
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "hasChangedMerchantId: %s", string_boolalpha(hasChangedMerchantId));
				bool hasUpdateTerminal = merchant_doManagement_checkTerminalChange(&hasChangedMerchantId, &hasChangedTerminalId);
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "hasChangedTerminalId: %s", string_boolalpha(hasChangedTerminalId));
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "hasChangedMerchantId: %s", string_boolalpha(hasChangedMerchantId));
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "hasUpdateTerminal: %s", string_boolalpha(hasUpdateTerminal));				
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
				m_managementCenter.updateStatus = false;
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
				if (hasUpdateTerminal ) {//v4.0.1
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					if (hasChangedMerchantId || hasChangedTerminalId) {
						debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//if (!uiShowDialog(DIALOG_CANCEL_OK, 3, IDS_ASK_TERMINAL_UPDATED, IDS_ASK_CHANGEMERCHANT_1, IDS_ASK_CHANGEMERCHANT_2)) {
						//	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//	net_disconnect();
						//	_netConnect2Management = 0;
						//	net_postDisconnect();
						//	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//	return false;
						//}
										
						
						//bool result1 = uiShowDialog(DIALOG_CANCEL_OK, 3, IDS_ASK_TERMINAL_UPDATED, IDS_ASK_CHANGEMERCHANT_1, IDS_ASK_CHANGEMERCHANT_2);
						bool result1;
						if (!firstBusinessId) {
							//result1 = uiShowDialog(DIALOG_CANCEL_OK, 3, IDS_ASK_TERMINAL_UPDATED, IDS_ASK_CHANGEMERCHANT_1, IDS_ASK_CHANGEMERCHANT_2);
							result1 = uiShowDialog(DIALOG_SHOW_NO_SLEEP, 3, IDS_ASK_TERMINAL_UPDATED, IDS_ASK_CHANGEMERCHANT_1, IDS_ASK_CHANGEMERCHANT_2);
						}
						if (firstBusinessId) {
							firstBusinessId = false;
							debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						} else if (!result1) {
							debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							net_disconnect();
							_netConnect2Management = 0;
							net_postDisconnect();
							debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							ret = false;
							debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
							return ret;
						}


						debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						terminal_showTransactionsAll(true);
						debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						ret = 0x02; //successful + delete files 
						bUpdated = true; //successful + delete files
					}
				}
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				bRes = merchant_doManagement(&bUpdated, true);
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (!bRes) {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					showMessageBox(IDS_ERR_ADD_DATA, 0, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
					m_ForceDisconnect = true;
					return false;
				}
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			break;
			case TERMINAL_CONFIG_GET_CONFIG_SHARING:
			{
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				bRes = terminal_getSharingConfig();
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			break;
			case TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID:
			{
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				bRes = terminal_connectToGetMultiMerchantConfig();
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (bRes) {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					int i;
					for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
						//-----------------------------------------------------------------------------------------------------------------------
						encoding_iranSystem_separateLaChasban(terminalConfig_getSubMerchantName(i));
						//-----------------------------------------------------------------------------------------------------------------------
						encoding_iranSystem_separateLaChasban(terminalConfig_getSubMerchantAddress(i));
					}
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			break;
			}
			//---------------------------------------------------------------------------------------------------------------------
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//---------------------------------------------------------------------------------------------------------------------
			if (bRes) {
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				encoding_iranSystem_separateLaChasban(terminalConfig_getMainMerchantName());
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				encoding_iranSystem_separateLaChasban(terminalConfig_getMainMerchantAddress());
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//-----------------------------------------------------------------------------------------------------------------
				if (updatingMode == TERMINAL_CONFIG_GET_CONFIG_SHARING) {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					project_sharing_saveFile();
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				//-----------------------------------------------------------------------------------------------------------------
			}
			else {
				if (updatingMode == TERMINAL_CONFIG_GET_CONFIG_SHARING) {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					project_sharing_loadFile();
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					terminalconfig_loadFile();
				}
			}
			//---------------------------------------------------------------------------------------------------------------------
			if (updatingMode == TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID) {
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				uiShowDialog(DIALOG_SHOW_NO_SLEEP/*DIALOG_SHOW_ANY_KEY*/, 2, IDS_TRANSACTION_SUCCESSFULL, (bUpdated != 0x00) ? IDS_DISP_MERCHANT_UPDATED : IDS_DISP_MERCHANT_NO_UPDATE);
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			else if (updatingMode == TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID) {
				if (bUpdated == 0x01) {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					uiShowDialog(DIALOG_SHOW_NO_SLEEP/*DIALOG_SHOW_ANY_KEY*/, 2, IDS_TRANSACTION_SUCCESSFULL, IDS_DISP_MERCHANT_ERROR_UPDATE);
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					uiShowDialog(DIALOG_SHOW_NO_SLEEP/*DIALOG_SHOW_ANY_KEY*/, 2, IDS_TRANSACTION_SUCCESSFULL, IDS_DISP_MERCHANT_UPDATED);
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
			}
			else {
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				uiShowDialog(DIALOG_SHOW_NO_SLEEP/*DIALOG_SHOW_ANY_KEY*/, 1, IDS_TRANSACTION_SUCCESSFULL);
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			//---------------------------------------------------------------------------------------------------------------------
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
		break;
		//=======================================================================================================================================
		case 7:
		case 8:
		case 9:
		case 64:
		{
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			ui_ShowTransactionError2(&transaction, 0);
			ret = false;
		}
		break;
		case 96:
		{
			if (updatingMode == TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID) {
				//---------------------------------------------------------------------------------------------------------------------
				m_managementCenter.updateStatus = false;
				bRes = merchant_doManagement(&bUpdated, false);
				if (!bRes) {
					showMessageBox(IDS_ERR_ADD_DATA, 0, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
					net_disconnect();
					_netConnect2Management = 0;
					net_postDisconnect();
					m_ForceDisconnect = true;
					ret = false;
					debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
					return ret;
				}
				//---------------------------------------------------------------------------------------------------------------------
				if (bRes) {
					encoding_iranSystem_separateLaChasban(terminalConfig_getMainMerchantName());
					encoding_iranSystem_separateLaChasban(terminalConfig_getMainMerchantAddress());
				}
				else {
					terminalconfig_loadFile();
				}
				//---------------------------------------------------------------------------------------------------------------------
				if (updatingMode == TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID) {
					if (bUpdated == 0x01) {
						uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_SUCCESSFULL, IDS_DISP_MERCHANT_ERROR_UPDATE);
					}
					else {
						uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_SUCCESSFULL, IDS_DISP_MERCHANT_UPDATED);
					}
				}
			}
		}
		break;
		//============================================================================================
		default:
		{
			if (transaction.communicationError) {
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				ui_ShowCommunicationError(transaction.communicationError, 0);
				ret = false;
			}
			else {
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				ui_ShowTransactionError2(&transaction, 0);
				ret = false;
			}
		}
		break;
		//============================================================================================
		}// end of switch

		net_disconnect();
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	_netConnect2Management = 0;
	net_postDisconnect();
	
	{
		DateTime dt = { 0 };
		terminal_getDateTime(&dt);
		sprintf(m_managementCenter.monthDayHourMinuteStringOfLastConnection,
			"%02d%02d%02d%02d",
			dateTime_getMonth(&dt),
			dateTime_getDay(&dt),
			dateTime_getHours(&dt),
			dateTime_getMinutes(&dt));
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "m_managementCenter.monthDayHourMinuteStringOfLastConnection: %s", m_managementCenter.monthDayHourMinuteStringOfLastConnection);
	merchant_doManagement_Adv_MinAmt(updatingMode);
	terminal_minimumAmountForPrint_change(updatingMode);
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	terminal_saveManagement();
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	if (m_AutoChangeConnection == true && terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		terminalConfig_setConnectionType(CONNECTION_TYPE_WIFI);
		RouteSetDefault(WIFI_ROUTE_NUM);
		terminalConfig_saveFile();
		m_AutoChangeConnection = false;
	}
	else if (m_AutoChangeConnection == true && terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
		RouteSetDefault(GPRS_ROUTE_NUM);
		terminalConfig_saveFile();
		m_AutoChangeConnection = false;
	}
	m_ForceDisconnect = true;
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
	return ret;
}

bool terminal_loadManagement(void) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	bool bRead = false;
	fileManagement = fileManagement_openFile(FILE_NAME_OF_MANAGEMENT_CENTER);
	if (fileManagement != NULL) {
		if (fileManagement_readFromFile(fileManagement, &m_managementCenter, sizeof(m_managementCenter)) == sizeof(m_managementCenter)) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__, __LINE__, NULL, "file %s read successfully", FILE_NAME_OF_MANAGEMENT_CENTER);
			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}

	if (bRead == false) {
		memset(&m_managementCenter, 0, sizeof(m_managementCenter));
	}
	return bRead;
}

void terminal_saveManagement(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	FileManagement* fileManagement = (FileManagement*)NULL;

	fileManagement_deleteFileByName(FILE_NAME_OF_MANAGEMENT_CENTER);
	if ((fileManagement = fileManagement_createFile(FILE_NAME_OF_MANAGEMENT_CENTER)) != NULL) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		fileManagement_writeInFile(fileManagement, &m_managementCenter, sizeof(m_managementCenter));
		fileManagement_closeFile(fileManagement);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
}
void merchant_ResetAppAll(void) {
	transaction_setOkLastTransaction();
	m_ForceDisconnect = true;
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_TRANSACTION_SUCCESSFULL);
}
void merchant_Print_Cnn_Settings(void) {
	char szBuffer[1000 + 1];
	char tmp[10] = { 0 };
	char tmp_baudrate[10] = { 0 };
	DEBUGDWORD(terminalConfig_getConnectionType());

	switch (deviceModel) {
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		char szSubnet[17];
		char szGateway[17];
		char szLocalIP[17];

		bool bDHCP = strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0;
		if (bDHCP) {
			EthGet(szLocalIP, szSubnet, szGateway, 0, 0);
		}
		//=========================================================================================
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
			strcpy(tmp, "Dial");
		}
		else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
			strcpy(tmp, "LAN");
		}
		else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
			strcpy(tmp, "GPRS");
		}
		else {
			strcpy(tmp, "UNKHOWN!");
		}

		switch (terminalConfig.netSetting.hdlc.baudrate) {
		case 0:
			strcpy(tmp_baudrate, "1200");
			break;
		case 1:
			strcpy(tmp_baudrate, "2400");
			break;
		case 2:
			strcpy(tmp_baudrate, "9600");
			break;
		default:
			strcpy(tmp_baudrate, "UNKHOWN");
			break;

		}
		//sprintf(szBuffer,
		//	"Dial Settings\n			\
		//	Tel Number 1: %s\n			\
		//	Tel Number 2: %s\n			\
		//	Centre Code: %s\n			\
		//	Baudrate: %s\n				\
		//								\
		//	GPRS Settings\n				\
		//	Host IP: %s\n				\
		//	Host Port: %d\n				\
		//	SSL: %s\n					\
		//	APN: %s\n					\
		//								\
		//	Active Connection: %s \n\n\n",
		//	//======================================================================================================
		//	terminalConfig.hdlc.telephoneNumber1,
		//	terminalConfig.hdlc.telephoneNumber2,
		//	m_managementCenter.managementCode,
		//	tmp_baudrate,
		//	//======================================================================================================
		//	terminalConfig.gprs.hostIP,
		//	terminalConfig.gprs.hostPort,
		//	terminalConfig.sslStatus ? "Yes" : "No",
		//	terminalConfig.gprs.apn,
		//	//======================================================================================================
		//	tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "GPRS"*/);




		//Lan Settings\nHost IP : %s\nHost Port : %d\nSSL : %s\nDHCP : %s\nLocal IP : %s\nLocal Port : %d\nGateway : %s\nSubnet : %s\n

		sprintf(szBuffer,
			"Dial Settings\n			\
			Tel Number 1: %s\n			\
			Tel Number 2: %s\n			\
			Centre Code: %s\n			\
			Baudrate: %s\n				\
										\
			Lan Settings\n				\
			Host IP : %s\n				\
			Host Port : %d\n			\
			SSL : %s\n					\
			DHCP : %s\n					\
			Local IP : %s\n				\
			Local Port : %d\n			\
			Gateway : %s\n				\
			Subnet : %s\n				\
										\
			GPRS Settings\n				\
			Host IP: %s\n				\
			Host Port: %d\n				\
			SSL: %s\n					\
			APN: %s\n					\
										\
			Active Connection: %s \n\n\n",
			//======================================================================================================
			terminalConfig.netSetting.hdlc.telephoneNumber1,
			terminalConfig.netSetting.hdlc.telephoneNumber2,
			m_managementCenter.managementCode,
			tmp_baudrate,
			//======================================================================================================
			terminalConfig.netSetting.lan.hostIP,
			terminalConfig.netSetting.lan.hostPort,
			terminalConfig_getSslStatus() ? "Yes" : "No",
			bDHCP ? "Yes" : "No",
			bDHCP ? szLocalIP : terminalConfig.netSetting.lan.localIP,
			terminalConfig.netSetting.lan.localPort,
			bDHCP ? szGateway : terminalConfig.netSetting.lan.broadcastIpAddress,
			bDHCP ? szSubnet : terminalConfig.netSetting.lan.subNetworkMask,
			//=====================================================================================
			terminalConfig.netSetting.gprs.hostIP,
			terminalConfig.netSetting.gprs.hostPort,
			terminalConfig_getSslStatus() ? "Yes" : "No",
			terminalConfig.netSetting.gprs.apn,
			//======================================================================================================
			tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "GPRS"*/);
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		char szSubnet[17];
		char szGateway[17];
		char szLocalIP[17];
		
		bool bDHCP = strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0;
		if (bDHCP) {
			EthGet(szLocalIP, szSubnet, szGateway, 0, 0);
		}
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC)
			strcpy(tmp, "Dial");
		else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN)
			strcpy(tmp, "LAN");
		else
			strcpy(tmp, "UNKHOWN!");
		
		switch (terminalConfig.netSetting.hdlc.baudrate) {
		case 0:
			strcpy(tmp_baudrate, "1200");
			break;
		case 1:
			strcpy(tmp_baudrate, "2400");
			break;
		case 2:
			strcpy(tmp_baudrate, "9600");
			break;
		default:
			strcpy(tmp_baudrate, "UNKHOWN");
			break;
		
		}
		
		sprintf(szBuffer, "Lan Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nDHCP: %s\nLocal IP: %s\nLocal Port: %d\nGateway: %s\nSubnet: %s\nDial Settings\nTel Number 1: %s\nTel Number 2: %s\nCentre Code: %s\nBaudrate: %s\nActive Connection: %s\n\n\n",
			terminalConfig.netSetting.lan.hostIP, terminalConfig.netSetting.lan.hostPort, terminalConfig_getSslStatus() ? "Yes" : "No", bDHCP ? "Yes" : "No", bDHCP ? szLocalIP : terminalConfig.netSetting.lan.localIP, terminalConfig.netSetting.lan.localPort,
			bDHCP ? szGateway : terminalConfig.netSetting.lan.broadcastIpAddress, bDHCP ? szSubnet : terminalConfig.netSetting.lan.subNetworkMask, terminalConfig.netSetting.hdlc.telephoneNumber1, terminalConfig.netSetting.hdlc.telephoneNumber2,
			m_managementCenter.managementCode, tmp_baudrate, tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "Lan"*/);
	}
	break;
	case DEVICE_MODEL_D210_COLOR:
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
			sprintf(szBuffer, "WIFI Settings \nSSL: %s\nlocal IP: %s\nActive Connection: WIFI",
				terminalConfig_getSslStatus() ? "Yes" : "No", terminalConfig.netSetting.wifi.localIP);
		}
		else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
			sprintf(szBuffer, "GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s\nActive Connection: GPRS",
				terminalConfig.netSetting.gprs.hostIP, terminalConfig.netSetting.gprs.hostPort, terminalConfig_getSslStatus() ? "Yes" : "No", terminalConfig.netSetting.gprs.apn);
		}
		break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
			sprintf(szBuffer, "GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s\nActive Connection: GPRS",
				terminalConfig.netSetting.gprs.hostIP, terminalConfig.netSetting.gprs.hostPort, terminalConfig_getSslStatus() ? "Yes" : "No", terminalConfig.netSetting.gprs.apn);
		}
		break;
	default:
		sprintf(szBuffer,
			"GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s",
			terminalConfig.netSetting.gprs.hostIP,
			terminalConfig.netSetting.gprs.hostPort,
			terminalConfig_getSslStatus() ? "Yes" : "No",
			terminalConfig.netSetting.gprs.apn);
		break;
	}
	
	printer_PrintLine(szBuffer, 'c');
	printer_printShaparakLogo(true);
	printform_printForce(false, false);
}
bool terminal_getSharingConfig(void) {
	char *p;
	char *buffer;
	char tmp[64];
	char szDateTime[16];
	int index;
	int i;
	int cTashims;

	buffer = m_managementCenter.response;
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	communicationPort_usb_string_send("terminal_getSharingConfig() 1, m_managementCenter.response: ", m_managementCenter.response, "");
#endif


	if (0 == (p = pv_readParam(buffer, 2, tmp))) {
		return false;
	} else {
		strcpy(szDateTime, tmp);
	}

	if (0 == (p = pv_readParam(buffer, 3, tmp))) {
		return false;
	} else {
		DateTime dt;
		
		char t[4 + 1];

		strcat(szDateTime, tmp);

		memset(t, 0, 5);
		strncpy(t, szDateTime + 0, 4);
		//dt.year = atoi(t);
		dateTime_setYear(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, szDateTime + 4, 2);
		//dt.month = atoi(t);
		dateTime_setMonth(&dt, atoi(t));

		strncpy(t, szDateTime + 6, 2);
		//dt.day = atoi(t);
		dateTime_setDay(&dt, atoi(t));

		strncpy(t, szDateTime + 8, 2);
		//dt.hour = atoi(t);
		dateTime_setHours(&dt, atoi(t));

		strncpy(t, szDateTime + 10, 2);
		//dt.minutes = atoi(t);
		dateTime_setMinutes(&dt, atoi(t));

		strncpy(t, szDateTime + 12, 2);
		//dt.seconds = atoi(t);
		dateTime_setSecond(&dt, atoi(t));

		terminal_setDateTime(&dt);
	}

	index = 4;
	if (0 == (p = pv_readParam(buffer, index++, tmp))) {
		return false;
	} else {
		cTashims = atoi(p);
	}

	if (0 > cTashims || cTashims > ARRAY_LENGTH(terminalConfig.sharings)) {
		return false;
	}
	//===========================================================================================================================================
	memset(terminalConfig.sharings, 0, sizeof(Sharing) * ARRAY_LENGTH(terminalConfig.sharings));
	//===========================================================================================================================================
	for (i = 0; i < cTashims; i++) {
		int j;
		if (0 == (p = pv_readParam(buffer, index++, tmp))) {
			return false;
		} else {
			//strcpy((char*)terminalConfig.sharings[i].uName, p);
			
			//========================================================================================


			memset(terminalConfig.sharings[i].uName, 0, sizeof(terminalConfig.sharings[i].uName));
			if (strlen(p) <= MAXIMUM_OF_DISCOUNT_NAME_LENGTH) {
				memcpy(terminalConfig.sharings[i].uName, p, MAXIMUM_OF_DISCOUNT_NAME_LENGTH);
			}
			else {
				memcpy(terminalConfig.sharings[i].uName, p + (strlen(p) - MAXIMUM_OF_DISCOUNT_NAME_LENGTH), MAXIMUM_OF_DISCOUNT_NAME_LENGTH);
			}


			//========================================================================================
		}
		
		if (0 == (p = pv_readParam(buffer, index++, tmp))) {
			return false;
		} else if (*p) {
			terminalConfig.sharings[i].uOverallDiscount = atoi(p);
		}

		if (0 == (p = pv_readParam(buffer, index++, tmp))) {
			return false;
		} else if (*p) {
			terminalConfig.sharings[i].uMerDiscount = atoi(p);
		}

		for (j = 0; j < 9; j++) {
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				return false;
			} else if (*p) {
				terminalConfig.sharings[i].uMerDisPart[j] = atoi(p);
			}
		}

		if (0 == (p = pv_readParam(buffer, index++, tmp))) {
			return false;
		} else if (*p) {
			terminalConfig.sharings[i].ubWSaleID = atoi(p);
		}

		if (0 == (p = pv_readParam(buffer, index++, tmp))) {
			return false;
		} else if (*p) {
			strcpy((char *)terminalConfig.sharings[i].organizationCode, p);
		} else {
			strcpy((char *)terminalConfig.sharings[i].organizationCode, "11");
		}
	}
	return true;
}
bool terminal_connectToGetMultiMerchantConfig(void) {
	char* p;
	char* buffer, tmp[192];
	int index;
	int cMerchant;
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 1 m_managementCenter.response: ", m_managementCenter.response, "");
#endif
	buffer = m_managementCenter.response;

	if (0 == (p = pv_readParam(buffer, 0, tmp))) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 2", "", "");
#endif
		return false;
	}
	cMerchant = atoi(p);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	communicationPort_usb_int_sendAsDecimal("terminal_connectToGetMultiMerchantConfig() 3 cMerchant: ", cMerchant, "");
#endif

	
	//index = 1;//This is not true
	index = 7;

	//===========================================================================================================================================
	terminalConfig_resetAllSubBusinessId();
	//===========================================================================================================================================
	if (cMerchant > terminalConfig_getTotalSubLengthBusinessId()) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 4 ", "cMerchant > terminalConfig_getTotalSubLengthBusinessId()", "");
#endif
		return false;
	}
	//===========================================================================================================================================
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	communicationPort_usb_int_sendAsDecimal("terminal_connectToGetMultiMerchantConfig() 4-1, terminalConfig_getSubLengthBusinessId():", terminalConfig_getSubLengthBusinessId(), "");
#endif
	//===========================================================================================================================================
	
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_int_sendAsDecimal("terminal_connectToGetMultiMerchantConfig() 5, in for loop, i: ", i, "");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 6 ", "", "");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 7, p: ", p, "");
#endif
		terminalConfig_setSubMerchantId(p, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 8 ", "", "");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 9 ", "", "");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 10, p: ", p, "");
#endif
		terminalConfig_setSubTerminalId(p, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 11 ", "", "");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 12 ", "", "");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 13, p: ", p, "");
#endif
		terminalConfig_resetSubMerchantName(i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 14 ", "", "");
#endif
		char merchantName[BUSINESS_ID_MAXIMUM_MERCHANT_NAME_LENGTH + 1] = { 0 };
		hex2bin(merchantName, p, strlen(p) / 2);
		terminalConfig_setSubMerchantName(merchantName, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 15 ", "", "");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 16 ", "", "");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 17, p: ", p, "");
#endif
		terminalConfig_resetSubMerchantAddress(i);
		char merchantAddress[BUSINESS_ID_MAXIMUM_MERCHANT_ADDRESS_LENGTH + 1] = { 0 };
		hex2bin(merchantAddress, p, strlen(p) / 2);
		terminalConfig_setSubMerchantAddress(merchantAddress, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 18", "", "");
#endif
		//--------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 19", "", "");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 20, p: ", p, "");
#endif
		terminalConfig_setSubMerchantPhoneNumber(p, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 21", "", "");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 22", "", "");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 23, p: ", p, "");
#endif
		terminalConfig_setSubMerchantPostalCode(p, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 24", "", "");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("----------------------------------------------------------", "", "");
#endif
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	communicationPort_usb_int_sendAsDecimal("terminal_connectToGetMultiMerchantConfig() 25, terminalConfig_getSubLengthBusinessId(): ", terminalConfig_getSubLengthBusinessId(), "");
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		char string[1024] = { 0 };
		terminalConfig_toStringSubBusinessId(string, i);
		communicationPort_usb_stringArray_sendElement("terminal_connectToGetMultiMerchantConfig() 26, subBusinessId[", i, "]: ", string, "");
		communicationPort_usb_string_send("----------------------------------------------------------", "", "");
	}
	communicationPort_usb_string_send("terminal_connectToGetMultiMerchantConfig() 27", "", "");
#endif
	//-------------------------------------------------------------------------------------------------------------------------------------------
	return true;
}
bool merchant_setConfirmationTransactionStatus() {
	if (ui_changeConfirmationTransactionStatus()) {
		terminalConfig_saveFile();
		return true;
	}
	return false;	
}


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
		communicationPort_usb_int_sendAsDecimal("shift_size", sizeof(shift), "");
		communicationPort_usb_int_sendAsDecimal("shift_num", shift->shiftNumber, "");
		communicationPort_usb_int_sendAsDecimal("shiftID", shiftID, "");
		if (nsizeFS == nLenghtTran) {
			bRet = 1;
			if (shiftID == (int)shift->shiftNumber) {
				communicationPort_usb_int_sendAsDecimal("here", "", "");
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

	if (!ui_GetShamsiDate(&startDate, IDS_NULL, IDS_MERCHANT_REPORTSARTDATE))
		return;

	if (!ui_GetShamsiDate(&endDate, IDS_NULL, IDS_MERCHANT_REPORTENDDATE))
		return;

	dateTime_convertDateToString(&startDate, sdate);
	dateTime_convertDateToString(&endDate, edate);
	if (strncmp(sdate, edate, 8) > 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_WRONG_DATE);
		return;
	}

	pFs = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	if (!pFs) {
		communicationPort_usb_string_send("shift_by_num_1", "", "");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
		return;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		communicationPort_usb_string_send("shift_by_num_2", "", "");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
		return;
	}
	nCounter = 0;
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_MERCHANT_SHIFT_REPORT);
	{
		char sDatePr[64], sUserPr[64] = { 0 };
		DateTime dt1, dt2;

		sprintf(sDatePr, "%02d/%02d/%04d \x97\x91 %02d/%02d/%04d", startDate.day, startDate.month, startDate.year, endDate.day, endDate.month, endDate.year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2,&dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.day, dt2.month, dt2.year);
		printform_PrintField(IDS_PRINT_CURRENT_DATE, sDatePr);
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
		printform_PrintAmount(IDS_REPORTS_ALL_SHIFTS, sTmp, 0);

		printer_printShaparakLogo(0);

		printform_printForce(true, false);
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
		// uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_MERCHANT_REPORTSUCCSESS1, IDS_MERCHANT_REPORTSUCCSESS2);
	}
	else {
		communicationPort_usb_string_send("shift_by_num_3", "", "");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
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

		communicationPort_usb_int_sendAsDecimal("shiftNumber_1", terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber, "");

		sprintf(buffer, "%d", terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber);

		communicationPort_usb_string_send("shiftNumber_2", buffer, "");
	}
	merchant_LoadCurrentShift_v2(szTerminalID);
	fileManagement = fileManagement_openFile((char*)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	if (!fileManagement) {
		communicationPort_usb_string_send("shift_by_num_4", "", "");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(fileManagement);
		communicationPort_usb_string_send("shift_by_num_5", "", "");
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
		return;
	}
	nCounter = 0;
	if (flag == 0)
		title = IDS_MERCHANT_SHIFT_NUMB_REPORT;
	else if (flag == 1)
		title = IDS_MERCHANT_CURRENT_SHIFT_REPORT;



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
				printform_PrintField(IDS_PRINT_CURRENT_DATE, sPr);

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
		printform_PrintAmount(IDS_REPORTS_ALL_SHIFTS, sTmp, 0);
		printer_printShaparakLogo(0);

		printform_printForce(true, false);
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
		//uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_MERCHANT_REPORTSUCCSESS1, IDS_MERCHANT_REPORTSUCCSESS2);
	}
	else {
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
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
		strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfFuelTransactions, "000000000000");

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
	showMessageBox(IDS_PLEASE_WAIT, IDS_CALCULATING, NULL, BOTTOM, NULL);
	if (!merchant_LoadShift(szTerminalID, 1, &sh))  //load first shift into sh //BUG: if called after open file, somehow this function affects file position!
		goto Reset;

	//Check for any Transcaction
	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return;
	}
	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return;
	}
	fileManagement_closeFile(pFs);

	pFs = fileManagement_openFile((char *)terminalConfig_getMerchantShiftsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
		goto Reset;
	}
	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		fileManagement_closeFile(pFs);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
		goto Reset;
	}


	nCounter = 0;
	strcpy(tran_info.terminalId, szTerminalID);
	strcpy(tran_info.merchantId, szMerchantID);
	printform_PrintReportDateHeader2(&tran_info, IDS_MERCHANT_SHIFT_REPORT);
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

		//sprintf(sDatePr, "%04d/%02d/%02d \x97\x91 %04d/%02d/%02d", startDate.Year, startDate.Month, startDate.Day, endDate.Year, endDate.Month, endDate.Day);
		sprintf(sDatePr, "%02d:%02d  %02d/%02d/%02d  \x20\x97\x91\x20  %02d:%02d  %02d/%02d/%02d", startDate.hour, startDate.minutes, startDate.day,
			startDate.month, startDate.year % 100, endDate.hour, endDate.minutes, endDate.day, endDate.month, endDate.year % 100);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		//printer_PrintLine(sDatePr, 'C');
		printer_PrintLine(sDatePr, 'C');

		/*
		sprintf(sDatePr, "%02d/%02d/%04d \x97\x91 %02d/%02d/%04d", startDate.Day, startDate.Month, startDate.Year, endDate.Day, endDate.Month, endDate.Year);
		fontManagement_arabic_convertStringToPaxPS(sDatePr, -1, 0);
		printer_PrintLine(sDatePr, 'C');

		terminal_getDateTime(&dt1);
		dateTime_convertDateFromGregorianToPersian(&dt2, &dt1);

		sprintf(sDatePr, "%02d/%02d/%04d", dt2.Day, dt2.Month, dt2.Year);
		printform_PrintField(IDS_PRINT_CURRENT_DATE, sDatePr);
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
		printform_PrintAmount(IDS_REPORTS_ALL_SHIFTS, sTmp, 0);

		printer_printShaparakLogo(0);

		printform_printForce(true, false);
		printer_printShaparakLogo(true);
		printform_printForce(false, false);
		// uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_MERCHANT_REPORTSUCCSESS1, IDS_MERCHANT_REPORTSUCCSESS2);
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERR_SHIFT_FILE_NOT_FOUND);
		printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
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

	strcpy(msg_ShiftType, stringsResource_getStringContent(IDS_MENU2_MERCHANT_SHIFT));
	strcat(msg_ShiftType, "\x20");

	strcat(msg_ShiftType, stringsResource_getStringContent(IDS_MENU2_SHIFT_NORMAL));
	sprintf(msg_ShiftNo, "%s : %d", stringsResource_getStringContent(IDS_MENU2_SHIFT_NO), terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber);

	switch (screen_isColor()) {
	case true:
		sprintf(msg_ShiftStart, "%s : %s", stringsResource_getStringContent(IDS_SHIFT_DATE_START), buffer);
		break;
	case false:
		sprintf(msg_ShiftStart, "%s", buffer);
		break;
	}




	displayShowTextTitle(stringsResource_getStringContent(IDS_MENU2_CURRENT_SHIFT));
	//screen_showStringOnCenter(2 , msg_ShiftType);
	screen_showStringOnCenter(1, msg_ShiftNo);
	screen_showStringOnCenter(2, msg_ShiftStart);
	screen_showStringOnCenter(3, stringsResource_getStringContent(IDS_PRINT_STORE_RECEIPT_2));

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
		screen_showStringOnCenter(0, stringsResource_getStringContent(IDS_CAUTION));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
	
		strcpy(yes, "\xf9\xf3\x93");
		strcpy(no, "\xa4\xfe\xa1");
	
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
	strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfFuelTransactions, "000000000000");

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
	strcpy(terminalConfig_getMerchantCurrentShift(szTerminalID)->amountOfFuelTransactions, "000000000000");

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
	communicationPort_usb_string_send("merchant_AddTrans2Shift", "", "");
	switch (pTrans->cIsoMsgType) {
	case isoSale:
	case isoSubsidy:
	case isoIsacoFinancial:
	case isoSalewID:
	case isoParmissSale:
	case isoTermeCardFinancial:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
		terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->numberOfPurchaseTransactions++;
		common_AddAmounts(pTrans->amount, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfPurchaseTransactions, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfPurchaseTransactions);
		break;
	case isoFuelFinancial:
	case isoOilSale:
	case isoGasSale:
		terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->numberOfFuelTransactions++;
		common_AddAmounts(pTrans->amount, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfFuelTransactions, terminalConfig_getMerchantCurrentShift(pTrans->terminalId)->amountOfFuelTransactions);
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
		bContinue = uiShowDialog(DIALOG_CANCEL_OK, 3, IDS_SHOW_CONTINUE_RESET_SHIFTS, IDS_SHOW_CONTINUE_RESET_SHIFTS_2, IDS_SHOW_CONTINUE_RESET_SHIFTS_3);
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
			strcpy(terminalConfig_getMerchantCurrentShift(terminalID)->amountOfFuelTransactions, "000000000000");

			fileManagement = fileManagement_createFile((char*)terminalConfig_getMerchantShiftsFileName(terminalID));
			fileManagement_writeInFile(fileManagement, terminalConfig_getMerchantCurrentShift(terminalID), sizeof(Shift));
			fileManagement_closeFile(fileManagement);
			if (bWrnng)
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CHANGE_SHIFT_DONE);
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
		reportStatus = uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_TRANSACTIONS_REPORT, IDS_PRINT_STORE_RECEIPT_2);
	else
		reportStatus = uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_MERCHANT_SHIFT_REPORT, IDS_PRINT_STORE_RECEIPT_2);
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
		inputboolean ? IDS_SHOW_CONTINUE_RESET_TRANSACTIONS : IDS_SHOW_CONTINUE_RESET_SHIFTS,
		terminalConfig_getShiftStatus() ? IDS_SHOW_CONTINUE_RESET_SHIFTS_2 : -1,
		IDS_SHOW_CONTINUE_RESET_SHIFTS_3)) {
		;
		////This added by Moslehi for testing
		//return;
	}
	else {
		terminal_shifts_reset(false, szTerminalID);
		if (terminalConfig_getShiftStatus() == true) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CHANGE_SHIFT_DONE);
		}

	}
	return;
}

int	merchant_ResetPass(int flag_Type) {
	screen_clear();

	if (flag_Type == 1)
		terminalConfig.merchantPassword = 0;
	terminalConfig_saveFile();

	showMessageBox(IDS_ENTER_TERMINAL_PIN1, IDS_CHANGE_SHIFT_TYPE_SUCCEEDED2, NULL/*MB_SUCCESSFULL*/, BOTTOM, DIALOG_SHOW_ANY_KEY);

	return SUCCESSFULL;
}
int merchant_ChangePass(int flag_Type) {
	char lpszNewPIN[5] = { 0 };
	char lpszNewConfirmPIN[5] = { 0 };

	screen_clear();

	while (true) {
		//get new pass
		memset(lpszNewPIN, 0, sizeof(lpszNewPIN));
		if (ui_GetNewPin_Admin(lpszNewPIN, 1) == 0)
			return FAIL;
		if (flag_Type == 1) {
			terminalConfig.merchantPassword = atol(lpszNewPIN);
			terminalConfig_saveFile();
			showMessageBox(IDS_CHANGE_SHIFT_CHANGE_PIN_SUCCEEDED, 0, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
			//keyboard_waitForPressingKey();
			return SUCCESSFULL;
		}
		else {
			//get confirm pass
			memset(lpszNewConfirmPIN, 0, sizeof(lpszNewConfirmPIN));
			if (ui_GetNewPin_Admin(lpszNewConfirmPIN, 2) == 0)
				return FAIL;

			//check confirm pass
			if (strcmp(lpszNewPIN, lpszNewConfirmPIN) == 0) {
				terminalConfig.supportSetting.staticPassword = atol(lpszNewConfirmPIN);
				terminalConfig_saveFile();

				showMessageBox(IDS_CHANGE_SHIFT_CHANGE_PIN_SUCCEEDED, 0, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
				//keyboard_waitForPressingKey();
				return SUCCESSFULL;
			}
			else {
				showMessageBox(IDS_WARRNING, IDS_SHIFT_USER_BADPIN, MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
				//keyboard_waitForPressingKey();
			}
		}
	}
	return FAIL;
}
//-------------------------------------------------------------------------------------------------------------
bool terminal_checkIsThereAnyTransactionForSending(void) {
	bool bRet = (fexist(FILE_NAME_OF_LAST_TRANSACTION) != -1);
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, "bRet: %s", string_boolalpha(bRet));
	return bRet;
}
//This function must be analyzed for sending reversal(confirmation or correction)
bool terminal_sendTheRemainingTransaction_withChanges(bool bChangeConnection) {
	int nRead;
	bool bRet = false;
	FileManagement* fileManagement;
	Transaction transaction;
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		bChangeConnection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = fileManagement_openFile(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		nRead = fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction));
		
		if (nRead == sizeof(Transaction)) {
			//---------------------------------------------------------------------------------------------------------------------
			fileManagement_closeFile(fileManagement);
			//---------------------------------------------------------------------------------------------------------------------
			{
				DateTime dateTime;
				terminal_getDateTime(&dateTime);
				if (transaction.gregorianDateTime.day != dateTime.day) {
					transaction_setOkLastTransaction();
					return true;
				}
			}
			//=====================================================================================================================
			switch (transaction.actionCode) {
			case 0:
			//case 8://danger
			//case 16:
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_VERIFY_DOING1, IDS_MERCHANT_VERIFY_DOING2);
				if (bRet = transaction_confirmationOfFinancial_send(&transaction, true, bChangeConnection)) {
					transaction_setOkLastTransaction();
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_VERIFY_SUCCESS1, IDS_MERCHANT_VERIFY_SUCCESS2);
				}
				else {
					//DateTime dt;
					uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MERCHANT_VERIFY_NOT_DONE);
					//terminal_getDateTime(&dt);
					//if (transaction.gregorianDateTime.day != dt.day
					//	&&
					//	transaction.gregorianDateTime.hour >= dt.hour) {
					//
					//	transaction_setOkLastTransaction();//danger
					//}
				}
				return bRet;

			default:
				break;
			}
			//=====================================================================================================================
			switch (transaction.cIsoMsgType) {
			case isoSale:
			//case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
			//case isoNormalCharge:
			//case isoDirectCharge:

				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (bRet = transaction_correctionOfFinancial_send(&transaction, true, bChangeConnection)) {
					transaction_setOkLastTransaction();
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_SUCCESS1, IDS_MERCHANT_REVERSAL_SUCCESS2);
				}
				else {

					//DateTime dt;
					uiShowDialog(DIALOG_SHOW_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					//uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
					//terminal_getDateTime(&dt);
					//
					//if (transaction.gregorianDateTime.day != dt.day
					//	&&
					//	transaction.gregorianDateTime.hour >= dt.hour) {
					//
					//	////This day
					//// timer_setTimeOut(&transactionReverseTimer, 30001);
					//	//timer_start(&transactionReverseTimer);
					//	transaction_setOkLastTransaction();
					//}
				}
				return bRet;

			default:
				break;
			}
			bRet = true;
			transaction_setOkLastTransaction();//danger
		}
		else {
			bRet = true;
			fileManagement_closeFile(fileManagement);
			transaction_setOkLastTransaction();//danger
		}
	}
	else {
		bRet = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	return bRet;
}

bool terminal_sendTheRemainingTransaction_1(bool bChangeConnection) {
	int nRead;
	bool bRet = false;
	FileManagement* fileManagement =(FileManagement*) NULL;
	Transaction transaction = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		bChangeConnection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = fileManagement_openFile(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		nRead = fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction));
		fileManagement_closeFile(fileManagement);
		if (nRead == sizeof(Transaction)) {
			//=====================================================================================================================
			DateTime currentDateTime;
			terminal_getDateTime(&currentDateTime);
			//=====================================================================================================================
			switch (transaction.actionCode) {
			case 0://if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
				//case 8://danger
				//case 16:
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_VERIFY_DOING1, IDS_MERCHANT_VERIFY_DOING2);
				if (bRet = transaction_confirmationOfFinancial_send(&transaction, true, bChangeConnection)) {
					transaction_setOkLastTransaction();
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_VERIFY_SUCCESS1, IDS_MERCHANT_VERIFY_SUCCESS2);
				}
				else {
					uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MERCHANT_VERIFY_NOT_DONE);
					if (transaction.gregorianDateTime.day != currentDateTime.day
						&&
						transaction.gregorianDateTime.hour >= currentDateTime.hour) {
						
						//transaction_setOkLastTransaction();//danger

					}
				}
				return bRet;

			default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
				break;
			}
			//=====================================================================================================================
			switch (transaction.cIsoMsgType) {
			case isoSale:
				//case isoIsacoFinancial:
			case isoSalewID:
			case isoParmissSale:
			//case isoNormalCharge:
			//case isoDirectCharge:
			case isoSubsidy:
			case isoKishLoverFirstMarketFinancial:
			case isoKishLoverSecondMarketFinancial:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
				communicationPort_usb_int_sendAsDecimal("terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: ", transaction.cIsoMsgType, "");
#endif
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (bRet = transaction_correctionOfFinancial_send(&transaction, true, bChangeConnection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					communicationPort_usb_string_send("terminal_sendTheRemainingTransaction() in if", "", "");
#endif
					transaction_setOkLastTransaction();
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_SUCCESS1, IDS_MERCHANT_REVERSAL_SUCCESS2);
				}
				else {
					uiShowDialog(DIALOG_SHOW_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					//uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					communicationPort_usb_string_send("terminal_sendTheRemainingTransaction() in else", "", "");
#endif
					if (transaction.gregorianDateTime.day != currentDateTime.day) {
					
						//timer_setTimeOut(&transactionReverseTimer, 30001);
						//timer_start(&transactionReverseTimer);


						transaction_setOkLastTransaction();
						bRet = true;
					}
				}
				return bRet;
			default:
				break;
			}
			bRet = true;
			transaction_setOkLastTransaction();//danger
		}
		else {
			bRet = true;
			transaction_setOkLastTransaction();//danger
		}
	}
	else {
		bRet = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	return bRet;
}
bool terminal_sendTheRemainingTransaction(bool bChangeConnection) {
	int nRead;

	ConnectionConfig defaultNetSetting;
	defaultNetSetting = getConnectionConfig();

	bool bRet = false;
	FileManagement* fileManagement =(FileManagement*) NULL;
	Transaction transaction = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		bChangeConnection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = fileManagement_openFile(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		nRead = fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction));
		fileManagement_closeFile(fileManagement);
		if (nRead == sizeof(Transaction)) {
			if (transaction.testStatus==true) {

				ConnectionConfig testUnitNetSetting;
				//=====================================================================================================================
				// if (confirmationOfInputFinancialTransaction.testStatus == true) {
				testUnitNetSetting = getTestUnitconnectionConfig();
				setConnectionConfig(testUnitNetSetting);

				/*switch (terminalConfig_getConnectionType())
				{
				case CONNECTION_TYPE_GPRS:
				{
					strcpy(hostIp, terminalConfig.netSetting.gprs.hostIP);
					hostport = terminalConfig.netSetting.gprs.hostPort;

					strcpy(terminalConfig.netSetting.gprs.hostIP, "185.79.63.100");
					terminalConfig.netSetting.gprs.hostPort = 17777;
				}
				break;
				case CONNECTION_TYPE_HDLC:
				{
					strcpy(phonenumber1, terminalConfig.netSetting.hdlc.telephoneNumber1);
					strcpy(phonenumber2, terminalConfig.netSetting.hdlc.telephoneNumber2);

					strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, "23059");
					strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, "23069");
				}
				break;
				case CONNECTION_TYPE_LAN:
				{
					strcpy(hostIp, terminalConfig.netSetting.lan.hostIP);
					hostport = terminalConfig.netSetting.lan.hostPort;

					strcpy(terminalConfig.netSetting.lan.hostIP, "185.79.63.100");
					terminalConfig.netSetting.lan.hostPort = 17777;
				}
				break;
				case CONNECTION_TYPE_WIFI:
				{
					strcpy(hostIp, terminalConfig.netSetting.wifi.localIP);
					hostport = terminalConfig.netSetting.wifi.localPort;

					strcpy(terminalConfig.netSetting.wifi.localIP, "185.79.63.100");
					terminalConfig.netSetting.wifi.localPort = 17777;
				}
				break;
				default:
					break;
				}*/
				//strcpy(tpdu, terminalConfig.transactionSetting.tpdu.saleAndBalance);
				//hex2bin(terminalConfig.transactionSetting.tpdu.saleAndBalance, "60010C0001", 6);
				//=====================================================================================================================
				DateTime currentDateTime;
				terminal_getDateTime(&currentDateTime);
				//=====================================================================================================================
				switch (transaction.actionCode) {
				case 0:
					//if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
					//case 8://danger
					//case 16:
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_VERIFY_DOING1, IDS_MERCHANT_VERIFY_DOING2);
					if (bRet = transaction_confirmationOfFinancial_send(&transaction, true, bChangeConnection)) {
						transaction_setOkLastTransaction();
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_VERIFY_SUCCESS1, IDS_MERCHANT_VERIFY_SUCCESS2);
					}
					else {
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MERCHANT_VERIFY_NOT_DONE);
						if (transaction.gregorianDateTime.day != currentDateTime.day
							&&
							transaction.gregorianDateTime.hour >= currentDateTime.hour) {

							//transaction_setOkLastTransaction();//danger

						}
					}
					setConnectionConfig(defaultNetSetting);
					return bRet;

				default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
					break;
				}
				//=====================================================================================================================
				switch (transaction.cIsoMsgType) {
				case isoSale:
				case isoEmvFinancial:
					//case isoIsacoFinancial:
				case isoSalewID:
				case isoParmissSale:
					//case isoNormalCharge:
					//case isoDirectCharge:
				case isoSubsidy:
				case isoKishLoverFirstMarketFinancial:
				case isoKishLoverSecondMarketFinancial:
				{
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					communicationPort_usb_int_sendAsDecimal("terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: ", transaction.cIsoMsgType, "");
#endif
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
					if (bRet = transaction_correctionOfFinancial_send(&transaction, true, bChangeConnection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						communicationPort_usb_string_send("terminal_sendTheRemainingTransaction() in if", "", "");
#endif
						transaction_setOkLastTransaction();
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_SUCCESS1, IDS_MERCHANT_REVERSAL_SUCCESS2);
					}
					else {
						uiShowDialog(DIALOG_SHOW_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
						//uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						communicationPort_usb_string_send("terminal_sendTheRemainingTransaction() in else", "", "");
#endif
						if (transaction.gregorianDateTime.day != currentDateTime.day) {

							//timer_setTimeOut(&transactionReverseTimer, 30001);
							//timer_start(&transactionReverseTimer);


							transaction_setOkLastTransaction();
							bRet = true;
						}
					}
					setConnectionConfig(defaultNetSetting);
					return bRet;
				}
				default:
					break;
				}
				bRet = true;
				transaction_setOkLastTransaction();//danger
			}
			else {
				//=====================================================================================================================
				DateTime currentDateTime;
				terminal_getDateTime(&currentDateTime);
				//=====================================================================================================================
				switch (transaction.actionCode) {
				case 0://if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
					//case 8://danger
					//case 16:
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_VERIFY_DOING1, IDS_MERCHANT_VERIFY_DOING2);
					if (bRet = transaction_confirmationOfFinancial_send(&transaction, true, bChangeConnection)) {
						transaction_setOkLastTransaction();
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_VERIFY_SUCCESS1, IDS_MERCHANT_VERIFY_SUCCESS2);
					}
					else {
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MERCHANT_VERIFY_NOT_DONE);
						if (transaction.gregorianDateTime.day != currentDateTime.day
							&&
							transaction.gregorianDateTime.hour >= currentDateTime.hour) {

							//transaction_setOkLastTransaction();//danger

						}
					}
					setConnectionConfig(defaultNetSetting);
					return bRet;

				default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
					break;
				}
				//=====================================================================================================================
				switch (transaction.cIsoMsgType) {
				case isoSale:
				case isoEmvFinancial:
					//case isoIsacoFinancial:
				case isoSalewID:
				case isoParmissSale:
					//case isoNormalCharge:
					//case isoDirectCharge:
				case isoSubsidy:
				case isoKishLoverFirstMarketFinancial:
				case isoKishLoverSecondMarketFinancial:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					communicationPort_usb_int_sendAsDecimal("terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: ", transaction.cIsoMsgType, "");
#endif
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
					if (bRet = transaction_correctionOfFinancial_send(&transaction, true, bChangeConnection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						communicationPort_usb_string_send("terminal_sendTheRemainingTransaction() in if", "", "");
#endif
						transaction_setOkLastTransaction();
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_SUCCESS1, IDS_MERCHANT_REVERSAL_SUCCESS2);
					}
					else {
						uiShowDialog(DIALOG_SHOW_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
						//uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						communicationPort_usb_string_send("terminal_sendTheRemainingTransaction() in else", "", "");
#endif
						if (transaction.gregorianDateTime.day != currentDateTime.day) {

							//timer_setTimeOut(&transactionReverseTimer, 30001);
							//timer_start(&transactionReverseTimer);


							transaction_setOkLastTransaction();
							bRet = true;
						}
					}
					return bRet;
				default:
					break;
				}
				bRet = true;
				transaction_setOkLastTransaction();//danger
			}
		}
		else {
			bRet = true;
			transaction_setOkLastTransaction();//danger
		}
	}
	else {
		bRet = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	setConnectionConfig(defaultNetSetting);
	return bRet;
}
void terminal_confirmationOfFinancial_send(Transaction* inputFinancialTransaction) {
	switch (inputFinancialTransaction->cIsoMsgType) {
	case isoSale:
	case isoSalewID:
	case isoParmissSale:
	case isoIsacoFinancial:
	case isoSubsidy:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
	case isoEmvFinancial:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		unsigned char i = 0;
		bool result = false;
		ui_ShowDoingVerify();
		result = transaction_confirmationOfFinancial_send(inputFinancialTransaction, false, true);
		if (result == false) {
			result = transaction_confirmationOfFinancial_send(inputFinancialTransaction, false, true);
			if (result == false) {

				ui_ShowVerifyNotDone();
				timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
				timer_start(&transactionReverseTimer);
			}
			else {
				transaction_setOkLastTransaction();
				ui_ShowVerifySuccessful();
			}
		}
		else {

			transaction_setOkLastTransaction();
			ui_ShowVerifySuccessful();
		}
		timer_createDelay(500);
	}
	break;
	case isoNormalCharge:
	{
	//	ui_ShowDoingVerify();
	//	if (transaction_confirmationOfFinancial_send(inputFinancialTransaction, false, true)) {
	//		transaction_setOkLastTransaction();
	//		ui_ShowVerifySuccessful();
	//	}
	//	else {
	//		ui_ShowVerifyNotDone();
	//		timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
	//		timer_start(&transactionReverseTimer);
	//	}
	//	timer_createDelay(500);
	}
	break;
	default:
		break;
	}
}
unsigned char terminal_isSuccessfulSendingRemainTransaction() {
	unsigned char remainTransactionStatus = false;
	if (terminal_checkIsThereAnyTransactionForSending()) {
		int i;
		remainTransactionStatus = true;
		for (i = 0; i < 3; i++) {
			if (terminal_sendTheRemainingTransaction(true)) {
				transaction_setOkLastTransaction();
				timer_createDelay(500);
				remainTransactionStatus = false;
				break;
			}
		}
	}
	if (remainTransactionStatus == true) {
		return false;
	} else {
		return true;
	}
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
unsigned char unsignedChar_convertFromIntegerToBcd(unsigned char input) {
	unsigned char c1 = input / 10;
	unsigned char c2 = input % 10;
	unsigned char output = (c1 * 16) + c2;
	return output;
}
unsigned char unsignedChar_convertFromBcdToInteger(unsigned char input) {
	unsigned char output = ((((input) >> 4) & 0xf) * 10 + ((input) & 0xf));
	return output;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
void terminal_getDateTime(DateTime* outputDateTime) {
	unsigned char arDate[7] = { 0 };
	GetTime(arDate);
	dateTime_setYear(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[0]) + 2000);
	dateTime_setMonth(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[1]));
	dateTime_setDay(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[2]) );
	dateTime_setHours(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[3]));
	dateTime_setMinutes(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[4]));
	dateTime_setSecond(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[5]) );
	dateTime_setWeekDay(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[6]));
}
void terminal_setDateTime(DateTime* inputDateTime) {
	unsigned char arDate[7] = {0};
	if (dateTime_getYear(inputDateTime) > 2000) {
		arDate[0] = unsignedChar_convertFromIntegerToBcd((unsigned char)(dateTime_getYear(inputDateTime) - 2000));
	}
	else {
		arDate[0] = unsignedChar_convertFromIntegerToBcd((unsigned char)dateTime_getYear(inputDateTime));
	}
	arDate[1] = unsignedChar_convertFromIntegerToBcd(dateTime_getMonth(inputDateTime));
	arDate[2] = unsignedChar_convertFromIntegerToBcd(dateTime_getDay(inputDateTime));
	arDate[3] = unsignedChar_convertFromIntegerToBcd(dateTime_getHours(inputDateTime));
	arDate[4] = unsignedChar_convertFromIntegerToBcd(dateTime_getMinutes(inputDateTime));
	arDate[5] = unsignedChar_convertFromIntegerToBcd(dateTime_getSecond(inputDateTime));
	arDate[6] = unsignedChar_convertFromIntegerToBcd(dateTime_getWeekDay(inputDateTime));
	SetTime(arDate);
}
int terminal_piccDetector() {
	unsigned char result;
	bool contactlessReader;
	unsigned short time = 2 SECONDS;

	contactlessReader = hasContactlessReader();

	switch (contactlessReader) {
	case true:
		ui_showApproximateSmartCardOrMobile();
		unsigned char  mode = 0;
		Timer timer;
		timer_setTimerNumber(&timer, 0);
		timer_setTimeOut(&timer, 15 SECONDS);
		timer_start(&timer);
		while (!timer_isTimedOut(&timer)) {
			result = iso14443_detectPicc(mode, NULL, NULL, NULL, NULL);
			communicationPort_usb_character_sendAsHexaDecimal("piccReader: ", result, "");
			if (result == PICC_RESPONSE_SUCCESSFULLY_DETECTED) {
				screen_clear();
				Beep();
				screen_showStringOnCenter(1, stringsResource_getStringContent(IDS_PICC_DETECTED));
				//for delying
				ui_getConfirmFromUser(time);
				return PICC_OK;
			}
			else if (result == PICC_RESPONSE_INTERFACE_CHIP_DOES_NOT_EXIST_OR_ANORMAL) {
				screen_clear();
				screen_showStringOnCenter(1, stringsResource_getStringContent(IDS_PICC_NOT_DETECTED));
				ui_getConfirmFromUser(time);
				return PICC_NOT_OK;
			}
			else if (keyboard_isPressedCancleKey()) { //if cancel is pressed just return
				//timer_createDelay(100 MILISECONDS);
				screen_clear();
				screen_showStringOnCenter(1, stringsResource_getStringContent(IDS_PICC_CANCELED));
				ui_getConfirmFromUser(time);
				return PICC_CANCELED;
			}
		}
		screen_clear();
		screen_showStringOnCenter(1, stringsResource_getStringContent(IDS_PICC_NOT_DETECTED));
		ui_getConfirmFromUser(time);
		return PICC_NOT_OK;
		break;
	case false:
		screen_clear();
		screen_showStringOnCenter(1, stringsResource_getStringContent(IDS_PICC_NOT_EXIST));
		ui_getConfirmFromUser(time);
		return PICC_NOT_EXIST;
	default:
		return 0;
	}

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









