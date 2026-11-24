#include "../inc/Transaction.h"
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
void transaction_fuelStationRecord_debug(FuelStationRecord *fuelStationRecord) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (fuelStationRecord == NULL) {
		return;
	}
	communicationPort_usb_string_send("fuelStationRecord->terminalId: ", fuelStationRecord->terminalId, "");
	communicationPort_usb_string_send("fuelStationRecord->amount: ", fuelStationRecord->amount, "");
	communicationPort_usb_string_send("fuelStationRecord->traceNumber: ", fuelStationRecord->traceNumber, "");
	communicationPort_usb_string_send("fuelStationRecord->referenceNumber: ", fuelStationRecord->referenceNumber, "");
	communicationPort_usb_string_send("fuelStationRecord->pan: ", fuelStationRecord->pan, "");
	communicationPort_usb_string_send("fuelStationRecord->dateTime: ", fuelStationRecord->dateTime, "");
	communicationPort_usb_string_send("fuelStationRecord->paymentType: ", fuelStationRecord->paymentType, "");
#endif
}
//================================================================================================================================
static void transaction_debugIsoMessageType(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_int_sendAsDecimal("transaction->cIsoMsgType: ", thisTransaction->cIsoMsgType, "");
#endif
}
static void transaction_debugMessageTypeId(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_int_sendAsDecimal("transaction->messageTypeId: ", thisTransaction->messageTypeId, "");
#endif
}
static void transaction_debugProcessCode(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_int_sendAsDecimal("transaction->processCode: ", thisTransaction->processCode, "");
#endif
}
static void transaction_debugTrack2(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->track2: ", thisTransaction->track2, "");
#endif
}
static void transaction_debugEncryptedPin1(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->encryptedPin1: ", thisTransaction->encryptedPin1, "");
#endif
}
static void transaction_debugMerchantId(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->merchantId: ", thisTransaction->merchantId, "");
#endif
}
static void transaction_debugTerminalId(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->terminalId: ", thisTransaction->terminalId, "");
#endif
}
static void transaction_debugAmount(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->amount: ", thisTransaction->amount, "");
#endif
}
static void transaction_debugReferenceNumber(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->referenceNumber: ", thisTransaction->referenceNumber, "");
#endif
}
static void transaction_debugTraceNumber(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_int_sendAsDecimal("transaction->traceNumber: ", thisTransaction->traceNumber, "");
#endif
}
static void transaction_debugSolarDateTime(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	char dateTime[14 + sizeof("/") + sizeof("/") + sizeof("-") + sizeof(":") + sizeof(":") + 1] = { 0 };
	sprintf(dateTime,
		"%4d/%02d/%02d-%02d:%02d:%02d",
		thisTransaction->solarDateTime.year,
		thisTransaction->solarDateTime.month,
		thisTransaction->solarDateTime.day,
		thisTransaction->solarDateTime.hour,
		thisTransaction->solarDateTime.minutes,
		thisTransaction->solarDateTime.seconds);
	communicationPort_usb_string_send("transaction->solarDateTime: ", dateTime, "");
#endif
}
static void transaction_debugGregorianDateTime(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	char dateTime[14 + sizeof("/") + sizeof("/") + sizeof("-") + sizeof(":") + sizeof(":") + 1] = { 0 };
	memset(dateTime, NULL, sizeof(dateTime));
	sprintf(dateTime,
		"%4d/%02d/%02d-%02d:%02d:%02d",
		thisTransaction->gregorianDateTime.year,
		thisTransaction->gregorianDateTime.month,
		thisTransaction->gregorianDateTime.day,
		thisTransaction->gregorianDateTime.hour,
		thisTransaction->gregorianDateTime.minutes,
		thisTransaction->gregorianDateTime.seconds);
	communicationPort_usb_string_send("transaction->gregorianDateTime: ", dateTime, "");
#endif
}
static void transaction_debugActionCode(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_int_sendAsDecimal("transaction->actionCode: ", thisTransaction->actionCode, "");
#endif
}
static void transaction_debugCommunicationError(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION	
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_int_sendAsDecimal("transaction->communicationError: ", thisTransaction->communicationError, "");
#endif
}
static void transaction_debugField46(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION	
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->field46: ", thisTransaction->field46, "");
#endif
}
static void transaction_debugField48(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION	
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->field48: ", thisTransaction->field48, "");
#endif
}
static void transaction_debugField55(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_TRANSACTION
	if (thisTransaction == NULL) {
		return;
	}
	communicationPort_usb_string_send("transaction->field55: ", thisTransaction->field55, "");
#endif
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
	case isoFuelFinancial://this transaction has separated file and should not be saved in last transaction file

	case isoReversal:
	case isoVerify:

	case isoEmvReversal:
	case isoEmvVerify:

	case isoReversalCharge:
	case isoVerifyCharge:


	case isoManagement:

	case isoIsacoVerify:

	case isoKishLoverFirstMarketReversal:
	case isoKishLoverFirstMarketVerify:

	case isoKishLoverSecondMarketReversal:
	case isoKishLoverSecondMarketVerify:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return true;

	default:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;
	}

	fileManagement_deleteFileByName(FILE_NAME_OF_LAST_TRANSACTION);
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	screen_icon_set(SCREEN_ICON_LOCK, SCREEN_ICON_DISABLE);//danger


	switch (thisTransaction->cIsoMsgType) {
	case isoSale:
	case isoSalewID:
	case isoParmissSale:

	case isoEmvFinancial:

	case isoNormalCharge:
	case isoDirectCharge:

	case isoIsacoFinancial:
	case isoIsacoVerify:

	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;

	default:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return true;
	}


	//=======================================================================================================	
	{
		FileManagement* fileManagement = NULL;
		fileManagement = fileManagement_openFile(FILE_NAME_OF_LAST_TRANSACTION);
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		if (fileManagement == NULL) {
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			fileManagement = fileManagement_createFile(FILE_NAME_OF_LAST_TRANSACTION);
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
		if (fileManagement) {
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (fileManagement_saveTransactionObjectWithoutPassword(fileManagement, thisTransaction)) {
				debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				fileManagement_closeFile(fileManagement);
				debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				bRes = true;
			}
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			bRes = false;
		}
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, "bRes: %s", string_boolalpha(bRes));
	return bRes;
}
bool transaction_saveIsacoTransaction(Transaction* transaction) {

	bool bRes = false;
	fileManagement_deleteFileByName(FILE_NAME_OF_ISACO_LAST_TRANSACTION);
	screen_icon_set(SCREEN_ICON_LOCK, SCREEN_ICON_DISABLE);//danger

	switch (transaction->cIsoMsgType) {
	case isoSale:
	case isoIsacoFinancial:
	case isoSalewID:
	case isoParmissSale:
	case isoEmvFinancial:
	case isoNormalCharge:
	case isoDirectCharge:

	case isoIsacoVerify:
		
		break;

	default:
		return true;
	}

	{
		FileManagement *fileManagement;
		fileManagement = fileManagement_openFile(FILE_NAME_OF_ISACO_LAST_TRANSACTION);
		if (fileManagement == NULL) {
			fileManagement = fileManagement_createFile(FILE_NAME_OF_ISACO_LAST_TRANSACTION);
		}

		if (fileManagement) {
			if (fileManagement_saveTransactionObjectWithoutPassword(fileManagement, transaction)) {
				fileManagement_closeFile(fileManagement);
				bRes = true;
			}
		}
		else {
			bRes = false;
		}
	}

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
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

	//v2.2.30-PF990624
	//common_EncryptPin(pTranInfo);
	if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		common_EncryptPin(transaction);
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		if (strlen(customer_magneticCard_cipheredTextPin1) > 0) {
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			strcpy(transaction->encryptedPin1, customer_magneticCard_cipheredTextPin1);
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			common_EncryptPin(transaction);
		}
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	//=============================================================================================================================
	transaction_debug(transaction);
	//=============================================================================================================================
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	//=============================================================================================================================
FirstLine:
	if (isEstablishedNetwork == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		m_ForceDisconnect = true;
		isEstablishedNetwork = net_connect();

	}
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	//common_EncryptPin(pTranInfo);
	if (isEstablishedNetwork == true) {
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		if (net_send(transaction)) {
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, "11", NULL);
			bRes = true;
			switch (transaction->cIsoMsgType) {
			case isoSale:
			case isoSalewID:
			case isoParmissSale:

			case isoSubsidy://this is like isoSale for 0220 and 0400 completely 

			case isoEmvFinancial:

			case isoFuelFinancial:
			case isoFuelVerify:

			case isoNormalCharge:
			case isoDirectCharge:

			case isoIsacoFinancial:
			case isoIsacoVerify:

			case isoTermeCardFinancial:

			case isoKishLoverFirstMarketFinancial:
			case isoKishLoverSecondMarketFinancial:
				debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, "12", NULL);
				break;

			default:
				debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, "13", NULL);
				net_disconnect();
				break;
			}
		}
		else {
			if (transaction->communicationError == COMM_ERR_SENDINGFAILED && Counter == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				isEstablishedNetwork = false;
				Counter++;
				m_ForceDisconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (transaction->communicationError == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (transaction->actionCode < 0) {//danger
					debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					transaction->communicationError = COMM_ERR_BADFORMAT;
				}
			}
			m_ForceDisconnect = true;
			net_disconnect();
		}
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		transaction->communicationError = COMM_ERR_NOSERVER;
	}
	//---------------------------------------------------------------------------------------------------------
	if (_CharityIndex > 0 && _CharityParentIndex > 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		strcpy(transaction->terminalId, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szTerminalID);
		strcpy(transaction->merchantId, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szMerchantID);
	}
	//---------------------------------------------------------------------------------------------------------
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	transaction_saveInLastTransactionFile(transaction);
	//---------------------------------------------------------------------------------------------------------
	switch (transaction->cIsoMsgType) {
	case isoIsacoFinancial:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		transaction_saveIsacoTransaction(transaction);
		break;

	case isoFuelFinancial:
		switch (merchant_detectIsDuplicateFuelTransactionByTrraceNumber(transaction)) {
		case true:
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			terminal_updateAllFuelTransaction(transaction);
			break;
		case false:
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			terminal_saveAllFuelTransaction(transaction);
			break;
		}
		break;
	case isoFuelVerify:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		transaction->cIsoMsgType = isoFuelFinancial;
		terminal_updateAllFuelTransaction(transaction);
		transaction->cIsoMsgType = isoFuelVerify;
		break;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, "24, ", "bRes: %hhd", bRes);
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
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "thisTransaction->cIsoMsgType: %hhd", thisTransaction->cIsoMsgType);

	switch (transaction_hasCommunicationError(thisTransaction)) {
	case true:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return false;
	case false:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;
	}
	//=========================================================================================================
	bool reversedStatus;
		switch (thisTransaction->cIsoMsgType) {
	case isoVerify:
	case isoReversal:

	case isoEmvVerify:
	case isoEmvReversal:

	case isoKishLoverFirstMarketReversal:
	case isoKishLoverFirstMarketVerify:
	case isoKishLoverSecondMarketReversal:
	case isoKishLoverSecondMarketVerify:

	//case isoVerifyCharge:
	//case isoReversalCharge:
	//case isoIsacoVerify:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		reversedStatus = true;
		break;

	default:
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return false;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return true;
		}
	}
	break;
	case false:
	{
		switch (thisTransaction->actionCode) {
		case 0:
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return true;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return false;
		}
	}
	break;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
	case isoEmvFinancial:
	case isoEmvVerify:
	case isoEmvReversal:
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

Transaction* transaction_getLastIsacoTransaction(Transaction* outputTransaction) {
	FileManagement* fileManagement;

	Transaction transaction;

	char szTerminalID[8 + 1];
	char szMerchantID[15 + 1];

	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return NULL;
	}

	fileManagement = fileManagement_openFile(FILE_NAME_OF_ISACO_LAST_TRANSACTION);
	if (fileManagement == NULL) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return NULL;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		fileManagement_closeFile(fileManagement);
		return NULL;
	}

	if (pv_merchant_ReceiveTransaction2(fileManagement, &transaction, 0, 0)) {
		//if (merchant_ShowLastTransactionSummary(&transaction)) {
		//reciept_paper_printTransactionAgain(transaction);
		////uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_MERCHANT_REPORTSUCCSESS1, IDS_MERCHANT_REPORTSUCCSESS2);


		// outputTransaction = transaction;
		//memcpy(outputTransaction, &transaction, sizeof(Transaction));

		//}
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
	}
	fileManagement_closeFile(fileManagement);

	memcpy(outputTransaction, &transaction, sizeof(Transaction));
	return outputTransaction;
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
		Battery_check = BatteryCheck();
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

	case isoIsacoFinancial:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoIsacoVerify;
		break;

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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
			return false;
		}
		if (!net_connect()) {
			m_ForceDisconnect = true;
			net_disconnect();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
			return false;
		}
	}
	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->cIsoMsgType == isoSale) {
		confirmationOfInputFinancialTransaction.processCode = 500000;
	}
	if (terminalConfig.reserved[10] && inputFinancialTransaction->cIsoMsgType == isoSalewID) {
		confirmationOfInputFinancialTransaction.processCode = 500000;
	}
	if (inputFinancialTransaction->cIsoMsgType == isoIsacoFinancial) {

		confirmationOfInputFinancialTransaction.processCode = 170002;
		strcpy(confirmationOfInputFinancialTransaction.field48, inputFinancialTransaction->isaco.factorNumber);
		strcat(confirmationOfInputFinancialTransaction.field48, "|");
		strcat(confirmationOfInputFinancialTransaction.field48, inputFinancialTransaction->isaco.serviceCode);

		strcpy(confirmationOfInputFinancialTransaction.isaco.factorNumber, inputFinancialTransaction->isaco.factorNumber);
		strcpy(confirmationOfInputFinancialTransaction.isaco.serviceCode, inputFinancialTransaction->isaco.serviceCode);

	}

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
		Battery_check = BatteryCheck();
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

	case isoIsacoFinancial:
		return true;//isoIsacoFinancial must not have correctionTransaction(0400)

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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
			return false;
		}
		if (!net_connect()) {
			m_ForceDisconnect = true;
			net_disconnect();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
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
		Battery_check = BatteryCheck();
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
	case isoIsacoFinancial:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoIsacoVerify;
		break;

	case isoKishLoverFirstMarketFinancial:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoKishLoverFirstMarketVerify;
		break;

	case isoKishLoverSecondMarketFinancial:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoKishLoverSecondMarketVerify;
		break;
	case isoEmvFinancial:
		confirmationOfInputFinancialTransaction.cIsoMsgType = isoEmvVerify;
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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
			return false;
		}
		if (!net_connect()) {
			m_ForceDisconnect = true;
			net_disconnect();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
			return false;
		}
	}
	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->cIsoMsgType == isoSale) {
		confirmationOfInputFinancialTransaction.processCode = 500000;
	}
	if (terminalConfig.reserved[10] && inputFinancialTransaction->cIsoMsgType == isoSalewID) {
		confirmationOfInputFinancialTransaction.processCode = 500000;
	}
	if (inputFinancialTransaction->cIsoMsgType == isoIsacoFinancial) {

		confirmationOfInputFinancialTransaction.processCode = 170002;
		strcpy(confirmationOfInputFinancialTransaction.field48, inputFinancialTransaction->isaco.factorNumber);
		strcat(confirmationOfInputFinancialTransaction.field48, "|");
		strcat(confirmationOfInputFinancialTransaction.field48, inputFinancialTransaction->isaco.serviceCode);

		strcpy(confirmationOfInputFinancialTransaction.isaco.factorNumber, inputFinancialTransaction->isaco.factorNumber);
		strcpy(confirmationOfInputFinancialTransaction.isaco.serviceCode, inputFinancialTransaction->isaco.serviceCode);

	}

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
		Battery_check = BatteryCheck();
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

	case isoIsacoFinancial:
		return true;//isoIsacoFinancial must not have correctionTransaction(0400)
	
	case isoKishLoverFirstMarketFinancial:
		correctionOfInputFinancialTransaction.cIsoMsgType = isoKishLoverFirstMarketReversal;
		break;

	case isoKishLoverSecondMarketFinancial:
		correctionOfInputFinancialTransaction.cIsoMsgType = isoKishLoverSecondMarketReversal;
		break;

	case isoEmvFinancial:
		correctionOfInputFinancialTransaction.cIsoMsgType = isoEmvReversal;
		break;
	
	case isoSubsidy:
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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
			return false;
		}
		if (!net_connect()) {
			m_ForceDisconnect = true;
			net_disconnect();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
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
	//case isoParmissSale:
	//case isoIsacoFinancial:
	//case isoSubsidy:
	//
	//case isoOilSale:
	//case isoGasSale:
	//
	////case isoTermeCardFinancial:
	////case isoNormalCharge:
	//	return true;
	//}
	return false;
}
bool transaction_shouldBeSendCorrectionOfTransaction(Transaction* thisTransaction) {
	//switch (thisTransaction->cIsoMsgType) {
	//case isoSale:
	//case isoSalewID:
	//case isoParmissSale:
	//case isoIsacoFinancial:
	//case isoSubsidy:
	//case isoOilSale:
	//case isoGasSale:
	//
	//	//case isoTermeCardFinancial:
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
	case isoEmvFinancial:
	case isoIsacoFinancial:
	case isoSalewID:
	case isoOilSale:
	case isoGasSale:
	case isoParmissSale:
	//case isoTermeCardFinancial:
	//case isoNormalCharge:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return NULL;
	}

	if (!fileManagement_seekInFile(file, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		fileManagement_closeFile(file);
		return NULL;
	}

	if (pv_merchant_ReceiveTransaction2(file, &transaction, 0, 0)) {
		//if (merchant_ShowLastTransactionSummary(&transaction)) {
		//reciept_paper_printTransactionAgain(transaction);
		////uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_MERCHANT_REPORTSUCCSESS1, IDS_MERCHANT_REPORTSUCCSESS2);


		// outputTransaction = transaction;
		//memcpy(outputTransaction, &transaction, sizeof(Transaction));

		//}
	}
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
	}
	fileManagement_closeFile(file);

	memcpy(outputTransaction, &transaction, sizeof(Transaction));
	return outputTransaction;
}
bool transaction_isFinancialType(Transaction* transaction) {
	switch (transaction->cIsoMsgType) {
	//case isoSale:
	//case isoSalewID:
	//case isoSubsidy:
	//case isoIsacoFinancial:
	//case isoIsacoVerify://This must be here, Do not delete it
	//case isoOilSale:
	//case isoGasSale:
	//case isoParmissSale:
	//case isoTermeCardFinancial:
	//case isoFuelFinancial:
	////these are from if with || operator
		//-----------------------------------------------------------------------------
	case isoSale:
	case isoSalewID:
	case isoBillPayment://Added
	case isoNormalCharge://Added
	case isoDirectCharge://Added
	case isoParmissSale:
	case isoOilSale:
	case isoGasSale:
	case isoIsacoFinancial:
	case isoIsacoVerify://This must be here, Do not delete it
	case isoFuelFinancial:
	case isoTermeCardFinancial:
	case isoEmvFinancial:
	case isoSubsidy:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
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
		case isoEmvFinancial:
		case isoSalewID:
		case isoParmissSale:
		case isoIsacoFinancial:
		case isoSubsidy:
		case isoKishLoverFirstMarketFinancial:
		case isoKishLoverSecondMarketFinancial:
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
		case isoEmvFinancial:
		case isoSalewID:
		case isoParmissSale:
		case isoIsacoFinancial:
		case isoSubsidy:
		case isoNormalCharge:
		case isoKishLoverFirstMarketFinancial:
		case isoKishLoverSecondMarketFinancial:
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
		case isoEmvFinancial:
		case isoSalewID:
		case isoParmissSale:
		case isoIsacoFinancial:
		case isoSubsidy:
		case isoNormalCharge:
		case isoKishLoverFirstMarketFinancial:
		case isoKishLoverSecondMarketFinancial:
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			break;
		}
	}
	break;
	case false:
	{
		switch (transaction->cIsoMsgType) {
		case isoSale:
		case isoEmvFinancial:
		case isoSalewID:
		case isoParmissSale:
		case isoIsacoFinancial:
		case isoSubsidy:
		case isoKishLoverFirstMarketFinancial:
		case isoKishLoverSecondMarketFinancial:
		case isoNormalCharge:
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			terminal_confirmationOfFinancial_send(transaction);
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			break;
		}
	}
	break;
	}
}
bool Transaction_isFuel(const Transaction* transaction) {
	switch (transaction->cIsoMsgType)
	{
	case isoGasMenu:
	case isoOilBalance:
	case isoGasAmount:
	case isoGasSale:
	case isoOilEstelam:
	case isoOilInq:
	case isoOilSale:
		return true;
	default:
		break;
	}
	return false;
}



