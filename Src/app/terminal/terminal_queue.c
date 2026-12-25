#include "app/i18n/text.h"
#include "service/transaction_flow.h"
#include "app/terminal/followup_queue.h"
#include "app/config/terminal_config.h"
#include "app/tx/transaction_storage.h"
#include "app/terminal/terminal.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/device/pal_system.h"
#include "pal/device/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "service/payment_switch.h"

bool terminal_has_pending_transactions(void) {
	return pal_storage_file_exists_status(FILE_NAME_OF_LAST_TRANSACTION) != -1;
}
//This function must be analyzed for sending reversal(confirmation or correction)
connection_config get_connection_config(void) {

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



/* The same decision and retirement rules apply on receipt, failure and
 * restart. Only the delivery policy (queued or immediate) changes. */
static bool dispatch_followup(transaction_t *tx, bool recovering, bool allow_change)
{
    const transaction_profile_t *profile = transaction_profile(tx->c_iso_msg_type);
    const bool confirm = transaction_can_confirm(tx);
    const bool reverse = transaction_should_it_be_reversed(tx);
    /* Venon follow-ups require DE2. The background queue deliberately has
     * no PAN. Keep these on the existing direct / LastTran recovery path. */
    const bool queued = profile && profile->payload != FLOW_VENON &&
                        !tx->receipt.is_test && followup_enabled();
    bool ok;
    if (!profile || profile->role != FLOW_PAYMENT || (!confirm && !reverse)) return false;
    if (queued) {
        ok = followup_store(tx, confirm);
    } else if (confirm) {
        ui_show_doing_verify();
        ok = transaction_send_confirmation(tx, recovering, allow_change);
        if (!ok && !recovering) {
            /* PPP readiness does not validate the previous TCP stream. */
            const bool cellular = terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS;
            if (cellular) net_disconnect();
            ok = transaction_send_confirmation(tx, cellular, !cellular && allow_change);
        }
        if (ok) ui_show_verify_successful();
        else ui_show_verify_not_done();
        if (!recovering) timer_create_delay(500);
    } else {
        /* Preserve the original deferred recovery for non-purchase services. */
        if (!recovering && !profile->reverse_now) return false;
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TXT(REVERSING_TRANSACTION));
        ok = transaction_send_reversal(tx, true, allow_change);
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, ok ?
            TXT(REVERSAL_SUCCESSFUL_2) :
            TXT(REVERSAL_FAILED));
    }
    if (ok) {
        transaction_set_ok_last_transaction();
        return !terminal_has_pending_transactions();
    }
    if (!recovering) {
        timer_set_time_out(&transactionReverseTimer, queued ? (5 SECONDS) : (3 MINUTES));
        timer_start(&transactionReverseTimer);
    }
    return false;
}

bool terminal_send_the_remaining_transaction(bool allow_connection_change)
{
    transaction_t tx = { 0 };
    file_management *file = file_management_open_file(FILE_NAME_OF_LAST_TRANSACTION);
    int bytes;
    bool ok;
    if (!file) return !terminal_has_pending_transactions();
    bytes = transaction_storage_read(file, &tx);
    file_management_close_file(file);
    if (bytes != transaction_storage_size() || !transaction_is_financial_type(&tx)) return false;
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    if (terminal_config_debug_hold_active()) return false;
#endif
    if (tx.result.communication_error == COMM_ERR_SUCCESSFUL && tx.result.action_code > 0 &&
        !transaction_should_it_be_reversed(&tx)) {
        transaction_set_ok_last_transaction();
        return !terminal_has_pending_transactions();
    }
    if (tx.receipt.is_test) {
        const connection_config saved = get_connection_config();
        set_connection_config(get_test_unit_connection_config());
        ok = dispatch_followup(&tx, true, allow_connection_change);
        set_connection_config(saved);
    } else {
        ok = dispatch_followup(&tx, true, allow_connection_change);
    }
    hps_secure_zero(&tx, sizeof(tx));
    return ok;
}

void terminal_confirmation_of_financial_send(transaction_t *tx)
{
    if (transaction_can_confirm(tx)) (void)dispatch_followup(tx, false, true);
}

void terminal_reverse_if_pending(transaction_t *tx)
{
    if (transaction_should_it_be_reversed(tx) && terminal_has_pending_transactions())
        (void)dispatch_followup(tx, false, true);
}

unsigned char terminal_is_successful_sending_remain_transaction() {
	unsigned char remain_transaction_status = false;
	if (terminal_has_pending_transactions()) {
		int i;
		remain_transaction_status = true;
		for (i = 0; i < 3; i++) {
			if (terminal_send_the_remaining_transaction(true)) {
				if (!followup_enabled()) timer_create_delay(500);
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
