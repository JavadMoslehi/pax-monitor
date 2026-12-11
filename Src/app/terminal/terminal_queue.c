#include "app/terminal/terminal.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/monitor/pal_system.h"
#include "pal/monitor/pal_serial.h"
#include "pal/monitor/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "app/protocol/monitor_ecd_bridge.h"

bool terminal_check_is_there_any_transaction_for_sending(void) {
	bool b_ret = (pal_storage_file_exists_status(FILE_NAME_OF_LAST_TRANSACTION) != -1);
	LOG_DBG(LOG_MOD_TERMINAL, "bRet: %s", string_boolalpha(b_ret));
	return b_ret;
}
//This function must be analyzed for sending reversal(confirmation or correction)
bool terminal_send_the_remaining_transaction_with_changes(bool b_change_connection) {
	int n_read;
	bool b_ret = false;
	file_management* fileManagement;
	Transaction transaction;
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		b_change_connection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = file_management_open_file(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		n_read = file_management_read_from_file(fileManagement, &transaction, sizeof(Transaction));
		
		if (n_read == sizeof(Transaction)) {
			//---------------------------------------------------------------------------------------------------------------------
			file_management_close_file(fileManagement);
			//---------------------------------------------------------------------------------------------------------------------
			{
				DateTime dateTime;
				terminal_get_date_time(&dateTime);
				if (transaction.gregorianDateTime.day != dateTime.day) {
					transaction_set_ok_last_transaction();
					return true;
				}
			}
			//=====================================================================================================================
			switch (transaction.actionCode) {
			case 0:
			//case 8://danger
			//case 16:
				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تایید تراکنش", "Confirming transaction"), TR("در حال انجام", "In progress"));
				if (b_ret = transaction_confirmation_of_financial_send(&transaction, true, b_change_connection)) {
					transaction_set_ok_last_transaction();
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تایید تراکنش موفق بود", "Confirmation successful"), TR("تایید تراکنش موفق بود", "Confirmation successful"));
				}
				else {
					//DateTime dt;
					ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("تایید تراکنش انجام نشد", "Confirmation failed"));
					//terminal_getDateTime(&dt);
					//if (transaction.gregorianDateTime.day != dt.day
					//	&&
					//	transaction.gregorianDateTime.hour >= dt.hour) {
					//
					//	transaction_setOkLastTransaction();//danger
					//}
				}
				return b_ret;

			default:
				break;
			}
			//=====================================================================================================================
			switch (transaction.c_iso_msg_type) {
			case isoSale:
			//case (-999):
			case isoSalewID:
			//case isoNormalCharge:
			//case isoDirectCharge:

				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش", "Reversing transaction"), TR("در حال انجام", "In progress"));
				if (b_ret = transaction_correction_of_financial_send(&transaction, true, b_change_connection)) {
					transaction_set_ok_last_transaction();
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش موفق بود", "Reversal successful"), TR("برگشت تراکنش موفق بود", "Reversal successful"));
				}
				else {

					//DateTime dt;
					ui_show_dialog(DIALOG_SHOW_SLEEP, 2, TR("برگشت تراکنش انجام نشد", "Reversal failed"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					//uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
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
				return b_ret;

			default:
				break;
			}
			b_ret = true;
			transaction_set_ok_last_transaction();//danger
		}
		else {
			b_ret = true;
			file_management_close_file(fileManagement);
			transaction_set_ok_last_transaction();//danger
		}
	}
	else {
		b_ret = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	return b_ret;
}

bool terminal_send_the_remaining_transaction_1(bool b_change_connection) {
	int n_read;
	bool b_ret = false;
	file_management* fileManagement =(file_management*) NULL;
	Transaction transaction = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		b_change_connection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = file_management_open_file(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		n_read = file_management_read_from_file(fileManagement, &transaction, sizeof(Transaction));
		file_management_close_file(fileManagement);
		if (n_read == sizeof(Transaction)) {
			//=====================================================================================================================
			DateTime currentDateTime;
			terminal_get_date_time(&currentDateTime);
			//=====================================================================================================================
			switch (transaction.actionCode) {
			case 0://if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
				//case 8://danger
				//case 16:
				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تایید تراکنش", "Confirming transaction"), TR("در حال انجام", "In progress"));
				if (b_ret = transaction_confirmation_of_financial_send(&transaction, true, b_change_connection)) {
					transaction_set_ok_last_transaction();
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تایید تراکنش موفق بود", "Confirmation successful"), TR("تایید تراکنش موفق بود", "Confirmation successful"));
				}
				else {
					ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("تایید تراکنش انجام نشد", "Confirmation failed"));
					if (transaction.gregorianDateTime.day != currentDateTime.day
						&&
						transaction.gregorianDateTime.hour >= currentDateTime.hour) {
						
						//transaction_setOkLastTransaction();//danger

					}
				}
				return b_ret;

			default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
				break;
			}
			//=====================================================================================================================
			switch (transaction.c_iso_msg_type) {
			case isoSale:
				//case (-999):
			case isoSalewID:
			//case isoNormalCharge:
			//case isoDirectCharge:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
				LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: %d", (int)(transaction.c_iso_msg_type));
#endif
				ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش", "Reversing transaction"), TR("در حال انجام", "In progress"));
				if (b_ret = transaction_correction_of_financial_send(&transaction, true, b_change_connection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in if");
#endif
					transaction_set_ok_last_transaction();
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش موفق بود", "Reversal successful"), TR("برگشت تراکنش موفق بود", "Reversal successful"));
				}
				else {
					ui_show_dialog(DIALOG_SHOW_SLEEP, 2, TR("برگشت تراکنش انجام نشد", "Reversal failed"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					//uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in else");
#endif
					if (transaction.gregorianDateTime.day != currentDateTime.day) {
					
						//timer_setTimeOut(&transactionReverseTimer, 30001);
						//timer_start(&transactionReverseTimer);


						transaction_set_ok_last_transaction();
						b_ret = true;
					}
				}
				return b_ret;
			default:
				break;
			}
			b_ret = true;
			transaction_set_ok_last_transaction();//danger
		}
		else {
			b_ret = true;
			transaction_set_ok_last_transaction();//danger
		}
	}
	else {
		b_ret = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	return b_ret;
}

connection_config get_connection_config() {

	connection_config connectionConfig;

	switch (terminal_config_get_connection_type()) {
	case CONNECTION_TYPE_GPRS:
	{
		hps_cstr_copy_unbounded(connectionConfig.netSetting.gprs.host_ip, terminalConfig.netSetting.gprs.host_ip);
		connectionConfig.netSetting.gprs.host_port = terminalConfig.netSetting.gprs.host_port;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		hps_cstr_copy_unbounded(connectionConfig.netSetting.hdlc.telephone_number1, terminalConfig.netSetting.hdlc.telephone_number1);
		hps_cstr_copy_unbounded(connectionConfig.netSetting.hdlc.telephone_number2, terminalConfig.netSetting.hdlc.telephone_number2);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		hps_cstr_copy_unbounded(connectionConfig.netSetting.lan.host_ip, terminalConfig.netSetting.lan.host_ip);
		connectionConfig.netSetting.lan.host_port = terminalConfig.netSetting.lan.host_port;
	}
	break;
	case CONNECTION_TYPE_WIFI:
	{
		hps_cstr_copy_unbounded(connectionConfig.netSetting.wifi.local_ip, terminalConfig.netSetting.wifi.local_ip);
		connectionConfig.netSetting.wifi.localPort = terminalConfig.netSetting.wifi.localPort;
	}
	break;
	default:
		break;
	}
	hps_memcpy(connectionConfig.sale_and_balancetpdu, get_sale_and_balance_tpdu(), sizeof(terminalConfig.transactionSetting.tpdu.sale_and_balance));
    connectionConfig.sale_and_balancetpdu[sizeof(terminalConfig.transactionSetting.tpdu.sale_and_balance)] = '\0';
	return connectionConfig;
}
void set_connection_config(connection_config connectionConfig) {

	switch (terminal_config_get_connection_type())
	{
	case CONNECTION_TYPE_GPRS:
	case CONNECTION_TYPE_WIFI:
	{
		hps_cstr_copy_unbounded(terminalConfig.netSetting.gprs.host_ip, connectionConfig.netSetting.gprs.host_ip);
		terminalConfig.netSetting.gprs.host_port = connectionConfig.netSetting.gprs.host_port;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		hps_cstr_copy_unbounded(terminalConfig.netSetting.hdlc.telephone_number1, connectionConfig.netSetting.hdlc.telephone_number1);
		hps_cstr_copy_unbounded(terminalConfig.netSetting.hdlc.telephone_number2, connectionConfig.netSetting.hdlc.telephone_number2);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		hps_cstr_copy_unbounded(terminalConfig.netSetting.lan.host_ip, connectionConfig.netSetting.lan.host_ip);
		terminalConfig.netSetting.lan.host_port = connectionConfig.netSetting.lan.host_port;
	}
	break;
	//case CONNECTION_TYPE_WIFI:
	//{
	//	strcpy(terminalConfig.netSetting.wifi.localIP, connectionConfig.netSetting.wifi.localIP);
	//	terminalConfig.netSetting.wifi.localPort = connectionConfig.netSetting.wifi.localPort;
	//}
	//break;
	default: {}
		   break;
	}
	hps_memcpy(terminalConfig.transactionSetting.tpdu.sale_and_balance,
           connectionConfig.sale_and_balancetpdu, sizeof(terminalConfig.transactionSetting.tpdu.sale_and_balance));
}



bool terminal_send_the_remaining_transaction(bool b_change_connection) {
	int n_read;

	connection_config defaultNetSetting = get_connection_config();

	bool b_ret = false;
	file_management* fileManagement =(file_management*) NULL;
	Transaction transaction = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		b_change_connection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = file_management_open_file(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		n_read = file_management_read_from_file(fileManagement, &transaction, sizeof(Transaction));
		file_management_close_file(fileManagement);
		if (n_read == sizeof(Transaction)) {
			if (transaction.test_status==true) {

				connection_config testUnitNetSetting;
				//=====================================================================================================================
				// if (confirmationOfInputFinancialTransaction.testStatus == true) {
				extern connection_config get_test_unit_connection_config();
				testUnitNetSetting = get_test_unit_connection_config();
				set_connection_config(testUnitNetSetting);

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

				//=====================================================================================================================
				DateTime currentDateTime;
				terminal_get_date_time(&currentDateTime);
				//=====================================================================================================================
				switch (transaction.actionCode) {
				case 0:
					//if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
					//case 8://danger
					//case 16:
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تایید تراکنش", "Confirming transaction"), TR("در حال انجام", "In progress"));
					if (b_ret = transaction_confirmation_of_financial_send(&transaction, true, b_change_connection)) {
						transaction_set_ok_last_transaction();
						ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تایید تراکنش موفق بود", "Confirmation successful"), TR("تایید تراکنش موفق بود", "Confirmation successful"));
					}
					else {
						ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("تایید تراکنش انجام نشد", "Confirmation failed"));
						if (transaction.gregorianDateTime.day != currentDateTime.day
							&&
							transaction.gregorianDateTime.hour >= currentDateTime.hour) {

							//transaction_setOkLastTransaction();//danger

						}
					}
					set_connection_config(defaultNetSetting);
					return b_ret;

				default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
					break;
				}
				//=====================================================================================================================
				switch (transaction.c_iso_msg_type) {
				case isoSale:
					//case (-999):
				case isoSalewID:
					//case isoNormalCharge:
					//case isoDirectCharge:
				{
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: %d", (int)(transaction.c_iso_msg_type));
#endif
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش", "Reversing transaction"), TR("در حال انجام", "In progress"));
					if (b_ret = transaction_correction_of_financial_send(&transaction, true, b_change_connection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in if");
#endif
						transaction_set_ok_last_transaction();
						ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش موفق بود", "Reversal successful"), TR("برگشت تراکنش موفق بود", "Reversal successful"));
					}
					else {
						ui_show_dialog(DIALOG_SHOW_SLEEP, 2, TR("برگشت تراکنش انجام نشد", "Reversal failed"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
						//uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in else");
#endif
						if (transaction.gregorianDateTime.day != currentDateTime.day) {

							//timer_setTimeOut(&transactionReverseTimer, 30001);
							//timer_start(&transactionReverseTimer);


							transaction_set_ok_last_transaction();
							b_ret = true;
						}
					}
					set_connection_config(defaultNetSetting);
					return b_ret;
				}
				default:
					break;
				}
				b_ret = true;
				transaction_set_ok_last_transaction();//danger
			}
			else {
				//=====================================================================================================================
				DateTime currentDateTime;
				terminal_get_date_time(&currentDateTime);
				//=====================================================================================================================
				switch (transaction.actionCode) {
				case 0://if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
					//case 8://danger
					//case 16:
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تایید تراکنش", "Confirming transaction"), TR("در حال انجام", "In progress"));
					if (b_ret = transaction_confirmation_of_financial_send(&transaction, true, b_change_connection)) {
						transaction_set_ok_last_transaction();
						ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تایید تراکنش موفق بود", "Confirmation successful"), TR("تایید تراکنش موفق بود", "Confirmation successful"));
					}
					else {
						ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("تایید تراکنش انجام نشد", "Confirmation failed"));
						if (transaction.gregorianDateTime.day != currentDateTime.day
							&&
							transaction.gregorianDateTime.hour >= currentDateTime.hour) {

							//transaction_setOkLastTransaction();//danger

						}
					}
					set_connection_config(defaultNetSetting);
					return b_ret;

				default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
					break;
				}
				//=====================================================================================================================
				switch (transaction.c_iso_msg_type) {
				case isoSale:
					//case (-999):
				case isoSalewID:
					//case isoNormalCharge:
					//case isoDirectCharge:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: %d", (int)(transaction.c_iso_msg_type));
#endif
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش", "Reversing transaction"), TR("در حال انجام", "In progress"));
					if (b_ret = transaction_correction_of_financial_send(&transaction, true, b_change_connection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in if");
#endif
						transaction_set_ok_last_transaction();
						ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش موفق بود", "Reversal successful"), TR("برگشت تراکنش موفق بود", "Reversal successful"));
					}
					else {
						ui_show_dialog(DIALOG_SHOW_SLEEP, 2, TR("برگشت تراکنش انجام نشد", "Reversal failed"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
						//uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in else");
#endif
						if (transaction.gregorianDateTime.day != currentDateTime.day) {

							//timer_setTimeOut(&transactionReverseTimer, 30001);
							//timer_start(&transactionReverseTimer);


							transaction_set_ok_last_transaction();
							b_ret = true;
						}
					}
					return b_ret;
				default:
					break;
				}
				b_ret = true;
				transaction_set_ok_last_transaction();//danger
			}
		}
		else {
			b_ret = true;
			transaction_set_ok_last_transaction();//danger
		}
	}
	else {
		b_ret = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	set_connection_config(defaultNetSetting);
	return b_ret;
}
void terminal_confirmation_of_financial_send(Transaction* inputFinancialTransaction) {
	switch (inputFinancialTransaction->c_iso_msg_type) {
	case isoSale:
	case isoSalewID:
	{
		LOG_MARK(LOG_MOD_CUSTOMER);
		unsigned char i = 0;
		bool result = false;
		ui_show_doing_verify();
		result = transaction_confirmation_of_financial_send(inputFinancialTransaction, false, true);
		if (result == false) {
			result = transaction_confirmation_of_financial_send(inputFinancialTransaction, false, true);
			if (result == false) {

				ui_show_verify_not_done();
				timer_set_time_out(&transactionReverseTimer, 3 MINUTES);
				timer_start(&transactionReverseTimer);
			}
			else {
				transaction_set_ok_last_transaction();
				ui_show_verify_successful();
			}
		}
		else {

			transaction_set_ok_last_transaction();
			ui_show_verify_successful();
		}
		timer_create_delay(500);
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
unsigned char terminal_is_successful_sending_remain_transaction() {
	unsigned char remain_transaction_status = false;
	if (terminal_check_is_there_any_transaction_for_sending()) {
		int i;
		remain_transaction_status = true;
		for (i = 0; i < 3; i++) {
			if (terminal_send_the_remaining_transaction(true)) {
				transaction_set_ok_last_transaction();
				timer_create_delay(500);
				remain_transaction_status = false;
				break;
			}
		}
	}
	if (remain_transaction_status == true) {
		return false;
	} else {
		return true;
	}
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
