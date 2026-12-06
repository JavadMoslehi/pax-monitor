#include "../Inc/Transaction.h"
#include "pal/pal_system.h"

Transaction_QR_Info  *Tran_QR_Info = NULL;
TRANSACTION_OIL_INFO *Tran_Oil_Info = NULL;
TRANSACTION_GAS_INFO *Tran_Gas_Info = NULL;
//==================================================================================================
int transaction_reset(Transaction* thisTransaction) {
	if (thisTransaction == NULL) {
		return -1;
	}
	memset(thisTransaction, 0, sizeof(*thisTransaction));
	return 0;
}
int transaction_setTrack2(Transaction* thisTransaction, char* track2) {
	if (thisTransaction == NULL) {
		return -1;
	}
	if (track2 == NULL) {
		return -2;
	}
	if (string_length(track2) <=0) {
		return -3;
	}
	strcpy(thisTransaction->track2, track2);
	return 0;
}
int transaction_setAmount(Transaction* thisTransaction, char* amount) {
	if (thisTransaction == NULL) {
		return -1;
	}
	if (amount == NULL) {
		return -2;
	}
	if (string_length(amount) <= 0) {
		return -3;
	}
	string_copy(thisTransaction->amount, ARRAY_LENGTH(thisTransaction->amount), amount);
	return 0;
}
void transaction_setField55(Transaction* thisTransaction, char* field55) {
	if (!thisTransaction) {
		return;
	}
	if (field55 == NULL) {
		return;
	}
	if (string_length(field55) <= 0) {
		return;
	}
	string_copy(thisTransaction->field55, ARRAY_LENGTH(thisTransaction->field55), field55);
	return;
}
void transaction_setField56(Transaction* thisTransaction, char* field56) {
	if (!thisTransaction) {
		return;
	}
	if (!field56) {
		return;
	}
	if (string_length(field56) <= 0) {
		return;
	}
	string_copy(thisTransaction->field56, ARRAY_LENGTH(thisTransaction->field56), field56);
}
int transaction_kahroba_setApplicationId(Transaction* thisTransaction, char* applicationId) {
	if (thisTransaction == NULL) {
		return -1;
	}
	if (applicationId == NULL) {
		return -2;
	}
	if (string_length(applicationId) <= 0) {
		return -3;
	}
	string_concatenate(thisTransaction->kahroba.applicationId, ARRAY_LENGTH(thisTransaction->kahroba.applicationId), applicationId);
	return 0;
}
void transaction_kahroba_setBin(Transaction* thisTransaction, uint8_t* bin) {
	if (!thisTransaction || !bin || string_length(bin) <= 0) {
		return;
	}
	memset(thisTransaction->kahroba.bin, 0, sizeof(thisTransaction->kahroba.bin));
	strncpy(thisTransaction->kahroba.bin, bin, sizeof(thisTransaction->kahroba.bin) - 1);
}
uint8_t* transaction_kahroba_getBin(Transaction* thisTransaction) {
	if (thisTransaction) {
		return thisTransaction->kahroba.bin;
	}
	return NULL;
}
void transaction_kahroba_setLast4DigitsOfPan(Transaction* thisTransaction, char* last4DigitsOfPan) {
	if (!thisTransaction || !last4DigitsOfPan || string_length(last4DigitsOfPan) <= 0) {
		return;
	}
	memset(thisTransaction->kahroba.last4DigitsOfPan, 0, sizeof(thisTransaction->kahroba.last4DigitsOfPan));
	strncpy(thisTransaction->kahroba.last4DigitsOfPan, last4DigitsOfPan, sizeof(thisTransaction->kahroba.last4DigitsOfPan) - 1);
}
char* transaction_kahroba_getLast4DigitsOfPan(Transaction* thisTransaction) {
	if (transaction_isKahroba(thisTransaction)) {
		return thisTransaction->kahroba.last4DigitsOfPan;
	}
	return NULL;
}
void transaction_kahroba_setApplicationLable(Transaction* thisTransaction, char* applicationLable) {
	if (!thisTransaction || !applicationLable || string_length(applicationLable) <= 0) {
		return;
	}
	memset(thisTransaction->kahroba.applicationLable, 0, sizeof(thisTransaction->kahroba.applicationLable));
	strncpy(thisTransaction->kahroba.applicationLable, applicationLable, sizeof(thisTransaction->kahroba.applicationLable) - 1);
}
char* transaction_kahroba_getApplicationLable(Transaction* thisTransaction) {
	if (transaction_isKahroba(thisTransaction)) {
		return thisTransaction->kahroba.applicationLable;
	}
	return NULL;
}
int transaction_addField55(Transaction* thisTransaction, char* field55) {
	if (thisTransaction == NULL) {
		return -1;
	}
	if (!field55 ) {
		return -2;
	}
	if (string_length(field55) <= 0) {
		return -3;
	}
	string_concatenate(thisTransaction->field55, ARRAY_LENGTH(thisTransaction->field55), field55);
	return 0;
}
bool transaction_isKahroba(Transaction* thisTransaction) {
	return
		(strlen(thisTransaction->kahroba.applicationCryptogram) > 0)
		&&
		(strlen(thisTransaction->kahroba.applicationId) > 0)
		&&
		(strlen(thisTransaction->kahroba.randomNumber) > 0);

}
bool transaction_kahroba_getPinRequirement(Transaction* thisTransaction) {
	return thisTransaction ? thisTransaction->kahroba.pinRequirement : false;
}
void transaction_kahroba_setPinRequirement(Transaction* thisTransaction, bool pinRequirement) {
	thisTransaction ? (thisTransaction->kahroba.pinRequirement = pinRequirement) : NULL;
}
int transaction_setReferenceNumber(Transaction* thisTransaction, char* inputReferenceNumber) {
	if (thisTransaction == NULL) {
		return -1;
	}
	if (inputReferenceNumber == NULL) {
		return -2;
	}
	if (string_length(inputReferenceNumber) <= 0) {
		return -3;
	}
	memset(thisTransaction->referenceNumber, 0, sizeof(thisTransaction->referenceNumber));
	string_copy(thisTransaction->referenceNumber, ARRAY_LENGTH(thisTransaction->referenceNumber), inputReferenceNumber);
	return 0;
}
//================================================================================================================================
static void transaction_debugIsoMessageType(Transaction* thisTransaction) {
}
static void transaction_debugMessageTypeId(Transaction* thisTransaction) {
}
static void transaction_debugProcessCode(Transaction* thisTransaction) {
}
static void transaction_debugTrack2(Transaction* thisTransaction) {
}
static void transaction_debugEncryptedPin1(Transaction* thisTransaction) {
}
static void transaction_debugMerchantId(Transaction* thisTransaction) {
}
static void transaction_debugTerminalId(Transaction* thisTransaction) {
}
static void transaction_debugAmount(Transaction* thisTransaction) {
}
static void transaction_debugReferenceNumber(Transaction* thisTransaction) {
}
static void transaction_debugTraceNumber(Transaction* thisTransaction) {
}
static void transaction_debugSolarDateTime(Transaction* thisTransaction) {
}
static void transaction_debugGregorianDateTime(Transaction* thisTransaction) {
}
static void transaction_debugActionCode(Transaction* thisTransaction) {
}
static void transaction_debugCommunicationError(Transaction* thisTransaction) {
}
static void transaction_debugField46(Transaction* thisTransaction) {
}
static void transaction_debugField48(Transaction* thisTransaction) {
}
static void transaction_debugField55(Transaction* thisTransaction) {
}

void transaction_debug(Transaction* thisTransaction) {
	if (thisTransaction == NULL) {
		return;
	}
	transaction_debugIsoMessageType(thisTransaction);
	transaction_debugMessageTypeId(thisTransaction);
	transaction_debugProcessCode(thisTransaction);
	transaction_debugTrack2(thisTransaction);
	transaction_debugEncryptedPin1(thisTransaction);
	transaction_debugMerchantId(thisTransaction);
	transaction_debugTerminalId(thisTransaction);
	transaction_debugAmount(thisTransaction);
	transaction_debugReferenceNumber(thisTransaction);
	transaction_debugTraceNumber(thisTransaction);
	transaction_debugSolarDateTime(thisTransaction);
	transaction_debugGregorianDateTime(thisTransaction);
	transaction_debugActionCode(thisTransaction);
	transaction_debugCommunicationError(thisTransaction);
	transaction_debugField46(thisTransaction);
	transaction_debugField48(thisTransaction);
	transaction_debugField55(thisTransaction);
}
unsigned char transaction_isEqualFinancialToVerify(Transaction* transaction1, Transaction* transaction2) {
	return (
		//(transaction1->cIsoMsgType == transaction1->cIsoMsgType)
		//&&
		(transaction1->messageTypeId == transaction1->messageTypeId)
		&&
		(transaction1->processCode == transaction1->processCode)
		&&
		(transaction1->traceNumber == transaction1->traceNumber)
		//&&
		//(strcmp(thisSendingTransactionUniqueData.referenceNumber, thisRecievingTransactionUniqueData.referenceNumber) == 0)
		&&
		(strcmp(transaction1->terminalId, transaction1->terminalId) == 0)
		);
}
//char* tran_GenerateAndSetRRN( Transaction *transaction) {
//	char* referenceNumber = (char *) malloc(sizeof(char) * (12 + 1));
//	//=============================================================================================
//	{
//		int randomNumber = common_GenerateRandomNumber(10000, 100000, transaction->solarDateTime);
//		char stringOfRandomNumber[5 + 1];
//		memset(&stringOfRandomNumber, 0, sizeof(stringOfRandomNumber));
//		sprintf(stringOfRandomNumber, "%05d", randomNumber);
//		memcpy(referenceNumber + 0, stringOfRandomNumber, 5);
//	}
//	//=============================================================================================
//	{
//		int spentDaysFromStartingSolarYear = dateTime_getSpentDaysFromStartOfSolarYear(&transaction->solarDateTime);
//		char stringOfSpentDaysFromStartingSolarYear[3 + 1];
//		sprintf(stringOfSpentDaysFromStartingSolarYear, "%03d", spentDaysFromStartingSolarYear);
//		memcpy(referenceNumber + 0 + 5, stringOfSpentDaysFromStartingSolarYear, 3);
//	}
//	//=============================================================================================
//	{
//		char stringOfAuditNumber[12 + 1];
//		char twoLastDigitsOfAuditNumber[2 + 1];
//		
//		memset(&stringOfAuditNumber, 0, sizeof(stringOfAuditNumber));
//		memset(&twoLastDigitsOfAuditNumber, 0, sizeof(twoLastDigitsOfAuditNumber));
//				
//		
//		sprintf(stringOfAuditNumber, "%d", transaction->auditNumber);//sprintf(stringOfAuditNumber, "%lld", transaction->auditNumber);
//
//		
//		if (strlen(stringOfAuditNumber) > 1) {
//			memcpy(twoLastDigitsOfAuditNumber, stringOfAuditNumber + (strlen(stringOfAuditNumber) - 2), 2);
//		}
//		else {
//			twoLastDigitsOfAuditNumber[0] = '0';
//			twoLastDigitsOfAuditNumber[1] = stringOfAuditNumber[0];
//		}
//		memcpy(referenceNumber + 0 + 5 + 3, twoLastDigitsOfAuditNumber, 2);
//	}
//	//=============================================================================================
//	{
//		char stringOfTransactionSeconds[2 + 1];
//		memset(&stringOfTransactionSeconds, 0, sizeof(stringOfTransactionSeconds));
//		sprintf(stringOfTransactionSeconds, "%02d", transaction->solarDateTime.Second);
//		memcpy(referenceNumber + 0 + 5 + 3 + 2, stringOfTransactionSeconds, 2);
//	}
//	//=============================================================================================
//	referenceNumber[0 + 5 + 3 + 2 + 2] = '\0';
//	//=============================================================================================
//	//memset(transaction->referenceNumber, 0, sizeof(transaction->referenceNumber));
//	//strcpy(transaction->referenceNumber, referenceNumber);
//
//	transaction_setReferenceNumber(transaction, referenceNumber);
//	return referenceNumber;
//}
bool transaction_saveInLastTransactionFile(Transaction* thisTransaction) {
	bool bRes = false;
	//=========================================================================================================
	switch (thisTransaction->cIsoMsgType) {

	case isoReversal:
	case isoVerify:

	case isoSale:
	case isoSale:

	case isoReversalCharge:
	case isoVerifyCharge:


	case isoManagement:


	case isoSale:
	case isoSale:

	case isoSale:
	case isoSale:
		LOG_MARK(LOG_MOD_TXN);
		return true;

	default:
		LOG_MARK(LOG_MOD_TXN);
		break;
	}

	fileManagement_deleteFileByName(FILE_NAME_OF_LAST_TRANSACTION);
	LOG_MARK(LOG_MOD_TXN);
	screen_icon_set(SCREEN_ICON_LOCK, SCREEN_ICON_DISABLE);//danger


	switch (thisTransaction->cIsoMsgType) {
	case isoSale:
	case isoSalewID:
	case isoSale:

	case isoSale:

	case isoNormalCharge:
	case isoDirectCharge:


	case isoSale:
	case isoSale:
		LOG_MARK(LOG_MOD_TXN);
		break;

	default:
		LOG_MARK(LOG_MOD_TXN);
		return true;
	}


	//=======================================================================================================	
	{
		FileManagement* fileManagement = NULL;
		fileManagement = fileManagement_openFile(FILE_NAME_OF_LAST_TRANSACTION);
		LOG_MARK(LOG_MOD_TXN);
		if (fileManagement == NULL) {
			LOG_MARK(LOG_MOD_TXN);
			fileManagement = fileManagement_createFile(FILE_NAME_OF_LAST_TRANSACTION);
			LOG_MARK(LOG_MOD_TXN);
		}
		if (fileManagement) {
			LOG_MARK(LOG_MOD_TXN);
			if (fileManagement_saveTransactionObjectWithoutPassword(fileManagement, thisTransaction)) {
				LOG_MARK(LOG_MOD_TXN);
				fileManagement_closeFile(fileManagement);
				LOG_MARK(LOG_MOD_TXN);
				bRes = true;
			}
		}
		else {
			LOG_MARK(LOG_MOD_TXN);
			bRes = false;
		}
	}
	LOG_DBG(LOG_MOD_TXN, "bRes: %s", string_boolalpha(bRes));
	return bRes;
}
void transaction_setOkLastTransaction(void) {
	fileManagement_deleteFileByName(FILE_NAME_OF_LAST_TRANSACTION);
	screen_icon_set(SCREEN_ICON_LOCK, SCREEN_ICON_DISABLE);
	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();
}
int transaction_send(Transaction* transaction, int isEstablishedNetwork) {
	int bRes = true;
	int Counter = 0;
	LOG_MARK(LOG_MOD_TXN);

	//v2.2.30-PF990624
	//common_EncryptPin(pTranInfo);
	if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
		LOG_MARK(LOG_MOD_TXN);
		common_EncryptPin(transaction);
	}
	else {
		LOG_MARK(LOG_MOD_TXN);
		if (strlen(customer_magneticCard_cipheredTextPin1) > 0) {
			LOG_MARK(LOG_MOD_TXN);
			strcpy(transaction->encryptedPin1, customer_magneticCard_cipheredTextPin1);
		}
		else {
			LOG_MARK(LOG_MOD_TXN);
			common_EncryptPin(transaction);
		}
	}
	LOG_MARK(LOG_MOD_TXN);
	//=============================================================================================================================
	transaction_debug(transaction);
	//=============================================================================================================================
	LOG_MARK(LOG_MOD_TXN);
	//=============================================================================================================================
FirstLine:
	if (isEstablishedNetwork == false) {
		LOG_MARK(LOG_MOD_TXN);
		m_ForceDisconnect = true;
		isEstablishedNetwork = net_connect();

	}
	LOG_MARK(LOG_MOD_TXN);
	//common_EncryptPin(pTranInfo);
	if (isEstablishedNetwork == true) {
		LOG_MARK(LOG_MOD_TXN);

		if (net_send(transaction)) {
			LOG_DBG(LOG_MOD_TXN, "11");
			bRes = true;
			switch (transaction->cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoSale:

			case isoSale://this is like isoSale for 0220 and 0400 completely 

			case isoSale:


			case isoNormalCharge:
			case isoDirectCharge:


			case isoSale:

			case isoSale:
			case isoSale:
				LOG_DBG(LOG_MOD_TXN, "12");
				break;

			default:
				LOG_DBG(LOG_MOD_TXN, "13");
				net_disconnect();
				break;
			}
		}
		else {
			if (transaction->communicationError == COMM_ERR_SENDINGFAILED && Counter == 0) {
				LOG_MARK(LOG_MOD_TXN);
				isEstablishedNetwork = false;
				Counter++;
				m_ForceDisconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (transaction->communicationError == 0) {
				LOG_MARK(LOG_MOD_TXN);
				if (transaction->actionCode < 0) {//danger
					LOG_MARK(LOG_MOD_TXN);
					transaction->communicationError = COMM_ERR_BADFORMAT;
				}
			}
			m_ForceDisconnect = true;
			net_disconnect();
		}
	}
	else {
		LOG_MARK(LOG_MOD_TXN);
		transaction->communicationError = COMM_ERR_NOSERVER;
	}
	//---------------------------------------------------------------------------------------------------------
	if (_CharityIndex > 0 && _CharityParentIndex > 0) {
		LOG_MARK(LOG_MOD_TXN);
	}
	//---------------------------------------------------------------------------------------------------------
	LOG_MARK(LOG_MOD_TXN);
	transaction_saveInLastTransactionFile(transaction);
	//---------------------------------------------------------------------------------------------------------
	switch (transaction->cIsoMsgType) {
}
	LOG_DBG(LOG_MOD_TXN, "24, bRes: %hhd", bRes);
	return bRes;
}



bool transaction_hasCommunicationError(Transaction* thisTransaction) {
	switch (thisTransaction->communicationError) {
	case 0:
		return false;
	default:
		return true;
	}
}
bool transaction_isSuccessful(Transaction* thisTransaction) {
	//=========================================================================================================
	LOG_DBG(LOG_MOD_CUSTOMER, "thisTransaction->cIsoMsgType: %hhd", thisTransaction->cIsoMsgType);

	switch (transaction_hasCommunicationError(thisTransaction)) {
	case true:
		LOG_MARK(LOG_MOD_TXN);
		return false;
	case false:
		LOG_MARK(LOG_MOD_TXN);
		break;
	}
	//=========================================================================================================
	bool reversedStatus;
		switch (thisTransaction->cIsoMsgType) {
	case isoVerify:
	case isoReversal:

	case isoSale:
	case isoSale:

	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:

	//case isoVerifyCharge:
	//case isoReversalCharge:
	//case isoIsacoVerify:
		LOG_MARK(LOG_MOD_TXN);
		reversedStatus = true;
		break;

	default:
		LOG_MARK(LOG_MOD_TXN);
		reversedStatus = false;
		break;
	}
	//=========================================================================================================
	switch (reversedStatus) {
	case true:
	{
		switch (thisTransaction->actionCode) {
		//case 80:
		//case 84:
		case 91:
		//case 5:
		case -1:
			LOG_MARK(LOG_MOD_TXN);
			return false;
		default:
			LOG_MARK(LOG_MOD_TXN);
			return true;
		}
	}
	break;
	case false:
	{
		switch (thisTransaction->actionCode) {
		case 0:
			LOG_MARK(LOG_MOD_TXN);
			return true;
		default:
			LOG_MARK(LOG_MOD_TXN);
			return false;
		}
	}
	break;
	}
	LOG_MARK(LOG_MOD_TXN);
	return false;
}
Transaction* transaction_getDateTime(Transaction* thisTransaction) {
	if (!thisTransaction) {
		return NULL;
	}
	terminal_getDateTime(&thisTransaction->gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&thisTransaction->solarDateTime, &thisTransaction->gregorianDateTime);
	return thisTransaction;
}
int transaction_getActionCode(Transaction* thisTransaction) {
	return thisTransaction->actionCode;
}
void transaction_setActionCode(Transaction* thisTransaction, int actionCode) {
	 thisTransaction->actionCode = actionCode;
}
unsigned char transaction_getIsoMessageType(Transaction* thisTransaction) {
	return thisTransaction->cIsoMsgType;
}
void transaction_setIsoMessageType(Transaction* thisTransaction, char isoMessageType) {
	thisTransaction->cIsoMsgType = isoMessageType;
}
char* transaction_getCardNumber(Transaction* thisTransaction, char* outputCardNumber) {
	int nEqIndex;
	char deleimnatorCharacter;
	switch (thisTransaction->cIsoMsgType) {
	case isoSale:
	case isoSale:
	case isoSale:
		deleimnatorCharacter = 'D';
		break;
	default:
		deleimnatorCharacter = '=';
		break;

	}
	
	char* lpEq = strchr(thisTransaction->track2, deleimnatorCharacter);
	if (lpEq) {
		nEqIndex = lpEq - thisTransaction->track2;
	}
	else {
		nEqIndex = 19;
	}
	strncpy(outputCardNumber, thisTransaction->track2, nEqIndex);
	outputCardNumber[nEqIndex] = '\0';
	return outputCardNumber;
}

bool transaction_confirmationOfFinancial_send_withCahnge(const Transaction* inputFinancialTransaction, bool bConnect, bool bChangeConnection) {
	bool bRet = false;
	Transaction confirmationOfInputFinancialTransaction;
	DateTime dt;
	//char szDateTran[9];
	//char szDateCurrent[9];
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		int Battery_check = 0;
		if (deviceModel == DEVICE_MODEL_S910_COLOR) {
			bChangeConnection = false;
			bConnect = true;
		}
		Battery_check = pal_system_battery_level();
		if (Battery_check < 2) {
			bConnect = true;
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		break;
	}

	if (bConnect) {

		m_ForceDisconnect = true;
	}

	memset(&confirmationOfInputFinancialTransaction, NULL, sizeof(Transaction));
	memcpy(&confirmationOfInputFinancialTransaction, inputFinancialTransaction, sizeof(Transaction));


	switch (inputFinancialTransaction->cIsoMsgType) {
	//case isoNormalCharge:
	//	confirmationOfInputFinancialTransaction.cIsoMsgType = isoVerifyCharge;
	//	break;

	default:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoVerify;
		break;
	}
	confirmationOfInputFinancialTransaction.actionCode = -1;
	confirmationOfInputFinancialTransaction.communicationError = COMM_ERR_SUCCESSFUL;

	// Check Verify Date: if it's the next day just delete it
	terminal_getDateTime(&dt);
	//dateTime_convertDateToString(&dt, szDateCurrent);
	//dateTime_convertDateToString(&confirmationOfInputFinancialTransaction.gregorianDateTime, szDateTran);
	//if (strncmp(szDateCurrent, szDateTran, 8) != 0) {
	//	// return true so that the verify file will be deleted
	//	return true;
	//}
	if (confirmationOfInputFinancialTransaction.gregorianDateTime.day != dt.day) {
		transaction_setOkLastTransaction();
		return true;
	}

	if (bConnect == true) {
		if (!net_preconnect(bChangeConnection)) {
			m_ForceDisconnect = true;
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
		if (!net_connect()) {
			m_ForceDisconnect = true;
			net_disconnect();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
	}
	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->cIsoMsgType == isoSale) {
		confirmationOfInputFinancialTransaction.processCode = 500000;
	}
	if (terminalConfig.reserved[10] && inputFinancialTransaction->cIsoMsgType == isoSalewID) {
		confirmationOfInputFinancialTransaction.processCode = 500000;
	}
	if (0) {}

	net_send_inBackground(&confirmationOfInputFinancialTransaction);


	///////////////////////////
	//tran_info.ActionCode = 80; //test
	///////////////////////////

	if (transaction_isSuccessful(&confirmationOfInputFinancialTransaction)) {
		bRet = true;
	}
	if (bConnect == true) {
		net_disconnect();
		net_postDisconnect();
	}
	return bRet;
}
bool transaction_correctionOfFinancial_send_withCahnge(const Transaction* inputFinancialTransaction, bool bConnect, bool bChangeConnection) {
	bool bRet = false;
	Transaction correctionOfInputFinancialTransaction;

	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		int Battery_check = 0;
		if (deviceModel == DEVICE_MODEL_S910_COLOR) {
			bChangeConnection = false;
			bConnect = true;
		}
		Battery_check = pal_system_battery_level();
		if (Battery_check < 2) {
			bConnect = true;
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		break;
	}

	//--------------------------------------------------------------------------------------------------------
	if (bConnect) {
		m_ForceDisconnect = true;
	}

	//--------------------------------------------------------------------------------------------------------
	memset(&correctionOfInputFinancialTransaction, NULL, sizeof(Transaction));
	memcpy(&correctionOfInputFinancialTransaction, inputFinancialTransaction, sizeof(Transaction));
	//--------------------------------------------------------------------------------------------------------
	switch (inputFinancialTransaction->cIsoMsgType) {
		//case isoNormalCharge:
		//	correctionOfInputFinancialTransaction.cIsoMsgType = isoReversalCharge;
		//	break;

	default:
		correctionOfInputFinancialTransaction.cIsoMsgType = isoReversal;
		break;
	}
	//--------------------------------------------------------------------------------------------------------
	correctionOfInputFinancialTransaction.actionCode = -1;
	correctionOfInputFinancialTransaction.communicationError = COMM_ERR_SUCCESSFUL;
	//========================================================================================================
	DateTime currentDateTime = { 0 };
	// Check reverse Date: if it's the next day just delete it
	terminal_getDateTime(&currentDateTime);
	if (correctionOfInputFinancialTransaction.gregorianDateTime.day != currentDateTime.day) {
		transaction_setOkLastTransaction();
		return true;
	}
	//--------------------------------------------------------------------------------------------------------
	if (bConnect) {
		if (!net_preconnect(bChangeConnection)) {
			m_ForceDisconnect = true;
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
		if (!net_connect()) {
			m_ForceDisconnect = true;
			net_disconnect();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
	}

	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->cIsoMsgType == isoSale)
		correctionOfInputFinancialTransaction.processCode = 500000;

	if (terminalConfig.reserved[10] && inputFinancialTransaction->cIsoMsgType == isoSalewID)
		correctionOfInputFinancialTransaction.processCode = 500000;
	//--------------------------------------------------------------------------------------------------------
	net_send(&correctionOfInputFinancialTransaction);
	//--------------------------------------------------------------------------------------------------------
	if (transaction_isSuccessful(&correctionOfInputFinancialTransaction)) {
		bRet = true;
	}
	//--------------------------------------------------------------------------------------------------------
	if (bConnect) {
		net_disconnect();
		net_postDisconnect();
	}
	//--------------------------------------------------------------------------------------------------------
	return bRet;
}
bool transaction_confirmationOfFinancial_send(const Transaction* inputFinancialTransaction, bool bConnect, bool bChangeConnection) {

	bool bRet = false;
	Transaction confirmationOfInputFinancialTransaction;
	DateTime dt;
	char szDateTran[9];
	char szDateCurrent[9];
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		int Battery_check = 0;
		if (deviceModel == DEVICE_MODEL_S910_COLOR) {
			bChangeConnection = false;
			bConnect = true;
		}
		Battery_check = pal_system_battery_level();
		if (Battery_check < 2) {
			bConnect = true;
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		break;
	}

	if (bConnect) {
		m_ForceDisconnect = true;
	}

	memset(&confirmationOfInputFinancialTransaction, 0, sizeof(Transaction));
	memcpy(&confirmationOfInputFinancialTransaction, inputFinancialTransaction, sizeof(Transaction));


	switch (inputFinancialTransaction->cIsoMsgType) {
		//case isoNormalCharge:
		//	confirmationOfInputFinancialTransaction.cIsoMsgType = isoVerifyCharge;
		//	break;
	case isoSale:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoSale;
		break;

	case isoSale:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoSale;
		break;
	case isoSale:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoSale;
		break;

	default:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoVerify;
		break;
	}
	confirmationOfInputFinancialTransaction.actionCode = -1;
	confirmationOfInputFinancialTransaction.communicationError = COMM_ERR_SUCCESSFUL;
	//=================================================================================================================
	
	//=================================================================================================================
	// Check Verify Date: if it's the next day just delete it
	terminal_getDateTime(&dt);
	dateTime_convertDateToString(&dt, szDateCurrent);
	dateTime_convertDateToString(&confirmationOfInputFinancialTransaction.gregorianDateTime, szDateTran);


	//if (strncmp(szDateCurrent, szDateTran, 8) != 0) {
	//	// return true so that the verify file will be deleted
	//	return true;
	//}

	if (bConnect == true) {
		if (!net_preconnect(bChangeConnection)) {
			m_ForceDisconnect = true;
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
		if (!net_connect()) {
			m_ForceDisconnect = true;
			net_disconnect();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
	}
	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->cIsoMsgType == isoSale) {
		confirmationOfInputFinancialTransaction.processCode = 500000;
	}
	if (terminalConfig.reserved[10] && inputFinancialTransaction->cIsoMsgType == isoSalewID) {
		confirmationOfInputFinancialTransaction.processCode = 500000;
	}
	if (0) {}

	net_send_inBackground(&confirmationOfInputFinancialTransaction);


	///////////////////////////
	//tran_info.ActionCode = 80; //test
	///////////////////////////

	if (transaction_isSuccessful(&confirmationOfInputFinancialTransaction)) {
		bRet = true;
	}
	if (bConnect == true) {
		net_disconnect();
		net_postDisconnect();
	}
	return bRet;
}
bool transaction_correctionOfFinancial_send(const Transaction* inputFinancialTransaction, bool bConnect, bool bChangeConnection) {
	bool bRet = false;	


	Transaction correctionOfInputFinancialTransaction = { 0 };
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		int Battery_check = 0;
		if (deviceModel == DEVICE_MODEL_S910_COLOR) {
			bChangeConnection = false;
			bConnect = true;
		}
		Battery_check = pal_system_battery_level();
		if (Battery_check < 2) {
			bConnect = true;
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		break;
	}

	//--------------------------------------------------------------------------------------------------------
	if (bConnect) {
		m_ForceDisconnect = true;
	}

	//--------------------------------------------------------------------------------------------------------
	memset(&correctionOfInputFinancialTransaction, 0, sizeof(Transaction));
	memcpy(&correctionOfInputFinancialTransaction, inputFinancialTransaction, sizeof(Transaction));
	//--------------------------------------------------------------------------------------------------------
	switch (inputFinancialTransaction->cIsoMsgType) {
	//case isoNormalCharge:
	//	correctionOfInputFinancialTransaction.cIsoMsgType = isoReversalCharge;
	//	break;

	case isoSale:
		correctionOfInputFinancialTransaction.cIsoMsgType = isoSale;
		break;

	case isoSale:
		correctionOfInputFinancialTransaction.cIsoMsgType = isoSale;
		break;

	case isoSale:
		correctionOfInputFinancialTransaction.cIsoMsgType = isoSale;
		break;
	
	case isoSale:
	default:
		correctionOfInputFinancialTransaction.cIsoMsgType = isoReversal;
		break;
	}
	//--------------------------------------------------------------------------------------------------------
	correctionOfInputFinancialTransaction.actionCode = -1;
	correctionOfInputFinancialTransaction.communicationError = COMM_ERR_SUCCESSFUL;
	//--------------------------------------------------------------------------------------------------------
	if (bConnect) {
		if (!net_preconnect(bChangeConnection)) {
			m_ForceDisconnect = true;
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
		if (!net_connect()) {
			m_ForceDisconnect = true;
			net_disconnect();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
	}
	//--------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->cIsoMsgType == isoSale)
		correctionOfInputFinancialTransaction.processCode = 500000;

	if (terminalConfig.reserved[10] && inputFinancialTransaction->cIsoMsgType == isoSalewID)
		correctionOfInputFinancialTransaction.processCode = 500000;
	//--------------------------------------------------------------------------------------------------------
	net_send(&correctionOfInputFinancialTransaction);
	//--------------------------------------------------------------------------------------------------------
	if (transaction_isSuccessful(&correctionOfInputFinancialTransaction)) {
		bRet = true;
	}
	//--------------------------------------------------------------------------------------------------------
	if (bConnect) {
		net_disconnect();
		net_postDisconnect();
	}
	//--------------------------------------------------------------------------------------------------------
	return bRet;
}
//=================================================================================================================================
bool transaction_shouldBeSendConfirmationOfTransaction(Transaction* thisTransaction) {
	//switch (thisTransaction->cIsoMsgType) {
	//case isoSale:
	//case isoSalewID:
	//case isoSale:
	//case isoIsacoFinancial:
	//case isoSale:
	//
	//case isoSale:
	//case isoSale:
	//
	////case isoSale:
	////case isoNormalCharge:
	//	return true;
	//}
	return false;
}
bool transaction_shouldBeSendCorrectionOfTransaction(Transaction* thisTransaction) {
	//switch (thisTransaction->cIsoMsgType) {
	//case isoSale:
	//case isoSalewID:
	//case isoSale:
	//case isoIsacoFinancial:
	//case isoSale:
	//case isoSale:
	//case isoSale:
	//
	//	//case isoSale:
	//	//case isoNormalCharge:
	//	return true;
	//}
	return false;
}
//=================================================================================================================================
bool transaction_shouldItBeReversed(Transaction* thisTransaction) {
	//=====================================================================================================================
	switch (thisTransaction->cIsoMsgType) {
	case isoSale:
	case isoSale:
	case isoSalewID:
	case isoSale:
	case isoSale:
	case isoSale:
	//case isoSale:
	//case isoNormalCharge:
	case isoSale:
	case isoSale:
		break;
	default:
		return false;
	}
	//=====================================================================================================================
	switch (thisTransaction->communicationError) {
	case 0:
		break;
	case COMM_ERR_RECEIVEERROR:
	case COMM_ERR_RECEIVETIMEOUT:
	case COMM_ERR_BADFORMAT:
		return true;
	default:
		return false;
	}
	//=====================================================================================================================
	switch (thisTransaction->actionCode) {
	case 91:
		break;
	default:
		return false;
	}
	return true;
}
Transaction* transaction_getLastTransaction(Transaction* outputTransaction) {
	FileManagement* file;
	Transaction transaction;

	char szTerminalID[8 + 1];
	char szMerchantID[15 + 1];

	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return NULL;
	}

	file = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (file == NULL) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return NULL;
	}

	if (!fileManagement_seekInFile(file, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		fileManagement_closeFile(file);
		return NULL;
	}

	if (pv_merchant_ReceiveTransaction2(file, &transaction, 0, 0)) {
		//if (merchant_ShowLastTransactionSummary(&transaction)) {
		//reciept_paper_printTransactionAgain(transaction);
		////uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));


		// outputTransaction = transaction;
		//memcpy(outputTransaction, &transaction, sizeof(Transaction));

		//}
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
	}
	fileManagement_closeFile(file);

	memcpy(outputTransaction, &transaction, sizeof(Transaction));
	return outputTransaction;
}
bool transaction_isFinancialType(Transaction* transaction) {
	switch (transaction->cIsoMsgType) {
	//case isoSale:
	//case isoSalewID:
	//case isoSale:
	//case isoIsacoFinancial:
	//case isoIsacoVerify://This must be here, Do not delete it
	//case isoSale:
	//case isoSale:
	//case isoSale:
	//case isoSale:
	//case isoFuelFinancial:
	////these are from if with || operator
		//-----------------------------------------------------------------------------
	case isoSale:
	case isoSalewID:
	case isoBillPayment://Added
	case isoNormalCharge://Added
	case isoDirectCharge://Added
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
		return true;

	default:
		return false;
	}
}
//===============================================================================================================================================
int transaction_readFromTheEndOfFile(Transaction* outputTransaction, char* inputFileName) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	int raedBytes = 0;
	if (!(fileManagement = fileManagement_openFile(inputFileName))) {
		memset(outputTransaction, 0, sizeof(Transaction));
		return -1;
	}
	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		memset(outputTransaction, 0, sizeof(Transaction));
		fileManagement_closeFile(fileManagement);
		return 0;
	}
	//===========================================================================================================================================
	if (fileManagement) {
		if (!fileManagement_seekInFile(fileManagement, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, sizeof(Transaction)), FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		 raedBytes= fileManagement_readFromFile(fileManagement, outputTransaction, sizeof(Transaction));
	}
	//===========================================================================================================================================
	if (raedBytes != sizeof(Transaction)) {
		memset(outputTransaction, 0, sizeof(outputTransaction));
	}
	fileManagement_closeFile(fileManagement);
	return raedBytes;
}
//===============================================================================================================================================
Transaction* transaction_hideEncryptedPin1(Transaction* outputTransaction, Transaction* inputTransaction) {
	if (!outputTransaction) {
		return (Transaction*)NULL;
	}
	if (!inputTransaction) {
		return (Transaction*)NULL;
	}
	transaction_reset(outputTransaction);
	memcpy(outputTransaction, inputTransaction, sizeof(Transaction));
	memset(outputTransaction->encryptedPin1, 0, sizeof(outputTransaction->encryptedPin1));
	strcpy(outputTransaction->encryptedPin1, "xxxxxxxxxxxxxxxx");
	return outputTransaction;
}
int transaction_writeAtTheEndOfFile(Transaction* inputTransaction,const char* inputFileName) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	int writtenBytes = 0;
	fileManagement = fileManagement_openFile((char*)inputFileName);
	if (!fileManagement) {
		fileManagement = fileManagement_createFile((char*)inputFileName);
	}
	if (fileManagement) {
		fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END);
		Transaction transaction = { 0 };
		transaction_hideEncryptedPin1(&transaction, inputTransaction);
		writtenBytes = fileManagement_writeInFile(fileManagement, &transaction, sizeof(Transaction));
	}
	fileManagement_closeFile(fileManagement);
	return writtenBytes;
}
//===============================================================================================================================================


//===============================================================================================================================================
void transaction_sendConfirmationBeforeReciept(Transaction* transaction) {
	switch (terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus) {
	case true:
	{
		switch (transaction->cIsoMsgType) {
		case isoSale:
		case isoSale:
		case isoSalewID:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
			terminal_confirmationOfFinancial_send(transaction);
			break;
		case isoNormalCharge:
			break;
		}
	}
	break;
	case false:
	{
		switch (transaction->cIsoMsgType) {
		case isoSale:
		case isoSale:
		case isoSalewID:
		case isoSale:
		case isoSale:
		case isoNormalCharge:
		case isoSale:
		case isoSale:
			break;
		}
	}
	break;
	}
}
void transaction_sendConfirmationAfterReciept(Transaction* transaction) {
	switch (terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus) {
	case true:
	{
		switch (transaction->cIsoMsgType) {
		case isoSale:
		case isoSale:
		case isoSalewID:
		case isoSale:
		case isoSale:
		case isoNormalCharge:
		case isoSale:
		case isoSale:
			LOG_MARK(LOG_MOD_CUSTOMER);
			break;
		default:
			LOG_MARK(LOG_MOD_CUSTOMER);
			break;
		}
	}
	break;
	case false:
	{
		switch (transaction->cIsoMsgType) {
		case isoSale:
		case isoSale:
		case isoSalewID:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoNormalCharge:
			LOG_MARK(LOG_MOD_CUSTOMER);
			terminal_confirmationOfFinancial_send(transaction);
			break;
		default:
			LOG_MARK(LOG_MOD_CUSTOMER);
			break;
		}
	}
	break;
	}
}





void transaction_to_record(const Transaction *legacy, transaction_record_t *out_rec) {
	char raw_pan[24];
	if (!legacy || !out_rec) return;
	transaction_record_init(out_rec, TX_OP_NONE);
	out_rec->stan        = (uint32_t)legacy->traceNumber;
	out_rec->action_code = (int32_t)legacy->actionCode;
	out_rec->comm_error  = (int32_t)legacy->communicationError;
	out_rec->shift_id    = (int16_t)legacy->nShift;
	out_rec->reversed    = legacy->bIsReversal;
	if (legacy->bIsReversal) out_rec->status = TX_STATUS_REVERSED;
	else if (legacy->actionCode == 0) out_rec->status = TX_STATUS_APPROVED;
	else if (legacy->communicationError != 0) out_rec->status = TX_STATUS_COMM_ERROR;
	else out_rec->status = TX_STATUS_DECLINED;
	strncpy(out_rec->terminal_id,    legacy->terminalId,      TX_REC_TERMINAL_ID_LEN);
	strncpy(out_rec->merchant_id,    legacy->merchantId,      TX_REC_MERCHANT_ID_LEN);
	strncpy(out_rec->amount,         legacy->amount,          TX_REC_AMOUNT_LEN);
	strncpy(out_rec->balance,        legacy->balance,         TX_REC_BALANCE_LEN);
	strncpy(out_rec->rrn,            legacy->referenceNumber, TX_REC_RRN_LEN);
	strncpy(out_rec->auth_code,      legacy->szAutIdRes,      TX_REC_AUTH_CODE_LEN);
	strncpy(out_rec->bill_id,        legacy->billId,          TX_REC_BILL_ID_LEN);
	strncpy(out_rec->pay_id,         legacy->payId,           TX_REC_PAY_ID_LEN);
	strncpy(out_rec->sale_id,        legacy->saleId,          TX_REC_SALE_ID_LEN);
	strncpy(out_rec->voucher_serial, legacy->serialCode,      TX_REC_VOUCHER_SERIAL_LEN);
	memset(raw_pan, 0, sizeof(raw_pan));
	if (legacy->track2[0] != '\0') {
		size_t k = 0u;
		while (k < 19u && legacy->track2[k] != '\0' && legacy->track2[k] != '=' && legacy->track2[k] != 'D' && legacy->track2[k] != 'd') {
			raw_pan[k] = legacy->track2[k];
			++k;
		}
		raw_pan[k] = '\0';
		transaction_record_mask_pan(raw_pan, out_rec->masked_pan, sizeof(out_rec->masked_pan));
		hps_secure_zero(raw_pan, sizeof(raw_pan));
	}
}

void transaction_from_record(const transaction_record_t *rec, Transaction *out_legacy) {
	if (!rec || !out_legacy) return;
	transaction_reset(out_legacy);
	out_legacy->traceNumber        = (int)rec->stan;
	out_legacy->actionCode         = (int)rec->action_code;
	out_legacy->communicationError = (int)rec->comm_error;
	out_legacy->nShift             = (short)rec->shift_id;
	out_legacy->bIsReversal        = rec->reversed;
	strncpy(out_legacy->terminalId,      rec->terminal_id,    MAXIMUM_NUMBER_OF_TERMINAL_ID);
	strncpy(out_legacy->merchantId,      rec->merchant_id,    MAXIMUM_NUMBER_OF_MERCHANT_ID);
	strncpy(out_legacy->amount,          rec->amount,         MAXIMUM_NUMBER_OF_AMOUNT);
	strncpy(out_legacy->balance,         rec->balance,        MAXIMUM_NUMBER_OF_AMOUNT);
	strncpy(out_legacy->referenceNumber, rec->rrn,            MAXIMUM_NUMBER_OF_REFERENCE_NUMBER);
	strncpy(out_legacy->szAutIdRes,      rec->auth_code,      6u);
	strncpy(out_legacy->billId,          rec->bill_id,        MAXIMUM_NUMBER_OF_BIIL_ID);
	strncpy(out_legacy->payId,           rec->pay_id,         MAXIMUM_NUMBER_OF_PAY_ID);
	strncpy(out_legacy->saleId,          rec->sale_id,        MAXIMUM_NUMBER_OF_SALE_ID);
	strncpy(out_legacy->serialCode,      rec->voucher_serial, MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE);
}

/* Financial amount & bill validation helpers */
#define MAX_LEN 20

void common_ConvertAmount2String(unsigned long amount, char* szText) {
    char szTemp[30] = {0};
    int nTempIndex = 28;
    szTemp[nTempIndex] = '0';
    do {
        szTemp[nTempIndex] = (amount % 10) + '0';
        nTempIndex--;
        amount /= 10;
	} while (amount);
    strcpy(szText, szTemp + nTempIndex + 1);
}
void common_ConvertString2Amount(char* szText, unsigned long* pAmount) {
    *pAmount = 0;
    while(*szText) {
        *pAmount *= 10;
        *pAmount += *szText - '0';
        ++szText;
    }
}
void common_ThousandsGroup(char* szInput, char* szOutput) {
	int nIndex = strlen(szInput) % 3;
	strcpy(szOutput, "");
	while (1) {
		if (nIndex) {
			strncat(szOutput, szInput, nIndex);
			szInput += nIndex;
			if (*szInput == '\0') {
				break;
			}
			strcat(szOutput, ",");
			szOutput += nIndex + 1;
		}
		nIndex = 3;
	}
}
void common_AddAmounts(const char* inputAmount1, const char* inputAmount2, char* output) {
	int i;
	int nLastTen = 0;
	char amount1[12 + 1];
	char amount2[12 + 1];
	int len1 = strlen(inputAmount1);
	int len2 = strlen(inputAmount2);

	strcpy(amount1, "000000000000");
	strcpy(amount2, "000000000000");

	strncpy(amount1 + (strlen(amount1) - len1), inputAmount1, len1);
	strncpy(amount2 + (strlen(amount2) - len2), inputAmount2, len2);

	for (i = 0; i < 12; i++) {
		int nT = (amount1[11 - i] - '0') + (amount2[11 - i] - '0') + nLastTen;
		output[11 - i] = nT%10 + '0';
		nLastTen = nT/10;
	}
	output[12] = '\0';

}
void common_AddAmounts_Report(const char* amt1, const char* amt2, char* output) {
	int i, nLastTen = 0;
	char tmp1[MAX_LEN] = { 0 };
	char tmp2[MAX_LEN] = { 0 };
	int len1 = strlen(amt1);
	int len2 = strlen(amt2);

	for (i = 0; i < MAX_LEN - len1; i++) {
		tmp1[i] = '0';
	}
	for (i = 0; i < MAX_LEN - len2; i++) {
		tmp2[i] = '0';
	}

	strncpy(tmp1 + (MAX_LEN - len1), amt1, len1);
	strncpy(tmp2 + (MAX_LEN - len2), amt2, len2);

	for (i = 0; i < MAX_LEN; i++) {
		int nT = (tmp1[MAX_LEN - 1 - i] - '0') + (tmp2[MAX_LEN - 1 - i] - '0') + nLastTen;
		output[MAX_LEN - 1 - i] = nT % 10 + '0';
		nLastTen = nT / 10;
	}
	output[MAX_LEN + 1] = '\0';
}
bool common_CheckBillID(char* Bbuffer) {
	int i;
	int j = 1;
	int Sum = 0;
	for (i = 11; i >= 0; i--) {
        j++;
        if(j>7)
			j=2;
		{
            Sum +=  (Bbuffer[i] - 48) * j ;
        }
    }
    Sum = Sum % 11 ;
    
	if (Sum == 1 || Sum == 0) {
        Sum = 0 ;
    } else {
		Sum = 11 - Sum;
	}
	if (Sum == Bbuffer[12] - 48) {
        return true;
    }
    return false;
}
bool common_CheckBillAmount(char* bufferID, char* bufferAmount) {
	char Fullbill[34] = { 0 };
	char bufferAmountTrim[17] = { 0 };
	int i;
	int j = 1;
	int Sum = 0;

	strcpy(bufferAmountTrim, bufferAmount);
	common_trimLeft(bufferAmountTrim, '0');
	strcat(Fullbill, bufferID);
	strcat(Fullbill, bufferAmountTrim);

	for (i = 10; i >= 0; i--) {
		j++;
		if (j > 7) j = 2; {
			Sum += (bufferAmount[i] - 48)* j;
		}
	}
	Sum = Sum % 11;
	if (Sum == 1 || Sum == 0) {
		Sum = 0;
	}
	else {
		Sum = 11 - Sum;
	}

	if (Sum != bufferAmount[11] - 48) {
		return false;
	}
	j = 1; Sum = 0;
	/* Ta inja Hamechi OK ! */
	for (i = strlen(Fullbill) - 2; i >= 0; i--) {
		j++;
		if (j > 7) j = 2; {
			Sum += (Fullbill[i] - 48)* j;
		}
	}
	Sum = Sum % 11;
	if (Sum == 1 || Sum == 0) {
		Sum = 0;
	}
	else {
		Sum = 11 - Sum;
	}
	if (Sum != Fullbill[strlen(Fullbill) - 1] - 48) {
		return false;
	}
	return true;
}
bool common_CheckBillID_new(char* Bbuffer) {
	char szTmp[128] = { 0 };
	char szDigit[128] = { 0 };
	int nCheckDigit = 0;
	int i = 0, nCoef = 0;
	int dCalc = 0;

	if (strlen(Bbuffer) == 0)
	{
		return false;
	}

	if ((szTmp[0] = Bbuffer[strlen(Bbuffer) - 1]) == 0x00)
	{
		return false;
	}

	nCheckDigit = atoi(szTmp);
	memcpy(szDigit, Bbuffer, strlen(Bbuffer) - 1);
	dCalc = 0;
	for (i = strlen(szDigit) - 1, nCoef = 2; i >= 0; --i, ++nCoef)
	{
		dCalc += (szDigit[i] - 0x30) * nCoef;
		if (nCoef == 7)
			nCoef = 1;
	}

	dCalc = dCalc % 11;
	dCalc = (dCalc < 2) ? 0 : 11 - dCalc;

	if (dCalc != nCheckDigit)
	{
		return false;
	}
	return true;
}
bool common_CheckBillAmount_new(char* bufferID, char* bufferAmount) {
	char lpszSub[128], * pTemp, szMain[256];

	strcpy(lpszSub, bufferID);
	pTemp = lpszSub;
	while (*pTemp == '0')
		pTemp++;
	strcpy(szMain, pTemp);

	strcpy(lpszSub, bufferAmount);

	pTemp = lpszSub;
	while (*pTemp == '0')
		pTemp++;

	strcat(szMain, pTemp);
	if (common_CheckBillID_new(szMain))
	{
		return true;
	}

	return false;
}
bool common_CheckNationalCode(const char* p) {
	char buffer[] = "0000000000";
	int i, reminder, sum = 0;

	if (strlen(p) != 10) {
		return false;
	}
	memcpy(buffer + 10 - strlen(p), p, strlen(p));
	reminder = (buffer[9] - '0');

	for (i = 0; i < 9; i++) {
		sum += (buffer[i] - '0')*(10 - i);
	}

	sum = (sum % 11);

	if (sum < 2 && sum == reminder)
		return true;
	return (sum + reminder == 11);
}
int common_GetResValue(int nProcessCode) {
	switch (nProcessCode) {
	case 0:
		return IDS_return TR("مشتری", "Customer Purchase");
	case 310000:
		return TR("شماره پایانه", "Customer Balance");
	case 170000:
		return TR("انجام گردید", "Customer Mobile Top-Up");
	default:
		return TR("را بکشید", "TR("منو", "Menu")"); //for next use
	}
}
int GetNameOilTran(int Type) {
	int oilType;
	char szText[32] = { 0 };
	//DEBUG("type3");
	//DEBUGDWORD(Tran_Oil_Info->oilType);
	switch (Type)	{
	case OILTYPE_GASOLINE:
		oilType = TR("حجم سوخت(لیتر):", "Gasoline");
		break;
	case OILTYPE_WHITEOIL:
		oilType = TR("بنزین", "Kerosene");
		break;
	case OILTYPE_FAMWHITEOIL:
		oilType = TR("نفت سفید", "Famwhiteoil");
		break;
	case OILTYPE_FUELOIL:
		oilType = TR("نفت سفید خانوار", "Fuel Oil");
		break;
	case OILTYPE_GASOIL:
		oilType = TR("بالکی", "Gasoil");
		break;
	case OILTYPE_LIQGAS:
		oilType = TR("نفت کوره", "Liquefied Gas");
		break;
	case OILTYPE_FAMLIQGAS:
		oilType = TR("گاز مایع", "Famliqgas");
		break;
	case OIL_TYPE_NON_SUBSIDIZED_LIQUEFIED_GAS:
		oilType = TR("عدم تعریف کد پایانه یا کد فروشندگی", "Non Subsidized Liquefied Gas");
		break;
	case OIL_TYPE_AUTOMATIVE_LIQUID_GAS:
		oilType = TR("گاز مایع غیر یارانه ای", "Automobile Liquid Gas");
		break;
	default:
		oilType = TR("سیمکارت فعال راعوض کنید", "Unknown Issuer");
		break;
	}
	return oilType;
}
int common_GenerateRandomNumber(int floor, int ceil, DateTime transactionDateTime) {
	int systemTime = (int)(transactionDateTime.year + transactionDateTime.month + transactionDateTime.day + transactionDateTime.hour + transactionDateTime.minutes + transactionDateTime.seconds);
	srand((unsigned int)systemTime);
	return (floor + (rand() % ceil));
}

int _CharityIndex = 0;
int _CharityParentIndex = 0;
int _discountIndex = 0;
int _nOriginalAmount = 0;
int _nMerchantAmt = 0;
char fixedAmount[12 + 1] = { 0 };
bool fixedOtherAmount = false;
int prePrintFlag = 0;


bool transaction_saveToDefaultFile(Transaction *thisTransaction, const char *filename) {
    FileManagement *fileManagement = NULL;
    bool bRes = false;
    if (!thisTransaction || !filename) return false;
    fileManagement = fileManagement_openFile(filename);
    if (fileManagement == NULL) {
        fileManagement = fileManagement_createFile(filename);
    }
    if (fileManagement) {
        if (fileManagement_saveTransactionObjectWithoutPassword(fileManagement, thisTransaction)) {
            fileManagement_closeFile(fileManagement);
            bRes = true;
        } else {
            fileManagement_closeFile(fileManagement);
        }
    }
    return bRes;
}

