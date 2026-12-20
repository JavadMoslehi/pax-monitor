#include "app/i18n/text.h"
#include "app/protocol/messaging.h"
#include "hal/net/hal_net.h"
#include "app/i18n/language.h"
#include <stddef.h>

const char* msg_get_error_message2(int n_error_code) {
	switch (n_error_code) {
	case 0:
	case -1:
		return NULL;
	case 1:
		return TXT(TRANSACTION_CANCELED);
	case 19:
	case 40:
	case 90:
	case 34:
	case 43:
	case 63:
		//return "Tran Error Unsucessfull Operation";
		return TXT(UNKNOWN_TRANSACTION_ERROR);
	case 3:
		return TXT(INVALID_MERCHANT);
	case 5:
		return TXT(CARD_OR_HOST_ERROR);
	case 38:
		return TXT(CARD_BLOCKED);
	case 12:
		return TXT(INVALID_AMOUNT);
	case 23:
	case 30:
	case 58:
	case 61:
	case 65:
	case 31:
	case 62:
		return TXT(INVALID_TRANSACTION);
	case 14:
		return TXT(INVALID_CARD_NUMBER);
	case 15:
	case 39:
	case 41:
	case 42:
	case 52:
	case 53:
	case 54:
	case 56:
	case 33:
		return TXT(INVALID_CARD);
	case 55:
		return TXT(INCORRECT_CARD_PIN);
	case 51:
		return TXT(INSUFFICIENT_BALANCE);
	case 48:
		return TXT(BILL_ALREADY_PAID);
	case 44:
		return TXT(INVALID_BILL_OR_PAYMENT_ID);
	case 13:
		return TXT(AMOUNT_OUT_OF_RANGE);
	case 75:
		return TXT(CARD_PIN_BLOCKED);
	case 7:
		return TXT(INVALID_TERMINAL_ID);
	case 8:
		return TXT(INVALID_MERCHANT_ID);
	case 9:
		return TXT(INVALID_SERIAL_NUMBER);
	case 10:
		return TXT(INVALID_ORIGINAL_REFERENCE);
	case 64:
		return TXT(UNSUPPORTED_TRANSACTION);
	case 2:
		return TXT(DUPLICATE_REFUND);
	case 57:
		return TXT(INVALID_ORIGINAL_AMOUNT);
	case 11:
		return TXT(CARD_NOT_ALLOWED_ON_THIS_TERMINAL);
	case 18:
		return TXT(REFUND_PERIOD_EXPIRED);
	case 25:
	case 72:
		return TXT(INVALID_TERMINAL_ID_2);
	case 59:
		return TXT(FUEL_LIMIT_EXCEEDED);
	case 73:
		return TXT(SHARING_CONFIGURATION_NOT_FOUND);
	case 74:
		return TXT(INVALID_FUEL_CODE);
	case 80:
		return TXT(NO_RESPONSE_FROM_SWITCH);
	case 91:
		return TXT(NO_RESPONSE_FROM_CARD_ISSUER);
	}
	return TXT(UNKNOWN_TRANSACTION_ERROR);
}
void msg_get_error_message(int n_error_code, const char** pMsg1, const char** pMsg2, const char** pMsg3) {
	const char* n_message1 = NULL;
	const char* nMessage2 = NULL;
	const char* nMessage3 = NULL;
	switch (n_error_code) {
	case 1:
		nMessage2 = TXT(DECLINED_BY_ISSUER);
		break;
	case 3:
		nMessage2 = TXT(INVALID_MERCHANT);
		break;
	case 5:
		nMessage2 = TXT(TRANSACTION_DECLINED);
		break;
	case 6:
		nMessage2 = TXT(TRANSACTION_ERROR);
		break;
	case 8:
		nMessage2 = TXT(CARDHOLDER_ACCEPTED);
		break;
	case 9:
		nMessage2 = TXT(REQUEST_PENDING);
		break;
	case 12:
		nMessage2 = TXT(INVALID_TRANSACTION);
		break;
	case 14:
		nMessage2 = TXT(INVALID_CARD_NUMBER_2);
		break;
	case 15:
		nMessage2 = TXT(INVALID_ISSUER);
		break;
	case 16:
		nMessage2 = TXT(TRANSACTION_ACCEPTED);
		break;
	case 19:
		nMessage2 = TXT(RESEND_TRANSACTION);
		break;
	case 23:
		nMessage2 = TXT(INVALID_FEE);
		break;
	case 24:
		nMessage2 = TXT(INVALID_INSTALLMENTS);
		break;
	case 26:
		nMessage2 = TXT(PERIOD_CREDIT_TOO_LOW);
		break;
	case 27:
		nMessage2 = TXT(INCOMPLETE_PLAN_DETAILS);
		break;
	case 28:
		nMessage2 = TXT(NO_ACTIVE_PLAN);
		break;
	case 29:
		nMessage2 = TXT(PLAN_CREDIT_TOO_LOW);
		break;
	case 30:
		nMessage2 = TXT(INVALID_MESSAGE_FORMAT);
		break;
	case 31:
		nMessage2 = TXT(BANK_NOT_SUPPORTED);
		break;
	case 33:
	case 54:
		nMessage2 = TXT(CARD_EXPIRED);
		break;
	case 35:
		nMessage2 = TXT(TOO_MANY_INSTALLMENTS);
		break;
	case 34:
		nMessage2 = TXT(SUSPECTED_CARD);
		break;
	case 59:
		nMessage2 = TXT(SUSPECTED_CARD);
		break;
	case 60:
		nMessage2 = TXT(AMOUNT_EXCEEDS_MAXIMUM);
		break;
	case 36:
	case 62:
		nMessage2 = TXT(CARD_RESTRICTED);
		break;
	case 38:
	case 75:
		nMessage2 = TXT(TOO_MANY_INCORRECT_PINS);
		break;
	case 39:
		nMessage2 = TXT(NO_CREDIT_ACCOUNT);
		break;
	case 40:
		nMessage2 = TXT(UNSUPPORTED_OPERATION);
		break;
	case 41:
		nMessage2 = TXT(CARD_REPORTED_LOST);
		break;
	case 42:
		nMessage2 = TXT(NO_UNIVERSAL_ACCOUNT);
		break;
	case 43:
		nMessage2 = TXT(CARD_REPORTED_STOLEN);
		break;
	case 44:
		nMessage2 = TXT(AMOUNT_BELOW_MINIMUM);
		break;
	case 45:
		nMessage2 = TXT(CARD_UPDATE_REQUIRED);
		break;
	case 46:
		nMessage2 = TXT(CARD_CREDIT_UNAVAILABLE);
		break;
	case 47:
		nMessage2 = TXT(NO_ACTIVE_PLAN_2);
		break;
	case 48:
		nMessage2 = TXT(CARD_CREDIT_EXHAUSTED);
		break;
	case 49:
		nMessage2 = TXT(CARD_PERIOD_CREDIT_TOO_LOW);
		break;
	case 50:
		nMessage2 = TXT(PLAN_CREDIT_TOO_LOW_2);
		break;
	case 51:
		nMessage2 = TXT(INSUFFICIENT_BALANCE);
		break;
	case 52:
		nMessage2 = TXT(NO_CURRENT_ACCOUNT);
		break;
	case 53:
		nMessage2 = TXT(NO_SAVINGS_ACCOUNT);
		break;
	case 56:
		nMessage2 = TXT(INVALID_CARD);
		break;
	case 57:
		nMessage2 = TXT(NOT_ALLOWED_FOR_CARDHOLDER);
		break;
	case 58:
		nMessage2 = TXT(NOT_ALLOWED_AT_TERMINAL);
		break;
	case 61:
		nMessage2 = TXT(AMOUNT_OVER_LIMIT);
		break;
	case 63:
		nMessage2 = TXT(SECURITY_CHECK_FAILED);
		break;
	case 65:
		nMessage2 = TXT(TRANSACTION_COUNT_OVER_LIMIT);
		break;
	case 55:
		nMessage2 = TXT(INCORRECT_PIN);
		break;
	case 37:
		nMessage2 = TXT(INVALID_DESTINATION_CARD);
		break;
	case 69:
		nMessage2 = TXT(TERMINAL_NOT_AUTHORIZED);
		break;
	case 70:
		nMessage2 = TXT(MERCHANT_NOT_AUTHORIZED);
		break;
	case 71:
		nMessage2 = TXT(BRANCH_NOT_AUTHORIZED);
		break;
	case 72:
		nMessage2 = TXT(INVALID_TRANSACTION_CODE);
		break;
	case 73:
		nMessage2 = TXT(TRANSACTION_SETUP_ERROR);
		break;
	case 74:
		nMessage2 = TXT(SAME_SOURCE_AND_DESTINATION);
		break;
	case 77:
		nMessage2 = TXT(INVALID_SETTLEMENT_DATE);
		break;
	case 78:
		nMessage2 = TXT(CARD_INACTIVE);
		break;
	case 79:
		nMessage2 = TXT(INVALID_LINKED_ACCOUNT);
		break;
	case 13:
		nMessage2 = TXT(INVALID_REVERSAL_AMOUNT);
		break;
	case 64:
		nMessage2 = TXT(INVALID_TRANSACTION_AMOUNT);
		break;
	case 25:
		nMessage2 = TXT(TRANSACTION_NOT_FOUND);
		break;
	case 91:
		nMessage2 = TXT(ISSUER_OR_SWITCH_UNAVAILABLE);
		break;
	case 92:
		nMessage2 = TXT(NO_ROUTE_FOR_TRANSACTION);
		break;
	case 93:
	case 90:
		nMessage2 = TXT(TRANSACTION_INCOMPLETE);
		break;
	case 94:
		nMessage2 = TXT(DUPLICATE_TRANSACTION);
		break;
	case 96:
		nMessage2 = TXT(SYSTEM_ERROR);
		break;
	case 80:
		nMessage2 = TXT(TRANSACTION_INCOMPLETE_2);
		break;
	case 81:
		nMessage2 = TXT(INSTALLMENT_CREDIT_TOO_LOW);
		break;
	case 82:
		nMessage2 = TXT(PERIOD_CREDIT_TOO_LOW_2);
		break;
	case 83:
		nMessage2 = TXT(INSUFFICIENT_CREDIT);
		break;
	case 84:
		nMessage2 = TXT(DESTINATION_BANK_UNAVAILABLE);
		break;
	case 97:
		nMessage2 = TXT(KEY_CHANGE_IN_PROGRESS);
		break;
	case 17:
		nMessage2 = TXT(CANCELED_BY_USER);
		break;
	case 20:
		nMessage2 = TXT(INVALID_RESPONSE);
		break;
	case 21:
		nMessage2 = TXT(NO_OPERATION_PERFORMED);
		break;
	case 22:
		nMessage2 = TXT(MERCHANT_INTERNAL_ERROR);
		break;
	case 68:
		nMessage2 = TXT(RESPONSE_ARRIVED_LATE);
		break;

	case 2:
	case 4:
	case 7:
	case 67:
	case -1:
		break;
	default:
		nMessage2 = TXT(TRANSACTION_ERROR);
		break;
	}
	if (pMsg1) {
		*pMsg1 = n_message1;
	}
	if (pMsg2) {
		*pMsg2 = nMessage2;
	}
	if (pMsg3) {
		*pMsg3 = nMessage3;
	}
}



void com_get_error_message(int n_error_code, const char** pMsg1, const char** pMsg2, const char** pMsg3){
    const char* n_message1 = NULL;
    const char* nMessage2 = NULL;
    const char* nMessage3 = NULL;
	
	switch (n_error_code) {
	case -1:
		nMessage2 = TXT(INTERNAL_ERROR);
		break;
	case COMM_ERR_BUSY:
		nMessage2 = TXT(LINE_BUSY);
		break;
	case COMM_ERR_NODIALTONE:
		nMessage2 = TXT(NO_DIAL_TONE);
		break;
	case COMM_ERR_NOSERVER:
		//nMessage2 = "Comm Error Noserver";
		//nMessage3 = "Comm Error Noserver";
		nMessage2 = TXT(COULD_NOT_CONNECT_TO_HOST);
		break;
	case COMM_ERR_NOSETTING:
		nMessage2 = TXT(NETWORK_SETTINGS_MISSING);
		break;
	case COMM_ERR_SENDINGFAILED:
		nMessage2 = TXT(MESSAGE_SEND_FAILED);
		break;
		
		
	//// BUGGY
	//case COMM_ERR_RECEIVETIMEOUT:
	//	nMessage2 = "Comm Error Receivetimeout";
	//	break;
	//case COMM_ERR_RECEIVEERROR:
	//	nMessage2 = "Comm Error Receiveerror";
	//	nMessage3 = "Comm Error Receiveerror";
	//	break;





	case COMM_ERR_RECEIVETIMEOUT:
		nMessage2 = TXT(RESPONSE_TIMED_OUT);
		break;
	case COMM_ERR_RECEIVEERROR:
		nMessage2 = TXT(RESPONSE_READ_FAILED);
		break;
	case COMM_ERR_BADFORMAT:
		nMessage2 = TXT(INVALID_RESPONSE_FORMAT);
		break;
	case PPP_ERR_NOCARIER:
		nMessage2 = TXT(MODEM_CARRIER_LOST);
		break;
	case PPP_ERR_CONNECTFAILED:
		nMessage2 = TXT(MODEM_CONNECTION_FAILED);
		break;
	case PPP_ERR_OTHERERROR:
		nMessage2 = TXT(MODEM_CONNECTION_ERROR);
		break;
	case PPP_ERR_NO_CHANNEL:
		nMessage2 = TXT(NO_MODEM_CHANNEL);
		break;
	case PPP_ERR_NO_MODEM:
		nMessage2 = TXT(MODEM_UNAVAILABLE);
		break;
	case PPP_ERR_CANNOT_CONFIGURE:
		nMessage2 = TXT(MODEM_SETUP_FAILED);
		break;
	case PPP_ERR_CANNOT_START:
		nMessage2 = TXT(MODEM_START_FAILED);
		break;
	case PPP_ERR_CANNOT_CONNECT:
		nMessage2 = TXT(COULD_NOT_CONNECT_MODEM);
		break;
	case PPP_ERR_CONNECTION_REFUSED:
		nMessage2 = TXT(MODEM_CONNECTION_REFUSED);
		break;
	case PPP_ERR_HOST_DOWN:
		nMessage2 = TXT(HOST_IS_DOWN);
		break;
	case PPP_ERR_HOST_UNREACHABLE:
		nMessage2 = TXT(HOST_UNREACHABLE);
		break;
	case PPP_ERR_TIMEOUT:
		nMessage2 = TXT(MODEM_TIMED_OUT);
		break;
	case LAN_ERR_NO_CHANNEL:
		nMessage2 = TXT(NO_ETHERNET_CHANNEL);
		break;
	case LAN_ERR_NO_ETHERNET:
		nMessage2 = TXT(ETHERNET_UNAVAILABLE);
		break;
	case LAN_ERR_CANNOT_CONFIGURE:
		nMessage2 = TXT(ETHERNET_SETUP_FAILED);
		break;
	case LAN_ERR_CANNOT_START:
		nMessage2 = TXT(ETHERNET_START_FAILED);
		break;
	case LAN_ERR_CANNOT_CONNECT:
		nMessage2 = TXT(ETHERNET_CONNECT_FAILED);
		break;
	case LAN_ERR_CONNECTION_REFUSED:
		nMessage2 = TXT(ETHERNET_CONNECTION_REFUSED);
		break;
	case LAN_ERR_HOST_DOWN:
		nMessage2 = TXT(HOST_IS_DOWN);
		break;
	case LAN_ERR_HOST_UNREACHABLE:
		nMessage2 = TXT(HOST_UNREACHABLE);
		break;
	case LAN_ERR_TIMEOUT:
		nMessage2 = TXT(ETHERNET_TIMED_OUT);
		break;
	default:
		nMessage2 = TXT(INVALID_RESPONSE_FORMAT);
		break;
	}
    
    if (pMsg1){
        *pMsg1 = n_message1;
    }
    if (pMsg2){
        *pMsg2 = nMessage2;
    }
    if (pMsg3){
        *pMsg3 = nMessage3;
    }
}

void com_show_starting(void) {
    ui_show_connecting();
}



