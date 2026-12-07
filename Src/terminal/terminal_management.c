#include "app/terminal.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "pal/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "protocol/monitor_ecd_bridge.h"

HPS_BUFFER_POOL_DEFINE(term_hex_pool, 512u, 4u)

bool terminal_connectToTms(void) {	
	LOG_DBG(LOG_MOD_TMS, "Go to Tms");
	int nRet;
	while (true) {
		if ((nRet = tms_remoteDownload()) == 0) {
			m_managementCenter.updateStatus = false;
			terminal_saveManagement();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("اتصال به تی ام اس", "TMS Operation Succeeded"));
			pal_system_reboot();
		}
		else if (!uiShowDialog(DIALOG_CANCEL_OK, 2, TR("تراکنش موفق بود.", "TMS Operation Failed"), TR("کاغذ تمام شد", "Try Again"))) {
			break;
		}
	}
	return (0 == nRet);
}
bool terminal_connectToTmsAndDownloadingAndInstalling(void) {
	LOG_DBG(LOG_MOD_TMS, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
	int32_t result = false;
	//uint8_t tryNumber = 3;
	uint8_t tryNumber = (terminalConfig_configurationServer_getTodayTryCount() > 0) ? terminalConfig_configurationServer_getTodayTryCount() : 0;
	LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", tryNumber);
	//while (tryNumber--/*true*/) {
	while (tryNumber--/*true*/) {
		result = tms_download();
		LOG_DBG(LOG_MOD_TMS, "tms_download() result: %d", result);
		switch (result) {
		case TMS_RESULT_DOWNLOAD_SUCCESS:
			LOG_DBG(LOG_MOD_TMS, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
			m_managementCenter.updateStatus = false;
			LOG_DBG(LOG_MOD_TMS, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
			terminal_saveManagement();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("اتصال به تی ام اس", "TMS Operation Succeeded"));
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", tryNumber);
			pal_system_reboot();
			break;

		case TMS_RESULT_USER_CANCELED:
			LOG_DBG(LOG_MOD_TMS, "Canceled by user for continuting, m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", tryNumber);
			tryNumber = 0;
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", tryNumber);
			terminalConfig_configurationServer_setTodayTryCount(0);
			terminalConfig_saveFile();
			break;

		default:
			if (!uiShowDialog(DIALOG_CANCEL_OK, 2, TR("تراکنش موفق بود.", "TMS Operation Failed"), TR("کاغذ تمام شد", "Try Again"))) {
				LOG_MARK(LOG_MOD_TMS);
				LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", tryNumber);
				tryNumber = 0;
				LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", tryNumber);
				return result;
			}
			break;
		}
	}
	LOG_DBG(LOG_MOD_TMS, "tms_download() result: %d", result);
	LOG_DBG(LOG_MOD_TMS, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
	return result;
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
			LOG_DBG(LOG_MOD_TERMINAL, "Separator not found");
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
bool terminal_parseAdditionalData(void) { return true; }
//=========================================================================================================================

void terminal_eraseAllServicesAndTransactions(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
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
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 1, updateStatus: %d", (int)(updateStatus));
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
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 2, m_managementCenter.response: %s", (const char*)(m_managementCenter.response));
#endif

	if (0 == (p = pv_readParam(buffer, 0, tmp))) {
		return false;
	}
	nCmd[0] = atoi(p);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 3, p: %s", (const char*)(p));
#endif
	if (0 == (p = pv_readParam(buffer, 1, tmp))) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 4, p: %s", (const char*)(p));
#endif
		nCmd[1] = 99;
	}
	else {
		nCmd[1] = atoi(p);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 5, p: %s", (const char*)(p));
#endif
	}

	if (nCmd[0] == nCmd[1]) {
		nCmd[1] = 99;
	}

	
	
	for (i = 0; i < 2; i++) {
		if (nCmd[i] == 11) { //temp
			if (0 == (p = pv_readParam(buffer, 34, tmp))) {  //34
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
				LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 6, p: %s", (const char*)(p));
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
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 7, p: %s", (const char*)(p));
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 8, m_managementCenter.advertisingText: %s", (const char*)(m_managementCenter.advertisingText));
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 8, terminalConfig.advertisingText: %s", (const char*)(terminalConfig.advertisingText));
#endif
		}
	}
	return true;
}
void asciiToHex(const char* input, char* hexstring) {
	size_t inputLength = strlen(input);
	size_t i = 0;
	char* hexString = (char*)term_hex_pool_malloc(sizeof(char) * (inputLength * 2 + 1));
	if (hexString == NULL) {
		printf("Memory allocation failed.\n");
		return NULL;
	}

	for (i ; i < inputLength; i++) {
		sprintf(hexString + (i * 2), "%02X", (unsigned int)input[i]);
	}
	hexString[inputLength * 2] = '\0';
	(void)term_hex_pool_free_ptr(hexString);

	//return hexString;
}



bool merchant_doManagement(bool* pbMerchantChanged, bool pbForceUpdateTermId) {//terminal_getBusinessIdFromManagement
	LOG_DBG(LOG_MOD_MGMT, "pbMerchantChanged: %s", string_boolalpha(*pbMerchantChanged));
	LOG_DBG(LOG_MOD_MGMT, "pbForceUpdateTermId: %s", string_boolalpha(pbForceUpdateTermId));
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
	//=====================================================================================================================
	if (*pbMerchantChanged) {
		changed = true; //not currently used
		*pbMerchantChanged = false;
		LOG_MARK(LOG_MOD_MGMT);
	}
	//*pbMerchantChanged = 0x00; 
	strcpy(buffer, m_managementCenter.response);
	//==================================================================================================================
	if ((p = pv_readParam(buffer, 0, tmp)) == 0) {
		LOG_MARK(LOG_MOD_MGMT);
		return false;
	}
	//==================================================================================================================
	nCmd[0] = atoi(p);
	//==================================================================================================================
	if ((p = pv_readParam(buffer, 1, tmp)) == 0) {
		LOG_MARK(LOG_MOD_MGMT);
		nCmd[1] = 99;
	}
	else {
		LOG_MARK(LOG_MOD_MGMT);
		nCmd[1] = atoi(p);
	}
	//==================================================================================================================
	if (nCmd[0] == nCmd[1]) {
		LOG_MARK(LOG_MOD_MGMT);
		nCmd[1] = 99;
	}
	//==================================================================================================================
	if ((p = pv_readParam(buffer, 2, tmp)) == 0) {
		LOG_MARK(LOG_MOD_MGMT);
		return false;
	}
	else {
		LOG_MARK(LOG_MOD_MGMT);
		strcpy(szDateTime, tmp);
	}
	//==================================================================================================================
	if ((p = pv_readParam(buffer, 3, tmp)) == 0) {
		LOG_MARK(LOG_MOD_MGMT);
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
	}
	//==================================================================================================================
	index = 4;
	LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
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
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (((cMerchants = atoi(p)) > 1)) {
			//	terminalConfig_setSubLengthBusinessId(cMerchants - 1);
			//}



			cMerchants = atoi(p);
			terminalConfig_setSubLengthBusinessId(cMerchants - 1);
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "cMerchants: %d", cMerchants);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig_getSubLengthBusinessId(): %d", terminalConfig_getSubLengthBusinessId());
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			if (strcmp(terminalConfig_getMainMerchantId(), p) != 0) {
				LOG_MARK(LOG_MOD_MGMT);
				changed = true;
			}
			if (pbForceUpdateTermId) {
				LOG_MARK(LOG_MOD_MGMT);
				if (changed) {
					LOG_MARK(LOG_MOD_MGMT);
					terminal_eraseAllServicesAndTransactions();
					*pbMerchantChanged = true;
				}
				LOG_MARK(LOG_MOD_MGMT);
				changed = false;
				terminalConfig_setMainMerchantId(p);
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.id: %s", p);
#ifdef _CFG_TST
			strcpy(terminalConfig.merchant1Id, "000000000000");
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			posId = pv_readParam2(p, mainTerminalId);
			LOG_MARK(LOG_MOD_MGMT);
			if (posId) {
				LOG_MARK(LOG_MOD_MGMT);
				if (strcmp(terminalConfig_getPosId(), posId) != 0) {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig_setPosId(posId);
				}
			}
			else {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig_resetPosId();
			}
			if (strcmp(terminalConfig_getMainTerminalId(), mainTerminalId) != 0) {
				LOG_MARK(LOG_MOD_MGMT);
				changed = true;
			}
			if (pbForceUpdateTermId) {
				LOG_MARK(LOG_MOD_MGMT);
				if (changed) {
					LOG_MARK(LOG_MOD_MGMT);
					terminal_eraseAllServicesAndTransactions();
					*pbMerchantChanged = true;
					LOG_MARK(LOG_MOD_MGMT);
				}
				LOG_MARK(LOG_MOD_MGMT);
				changed = false;
				terminalConfig_setMainTerminalId(mainTerminalId);
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.terminalId: %s", p);

#ifdef _CFG_TST
			strcpy(terminalConfig.terminal1Id, "00000000");
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (pbForceUpdateTermId) {			
			terminalConfig_resetMainMerchantName();
			terminalConfig_setMainMerchantName(p);
			//}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.name: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			if (pbForceUpdateTermId) {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig_resetMainMerchantAddress();
				terminalConfig_setMainMerchantAddress(p);
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.address: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminalConfig_resetMainMerchantPhoneNumber();
			terminalConfig_setMainMerchantPhoneNumber(p);
			//}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.phoneNumber: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			if (pbForceUpdateTermId) {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig_resetMainMerchantPostalCode();
				terminalConfig_setMainMerchantPostalCode(p);
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.postalCode: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminalConfig_setChargeMerchantId(p);
			//}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.charge.merchant.id: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminalConfig_setChargeTerminalId(p);
			//}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.charge.terminalId: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				LOG_MARK(LOG_MOD_MGMT);
				strcpy(terminalConfig.netSetting.gprs.hostIP, p);
#ifdef _CFG_TST
				//strcpy(terminalConfig.gprs.hostIP, "212.80.31.132");
				//terminalConfig.sslStatus = 0x00;
#endif
				//terminalConfig.sslStatus = 0x01;



				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.gprs.hostIp: %s", p);
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				strcpy(terminalConfig.netSetting.wifi.localIP, p);
				//terminalConfig.sslStatus = 0x01;
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.wifi.localIP: %s", p);
			}
			else {
				LOG_MARK(LOG_MOD_MGMT);
				strcpy(terminalConfig.netSetting.lan.hostIP, p);
#ifdef _CFG_TST
				strcpy(terminalConfig.netSetting.lan.hostIP, "212.80.31.132");
				terminalConfig.sslStatus = 0x00;
#endif
				//strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
				//terminalConfig.sslStatus = 0x01;

				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.lan.hostIP: %s", p);
			}
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig.netSetting.gprs.hostPort = (unsigned short)atoi(p);
#ifdef _CFG_TST
				//terminalConfig.gprs.hostPort = 8020;
#endif
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);


			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig.netSetting.wifi.localPort = (unsigned short)atoi(p);
			}
			else {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig.netSetting.lan.hostPort = (unsigned short)atoi(p);
#ifdef _CFG_TST
				terminalConfig.netSetting.lan.hostPort = 8020;
#endif
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			}
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_readParam(buffer, index++, tmp))) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, p);
#ifdef _CFG_TST
			strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, "81094000");
#endif
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			strcpy(terminalConfig.netSetting.hdlc.telephoneNumber2, p);
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			//----------------------------------------------------------------------------------------------------------
			//change for updating managment
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else {
				char tmpVer[256] = { 0 };
				p = pv_readParam2(p, tmpVer);
				LOG_DBG(LOG_MOD_MGMT, "app apn: %s, switch apn: %s", VERSION_APN, tmpVer);
				if (strcmp(VERSION_APN, tmpVer) != 0) {// Version
					LOG_MARK(LOG_MOD_MGMT);
					m_managementCenter.updateStatus = true;
					*terminalConfig.configUpdateDateTime = '\0';// Update immediately
					terminalConfig_configurationServer_setTodayTryCount(3);
					DateTime dt = { 0 };
					terminalConfig_tmsServer_setLastConnectingDateTime(&dt);
					terminalConfig_tmsServer_setTodayTryCount(3);
					LOG_DBG(LOG_MOD_MGMT, "Need to be update");
				}
				else {
					LOG_MARK(LOG_MOD_MGMT);
					m_managementCenter.updateStatus = false;
					*terminalConfig.configUpdateDateTime = '\0';
					//strncpy(terminalConfig.configUpdateDateTime, szDateTime + 2, sizeof(terminalConfig.configUpdateDateTime) - 1);
					LOG_DBG(LOG_MOD_MGMT, "No need to be update");
				}
				LOG_DBG(LOG_MOD_MGMT, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.updateStatus));
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.configUpdateDateTime: %s", terminalConfig.configUpdateDateTime);
				//----------------------------------------------------------------------------------------------------------
				//change for nikookari managment
				if (0) {}
				LOG_MARK(LOG_MOD_MGMT);
				LOG_MARK(LOG_MOD_MGMT);
			}
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			if (p) {
				char tmpVer[128] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.saleAndBalance, tmpVer, strlen(tmpVer) / 2);
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.saleAndBalance: %s", tmpVer);
			}
			if (p) {
				char tmpVer[128] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.vas, tmpVer, strlen(tmpVer) / 2);
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.vas: %s", tmpVer);
			}
			if (p) {
				char tmpVer[64] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.billPayment, tmpVer, strlen(tmpVer) / 2);
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.billPayment: %s", tmpVer);
			}
#ifdef _CFG_TST
			memcpy(terminalConfig.tpduForSaleAndBalance, "\x60\x00\x19\x00\x01", 5);
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			if (p) {
				char tmpVer[64] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.charge, tmpVer, strlen(tmpVer) / 2);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.charge: %s", tmpVer);
			}
			if (p) {
				char tmpVer[64] = { 0 };
				p = pv_readParam2(p, tmpVer);
				hex2bin((unsigned char*)terminalConfig.transactionSetting.tpdu.topup, tmpVer, strlen(tmpVer) / 2);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.topup: %s", tmpVer);
			}
			//---------------------------------------------------------------------------------------
#ifdef _CFG_TST
			memcpy(terminalConfig.tpduForCharge, "\x60\x00\x19\x00\x01", 5);
#endif
			//---------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else {
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				int lc = 0;
				while (lc < (int)strlen(tmp)) {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.menuStatus[lc] = ((tmp[lc] == '1') ? 1 : 0);
					lc++;
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
					LOG_DBG(LOG_MOD_TERMINAL, "MenuPrivilege[%d]:%c, ", (int)(lc), (char)(tmp[lc]));
					//communicationPort_usb_integerArray_sendElementAsDecimal("MenuPrivilege[", lc, "]:", tmp[lc], ", ");
#endif
				}
				if (tmp[0] == '2') {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.reserved[17] = 0x01;//anaam
				}
				else if (tmp[0] == '3') {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.reserved[17] = 0x02;//Up50
				}
				else if (tmp[0] == '4') {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.reserved[17] = 0x03;//market fixamount
				}
				else {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.reserved[17] = 0x00;
				}
				if (tmp[4] == '2') {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.reserved[10] = 0x01;
				}
				else {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.reserved[10] = 0x00;
				}
			}
			LOG_DBG(LOG_MOD_MGMT, "menuStatus: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (nCmd[0] != 11) {
				LOG_MARK(LOG_MOD_MGMT);
				if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				else if (deviceModel == DEVICE_MODEL_S80_COLOR || deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S58_COLOR || deviceModel == DEVICE_MODEL_S58_MONO) {
					LOG_MARK(LOG_MOD_MGMT);
					if (pbForceUpdateTermId) {
						switch (atoi(p)) {
						case 0://0 from Switch means GPRS
							//terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);//for these device if gprs connection set, ti will be crashed
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						case 1://1 from Switch means HDLC
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						case 2://2 from Switch means LAN
							terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						default:
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						}
					}
				}
				else if (deviceModel == DEVICE_MODEL_S80_COLOR_GPRS || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
					if (pbForceUpdateTermId) {
						switch (atoi(p)) {
						case 0://0 from Switch means GPRS
							terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						case 1://1 from Switch means HDLC
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						case 2://2 from Switch means LAN
							terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						default:
							terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						}
					}
				}
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "connectionType from switch: %s", p);
				//------------------------------------------------------------------------------------
				if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				else {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig_setSslStatus((strcmp(p, "0") != 0));
				}
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "sslStatus: %s", p);
				//------------------------------------------------------------------------------------
				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				else {
					bool bDHCP = (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0);
					if (strcmp(p, "0") != 0) {
						LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
						LOG_DBG(LOG_MOD_MGMT, "p: %s", p);
						if (!bDHCP) {
							strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
							DhcpStart();
							LOG_MARK(LOG_MOD_MGMT);
						}
						index += 3;
					}
					else {
						if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
							LOG_MARK(LOG_MOD_MGMT);
							return false;
						}
						else {
							LOG_MARK(LOG_MOD_MGMT);
							strcpy(terminalConfig.netSetting.lan.localIP, p);
						}
						LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
						LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.lan.localIP: %s", p);
						//----------------------------------------------------------------------------
						if (0 == (p = pv_readParam(buffer, index++, tmp))) {
							LOG_MARK(LOG_MOD_MGMT);
							return false;
						}
						else {
							LOG_MARK(LOG_MOD_MGMT);
							strcpy(terminalConfig.netSetting.lan.broadcastIpAddress, p);
						}
						LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
						LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.lan.broadcastIpAddress: %s", p);
						//----------------------------------------------------------------------------
						if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
							LOG_MARK(LOG_MOD_MGMT);
							return false;
						}
						else {
							LOG_MARK(LOG_MOD_MGMT);
							strcpy(terminalConfig.netSetting.lan.subNetworkMask, p);
						}

						if (bDHCP) {
							LOG_MARK(LOG_MOD_MGMT);
							DhcpStop();
						}
						LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
						LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.lan.subNetworkMask: %s", p);
					}
				}
				//------------------------------------------------------------------------------------
				if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.advertisingText, p);
				strcpy(terminalConfig.advertisingText, p);
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "m_managementCenter.advertisingText: %s", m_managementCenter.advertisingText);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.advertisingText: %s", terminalConfig.advertisingText);
				LOG_DBG(LOG_MOD_MGMT, "p: %s", p);
			}
			//----------------------------------------------------------------------------------------
			if ((p = pv_readParam(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else {
				strcpy(terminalConfig.additionalData, p);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.additionalData: %s", terminalConfig.additionalData);
				if (terminal_parseAdditionalData() == false) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.additionalData: %s", p);
			}
			//----------------------------------------------------------------------------------------------------------
			LOG_MARK(LOG_MOD_MGMT);
			terminal_saveManagement();
			LOG_MARK(LOG_MOD_MGMT);
			//----------------------------------------------------------------------------------------------------------			
		}
		//============================================================================================
		else if (nCmd[i] == 12) {
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				LOG_MARK(LOG_MOD_MGMT);
				index += 2;
				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tmsTelephone, p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tmsIp, p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				m_managementCenter.tmsPort = atoi(p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tmsUsername, p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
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
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tmsIp, p);

				if (0 == (p = pv_readParam(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				m_managementCenter.tmsPort = atoi(p);
				index += 5;
			}
		}
		else if (nCmd[i] == 13) {
			LOG_MARK(LOG_MOD_MGMT);
		}
	}
	return true;
}
void managementCenter_initialize() {
	LOG_MARK(LOG_MOD_TERM_CHG);
	strcpy(m_managementCenter.transactionIp, SERVER_IP_CSTR);
	strcpy(m_managementCenter.transactionPort, SERVER_PORT_CSTR);
	
	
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
	Transaction trInfo;
	Transaction trKeys;
	(void)updatingMode;
	(void)bDoPrint;

	memset(&trInfo, 0, sizeof(trInfo));
	memset(&trKeys, 0, sizeof(trKeys));

	m_ForceDisconnect = true;
	managementCenter_initialize();
	_netConnect2Management = 1;

	LOG_INFO(LOG_MOD_TERM_CHG, "0800 Config start: connType=%d ssl=%d sim=%d dst=%s:%s",
	         (int)terminalConfig_getConnectionType(), terminalConfig_getSslStatus() ? 1 : 0,
	         g_simCard ? 1 : 0, m_managementCenter.transactionIp, m_managementCenter.transactionPort);
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("اطلاعات", "Com Connecting Data"), TR("در حال برقراری", "Com Connecting Data"));
	if (!net_preconnect(false)) {
		LOG_ERR(LOG_MOD_TERM_CHG, "0800 Config aborted: net_preconnect() failed (connType=%d, g_simCard=%d)",
		        (int)terminalConfig_getConnectionType(), g_simCard ? 1 : 0);
		_netConnect2Management = 0;
		return false;
	}

	/* Step 1: 0800 Get Terminal Info (Func 995, MAC with TestKey 1C1C...1C) */
	trInfo.cIsoMsgType = isoManagement;
	trInfo.processCode = ECD_MGMT_PROC_GET_INFO;
	trInfo.actionCode  = -1;
	trInfo.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
	terminal_getDateTime(&trInfo.gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&trInfo.solarDateTime, &trInfo.gregorianDateTime);

	LOG_INFO(LOG_MOD_TERM_CHG, "Step 1 (0800/995 Info) stan=%d", trInfo.traceNumber);
	if (!net_connect() || !net_send(&trInfo) || trInfo.actionCode != 0) {
		LOG_ERR(LOG_MOD_TERM_CHG, "Step 1 (0800/995) failed: actionCode=%d commErr=%d",
		        trInfo.actionCode, (int)trInfo.communicationError);
		net_disconnect();
		_netConnect2Management = 0;
		net_postDisconnect();
		showMessageBox(TR("گزارش 001 تراکنش آخر", "Error Add Data"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		return false;
	}
	LOG_INFO(LOG_MOD_TERM_CHG, "Step 1 OK: TID='%s' MID='%s'", trInfo.terminalId, trInfo.merchantId);
	net_disconnect();

	/* Step 2: 0800 Get Terminal Keys (Func 996, MAC with TestKey 1C1C...1C, 3DES decrypt tags 45/46/47) */
	trKeys.cIsoMsgType = isoManagement;
	trKeys.processCode = ECD_MGMT_PROC_GET_KEYS;
	trKeys.actionCode  = -1;
	trKeys.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
	strncpy(trKeys.terminalId, trInfo.terminalId, sizeof(trKeys.terminalId) - 1);
	terminal_getDateTime(&trKeys.gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&trKeys.solarDateTime, &trKeys.gregorianDateTime);

	LOG_INFO(LOG_MOD_TERM_CHG, "Step 2 (0800/996 Keys) stan=%d tid='%s'", trKeys.traceNumber, trKeys.terminalId);
	if (!net_connect() || !net_send(&trKeys) || trKeys.actionCode != 0) {
		LOG_ERR(LOG_MOD_TERM_CHG, "Step 2 (0800/996) failed: actionCode=%d commErr=%d",
		        trKeys.actionCode, (int)trKeys.communicationError);
		net_disconnect();
		_netConnect2Management = 0;
		net_postDisconnect();
		showMessageBox(TR("گزارش 001 تراکنش آخر", "Error Add Data"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		return false;
	}
	LOG_INFO(LOG_MOD_TERM_CHG, "Step 2 OK: Working keys saved!");

	net_disconnect();
	_netConnect2Management = 0;
	net_postDisconnect();
	terminalConfig_saveFile();
	showMessageBox(TR("صادرکننده", "Transaction Successful"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_ANY_KEY);
	return true;
}

bool terminal_loadManagement(void) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	bool bRead = false;
	fileManagement = fileManagement_openFile(FILE_NAME_OF_MANAGEMENT_CENTER);
	if (fileManagement != NULL) {
		if (fileManagement_readFromFile(fileManagement, &m_managementCenter, sizeof(m_managementCenter)) == sizeof(m_managementCenter)) {
			LOG_DBG(LOG_MOD_CONFIG, "file %s read successfully", FILE_NAME_OF_MANAGEMENT_CENTER);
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
	LOG_MARK(LOG_MOD_TERMINAL);
	FileManagement* fileManagement = (FileManagement*)NULL;

	fileManagement_deleteFileByName(FILE_NAME_OF_MANAGEMENT_CENTER);
	if ((fileManagement = fileManagement_createFile(FILE_NAME_OF_MANAGEMENT_CENTER)) != NULL) {
		LOG_MARK(LOG_MOD_TERMINAL);
		fileManagement_writeInFile(fileManagement, &m_managementCenter, sizeof(m_managementCenter));
		fileManagement_closeFile(fileManagement);
	}
	LOG_MARK(LOG_MOD_TERMINAL);
}
void merchant_ResetAppAll(void) {
	transaction_setOkLastTransaction();
	m_ForceDisconnect = true;
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("صادرکننده", "Transaction Successful"));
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
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_getSharingConfig() 1, m_managementCenter.response: %s", (const char*)(m_managementCenter.response));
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
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 1 m_managementCenter.response: %s", (const char*)(m_managementCenter.response));
#endif
	buffer = m_managementCenter.response;

	if (0 == (p = pv_readParam(buffer, 0, tmp))) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 2");
#endif
		return false;
	}
	cMerchant = atoi(p);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 3 cMerchant: %d", (int)(cMerchant));
#endif

	
	//index = 1;//This is not true
	index = 7;

	//===========================================================================================================================================
	terminalConfig_resetAllSubBusinessId();
	//===========================================================================================================================================
	if (cMerchant > terminalConfig_getTotalSubLengthBusinessId()) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 4 cMerchant > terminalConfig_getTotalSubLengthBusinessId()");
#endif
		return false;
	}
	//===========================================================================================================================================
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 4-1, terminalConfig_getSubLengthBusinessId():%d", (int)(terminalConfig_getSubLengthBusinessId()));
#endif
	//===========================================================================================================================================
	
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 5, in for loop, i: %d", (int)(i));
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 6 ");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 7, p: %s", (const char*)(p));
#endif
		terminalConfig_setSubMerchantId(p, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 8 ");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 9 ");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 10, p: %s", (const char*)(p));
#endif
		terminalConfig_setSubTerminalId(p, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 11 ");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 12 ");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 13, p: %s", (const char*)(p));
#endif
		terminalConfig_resetSubMerchantName(i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 14 ");
#endif
		char merchantName[BUSINESS_ID_MAXIMUM_MERCHANT_NAME_LENGTH + 1] = { 0 };
		hex2bin(merchantName, p, strlen(p) / 2);
		terminalConfig_setSubMerchantName(merchantName, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 15 ");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 16 ");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 17, p: %s", (const char*)(p));
#endif
		terminalConfig_resetSubMerchantAddress(i);
		char merchantAddress[BUSINESS_ID_MAXIMUM_MERCHANT_ADDRESS_LENGTH + 1] = { 0 };
		hex2bin(merchantAddress, p, strlen(p) / 2);
		terminalConfig_setSubMerchantAddress(merchantAddress, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 18");
#endif
		//--------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 19");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 20, p: %s", (const char*)(p));
#endif
		terminalConfig_setSubMerchantPhoneNumber(p, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 21");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_readParam(buffer, index++, tmp)) == NULL) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 22");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 23, p: %s", (const char*)(p));
#endif
		terminalConfig_setSubMerchantPostalCode(p, i);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 24");
#endif
		//-------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERMINAL, "----------------------------------------------------------");
#endif
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 25, terminalConfig_getSubLengthBusinessId(): %d", (int)(terminalConfig_getSubLengthBusinessId()));
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		char string[1024] = { 0 };
		terminalConfig_toStringSubBusinessId(string, i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 26, subBusinessId[%d]: %s", (int)(i), (const char*)(string));
		LOG_DBG(LOG_MOD_TERMINAL, "----------------------------------------------------------");
	}
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 27");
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


