#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_storage.h"
#include "app/tx/transaction.h"
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
#include "app/config/terminal_config.h"
#include "app/protocol/iso8583_message.h"
#include "hps/container/hps_fixed_vec.h"
#endif
#include "hps/string/cstr.h"
#include "pal/monitor/pal_system.h"
#include "hps/memory/hps_memory.h"

//==================================================================================================
int transaction_reset(transaction_t* current_transaction) {
	if (current_transaction == NULL) {
		return -1;
	}
	hps_zero_obj(*current_transaction);
	return 0;
}
int transaction_set_track2(transaction_t* current_transaction, char* track2) {
	if (current_transaction == NULL) {
		return -1;
	}
	if (track2 == NULL) {
		return -2;
	}
	if (string_length(track2) <=0) {
		return -3;
	}
	hps_cstr_copy_unbounded(current_transaction->card.track2, track2);
	return 0;
}
int transaction_set_amount(transaction_t* current_transaction, char* amount) {
	if (current_transaction == NULL) {
		return -1;
	}
	if (amount == NULL) {
		return -2;
	}
	if (string_length(amount) <= 0) {
		return -3;
	}
	string_copy(current_transaction->amount, ARRAY_LENGTH(current_transaction->amount), amount);
	return 0;
}
int transaction_kahroba_set_application_id(transaction_t* current_transaction, char* application_id) {
	if (current_transaction == NULL) {
		return -1;
	}
	if (application_id == NULL) {
		return -2;
	}
	if (string_length(application_id) <= 0) {
		return -3;
	}
	string_concatenate(current_transaction->kahroba.application_id, ARRAY_LENGTH(current_transaction->kahroba.application_id), application_id);
	return 0;
}
void transaction_kahroba_set_bin(transaction_t* current_transaction, uint8_t* bin) {
	if (!current_transaction || !bin || string_length(bin) <= 0) {
		return;
	}
	hps_memset(current_transaction->kahroba.bin, 0, sizeof(current_transaction->kahroba.bin));
	hps_cstr_copy_padded(current_transaction->kahroba.bin, bin, sizeof(current_transaction->kahroba.bin) - 1);
}
uint8_t* transaction_kahroba_get_bin(transaction_t* current_transaction) {
	if (current_transaction) {
		return current_transaction->kahroba.bin;
	}
	return NULL;
}
void transaction_kahroba_set_last4_digits_of_pan(transaction_t* current_transaction, char* last4_digits_of_pan) {
	if (!current_transaction || !last4_digits_of_pan || string_length(last4_digits_of_pan) <= 0) {
		return;
	}
	hps_memset(current_transaction->kahroba.last4_digits_of_pan, 0, sizeof(current_transaction->kahroba.last4_digits_of_pan));
	hps_cstr_copy_padded(current_transaction->kahroba.last4_digits_of_pan, last4_digits_of_pan, sizeof(current_transaction->kahroba.last4_digits_of_pan) - 1);
}
char* transaction_kahroba_get_last4_digits_of_pan(transaction_t* current_transaction) {
	if (transaction_is_kahroba(current_transaction)) {
		return current_transaction->kahroba.last4_digits_of_pan;
	}
	return NULL;
}
void transaction_kahroba_set_application_lable(transaction_t* current_transaction, char* application_lable) {
	if (!current_transaction || !application_lable || string_length(application_lable) <= 0) {
		return;
	}
	hps_memset(current_transaction->kahroba.application_lable, 0, sizeof(current_transaction->kahroba.application_lable));
	hps_cstr_copy_padded(current_transaction->kahroba.application_lable, application_lable, sizeof(current_transaction->kahroba.application_lable) - 1);
}
char* transaction_kahroba_get_application_lable(transaction_t* current_transaction) {
	if (transaction_is_kahroba(current_transaction)) {
		return current_transaction->kahroba.application_lable;
	}
	return NULL;
}
bool transaction_is_kahroba(transaction_t* current_transaction) {
	return
		(hps_cstr_length(current_transaction->kahroba.application_cryptogram) > 0)
		&&
		(hps_cstr_length(current_transaction->kahroba.application_id) > 0)
		&&
		(hps_cstr_length(current_transaction->kahroba.random_number) > 0);

}
bool transaction_kahroba_get_pin_requirement(transaction_t* current_transaction) {
	return current_transaction ? current_transaction->kahroba.pin_requirement : false;
}
void transaction_kahroba_set_pin_requirement(transaction_t* current_transaction, bool pin_requirement) {
	current_transaction ? (current_transaction->kahroba.pin_requirement = pin_requirement) : NULL;
}
int transaction_set_reference_number(transaction_t* current_transaction, char* inputReferenceNumber) {
	if (current_transaction == NULL) {
		return -1;
	}
	if (inputReferenceNumber == NULL) {
		return -2;
	}
	if (string_length(inputReferenceNumber) <= 0) {
		return -3;
	}
	hps_memset(current_transaction->reference.rrn, 0, sizeof(current_transaction->reference.rrn));
	string_copy(current_transaction->reference.rrn, ARRAY_LENGTH(current_transaction->reference.rrn), inputReferenceNumber);
	return 0;
}
//================================================================================================================================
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
bool transaction_save_in_last_transaction_file(transaction_t* current_transaction) {
	bool b_res = false;
	//=========================================================================================================
	switch (current_transaction->c_iso_msg_type) {
    case isoSale:
    case isoSalewID:
    case isoBillPayment:
    case isoNormalCharge:
    case isoDirectCharge:
        break;
    default:
        /* Follow-ups must never overwrite the pending original. */
        return true;
    }

    {
        file_management* storage_file = NULL;
		storage_file = file_management_open_file(FILE_NAME_OF_LAST_TRANSACTION);
		LOG_MARK(LOG_MOD_TXN);
		if (storage_file == NULL) {
			LOG_MARK(LOG_MOD_TXN);
			storage_file = file_management_create_file(FILE_NAME_OF_LAST_TRANSACTION);
			LOG_MARK(LOG_MOD_TXN);
		}
		if (storage_file) {
			LOG_MARK(LOG_MOD_TXN);
			b_res = transaction_storage_write(storage_file, current_transaction) == transaction_storage_size();
			LOG_MARK(LOG_MOD_TXN);
			file_management_close_file(storage_file);
			LOG_MARK(LOG_MOD_TXN);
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
	terminal_config_save_file();
}
static bool transaction_exchange(transaction_t* transaction, int connected, bool bill_inquiry) {
    unsigned int attempt;

    for (attempt = 0; attempt < 2; ++attempt) {
        LOG_TRACE(LOG_MOD_TXN, "Exchange attempt: attempt=%u type=%u",
                  attempt + 1U, (unsigned int)transaction->c_iso_msg_type);
        if (!connected) {
            if (!bill_inquiry) {
                m_force_disconnect = true;
            }
            connected = net_connect();
        }
        if (!connected) {
            m_force_disconnect = true;
            transaction->result.communication_error = COMM_ERR_NOSERVER;
            LOG_ERR(LOG_MOD_TXN, "Exchange failed: switch connection unavailable");
            return false;
        }

        if (net_send(transaction)) {
            if (!bill_inquiry) {
                switch (transaction->c_iso_msg_type) {
                case isoSale:
                case isoSalewID:
                case isoBillPayment:
                case isoNormalCharge:
                case isoDirectCharge:
                    break;
                default:
                    net_disconnect();
                    break;
                }
            }
            return true;
        }

        if (transaction->result.communication_error == COMM_ERR_SENDINGFAILED && attempt == 0) {
            LOG_WARN(LOG_MOD_TXN, "Request send failed, reconnecting for one retry");
            m_force_disconnect = true;
            net_disconnect();
            connected = false;
            continue;
        }
        break;
    }

    if (transaction->result.communication_error == 0 &&
        (bill_inquiry || transaction->result.action_code < 0)) {
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
    }
    LOG_ERR(LOG_MOD_TXN, "Exchange ended with communication_error=%d",
            (int)transaction->result.communication_error);
    m_force_disconnect = true;
    net_disconnect();
    return false;
}

int transaction_send(transaction_t* transaction, int is_established_network) {
    bool sent;

    common_encrypt_pin(transaction);
    if ((transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSalewID) &&
        transaction->card.encrypted_pin[0] && hps_cstr_length(transaction->card.encrypted_pin) != 16u) {
        hps_secure_zero(transaction->card.encrypted_pin, sizeof(transaction->card.encrypted_pin));
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
        transaction->result.action_code = -1;
        LOG_ERR(LOG_MOD_TXN, "Purchase PIN block preparation failed");
        net_disconnect();
        return false;
    }

    transaction_debug("Transaction before exchange", transaction);
    sent = transaction_exchange(transaction, is_established_network, false);
    /* The transport already checkpointed the original after a complete write. */
    if (sent && !transaction_save_in_last_transaction_file(transaction)) {
        LOG_ERR(LOG_MOD_TXN, "Could not persist response stan=%d", (int)transaction->reference.stan);
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
        if (transaction_is_financial_type(transaction)) terminal_config_debug_end();
#endif
    }

    return sent;
}

void transaction_send_bill_inquiry(transaction_t* transaction) {
    /* The inquiry leaves its connection available for the payment step. */
    (void)transaction_exchange(transaction, false, true);
}

bool transaction_has_communication_error(transaction_t* current_transaction) {
	switch (current_transaction->result.communication_error) {
	case 0:
		return false;
	default:
		return true;
	}
}
bool transaction_is_successful(transaction_t* current_transaction) {
	//=========================================================================================================
	LOG_DBG(LOG_MOD_CUSTOMER, "thisTransaction->cIsoMsgType: %hhd", current_transaction->c_iso_msg_type);

	switch (transaction_has_communication_error(current_transaction)) {
	case true:
		LOG_MARK(LOG_MOD_TXN);
		return false;
	case false:
		LOG_MARK(LOG_MOD_TXN);
		break;
	}
	//=========================================================================================================
	bool reversed_status;
		switch (current_transaction->c_iso_msg_type) {
	case isoVerify:
	case isoReversal:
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
		switch (current_transaction->result.action_code) {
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
		switch (current_transaction->result.action_code) {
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
transaction_t* transaction_fill_data_time(transaction_t* self) {
	if (self) {
		terminal_get_date_time(&self->date_time.gregorian);
		date_time_convert_date_from_gregorian_to_persian(&self->date_time.solar, &self->date_time.gregorian);
	}
	return self;
}
transaction_t* transaction_get_date_time(transaction_t* current_transaction) {
	return transaction_fill_data_time(current_transaction);
}
int transaction_get_action_code(transaction_t* current_transaction) {
	return current_transaction->result.action_code;
}
void transaction_set_action_code(transaction_t* current_transaction, int actionCode) {
	 current_transaction->result.action_code = actionCode;
}
unsigned char transaction_get_iso_message_type(transaction_t* current_transaction) {
	return current_transaction->c_iso_msg_type;
}
void transaction_set_iso_message_type(transaction_t* current_transaction, char iso_message_type) {
	current_transaction->c_iso_msg_type = iso_message_type;
}
char* transaction_get_card_number(transaction_t* current_transaction, char* outputCardNumber) {
	int n_eq_index;
	char deleimnator_character;
	switch (current_transaction->c_iso_msg_type) {
	case isoSale:
		deleimnator_character = 'D';
		break;
	default:
		deleimnator_character = '=';
		break;

	}
	
	char* lpEq = hps_cstr_find_char(current_transaction->card.track2, deleimnator_character);
	if (lpEq) {
		n_eq_index = lpEq - current_transaction->card.track2;
	}
	else {
		n_eq_index = 19;
	}
	hps_cstr_copy_padded(outputCardNumber, current_transaction->card.track2, n_eq_index);
	outputCardNumber[n_eq_index] = '\0';
	return outputCardNumber;
}

static char transaction_followup_kind(const transaction_t *source, bool confirmation)
{
    const bool purchase = source->c_iso_msg_type == isoSale || source->c_iso_msg_type == isoSalewID;
    if (confirmation && source->c_iso_msg_type == isoNormalCharge) return isoVoucherConfirm;
    if (confirmation && source->c_iso_msg_type == isoBillPayment) return isoBillConfirm;
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    if (confirmation && source->c_iso_msg_type == isoDirectCharge) return isoTopupConfirm;
#endif
    if (confirmation) return purchase ? isoPurchaseConfirm : isoVerify;
    if (source->c_iso_msg_type == isoBillPayment) return isoBillReversal;
    if (source->c_iso_msg_type == isoNormalCharge) return isoVoucherReversal;
    if (source->c_iso_msg_type == isoDirectCharge) return isoTopupReversal;
    return purchase ? isoPurchaseReversal : isoReversal;
}

static bool transaction_followup_connect(bool allow_connection_change)
{
    if (net_preconnect(allow_connection_change)) {
        if (net_connect()) return true;
        net_disconnect();
    }
    m_force_disconnect = true;
    ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC
        ? TR("خط تلفن در دسترس نیست", "No telephone line")
        : TR("شبکه در دسترس نیست", "Network unavailable"));
    return false;
}

static bool transaction_send_followup(const transaction_t *source, bool connect_first,
                                      bool allow_connection_change, bool confirmation,
                                      bool check_day)
{
    transaction_t request;
    bool exchanged;

    if (!source) return false;
    if (confirmation && (source->c_iso_msg_type == isoBillPayment || source->c_iso_msg_type == isoNormalCharge) &&
        (source->result.communication_error != COMM_ERR_SUCCESSFUL ||
         source->result.action_code != 0 || source->result.reversed ||
         !hps_cstr_has_content(source->reference.rrn))) {
        LOG_WARN(LOG_MOD_TXN, "Financial confirmation skipped: approval or RRN missing");
        return false;
    }
    switch (g_device_model) {
    case DEVICE_MODEL_S910_COLOR:
        allow_connection_change = false;
        connect_first = true;
        break;
    case DEVICE_MODEL_D210_COLOR:
    case DEVICE_MODEL_S910_MONO:
    case DEVICE_MODEL_S90_COLOR:
    case DEVICE_MODEL_S90_MONO:
    case DEVICE_MODEL_S58_COLOR:
    case DEVICE_MODEL_S58_MONO:
        if (pal_system_battery_level() < 2) connect_first = true;
        break;
    default:
        break;
    }

#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    if (!confirmation && source->receipt.is_test)
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال ساخت اصلاحیه", "Preparing reversal"));
#endif
    if (!confirmation) {
        LOG_INFO(LOG_MOD_TXN, "Reversal 0420 function=400 stan=%d type=%d reconnect=%d",
                 (int)source->reference.stan, (int)source->c_iso_msg_type, (int)connect_first);
    }
    if (connect_first) m_force_disconnect = true;
    if (check_day) {
        hps_datetime_t now = { 0 };
        terminal_get_date_time(&now);
        if (source->date_time.gregorian.day != now.day) {
            LOG_WARN(LOG_MOD_TXN, "Follow-up deferred: date changed");
            return false;
        }
    }
#ifndef RELEASE
    /* Compare a fresh TCP connection with socket reuse. Keep PPP up.
     * Only before the first send; never replay an unanswered request. */
    if (confirmation && !connect_first &&
        terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS &&
        !terminal_config_get_ssl_status()) {
        LOG_INFO(LOG_MOD_TXN, "Cellular v8: fresh TCP for confirmation");
        net_disconnect();
        connect_first = true;
        allow_connection_change = false;
    }
#endif
    if (connect_first && !transaction_followup_connect(allow_connection_change)) return false;

    hps_copy_obj(request, *source);
    request.c_iso_msg_type = transaction_followup_kind(source, confirmation);
    request.result.action_code = -1;
    request.result.communication_error = COMM_ERR_SUCCESSFUL;
    if ((g_terminal_options.sales.purchase_mode == TERMINAL_PURCHASE_UP50 && source->c_iso_msg_type == isoSale) ||
        (g_terminal_options.sales.purchase_id_is_national_id && source->c_iso_msg_type == isoSalewID)) {
        request.process_code = 500000;
    }
    exchanged = confirmation ? net_send_in_background(&request) : net_send(&request);
    if (connect_first) {
        net_disconnect();
        net_post_disconnect();
    }
    return exchanged && transaction_is_successful(&request);
}

bool transaction_send_confirmation_with_reconnect(const transaction_t* original_transaction, bool connect_first, bool allow_connection_change) {
    return transaction_send_followup(original_transaction, connect_first, allow_connection_change, true, true);
}

bool transaction_send_reversal_with_reconnect(const transaction_t* original_transaction, bool connect_first, bool allow_connection_change) {
    return transaction_send_followup(original_transaction, connect_first, allow_connection_change, false, true);
}

bool transaction_send_confirmation(const transaction_t* original_transaction, bool connect_first, bool allow_connection_change) {
    return transaction_send_followup(original_transaction, connect_first, allow_connection_change, true, false);
}

bool transaction_send_reversal(const transaction_t* original_transaction, bool connect_first, bool allow_connection_change) {
    return transaction_send_followup(original_transaction, connect_first, allow_connection_change, false, false);
}

bool transaction_should_be_send_confirmation_of_transaction(transaction_t* current_transaction) {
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
bool transaction_should_be_send_correction_of_transaction(transaction_t* current_transaction) {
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
bool transaction_should_it_be_reversed(transaction_t* current_transaction) {
	//=====================================================================================================================
	switch (current_transaction->c_iso_msg_type) {
	case isoBillPayment:
    case isoNormalCharge:
    case isoDirectCharge:
    case isoSale:
	case isoSalewID:
	//case isoSale:
	//case isoNormalCharge:
		break;
	default:
		return false;
	}
	//=====================================================================================================================
	switch (current_transaction->result.communication_error) {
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
	switch (current_transaction->result.action_code) {
	case 91:
		break;
	default:
		return false;
	}
	return true;
}
transaction_t* transaction_get_last_transaction(transaction_t* outputTransaction) {
	file_management* file;
	transaction_t transaction;

	hps_cstr_field(terminal_id_text, 8);
	hps_cstr_field(merchant_id_text, 15);

	if (!ui_get_merchant_id_and_terminal_id_from_user(terminal_id_text, merchant_id_text, 0x00)) {
		return NULL;
	}

	file = file_management_open_file((char *)terminal_config_get_all_transactions_file_name(terminal_id_text));
	if (file == NULL) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
		return NULL;
	}

	if (!file_management_seek_in_file(file, 0, FILE_SEEK_FROM_END)) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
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
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Was not found"), TR("تراکنش", "Transaction"));
	}
	file_management_close_file(file);

	hps_copy_obj(*outputTransaction, transaction);
	return outputTransaction;
}
bool transaction_is_financial_type(transaction_t* transaction) {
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
		return true;

	default:
		return false;
	}
}
//===============================================================================================================================================
int transaction_read_from_the_end_of_file(transaction_t* outputTransaction, char* inputFileName) {
	file_management* storage_file = (file_management*)NULL;
	int raed_bytes = 0;
	if (!(storage_file = file_management_open_file(inputFileName))) {
		hps_memset(outputTransaction, 0, sizeof(transaction_t));
		return -1;
	}
	if (!file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
		hps_memset(outputTransaction, 0, sizeof(transaction_t));
		file_management_close_file(storage_file);
		return 0;
	}
	//===========================================================================================================================================
	if (storage_file) {
		if (!file_management_seek_in_file(storage_file, file_management_get_offset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, transaction_storage_size()), FILE_SEEK_FROM_CURRENT)) {
			file_management_close_file(storage_file);
			return 0;
		}
		raed_bytes = transaction_storage_read(storage_file, outputTransaction);
	}
	//===========================================================================================================================================
	if (raed_bytes != transaction_storage_size()) {
		hps_zero_obj(*outputTransaction);
	}
	file_management_close_file(storage_file);
	return raed_bytes;
}
//===============================================================================================================================================
int transaction_write_at_the_end_of_file(transaction_t* input_transaction,const char* inputFileName) {
	file_management* storage_file = (file_management*)NULL;
	int written_bytes = 0;
	storage_file = file_management_open_file((char*)inputFileName);
	if (!storage_file) {
		storage_file = file_management_create_file((char*)inputFileName);
	}
	if (storage_file) {
		if (file_management_seek_in_file(storage_file, 0, FILE_SEEK_FROM_END)) {
			written_bytes = transaction_storage_write(storage_file, input_transaction);
		}
		file_management_close_file(storage_file);
	}
	return written_bytes;
}
//===============================================================================================================================================


//===============================================================================================================================================
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
void transaction_debug_build_confirmation(const transaction_t *original)
{
    transaction_t request;
    hps_vec_storage(frame, uint8_t, 1024);
    hps_byte_buffer_t message;
    bool ok;
    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال ساخت تاییدیه", "Preparing confirmation"));
    hps_copy_obj(request, *original);
    request.c_iso_msg_type = transaction_followup_kind(original, true);
    request.result.action_code = -1;
    request.result.communication_error = COMM_ERR_SUCCESSFUL;
    ok = hps_byte_buffer_init(&message, frame, sizeof(frame)) == HPS_OK &&
         iso8583_message_pack_message(&message, &request) >= 0 &&
         hps_byte_buffer_length(&message) > 0u;
    LOG_INFO(LOG_MOD_TXN, "TEST 0220: stan=%d packed=%d bytes=%u sent=0",
             (int)original->reference.stan, (int)ok,
             ok ? (unsigned int)hps_byte_buffer_length(&message) : 0u);
    hps_secure_zero(frame, sizeof(frame));
    hps_secure_zero(&request, sizeof(request));
    ui_show_dialog(DIALOG_SHOW_SLEEP, 1, ok ? TR("تاییدیه ساخته و نگه داشته شد", "0220 built and held") :
                                            TR("ساخت تاییدیه ناموفق بود", "0220 build failed"));
}
#endif

static void transaction_confirm_at_receipt_stage(transaction_t *transaction, bool before)
{
    if (!transaction || before != g_terminal_transaction_settings.sending_confirmation_before_paper_recipt_status)
        return;
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    if (terminal_config_debug_hold_active() && transaction_is_financial_type(transaction)) {
        return;
    }
#endif
    switch (transaction->c_iso_msg_type) {
    case isoSale:
    case isoSalewID:
    case isoBillPayment:
    case isoNormalCharge:
        terminal_confirmation_of_financial_send(transaction);
        break;
    default:
        break;
    }
}

void transaction_send_confirmation_before_reciept(transaction_t *transaction)
{
    transaction_confirm_at_receipt_stage(transaction, true);
}

void transaction_send_confirmation_after_reciept(transaction_t *transaction)
{
    transaction_confirm_at_receipt_stage(transaction, false);
}

void transaction_to_record(const transaction_t *legacy, transaction_record_t *out_rec) {
	hps_cstr_field(raw_pan, 23);
	if (!legacy || !out_rec) return;
	transaction_record_init(out_rec, TX_OP_NONE);
	out_rec->stan        = (uint32_t)legacy->reference.stan;
	out_rec->action_code = (int32_t)legacy->result.action_code;
	out_rec->comm_error  = (int32_t)legacy->result.communication_error;
	out_rec->shift_id    = (int16_t)legacy->receipt.shift_number;
	out_rec->reversed    = legacy->result.reversed;
	if (legacy->result.reversed) out_rec->status = TX_STATUS_REVERSED;
	else if (legacy->result.action_code == 0) out_rec->status = TX_STATUS_APPROVED;
	else if (legacy->result.communication_error != 0) out_rec->status = TX_STATUS_COMM_ERROR;
	else out_rec->status = TX_STATUS_DECLINED;
	hps_cstr_copy_padded(out_rec->terminal_id,    legacy->terminal_id,      TX_REC_TERMINAL_ID_LEN);
	hps_cstr_copy_padded(out_rec->merchant_id,    legacy->merchant_id,      TX_REC_MERCHANT_ID_LEN);
	hps_cstr_copy_padded(out_rec->amount,         legacy->amount,          TX_REC_AMOUNT_LEN);
	hps_cstr_copy_padded(out_rec->balance,        legacy->service.balance.available,         TX_REC_BALANCE_LEN);
	hps_cstr_copy_padded(out_rec->rrn,            legacy->reference.rrn, TX_REC_RRN_LEN);
	hps_cstr_copy_padded(out_rec->auth_code,      legacy->result.authorization_code,      TX_REC_AUTH_CODE_LEN);
	hps_cstr_copy_padded(out_rec->bill_id,        legacy->service.bill.bill_id,          TX_REC_BILL_ID_LEN);
	hps_cstr_copy_padded(out_rec->pay_id,         legacy->service.bill.payment_id,           TX_REC_PAY_ID_LEN);
	hps_cstr_copy_padded(out_rec->sale_id,        legacy->service.purchase.sale_id,          TX_REC_SALE_ID_LEN);
	hps_cstr_copy_padded(out_rec->voucher_serial, legacy->service.recharge.voucher_serial,      TX_REC_VOUCHER_SERIAL_LEN);
	hps_zero_obj(raw_pan);
	if (legacy->card.track2[0] != '\0') {
		size_t k = 0u;
		while (k < 19u && legacy->card.track2[k] != '\0' && legacy->card.track2[k] != '=' && legacy->card.track2[k] != 'D' && legacy->card.track2[k] != 'd') {
			raw_pan[k] = legacy->card.track2[k];
			++k;
		}
		raw_pan[k] = '\0';
		transaction_record_mask_pan(raw_pan, out_rec->masked_pan, sizeof(out_rec->masked_pan));
		hps_secure_zero(raw_pan, sizeof(raw_pan));
	}
}

void transaction_from_record(const transaction_record_t *rec, transaction_t *out_legacy) {
	if (!rec || !out_legacy) return;
	transaction_reset(out_legacy);
	out_legacy->reference.stan        = (int)rec->stan;
	out_legacy->result.action_code         = (int)rec->action_code;
	out_legacy->result.communication_error = (int)rec->comm_error;
	out_legacy->receipt.shift_number             = (short)rec->shift_id;
	out_legacy->result.reversed        = rec->reversed;
	hps_cstr_copy_padded(out_legacy->terminal_id,      rec->terminal_id,    MAXIMUM_NUMBER_OF_TERMINAL_ID);
	hps_cstr_copy_padded(out_legacy->merchant_id,      rec->merchant_id,    MAXIMUM_NUMBER_OF_MERCHANT_ID);
	hps_cstr_copy_padded(out_legacy->amount,          rec->amount,         MAXIMUM_NUMBER_OF_AMOUNT);
	hps_cstr_copy_padded(out_legacy->service.balance.available,         rec->balance,        MAXIMUM_NUMBER_OF_AMOUNT);
	hps_cstr_copy_padded(out_legacy->reference.rrn, rec->rrn,            MAXIMUM_NUMBER_OF_REFERENCE_NUMBER);
	hps_cstr_copy_padded(out_legacy->result.authorization_code,      rec->auth_code,      6u);
	hps_cstr_copy_padded(out_legacy->service.bill.bill_id,          rec->bill_id,        MAXIMUM_NUMBER_OF_BIIL_ID);
	hps_cstr_copy_padded(out_legacy->service.bill.payment_id,           rec->pay_id,         MAXIMUM_NUMBER_OF_PAY_ID);
	hps_cstr_copy_padded(out_legacy->service.purchase.sale_id,          rec->sale_id,        MAXIMUM_NUMBER_OF_SALE_ID);
	hps_cstr_copy_padded(out_legacy->service.recharge.voucher_serial,      rec->voucher_serial, MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE);
}

/* Financial amount & bill validation helpers */
#define MAX_LEN 20

void common_convert_amount2_string(unsigned long amount, char* sz_text) {
    hps_cstr_define(sz_temp, 29);
    int n_temp_index = 28;
    sz_temp[n_temp_index] = '0';
    do {
        sz_temp[n_temp_index] = (amount % 10) + '0';
        n_temp_index--;
        amount /= 10;
	} while (amount);
    hps_cstr_copy_unbounded(sz_text, sz_temp + n_temp_index + 1);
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
	int n_index = hps_cstr_length(szInput) % 3;
	hps_cstr_copy_unbounded(szOutput, "");
	while (1) {
		if (n_index) {
			hps_cstr_append_prefix(szOutput, szInput, n_index);
			szInput += n_index;
			if (*szInput == '\0') {
				break;
			}
			hps_cstr_append_unbounded(szOutput, ",");
			szOutput += n_index + 1;
		}
		n_index = 3;
	}
}
void common_add_amounts(const char* inputAmount1, const char* inputAmount2, char* output) {
	int i;
	int n_last_ten = 0;
	hps_cstr_field(amount1, 12);
	hps_cstr_field(amount2, 12);
	int len1 = hps_cstr_length(inputAmount1);
	int len2 = hps_cstr_length(inputAmount2);

	hps_cstr_copy(amount1, sizeof(amount1), "000000000000");
	hps_cstr_copy(amount2, sizeof(amount2), "000000000000");

	hps_cstr_copy_padded(amount1 + (hps_cstr_length(amount1) - len1), inputAmount1, len1);
	hps_cstr_copy_padded(amount2 + (hps_cstr_length(amount2) - len2), inputAmount2, len2);

	for (i = 0; i < 12; i++) {
		int n_t = (amount1[11 - i] - '0') + (amount2[11 - i] - '0') + n_last_ten;
		output[11 - i] = n_t%10 + '0';
		n_last_ten = n_t/10;
	}
	output[12] = '\0';

}
void common_add_amounts_report(const char* amt1, const char* amt2, char* output) {
	int i, n_last_ten = 0;
	hps_cstr_define(tmp1, (MAX_LEN) - 1u);
	hps_cstr_define(tmp2, (MAX_LEN) - 1u);
	int len1 = hps_cstr_length(amt1);
	int len2 = hps_cstr_length(amt2);

	for (i = 0; i < MAX_LEN - len1; i++) {
		tmp1[i] = '0';
	}
	for (i = 0; i < MAX_LEN - len2; i++) {
		tmp2[i] = '0';
	}

	hps_cstr_copy_padded(tmp1 + (MAX_LEN - len1), amt1, len1);
	hps_cstr_copy_padded(tmp2 + (MAX_LEN - len2), amt2, len2);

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
	hps_cstr_define(fullbill, 33);
	hps_cstr_define(buffer_amount_trim, 16);
	int i;
	int j = 1;
	int Sum = 0;

	hps_cstr_copy(buffer_amount_trim, sizeof(buffer_amount_trim), bufferAmount);
	common_trim_left(buffer_amount_trim, '0');
	hps_cstr_append(fullbill, sizeof(fullbill), bufferID);
	hps_cstr_append(fullbill, sizeof(fullbill), buffer_amount_trim);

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
	for (i = hps_cstr_length(fullbill) - 2; i >= 0; i--) {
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
	if (Sum != fullbill[hps_cstr_length(fullbill) - 1] - 48) {
		return false;
	}
	return true;
}
bool common_check_bill_id_new(char* Bbuffer) {
	hps_cstr_define(sz_tmp, 127);
	hps_cstr_define(sz_digit, 127);
	int n_check_digit = 0;
	int i = 0, nCoef = 0;
	int d_calc = 0;

	if (hps_cstr_length(Bbuffer) == 0)
	{
		return false;
	}

	if ((sz_tmp[0] = Bbuffer[hps_cstr_length(Bbuffer) - 1]) == 0x00)
	{
		return false;
	}

	n_check_digit = hps_cstr_to_int(sz_tmp);
	hps_memcpy(sz_digit, Bbuffer, hps_cstr_length(Bbuffer) - 1);
	d_calc = 0;
	for (i = hps_cstr_length(sz_digit) - 1, nCoef = 2; i >= 0; --i, ++nCoef)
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
	hps_cstr_field(lpsz_sub, 127);
	char *pTemp;
	hps_cstr_field(szMain, 255);

	hps_cstr_copy(lpsz_sub, sizeof(lpsz_sub), bufferID);
	pTemp = lpsz_sub;
	while (*pTemp == '0')
		pTemp++;
	hps_cstr_copy_unbounded(szMain, pTemp);

	hps_cstr_copy(lpsz_sub, sizeof(lpsz_sub), bufferAmount);

	pTemp = lpsz_sub;
	while (*pTemp == '0')
		pTemp++;

	hps_cstr_append_unbounded(szMain, pTemp);
	if (common_check_bill_id_new(szMain))
	{
		return true;
	}

	return false;
}
bool common_check_national_code(const char* p) {
	hps_cstr_define_from(buffer, 10, "0000000000");
	int i, reminder, sum = 0;

	if (hps_cstr_length(p) != 10) {
		return false;
	}
	hps_memcpy(buffer + 10 - hps_cstr_length(p), p, hps_cstr_length(p));
	reminder = (buffer[9] - '0');

	for (i = 0; i < 9; i++) {
		sum += (buffer[i] - '0')*(10 - i);
	}

	sum = (sum % 11);

	if (sum < 2 && sum == reminder)
		return true;
	return (sum + reminder == 11);
}
const char*common_get_res_value(int n_process_code) {
	switch (n_process_code) {
	case 0: return TR("خرید", "Purchase");
	case 310000: return TR("موجودی کارت", "Balance inquiry");
	case 170000: return TR("خرید شارژ", "Mobile top-up");
	default: return TR("را بکشید", TR("منو", "Menu")); //for next use
	}
}

int common_generate_random_number(int floor, int ceil, hps_datetime_t transactionDateTime) {
    (void)transactionDateTime;
    if (ceil <= 0) {
        return floor;
    }
    return floor + (int)(pal_system_random_u32() % (unsigned int)ceil);
}

int _CharityIndex = 0;
int _CharityParentIndex = 0;
int _discountIndex = 0;
int _nOriginalAmount = 0;
int _nMerchantAmt = 0;
hps_cstr_define(fixedAmount, 12);
bool fixedOtherAmount = false;


bool transaction_save_to_default_file(transaction_t *current_transaction, const char *filename) {
    file_management *storage_file = NULL;
    bool b_res = false;
    if (!current_transaction || !filename) return false;
    storage_file = file_management_open_file(filename);
    if (storage_file == NULL) {
        storage_file = file_management_create_file(filename);
    }
    if (storage_file) {
        if (transaction_storage_write(storage_file, current_transaction) == transaction_storage_size()) {
            file_management_close_file(storage_file);
            b_res = true;
        } else {
            file_management_close_file(storage_file);
        }
    }
    return b_res;
}

transaction_t transaction_make(char iso_msg_type, int process_code) {
	transaction_t result = HPS_ZERO_INIT_;
	result.c_iso_msg_type= iso_msg_type;
	result.process_code = process_code;
	result.result.action_code = -1;
	result.result.communication_error = COMM_ERR_SUCCESSFUL;
	transaction_fill_data_time(&result);
	return result;
}
