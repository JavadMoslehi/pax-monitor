#include "app/transaction.h"
#include "pal/pal_system.h"
#include "hps/memory/hps_memory.h"

//==================================================================================================
int transaction_reset(Transaction* thisTransaction) {
	if (thisTransaction == NULL) {
		return -1;
	}
	memset(thisTransaction, 0, sizeof(*thisTransaction));
	return 0;
}
int transaction_set_track2(Transaction* thisTransaction, char* track2) {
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
int transaction_set_amount(Transaction* thisTransaction, char* amount) {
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
void transaction_set_field55(Transaction* thisTransaction, char* field55) {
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
void transaction_set_field56(Transaction* thisTransaction, char* field56) {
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
int transaction_kahroba_set_application_id(Transaction* thisTransaction, char* application_id) {
	if (thisTransaction == NULL) {
		return -1;
	}
	if (application_id == NULL) {
		return -2;
	}
	if (string_length(application_id) <= 0) {
		return -3;
	}
	string_concatenate(thisTransaction->kahroba.application_id, ARRAY_LENGTH(thisTransaction->kahroba.application_id), application_id);
	return 0;
}
void transaction_kahroba_set_bin(Transaction* thisTransaction, uint8_t* bin) {
	if (!thisTransaction || !bin || string_length(bin) <= 0) {
		return;
	}
	memset(thisTransaction->kahroba.bin, 0, sizeof(thisTransaction->kahroba.bin));
	strncpy(thisTransaction->kahroba.bin, bin, sizeof(thisTransaction->kahroba.bin) - 1);
}
uint8_t* transaction_kahroba_get_bin(Transaction* thisTransaction) {
	if (thisTransaction) {
		return thisTransaction->kahroba.bin;
	}
	return NULL;
}
void transaction_kahroba_set_last4_digits_of_pan(Transaction* thisTransaction, char* last4_digits_of_pan) {
	if (!thisTransaction || !last4_digits_of_pan || string_length(last4_digits_of_pan) <= 0) {
		return;
	}
	memset(thisTransaction->kahroba.last4_digits_of_pan, 0, sizeof(thisTransaction->kahroba.last4_digits_of_pan));
	strncpy(thisTransaction->kahroba.last4_digits_of_pan, last4_digits_of_pan, sizeof(thisTransaction->kahroba.last4_digits_of_pan) - 1);
}
char* transaction_kahroba_get_last4_digits_of_pan(Transaction* thisTransaction) {
	if (transaction_is_kahroba(thisTransaction)) {
		return thisTransaction->kahroba.last4_digits_of_pan;
	}
	return NULL;
}
void transaction_kahroba_set_application_lable(Transaction* thisTransaction, char* application_lable) {
	if (!thisTransaction || !application_lable || string_length(application_lable) <= 0) {
		return;
	}
	memset(thisTransaction->kahroba.application_lable, 0, sizeof(thisTransaction->kahroba.application_lable));
	strncpy(thisTransaction->kahroba.application_lable, application_lable, sizeof(thisTransaction->kahroba.application_lable) - 1);
}
char* transaction_kahroba_get_application_lable(Transaction* thisTransaction) {
	if (transaction_is_kahroba(thisTransaction)) {
		return thisTransaction->kahroba.application_lable;
	}
	return NULL;
}
int transaction_add_field55(Transaction* thisTransaction, char* field55) {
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
bool transaction_is_kahroba(Transaction* thisTransaction) {
	return
		(strlen(thisTransaction->kahroba.application_cryptogram) > 0)
		&&
		(strlen(thisTransaction->kahroba.application_id) > 0)
		&&
		(strlen(thisTransaction->kahroba.random_number) > 0);

}
bool transaction_kahroba_get_pin_requirement(Transaction* thisTransaction) {
	return thisTransaction ? thisTransaction->kahroba.pin_requirement : false;
}
void transaction_kahroba_set_pin_requirement(Transaction* thisTransaction, bool pin_requirement) {
	thisTransaction ? (thisTransaction->kahroba.pin_requirement = pin_requirement) : NULL;
}
int transaction_set_reference_number(Transaction* thisTransaction, char* inputReferenceNumber) {
	if (thisTransaction == NULL) {
		return -1;
	}
	if (inputReferenceNumber == NULL) {
		return -2;
	}
	if (string_length(inputReferenceNumber) <= 0) {
		return -3;
	}
	memset(thisTransaction->reference_number, 0, sizeof(thisTransaction->reference_number));
	string_copy(thisTransaction->reference_number, ARRAY_LENGTH(thisTransaction->reference_number), inputReferenceNumber);
	return 0;
}
//================================================================================================================================
static void transaction_debug_iso_message_type(Transaction* thisTransaction) {
}
static void transaction_debug_message_type_id(Transaction* thisTransaction) {
}
static void transaction_debug_process_code(Transaction* thisTransaction) {
}
static void transaction_debug_track2(Transaction* thisTransaction) {
}
static void transaction_debug_encrypted_pin1(Transaction* thisTransaction) {
}
static void transaction_debug_merchant_id(Transaction* thisTransaction) {
}
static void transaction_debug_terminal_id(Transaction* thisTransaction) {
}
static void transaction_debug_amount(Transaction* thisTransaction) {
}
static void transaction_debug_reference_number(Transaction* thisTransaction) {
}
static void transaction_debug_trace_number(Transaction* thisTransaction) {
}
static void transaction_debug_solar_date_time(Transaction* thisTransaction) {
}
static void transaction_debug_gregorian_date_time(Transaction* thisTransaction) {
}
static void transaction_debug_action_code(Transaction* thisTransaction) {
}
static void transaction_debug_communication_error(Transaction* thisTransaction) {
}
static void transaction_debug_field46(Transaction* thisTransaction) {
}
static void transaction_debug_field48(Transaction* thisTransaction) {
}
static void transaction_debug_field55(Transaction* thisTransaction) {
}

void transaction_debug(Transaction* thisTransaction) {
	if (thisTransaction == NULL) {
		return;
	}
	transaction_debug_iso_message_type(thisTransaction);
	transaction_debug_message_type_id(thisTransaction);
	transaction_debug_process_code(thisTransaction);
	transaction_debug_track2(thisTransaction);
	transaction_debug_encrypted_pin1(thisTransaction);
	transaction_debug_merchant_id(thisTransaction);
	transaction_debug_terminal_id(thisTransaction);
	transaction_debug_amount(thisTransaction);
	transaction_debug_reference_number(thisTransaction);
	transaction_debug_trace_number(thisTransaction);
	transaction_debug_solar_date_time(thisTransaction);
	transaction_debug_gregorian_date_time(thisTransaction);
	transaction_debug_action_code(thisTransaction);
	transaction_debug_communication_error(thisTransaction);
	transaction_debug_field46(thisTransaction);
	transaction_debug_field48(thisTransaction);
	transaction_debug_field55(thisTransaction);
}
unsigned char transaction_is_equal_financial_to_verify(Transaction* transaction1, Transaction* transaction2) {
	return (
		//(transaction1->cIsoMsgType == transaction1->cIsoMsgType)
		//&&
		(transaction1->message_type_id == transaction1->message_type_id)
		&&
		(transaction1->process_code == transaction1->process_code)
		&&
		(transaction1->trace_number == transaction1->trace_number)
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
bool transaction_save_in_last_transaction_file(Transaction* thisTransaction) {
	bool b_res = false;
	//=========================================================================================================
	switch (thisTransaction->c_iso_msg_type) {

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

	file_management_delete_file_by_name(FILE_NAME_OF_LAST_TRANSACTION);
	LOG_MARK(LOG_MOD_TXN);
	screen_icon_set(SCREEN_ICON_LOCK, SCREEN_ICON_DISABLE);//danger


	switch (thisTransaction->c_iso_msg_type) {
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
		file_management* fileManagement = NULL;
		fileManagement = file_management_open_file(FILE_NAME_OF_LAST_TRANSACTION);
		LOG_MARK(LOG_MOD_TXN);
		if (fileManagement == NULL) {
			LOG_MARK(LOG_MOD_TXN);
			fileManagement = file_management_create_file(FILE_NAME_OF_LAST_TRANSACTION);
			LOG_MARK(LOG_MOD_TXN);
		}
		if (fileManagement) {
			LOG_MARK(LOG_MOD_TXN);
			if (file_management_save_transaction_object_without_password(fileManagement, thisTransaction)) {
				LOG_MARK(LOG_MOD_TXN);
				file_management_close_file(fileManagement);
				LOG_MARK(LOG_MOD_TXN);
				b_res = true;
			}
		}
		else {
			LOG_MARK(LOG_MOD_TXN);
			b_res = false;
		}
	}
	LOG_DBG(LOG_MOD_TXN, "bRes: %s", string_boolalpha(b_res));
	return b_res;
}
void transaction_set_ok_last_transaction(void) {
	file_management_delete_file_by_name(FILE_NAME_OF_LAST_TRANSACTION);
	screen_icon_set(SCREEN_ICON_LOCK, SCREEN_ICON_DISABLE);
	terminalConfig.reserved[9] = 0x00;
	terminal_config_save_file();
}
int transaction_send(Transaction* transaction, int is_established_network) {
	int b_res = true;
	int Counter = 0;
	LOG_MARK(LOG_MOD_TXN);

	//v2.2.30-PF990624
	//common_EncryptPin(pTranInfo);
	if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
		LOG_MARK(LOG_MOD_TXN);
		common_encrypt_pin(transaction);
	}
	else {
		LOG_MARK(LOG_MOD_TXN);
		if (strlen(customer_magnetic_card_ciphered_text_pin1) > 0) {
			LOG_MARK(LOG_MOD_TXN);
			strcpy(transaction->encrypted_pin1, customer_magnetic_card_ciphered_text_pin1);
		}
		else {
			LOG_MARK(LOG_MOD_TXN);
			common_encrypt_pin(transaction);
		}
	}
	LOG_MARK(LOG_MOD_TXN);
	//=============================================================================================================================
	transaction_debug(transaction);
	//=============================================================================================================================
	LOG_MARK(LOG_MOD_TXN);
	//=============================================================================================================================
FirstLine:
	if (is_established_network == false) {
		LOG_MARK(LOG_MOD_TXN);
		m_force_disconnect = true;
		is_established_network = net_connect();

	}
	LOG_MARK(LOG_MOD_TXN);
	//common_EncryptPin(pTranInfo);
	if (is_established_network == true) {
		LOG_MARK(LOG_MOD_TXN);

		if (net_send(transaction)) {
			LOG_DBG(LOG_MOD_TXN, "11");
			b_res = true;
			switch (transaction->c_iso_msg_type) {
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
			if (transaction->communication_error == COMM_ERR_SENDINGFAILED && Counter == 0) {
				LOG_MARK(LOG_MOD_TXN);
				is_established_network = false;
				Counter++;
				m_force_disconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (transaction->communication_error == 0) {
				LOG_MARK(LOG_MOD_TXN);
				if (transaction->actionCode < 0) {//danger
					LOG_MARK(LOG_MOD_TXN);
					transaction->communication_error = COMM_ERR_BADFORMAT;
				}
			}
			m_force_disconnect = true;
			net_disconnect();
		}
	}
	else {
		LOG_MARK(LOG_MOD_TXN);
		transaction->communication_error = COMM_ERR_NOSERVER;
	}
	//---------------------------------------------------------------------------------------------------------
	if (_CharityIndex > 0 && _CharityParentIndex > 0) {
		LOG_MARK(LOG_MOD_TXN);
	}
	//---------------------------------------------------------------------------------------------------------
	LOG_MARK(LOG_MOD_TXN);
	transaction_save_in_last_transaction_file(transaction);
	//---------------------------------------------------------------------------------------------------------
	switch (transaction->c_iso_msg_type) {
}
	LOG_DBG(LOG_MOD_TXN, "24, bRes: %hhd", b_res);
	return b_res;
}



bool transaction_has_communication_error(Transaction* thisTransaction) {
	switch (thisTransaction->communication_error) {
	case 0:
		return false;
	default:
		return true;
	}
}
bool transaction_is_successful(Transaction* thisTransaction) {
	//=========================================================================================================
	LOG_DBG(LOG_MOD_CUSTOMER, "thisTransaction->cIsoMsgType: %hhd", thisTransaction->c_iso_msg_type);

	switch (transaction_has_communication_error(thisTransaction)) {
	case true:
		LOG_MARK(LOG_MOD_TXN);
		return false;
	case false:
		LOG_MARK(LOG_MOD_TXN);
		break;
	}
	//=========================================================================================================
	bool reversed_status;
		switch (thisTransaction->c_iso_msg_type) {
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
		reversed_status = true;
		break;

	default:
		LOG_MARK(LOG_MOD_TXN);
		reversed_status = false;
		break;
	}
	//=========================================================================================================
	switch (reversed_status) {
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
Transaction* transaction_get_date_time(Transaction* thisTransaction) {
	if (!thisTransaction) {
		return NULL;
	}
	terminal_get_date_time(&thisTransaction->gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&thisTransaction->solarDateTime, &thisTransaction->gregorianDateTime);
	return thisTransaction;
}
int transaction_get_action_code(Transaction* thisTransaction) {
	return thisTransaction->actionCode;
}
void transaction_set_action_code(Transaction* thisTransaction, int actionCode) {
	 thisTransaction->actionCode = actionCode;
}
unsigned char transaction_get_iso_message_type(Transaction* thisTransaction) {
	return thisTransaction->c_iso_msg_type;
}
void transaction_set_iso_message_type(Transaction* thisTransaction, char iso_message_type) {
	thisTransaction->c_iso_msg_type = iso_message_type;
}
char* transaction_get_card_number(Transaction* thisTransaction, char* outputCardNumber) {
	int n_eq_index;
	char deleimnator_character;
	switch (thisTransaction->c_iso_msg_type) {
	case isoSale:
	case isoSale:
	case isoSale:
		deleimnator_character = 'D';
		break;
	default:
		deleimnator_character = '=';
		break;

	}
	
	char* lpEq = strchr(thisTransaction->track2, deleimnator_character);
	if (lpEq) {
		n_eq_index = lpEq - thisTransaction->track2;
	}
	else {
		n_eq_index = 19;
	}
	strncpy(outputCardNumber, thisTransaction->track2, n_eq_index);
	outputCardNumber[n_eq_index] = '\0';
	return outputCardNumber;
}

bool transaction_confirmation_of_financial_send_with_cahnge(const Transaction* inputFinancialTransaction, bool b_connect, bool b_change_connection) {
	bool b_ret = false;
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
		int battery_check = 0;
		if (deviceModel == DEVICE_MODEL_S910_COLOR) {
			b_change_connection = false;
			b_connect = true;
		}
		battery_check = pal_system_battery_level();
		if (battery_check < 2) {
			b_connect = true;
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		break;
	}

	if (b_connect) {

		m_force_disconnect = true;
	}

	memset(&confirmationOfInputFinancialTransaction, NULL, sizeof(Transaction));
	memcpy(&confirmationOfInputFinancialTransaction, inputFinancialTransaction, sizeof(Transaction));


	switch (inputFinancialTransaction->c_iso_msg_type) {
	//case isoNormalCharge:
	//	confirmationOfInputFinancialTransaction.cIsoMsgType = isoVerifyCharge;
	//	break;

	default:
		confirmationOfInputFinancialTransaction.c_iso_msg_type = isoVerify;
		break;
	}
	confirmationOfInputFinancialTransaction.actionCode = -1;
	confirmationOfInputFinancialTransaction.communication_error = COMM_ERR_SUCCESSFUL;

	// Check Verify Date: if it's the next day just delete it
	terminal_get_date_time(&dt);
	//dateTime_convertDateToString(&dt, szDateCurrent);
	//dateTime_convertDateToString(&confirmationOfInputFinancialTransaction.gregorianDateTime, szDateTran);
	//if (strncmp(szDateCurrent, szDateTran, 8) != 0) {
	//	// return true so that the verify file will be deleted
	//	return true;
	//}
	if (confirmationOfInputFinancialTransaction.gregorianDateTime.day != dt.day) {
		transaction_set_ok_last_transaction();
		return true;
	}

	if (b_connect == true) {
		if (!net_preconnect(b_change_connection)) {
			m_force_disconnect = true;
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
		if (!net_connect()) {
			m_force_disconnect = true;
			net_disconnect();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
	}
	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->c_iso_msg_type == isoSale) {
		confirmationOfInputFinancialTransaction.process_code = 500000;
	}
	if (terminalConfig.reserved[10] && inputFinancialTransaction->c_iso_msg_type == isoSalewID) {
		confirmationOfInputFinancialTransaction.process_code = 500000;
	}
	if (0) {}

	net_send_in_background(&confirmationOfInputFinancialTransaction);


	///////////////////////////
	//tran_info.ActionCode = 80; //test
	///////////////////////////

	if (transaction_is_successful(&confirmationOfInputFinancialTransaction)) {
		b_ret = true;
	}
	if (b_connect == true) {
		net_disconnect();
		net_post_disconnect();
	}
	return b_ret;
}
bool transaction_correction_of_financial_send_with_cahnge(const Transaction* inputFinancialTransaction, bool b_connect, bool b_change_connection) {
	bool b_ret = false;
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
		int battery_check = 0;
		if (deviceModel == DEVICE_MODEL_S910_COLOR) {
			b_change_connection = false;
			b_connect = true;
		}
		battery_check = pal_system_battery_level();
		if (battery_check < 2) {
			b_connect = true;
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
	if (b_connect) {
		m_force_disconnect = true;
	}

	//--------------------------------------------------------------------------------------------------------
	memset(&correctionOfInputFinancialTransaction, NULL, sizeof(Transaction));
	memcpy(&correctionOfInputFinancialTransaction, inputFinancialTransaction, sizeof(Transaction));
	//--------------------------------------------------------------------------------------------------------
	switch (inputFinancialTransaction->c_iso_msg_type) {
		//case isoNormalCharge:
		//	correctionOfInputFinancialTransaction.cIsoMsgType = isoReversalCharge;
		//	break;

	default:
		correctionOfInputFinancialTransaction.c_iso_msg_type = isoReversal;
		break;
	}
	//--------------------------------------------------------------------------------------------------------
	correctionOfInputFinancialTransaction.actionCode = -1;
	correctionOfInputFinancialTransaction.communication_error = COMM_ERR_SUCCESSFUL;
	//========================================================================================================
	DateTime currentDateTime = { 0 };
	// Check reverse Date: if it's the next day just delete it
	terminal_get_date_time(&currentDateTime);
	if (correctionOfInputFinancialTransaction.gregorianDateTime.day != currentDateTime.day) {
		transaction_set_ok_last_transaction();
		return true;
	}
	//--------------------------------------------------------------------------------------------------------
	if (b_connect) {
		if (!net_preconnect(b_change_connection)) {
			m_force_disconnect = true;
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
		if (!net_connect()) {
			m_force_disconnect = true;
			net_disconnect();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
	}

	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->c_iso_msg_type == isoSale)
		correctionOfInputFinancialTransaction.process_code = 500000;

	if (terminalConfig.reserved[10] && inputFinancialTransaction->c_iso_msg_type == isoSalewID)
		correctionOfInputFinancialTransaction.process_code = 500000;
	//--------------------------------------------------------------------------------------------------------
	net_send(&correctionOfInputFinancialTransaction);
	//--------------------------------------------------------------------------------------------------------
	if (transaction_is_successful(&correctionOfInputFinancialTransaction)) {
		b_ret = true;
	}
	//--------------------------------------------------------------------------------------------------------
	if (b_connect) {
		net_disconnect();
		net_post_disconnect();
	}
	//--------------------------------------------------------------------------------------------------------
	return b_ret;
}
bool transaction_confirmation_of_financial_send(const Transaction* inputFinancialTransaction, bool b_connect, bool b_change_connection) {

	bool b_ret = false;
	Transaction confirmationOfInputFinancialTransaction;
	DateTime dt;
	char sz_date_tran[9];
	char sz_date_current[9];
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		int battery_check = 0;
		if (deviceModel == DEVICE_MODEL_S910_COLOR) {
			b_change_connection = false;
			b_connect = true;
		}
		battery_check = pal_system_battery_level();
		if (battery_check < 2) {
			b_connect = true;
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		break;
	}

	if (b_connect) {
		m_force_disconnect = true;
	}

	memset(&confirmationOfInputFinancialTransaction, 0, sizeof(Transaction));
	memcpy(&confirmationOfInputFinancialTransaction, inputFinancialTransaction, sizeof(Transaction));


	switch (inputFinancialTransaction->c_iso_msg_type) {
		//case isoNormalCharge:
		//	confirmationOfInputFinancialTransaction.cIsoMsgType = isoVerifyCharge;
		//	break;
	case isoSale:
		confirmationOfInputFinancialTransaction.c_iso_msg_type = isoSale;
		break;

	case isoSale:
		confirmationOfInputFinancialTransaction.c_iso_msg_type = isoSale;
		break;
	case isoSale:
		confirmationOfInputFinancialTransaction.c_iso_msg_type = isoSale;
		break;

	default:
		confirmationOfInputFinancialTransaction.c_iso_msg_type = isoVerify;
		break;
	}
	confirmationOfInputFinancialTransaction.actionCode = -1;
	confirmationOfInputFinancialTransaction.communication_error = COMM_ERR_SUCCESSFUL;
	//=================================================================================================================
	
	//=================================================================================================================
	// Check Verify Date: if it's the next day just delete it
	terminal_get_date_time(&dt);
	date_time_convert_date_to_string(&dt, sz_date_current);
	date_time_convert_date_to_string(&confirmationOfInputFinancialTransaction.gregorianDateTime, sz_date_tran);


	//if (strncmp(szDateCurrent, szDateTran, 8) != 0) {
	//	// return true so that the verify file will be deleted
	//	return true;
	//}

	if (b_connect == true) {
		if (!net_preconnect(b_change_connection)) {
			m_force_disconnect = true;
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
		if (!net_connect()) {
			m_force_disconnect = true;
			net_disconnect();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
	}
	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->c_iso_msg_type == isoSale) {
		confirmationOfInputFinancialTransaction.process_code = 500000;
	}
	if (terminalConfig.reserved[10] && inputFinancialTransaction->c_iso_msg_type == isoSalewID) {
		confirmationOfInputFinancialTransaction.process_code = 500000;
	}
	if (0) {}

	net_send_in_background(&confirmationOfInputFinancialTransaction);


	///////////////////////////
	//tran_info.ActionCode = 80; //test
	///////////////////////////

	if (transaction_is_successful(&confirmationOfInputFinancialTransaction)) {
		b_ret = true;
	}
	if (b_connect == true) {
		net_disconnect();
		net_post_disconnect();
	}
	return b_ret;
}
bool transaction_correction_of_financial_send(const Transaction* inputFinancialTransaction, bool b_connect, bool b_change_connection) {
	bool b_ret = false;	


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
		int battery_check = 0;
		if (deviceModel == DEVICE_MODEL_S910_COLOR) {
			b_change_connection = false;
			b_connect = true;
		}
		battery_check = pal_system_battery_level();
		if (battery_check < 2) {
			b_connect = true;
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
	if (b_connect) {
		m_force_disconnect = true;
	}

	//--------------------------------------------------------------------------------------------------------
	memset(&correctionOfInputFinancialTransaction, 0, sizeof(Transaction));
	memcpy(&correctionOfInputFinancialTransaction, inputFinancialTransaction, sizeof(Transaction));
	//--------------------------------------------------------------------------------------------------------
	switch (inputFinancialTransaction->c_iso_msg_type) {
	//case isoNormalCharge:
	//	correctionOfInputFinancialTransaction.cIsoMsgType = isoReversalCharge;
	//	break;

	case isoSale:
		correctionOfInputFinancialTransaction.c_iso_msg_type = isoSale;
		break;

	case isoSale:
		correctionOfInputFinancialTransaction.c_iso_msg_type = isoSale;
		break;

	case isoSale:
		correctionOfInputFinancialTransaction.c_iso_msg_type = isoSale;
		break;
	
	case isoSale:
	default:
		correctionOfInputFinancialTransaction.c_iso_msg_type = isoReversal;
		break;
	}
	//--------------------------------------------------------------------------------------------------------
	correctionOfInputFinancialTransaction.actionCode = -1;
	correctionOfInputFinancialTransaction.communication_error = COMM_ERR_SUCCESSFUL;
	//--------------------------------------------------------------------------------------------------------
	if (b_connect) {
		if (!net_preconnect(b_change_connection)) {
			m_force_disconnect = true;
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
		if (!net_connect()) {
			m_force_disconnect = true;
			net_disconnect();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			return false;
		}
	}
	//--------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x02 && inputFinancialTransaction->c_iso_msg_type == isoSale)
		correctionOfInputFinancialTransaction.process_code = 500000;

	if (terminalConfig.reserved[10] && inputFinancialTransaction->c_iso_msg_type == isoSalewID)
		correctionOfInputFinancialTransaction.process_code = 500000;
	//--------------------------------------------------------------------------------------------------------
	net_send(&correctionOfInputFinancialTransaction);
	//--------------------------------------------------------------------------------------------------------
	if (transaction_is_successful(&correctionOfInputFinancialTransaction)) {
		b_ret = true;
	}
	//--------------------------------------------------------------------------------------------------------
	if (b_connect) {
		net_disconnect();
		net_post_disconnect();
	}
	//--------------------------------------------------------------------------------------------------------
	return b_ret;
}
//=================================================================================================================================
bool transaction_should_be_send_confirmation_of_transaction(Transaction* thisTransaction) {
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
bool transaction_should_be_send_correction_of_transaction(Transaction* thisTransaction) {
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
bool transaction_should_it_be_reversed(Transaction* thisTransaction) {
	//=====================================================================================================================
	switch (thisTransaction->c_iso_msg_type) {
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
	switch (thisTransaction->communication_error) {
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
Transaction* transaction_get_last_transaction(Transaction* outputTransaction) {
	file_management* file;
	Transaction transaction;

	char sz_terminal_id[8 + 1];
	char sz_merchant_id[15 + 1];

	if (!ui_get_merchant_id_and_terminal_id_from_user(sz_terminal_id, sz_merchant_id, 0x00)) {
		return NULL;
	}

	file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(sz_terminal_id));
	if (file == NULL) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return NULL;
	}

	if (!file_management_seek_in_file(file, 0, FILE_SEEK_FROM_END)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		file_management_close_file(file);
		return NULL;
	}

	if (pv_merchant_receive_transaction2(file, &transaction, 0, 0)) {
		//if (merchant_ShowLastTransactionSummary(&transaction)) {
		//reciept_paper_printTransactionAgain(transaction);
		////uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, NULL, TR("گزارش", "Merchant Reportsuccsess"));


		// outputTransaction = transaction;
		//memcpy(outputTransaction, &transaction, sizeof(Transaction));

		//}
	}
	else {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
	}
	file_management_close_file(file);

	memcpy(outputTransaction, &transaction, sizeof(Transaction));
	return outputTransaction;
}
bool transaction_is_financial_type(Transaction* transaction) {
	switch (transaction->c_iso_msg_type) {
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
int transaction_read_from_the_end_of_file(Transaction* outputTransaction, char* inputFileName) {
	file_management* fileManagement = (file_management*)NULL;
	int raed_bytes = 0;
	if (!(fileManagement = file_management_open_file(inputFileName))) {
		memset(outputTransaction, 0, sizeof(Transaction));
		return -1;
	}
	if (!file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END)) {
		memset(outputTransaction, 0, sizeof(Transaction));
		file_management_close_file(fileManagement);
		return 0;
	}
	//===========================================================================================================================================
	if (fileManagement) {
		if (!file_management_seek_in_file(fileManagement, file_management_get_offset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, sizeof(Transaction)), FILE_SEEK_FROM_CURRENT)) {
			return 0;
		}
		 raed_bytes= file_management_read_from_file(fileManagement, outputTransaction, sizeof(Transaction));
	}
	//===========================================================================================================================================
	if (raed_bytes != sizeof(Transaction)) {
		memset(outputTransaction, 0, sizeof(outputTransaction));
	}
	file_management_close_file(fileManagement);
	return raed_bytes;
}
//===============================================================================================================================================
Transaction* transaction_hide_encrypted_pin1(Transaction* outputTransaction, Transaction* inputTransaction) {
	if (!outputTransaction) {
		return (Transaction*)NULL;
	}
	if (!inputTransaction) {
		return (Transaction*)NULL;
	}
	transaction_reset(outputTransaction);
	memcpy(outputTransaction, inputTransaction, sizeof(Transaction));
	memset(outputTransaction->encrypted_pin1, 0, sizeof(outputTransaction->encrypted_pin1));
	strcpy(outputTransaction->encrypted_pin1, "xxxxxxxxxxxxxxxx");
	return outputTransaction;
}
int transaction_write_at_the_end_of_file(Transaction* inputTransaction,const char* inputFileName) {
	file_management* fileManagement = (file_management*)NULL;
	int written_bytes = 0;
	fileManagement = file_management_open_file((char*)inputFileName);
	if (!fileManagement) {
		fileManagement = file_management_create_file((char*)inputFileName);
	}
	if (fileManagement) {
		file_management_seek_in_file(fileManagement, 0, FILE_SEEK_FROM_END);
		Transaction transaction = { 0 };
		transaction_hide_encrypted_pin1(&transaction, inputTransaction);
		written_bytes = file_management_write_in_file(fileManagement, &transaction, sizeof(Transaction));
	}
	file_management_close_file(fileManagement);
	return written_bytes;
}
//===============================================================================================================================================


//===============================================================================================================================================
void transaction_send_confirmation_before_reciept(Transaction* transaction) {
	switch (terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status) {
	case true:
	{
		switch (transaction->c_iso_msg_type) {
		case isoSale:
		case isoSale:
		case isoSalewID:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
			terminal_confirmation_of_financial_send(transaction);
			break;
		case isoNormalCharge:
			break;
		}
	}
	break;
	case false:
	{
		switch (transaction->c_iso_msg_type) {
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
void transaction_send_confirmation_after_reciept(Transaction* transaction) {
	switch (terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status) {
	case true:
	{
		switch (transaction->c_iso_msg_type) {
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
		switch (transaction->c_iso_msg_type) {
		case isoSale:
		case isoSale:
		case isoSalewID:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoNormalCharge:
			LOG_MARK(LOG_MOD_CUSTOMER);
			terminal_confirmation_of_financial_send(transaction);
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
	out_rec->stan        = (uint32_t)legacy->trace_number;
	out_rec->action_code = (int32_t)legacy->actionCode;
	out_rec->comm_error  = (int32_t)legacy->communication_error;
	out_rec->shift_id    = (int16_t)legacy->n_shift;
	out_rec->reversed    = legacy->b_is_reversal;
	if (legacy->b_is_reversal) out_rec->status = TX_STATUS_REVERSED;
	else if (legacy->actionCode == 0) out_rec->status = TX_STATUS_APPROVED;
	else if (legacy->communication_error != 0) out_rec->status = TX_STATUS_COMM_ERROR;
	else out_rec->status = TX_STATUS_DECLINED;
	strncpy(out_rec->terminal_id,    legacy->terminalId,      TX_REC_TERMINAL_ID_LEN);
	strncpy(out_rec->merchant_id,    legacy->merchantId,      TX_REC_MERCHANT_ID_LEN);
	strncpy(out_rec->amount,         legacy->amount,          TX_REC_AMOUNT_LEN);
	strncpy(out_rec->balance,        legacy->balance,         TX_REC_BALANCE_LEN);
	strncpy(out_rec->rrn,            legacy->reference_number, TX_REC_RRN_LEN);
	strncpy(out_rec->auth_code,      legacy->sz_aut_id_res,      TX_REC_AUTH_CODE_LEN);
	strncpy(out_rec->bill_id,        legacy->billId,          TX_REC_BILL_ID_LEN);
	strncpy(out_rec->pay_id,         legacy->payId,           TX_REC_PAY_ID_LEN);
	strncpy(out_rec->sale_id,        legacy->saleId,          TX_REC_SALE_ID_LEN);
	strncpy(out_rec->voucher_serial, legacy->serial_code,      TX_REC_VOUCHER_SERIAL_LEN);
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
	out_legacy->trace_number        = (int)rec->stan;
	out_legacy->actionCode         = (int)rec->action_code;
	out_legacy->communication_error = (int)rec->comm_error;
	out_legacy->n_shift             = (short)rec->shift_id;
	out_legacy->b_is_reversal        = rec->reversed;
	strncpy(out_legacy->terminalId,      rec->terminal_id,    MAXIMUM_NUMBER_OF_TERMINAL_ID);
	strncpy(out_legacy->merchantId,      rec->merchant_id,    MAXIMUM_NUMBER_OF_MERCHANT_ID);
	strncpy(out_legacy->amount,          rec->amount,         MAXIMUM_NUMBER_OF_AMOUNT);
	strncpy(out_legacy->balance,         rec->balance,        MAXIMUM_NUMBER_OF_AMOUNT);
	strncpy(out_legacy->reference_number, rec->rrn,            MAXIMUM_NUMBER_OF_REFERENCE_NUMBER);
	strncpy(out_legacy->sz_aut_id_res,      rec->auth_code,      6u);
	strncpy(out_legacy->billId,          rec->bill_id,        MAXIMUM_NUMBER_OF_BIIL_ID);
	strncpy(out_legacy->payId,           rec->pay_id,         MAXIMUM_NUMBER_OF_PAY_ID);
	strncpy(out_legacy->saleId,          rec->sale_id,        MAXIMUM_NUMBER_OF_SALE_ID);
	strncpy(out_legacy->serial_code,      rec->voucher_serial, MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE);
}

/* Financial amount & bill validation helpers */
#define MAX_LEN 20

void common_convert_amount2_string(unsigned long amount, char* sz_text) {
    char sz_temp[30] = {0};
    int n_temp_index = 28;
    sz_temp[n_temp_index] = '0';
    do {
        sz_temp[n_temp_index] = (amount % 10) + '0';
        n_temp_index--;
        amount /= 10;
	} while (amount);
    strcpy(sz_text, sz_temp + n_temp_index + 1);
}
void common_convert_string2_amount(char* sz_text, unsigned long* pAmount) {
    *pAmount = 0;
    while(*sz_text) {
        *pAmount *= 10;
        *pAmount += *sz_text - '0';
        ++sz_text;
    }
}
void common_thousands_group(char* szInput, char* szOutput) {
	int n_index = strlen(szInput) % 3;
	strcpy(szOutput, "");
	while (1) {
		if (n_index) {
			strncat(szOutput, szInput, n_index);
			szInput += n_index;
			if (*szInput == '\0') {
				break;
			}
			strcat(szOutput, ",");
			szOutput += n_index + 1;
		}
		n_index = 3;
	}
}
void common_add_amounts(const char* inputAmount1, const char* inputAmount2, char* output) {
	int i;
	int n_last_ten = 0;
	char amount1[12 + 1];
	char amount2[12 + 1];
	int len1 = strlen(inputAmount1);
	int len2 = strlen(inputAmount2);

	strcpy(amount1, "000000000000");
	strcpy(amount2, "000000000000");

	strncpy(amount1 + (strlen(amount1) - len1), inputAmount1, len1);
	strncpy(amount2 + (strlen(amount2) - len2), inputAmount2, len2);

	for (i = 0; i < 12; i++) {
		int n_t = (amount1[11 - i] - '0') + (amount2[11 - i] - '0') + n_last_ten;
		output[11 - i] = n_t%10 + '0';
		n_last_ten = n_t/10;
	}
	output[12] = '\0';

}
void common_add_amounts_report(const char* amt1, const char* amt2, char* output) {
	int i, n_last_ten = 0;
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
		int n_t = (tmp1[MAX_LEN - 1 - i] - '0') + (tmp2[MAX_LEN - 1 - i] - '0') + n_last_ten;
		output[MAX_LEN - 1 - i] = n_t % 10 + '0';
		n_last_ten = n_t / 10;
	}
	output[MAX_LEN + 1] = '\0';
}
bool common_check_bill_id(char* Bbuffer) {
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
bool common_check_bill_amount(char* bufferID, char* bufferAmount) {
	char fullbill[34] = { 0 };
	char buffer_amount_trim[17] = { 0 };
	int i;
	int j = 1;
	int Sum = 0;

	strcpy(buffer_amount_trim, bufferAmount);
	common_trim_left(buffer_amount_trim, '0');
	strcat(fullbill, bufferID);
	strcat(fullbill, buffer_amount_trim);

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
	for (i = strlen(fullbill) - 2; i >= 0; i--) {
		j++;
		if (j > 7) j = 2; {
			Sum += (fullbill[i] - 48)* j;
		}
	}
	Sum = Sum % 11;
	if (Sum == 1 || Sum == 0) {
		Sum = 0;
	}
	else {
		Sum = 11 - Sum;
	}
	if (Sum != fullbill[strlen(fullbill) - 1] - 48) {
		return false;
	}
	return true;
}
bool common_check_bill_id_new(char* Bbuffer) {
	char sz_tmp[128] = { 0 };
	char sz_digit[128] = { 0 };
	int n_check_digit = 0;
	int i = 0, nCoef = 0;
	int d_calc = 0;

	if (strlen(Bbuffer) == 0)
	{
		return false;
	}

	if ((sz_tmp[0] = Bbuffer[strlen(Bbuffer) - 1]) == 0x00)
	{
		return false;
	}

	n_check_digit = atoi(sz_tmp);
	memcpy(sz_digit, Bbuffer, strlen(Bbuffer) - 1);
	d_calc = 0;
	for (i = strlen(sz_digit) - 1, nCoef = 2; i >= 0; --i, ++nCoef)
	{
		d_calc += (sz_digit[i] - 0x30) * nCoef;
		if (nCoef == 7)
			nCoef = 1;
	}

	d_calc = d_calc % 11;
	d_calc = (d_calc < 2) ? 0 : 11 - d_calc;

	if (d_calc != n_check_digit)
	{
		return false;
	}
	return true;
}
bool common_check_bill_amount_new(char* bufferID, char* bufferAmount) {
	char lpsz_sub[128], * pTemp, szMain[256];

	strcpy(lpsz_sub, bufferID);
	pTemp = lpsz_sub;
	while (*pTemp == '0')
		pTemp++;
	strcpy(szMain, pTemp);

	strcpy(lpsz_sub, bufferAmount);

	pTemp = lpsz_sub;
	while (*pTemp == '0')
		pTemp++;

	strcat(szMain, pTemp);
	if (common_check_bill_id_new(szMain))
	{
		return true;
	}

	return false;
}
bool common_check_national_code(const char* p) {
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
int common_get_res_value(int n_process_code) {
	switch (n_process_code) {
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

int common_generate_random_number(int floor, int ceil, DateTime transactionDateTime) {
	int system_time = (int)(transactionDateTime.year + transactionDateTime.month + transactionDateTime.day + transactionDateTime.hour + transactionDateTime.minutes + transactionDateTime.seconds);
	srand((unsigned int)system_time);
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


bool transaction_save_to_default_file(Transaction *thisTransaction, const char *filename) {
    file_management *fileManagement = NULL;
    bool b_res = false;
    if (!thisTransaction || !filename) return false;
    fileManagement = file_management_open_file(filename);
    if (fileManagement == NULL) {
        fileManagement = file_management_create_file(filename);
    }
    if (fileManagement) {
        if (file_management_save_transaction_object_without_password(fileManagement, thisTransaction)) {
            file_management_close_file(fileManagement);
            b_res = true;
        } else {
            file_management_close_file(fileManagement);
        }
    }
    return b_res;
}

