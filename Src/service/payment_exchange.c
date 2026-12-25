#include "hps/memory/hps_memory.h"
#include "app/i18n/text.h"
#include "service/transaction_flow.h"
#include "hal/net/hal_exchange_lock.h"
#include "service/payment_exchange.h"
#include "service/payment_switch.h"
#include "app/tx/transaction.h"
#include "app/config/terminal_config.h"
#include "app/ui/app_ui.h"
#include "app/i18n/language.h"
#include "app/log/debug.h"
#include "hal/net/hal_net.h"
#include "hal/ui/hal_display.h"
#include "hps/container/hps_fixed_vec.h"

static unsigned char net_transaction_connection_type(void)
{
    unsigned char type = terminal_config_get_connection_type();

    if (type != CONNECTION_TYPE_GPRS && type != CONNECTION_TYPE_WIFI && hal_net_temporary_dial()) {
        return CONNECTION_TYPE_HDLC;
    }
    return type;
}

static const char* net_transaction_transport(unsigned char type, net_transport_proto proto)
{
    switch (type) {
    case CONNECTION_TYPE_WIFI: return proto == NET_PROTO_SSL ? "wifi/tls" : "wifi/tcp";
    case CONNECTION_TYPE_GPRS: return proto == NET_PROTO_SSL ? "gprs/tls" : "gprs/tcp";
    case CONNECTION_TYPE_LAN:  return proto == NET_PROTO_SSL ? "lan/tls" : "lan/tcp";
    case CONNECTION_TYPE_HDLC: return "hdlc";
    default:                  return NULL;
    }
}

static int net_transaction_write(uint8_t* frame, int length, bool framed,
    net_transport_proto proto)
{
    if (!framed) {
        return mdm_send(frame, length) ? length : -1;
    }
    frame[0] = (uint8_t)((length - 2) >> 8);
    frame[1] = (uint8_t)(length - 2);
    return net_send_raw(g_network_socket, proto, frame, length);
}

static int net_transaction_read(uint8_t* frame, int capacity, bool framed,
    net_transport_proto proto)
{
    unsigned short length = (unsigned short)capacity;

    if (!framed) {
        return mdm_recv(frame, &length) ? (int)length : -1;
    }
    return net_recv_framed(g_network_socket, proto, frame, capacity);
}

static bool net_exchange_transaction(transaction_t* transaction, unsigned char type, bool show_ui, payment_exchange_t *exchange)
{
    hps_vec_storage(frame, uint8_t, 1024) = { 0 };
    hps_byte_buffer_t message;
    const net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
    const char* transport = net_transaction_transport(type, proto);
    const bool framed = type != CONNECTION_TYPE_HDLC;
    const int prefix = framed ? 2 : 0;
    const bool venon_debit = transaction->c_iso_msg_type == isoVenonPurchase;
    const bool trace_frame = !venon_debit && transaction->c_iso_msg_type != isoVenonRegister &&
        transaction->c_iso_msg_type != isoVenonInquiry &&
        transaction->c_iso_msg_type != isoVenonConfirm && transaction->c_iso_msg_type != isoVenonReversal;
    const int capacity = framed ? (int)sizeof(frame) : 512;
    int wire_bytes;
    int payload_bytes;
    int result;

    if (transport == NULL) {
        transaction->result.communication_error = COMM_ERR_NOSETTING;
        return false;
    }
    if (hps_byte_buffer_init(&message, frame + prefix, (size_t)(capacity - prefix)) != HPS_OK ||
        !transaction_flow_encode(exchange, transaction, &message)) {
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
        LOG_WARN(LOG_MOD_NET, "Could not encode transaction: transport=%s", transport);
        return false;
    }

    if (show_ui) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TXT(REQUEST), TXT(SENDING));
    }
    wire_bytes = prefix + (int)hps_byte_buffer_length(&message);
    /* Persist a recoverable 0420 candidate before the first byte can
     * leave. A partial write has an unknown outcome and must not retry. */
    if (venon_debit) {
        transaction->result.communication_error = COMM_ERR_RECEIVEERROR;
        if (terminal_has_pending_transactions() || !transaction_save_in_last_transaction_file(transaction)) {
            transaction->result.communication_error = COMM_ERR_NOSETTING;
            return false;
        }
    }
    result = net_transaction_write(frame, wire_bytes, framed, proto);
    if (transaction->c_iso_msg_type == isoVenonRegister) hps_secure_zero(frame, sizeof(frame));
    if (result != wire_bytes) {
        if (!venon_debit) transaction->result.communication_error = COMM_ERR_SENDINGFAILED;
        LOG_WARN(LOG_MOD_NET, "Transaction write failed: transport=%s expected_bytes=%d sdk_rc=%d",
            transport, wire_bytes, result);
        return false;
    }
    if (trace_frame) payment_switch.trace(transport, false, framed, frame, (size_t)wire_bytes);

    transaction->result.communication_error = COMM_ERR_RECEIVEERROR;
    if (!venon_debit && !transaction_save_in_last_transaction_file(transaction)) {
        LOG_ERR(LOG_MOD_NET, "Pending record write failed stan=%d", (int)transaction->reference.stan);
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    }
    else if (transaction_is_financial_type(transaction) &&
        terminal_config_debug_current() == TERMINAL_DEBUG_DROP_0210) {
        terminal_config_debug_end();
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TXT(PREPARING_REVERSAL));
        transaction->result.communication_error = COMM_ERR_RECEIVETIMEOUT;
        transaction->result.action_code = -1;
        LOG_WARN(LOG_MOD_NET, "TEST 0420: 0200 saved, skipping 0210 read stan=%d",
            (int)transaction->reference.stan);
        /* transaction_exchange closes the unread stream before reconnecting. */
        return false;
#endif
    }

    if (show_ui) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TXT(SERVER_RESPONSE), TXT(RECEIVING));
    }
    wire_bytes = net_transaction_read(frame, capacity, framed, proto);
    if (wire_bytes <= prefix) {
        transaction->result.communication_error = wire_bytes == -13 ?
            COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
        LOG_WARN(LOG_MOD_NET, "Transaction read failed: transport=%s sdk_rc=%d", transport, wire_bytes);
        return false;
    }

    payload_bytes = wire_bytes - prefix;
    if (wire_bytes > capacity ||
        (framed && (payload_bytes > 1000 ||
            payload_bytes != (((int)frame[0] << 8) | (int)frame[1])))) {
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
        LOG_WARN(LOG_MOD_NET, "Invalid transaction frame length: transport=%s wire_bytes=%d",
            transport, wire_bytes);
        return false;
    }
    if (trace_frame) payment_switch.trace(transport, true, framed, frame, (size_t)wire_bytes);

    return transaction_flow_decode(exchange, transaction, frame + prefix, payload_bytes);
}

static int send_foreground(transaction_t* transaction) {
    payment_exchange_t exchange = {0};
    const unsigned char connection_kind = net_transaction_connection_type();
    int n_width = 0;
    int n_height = 0;
    int gif_no;
    bool ret;

    if (net_transaction_transport(connection_kind, NET_PROTO_TCP) == NULL) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(UNKNOWN_CONNECTION_TYPE));
        return false;
    }

    screen_get_size(&n_width, &n_height);
    gif_no = display_gif_start(n_width - 40, n_height + 30, "waitting_green.gif");

    ret = net_exchange_transaction(transaction, connection_kind, true, &exchange);

    if (transaction->c_iso_msg_type != isoVenonRegister) {
        transaction_debug("Transaction after network exchange", transaction);
    }

    display_gif_stop(gif_no);
    return ret;
}

static int send_background(transaction_t* transaction) {
    payment_exchange_t exchange = {0};
    const unsigned char type = net_transaction_connection_type();

    if (net_transaction_transport(type, NET_PROTO_TCP) == NULL) {
        transaction->result.communication_error = COMM_ERR_NOSETTING;
        return false;
    }
    return net_exchange_transaction(transaction, type, false, &exchange);
}


static int send_serialized(transaction_t *transaction, int (*send_fn)(transaction_t *))
{
    const hps_lock_t *lock = hal_exchange_lock();
    int result;

    if (transaction == NULL) return false;
    if (hps_lock_acquire(lock) != HPS_OK) {
        transaction->result.communication_error = COMM_ERR_SENDINGFAILED;
        return false;
    }
    result = send_fn(transaction);
    /* Unlock failure cannot turn an approved payment into a retry. */
    if (hps_lock_release(lock) != HPS_OK) {
        LOG_ERR(LOG_MOD_NET, "Payment exchange unlock failed");
    }
    return result;
}

int net_send(transaction_t *transaction)
{
    return send_serialized(transaction, send_foreground);
}

int net_send_in_background(transaction_t *transaction)
{
    return send_serialized(transaction, send_background);
}
