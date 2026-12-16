#include "app/config/terminal_config.h"
#include "app/tx/transaction_storage.h"
#include "app/terminal/terminal.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/monitor/pal_system.h"
#include "pal/monitor/pal_serial.h"
#include "pal/monitor/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "app/protocol/monitor_ecd_bridge.h"

bool terminal_has_pending_transactions(void) {
	return pal_storage_file_exists_status(FILE_NAME_OF_LAST_TRANSACTION) != -1;
}
//This function must be analyzed for sending reversal(confirmation or correction)
connection_config get_connection_config() {

	connection_config connectionConfig = {0};

	switch (terminal_config_get_connection_type()) {
	case CONNECTION_TYPE_WIFI:
	case CONNECTION_TYPE_GPRS:
	{
		hps_cstr_copy_unbounded(connectionConfig.netSetting.gprs.host_ip, g_terminal_network_settings.gprs.host_ip);
		connectionConfig.netSetting.gprs.host_port = g_terminal_network_settings.gprs.host_port;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		hps_cstr_copy_unbounded(connectionConfig.netSetting.hdlc.telephone_number1, g_terminal_network_settings.hdlc.telephone_number1);
		hps_cstr_copy_unbounded(connectionConfig.netSetting.hdlc.telephone_number2, g_terminal_network_settings.hdlc.telephone_number2);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		hps_cstr_copy_unbounded(connectionConfig.netSetting.lan.host_ip, g_terminal_network_settings.lan.host_ip);
		connectionConfig.netSetting.lan.host_port = g_terminal_network_settings.lan.host_port;
	}
	break;
	default:
		break;
	}
	hps_memcpy(connectionConfig.sale_and_balancetpdu, get_sale_and_balance_tpdu(), sizeof(g_terminal_transaction_settings.tpdu.sale_and_balance));
    connectionConfig.sale_and_balancetpdu[sizeof(g_terminal_transaction_settings.tpdu.sale_and_balance)] = '\0';
	return connectionConfig;
}
void set_connection_config(connection_config connectionConfig) {

	switch (terminal_config_get_connection_type())
	{
	case CONNECTION_TYPE_GPRS:
	case CONNECTION_TYPE_WIFI:
	{
		hps_cstr_copy_unbounded(g_terminal_network_settings.gprs.host_ip, connectionConfig.netSetting.gprs.host_ip);
		g_terminal_network_settings.gprs.host_port = connectionConfig.netSetting.gprs.host_port;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		hps_cstr_copy_unbounded(g_terminal_network_settings.hdlc.telephone_number1, connectionConfig.netSetting.hdlc.telephone_number1);
		hps_cstr_copy_unbounded(g_terminal_network_settings.hdlc.telephone_number2, connectionConfig.netSetting.hdlc.telephone_number2);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		hps_cstr_copy_unbounded(g_terminal_network_settings.lan.host_ip, connectionConfig.netSetting.lan.host_ip);
		g_terminal_network_settings.lan.host_port = connectionConfig.netSetting.lan.host_port;
	}
	break;
	//case CONNECTION_TYPE_WIFI:
	//{
	//	strcpy(g_terminal_network_settings.wifi.localIP, connectionConfig.netSetting.wifi.localIP);
	//	g_terminal_network_settings.wifi.localPort = connectionConfig.netSetting.wifi.localPort;
	//}
	//break;
	default: {}
		   break;
	}
	hps_memcpy(g_terminal_transaction_settings.tpdu.sale_and_balance,
           connectionConfig.sale_and_balancetpdu, sizeof(g_terminal_transaction_settings.tpdu.sale_and_balance));
}



bool terminal_send_the_remaining_transaction(bool allow_connection_change) {
	int n_read;

	connection_config defaultNetSetting = get_connection_config();

	bool b_ret = false;
	file_management* storage_file =(file_management*) NULL;
	transaction_t transaction = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	if (g_device_model == DEVICE_MODEL_S910_COLOR) {
		allow_connection_change = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	storage_file = file_management_open_file(FILE_NAME_OF_LAST_TRANSACTION);
	if (storage_file) {
		n_read = transaction_storage_read(storage_file, &transaction);
		file_management_close_file(storage_file);
		if (n_read == transaction_storage_size()) {
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
            if (transaction_is_financial_type(&transaction) && terminal_config_debug_hold_active() &&
                transaction.result.action_code == 0 &&
                transaction.result.communication_error == COMM_ERR_SUCCESSFUL) {
                LOG_INFO(LOG_MOD_TERMINAL, "TEST 0220: held during customer payment");
                return false;
            }
#endif
            LOG_INFO(LOG_MOD_TERMINAL, "Recovery: type=%d stan=%d action=%d comm=%d",
                     (int)transaction.c_iso_msg_type, (int)transaction.reference.stan,
                     (int)transaction.result.action_code, (int)transaction.result.communication_error);
            if (transaction.result.communication_error != COMM_ERR_SUCCESSFUL)
                transaction.result.action_code = -1;
            if (transaction.result.action_code != 0 && !transaction_should_it_be_reversed(&transaction)) {
                if (transaction.result.communication_error == COMM_ERR_SUCCESSFUL && transaction.result.action_code > 0) {
                    transaction_set_ok_last_transaction();
                    return true;
                }
                LOG_WARN(LOG_MOD_TERMINAL, "Pending record needs review, no automatic reversal");
                return false;
            }
			if (transaction.receipt.is_test==true) {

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
					strcpy(hostIp, g_terminal_network_settings.gprs.hostIP);
					hostport = g_terminal_network_settings.gprs.hostPort;

					strcpy(g_terminal_network_settings.gprs.hostIP, "185.79.63.100");
					g_terminal_network_settings.gprs.hostPort = 17777;
				}
				break;
				case CONNECTION_TYPE_HDLC:
				{
					strcpy(phonenumber1, g_terminal_network_settings.hdlc.telephoneNumber1);
					strcpy(phonenumber2, g_terminal_network_settings.hdlc.telephoneNumber2);

					strcpy(g_terminal_network_settings.hdlc.telephoneNumber1, "23059");
					strcpy(g_terminal_network_settings.hdlc.telephoneNumber1, "23069");
				}
				break;
				case CONNECTION_TYPE_LAN:
				{
					strcpy(hostIp, g_terminal_network_settings.lan.hostIP);
					hostport = g_terminal_network_settings.lan.hostPort;

					strcpy(g_terminal_network_settings.lan.hostIP, "185.79.63.100");
					g_terminal_network_settings.lan.hostPort = 17777;
				}
				break;
				case CONNECTION_TYPE_WIFI:
				{
					strcpy(hostIp, g_terminal_network_settings.wifi.localIP);
					hostport = g_terminal_network_settings.wifi.localPort;

					strcpy(g_terminal_network_settings.wifi.localIP, "185.79.63.100");
					g_terminal_network_settings.wifi.localPort = 17777;
				}
				break;
				default:
					break;
				}*/
				//strcpy(tpdu, g_terminal_transaction_settings.tpdu.saleAndBalance);

				//=====================================================================================================================
				hps_datetime_t current_date_time;
				terminal_get_date_time(&current_date_time);
				//=====================================================================================================================
				switch (transaction.result.action_code) {
				case 0:
					//if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
					//case 8://danger
					//case 16:
					ui_show_dialog_text(DIALOG_SHOW_NO_SLEEP, TR("تایید تراکنش", "Confirming transaction"), TR("در حال انجام", "In progress"), UI_DIALOG_END);
					if (b_ret = transaction_send_confirmation(&transaction, true, allow_connection_change)) {
						transaction_set_ok_last_transaction();
						ui_show_dialog_text(DIALOG_SHOW_NO_SLEEP, TR("تایید تراکنش موفق بود", "Confirmation successful"), TR("تایید تراکنش موفق بود", "Confirmation successful"), UI_DIALOG_END);
					}
					else {
						ui_show_dialog_text(DIALOG_SHOW_SLEEP, TR("تایید تراکنش انجام نشد", "Confirmation failed"), UI_DIALOG_END);
						if (transaction.date_time.gregorian.day != current_date_time.day
							&&
							transaction.date_time.gregorian.hour >= current_date_time.hour) {

							//transaction_setOkLastTransaction();//danger

						}
					}
					if (transaction.receipt.is_test) set_connection_config(defaultNetSetting);
					return b_ret;

				default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
					break;
				}
				//=====================================================================================================================
				switch (transaction.c_iso_msg_type) {
				case isoSale:
					//case (-999):
				case isoBillPayment:
                case isoNormalCharge:
                case isoDirectCharge:
                case isoSalewID:
					//case isoNormalCharge:
					//case isoDirectCharge:
				{
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: %d", (int)(transaction.c_iso_msg_type));
#endif
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش", "Reversing transaction"), TR("در حال انجام", "In progress"));
					if (b_ret = transaction_send_reversal(&transaction, true, allow_connection_change)) {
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
						LOG_WARN(LOG_MOD_TERMINAL, "Reversal pending, keeping original");
					}
					if (transaction.receipt.is_test) set_connection_config(defaultNetSetting);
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
				hps_datetime_t current_date_time;
				terminal_get_date_time(&current_date_time);
				//=====================================================================================================================
				switch (transaction.result.action_code) {
				case 0://if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
					//case 8://danger
					//case 16:
					ui_show_dialog_text(DIALOG_SHOW_NO_SLEEP, TR("تایید تراکنش", "Confirming transaction"), TR("در حال انجام", "In progress"), UI_DIALOG_END);
					if (b_ret = transaction_send_confirmation(&transaction, true, allow_connection_change)) {
						transaction_set_ok_last_transaction();
						ui_show_dialog_text(DIALOG_SHOW_NO_SLEEP, TR("تایید تراکنش موفق بود", "Confirmation successful"), TR("تایید تراکنش موفق بود", "Confirmation successful"), UI_DIALOG_END);
					}
					else {
						ui_show_dialog_text(DIALOG_SHOW_SLEEP, TR("تایید تراکنش انجام نشد", "Confirmation failed"), UI_DIALOG_END);
						if (transaction.date_time.gregorian.day != current_date_time.day
							&&
							transaction.date_time.gregorian.hour >= current_date_time.hour) {

							//transaction_setOkLastTransaction();//danger

						}
					}
					if (transaction.receipt.is_test) set_connection_config(defaultNetSetting);
					return b_ret;

				default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
					break;
				}
				//=====================================================================================================================
				switch (transaction.c_iso_msg_type) {
				case isoSale:
					//case (-999):
				case isoBillPayment:
                case isoNormalCharge:
                case isoDirectCharge:
                case isoSalewID:
					//case isoNormalCharge:
					//case isoDirectCharge:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: %d", (int)(transaction.c_iso_msg_type));
#endif
					ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("برگشت تراکنش", "Reversing transaction"), TR("در حال انجام", "In progress"));
					if (b_ret = transaction_send_reversal(&transaction, true, allow_connection_change)) {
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
						LOG_WARN(LOG_MOD_TERMINAL, "Reversal pending, keeping original");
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
            LOG_ERR(LOG_MOD_TERMINAL, "Pending record read failed: bytes=%d", n_read);
            return false;
		}
	}
	else {
        b_ret = !terminal_has_pending_transactions();
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (transaction.receipt.is_test) set_connection_config(defaultNetSetting);
	return b_ret;
}
void terminal_confirmation_of_financial_send(transaction_t* original_transaction) {
	switch (original_transaction->c_iso_msg_type) {
	case isoNormalCharge:
	case isoBillPayment:
	case isoSale:
	case isoSalewID:
	{
		LOG_MARK(LOG_MOD_CUSTOMER);
		unsigned char i = 0;
		bool result = false;
		ui_show_doing_verify();
		result = transaction_send_confirmation(original_transaction, false, true);
		if (result == false) {
			result = transaction_send_confirmation(original_transaction, false, true);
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
	default:
		break;
	}
}
unsigned char terminal_is_successful_sending_remain_transaction() {
	unsigned char remain_transaction_status = false;
	if (terminal_has_pending_transactions()) {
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
