#include "service/transaction_flow.h"
#include "app/protocol/iso8583_message_kind.h"
#include "app/tx/transaction.h"

/* Registration supplies the two follow-up roles automatically. The switch
 * provider owns MTI, field encoding, response rules and operation codes. */
static const transaction_profile_t profiles[] = {
    { isoSale, FLOW_PAYMENT, FLOW_PURCHASE, isoPurchaseConfirm, isoPurchaseReversal, false, true },
    { isoSalewID, FLOW_PAYMENT, FLOW_PURCHASE, isoPurchaseConfirm, isoPurchaseReversal, false, true },
    { isoBillPayment, FLOW_PAYMENT, FLOW_BILL, isoBillConfirm, isoBillReversal, true, false },
    { isoNormalCharge, FLOW_PAYMENT, FLOW_VOUCHER, isoVoucherConfirm, isoVoucherReversal, true, false },
    { isoDirectCharge, FLOW_PAYMENT, FLOW_TOPUP, isoTopupConfirm, isoTopupReversal, true, false },
    { isoVenonRegister, FLOW_INQUIRY, FLOW_VENON, 0, 0, false, false },
    { isoVenonInquiry, FLOW_INQUIRY, FLOW_VENON, 0, 0, false, false },
    { isoVenonPurchase, FLOW_PAYMENT, FLOW_VENON, isoVenonConfirm, isoVenonReversal, true, true },
    { isoBalanceInquiry, FLOW_BALANCE, FLOW_NO_DATA, 0, 0, false, false },
    { isoBillPaymentInq, FLOW_INQUIRY, FLOW_NO_DATA, 0, 0, false, false },
    { isoManagement, FLOW_CONFIG, FLOW_NO_DATA, 0, 0, false, false }
};
static const transaction_profile_t confirm_profile = { 0, FLOW_CONFIRM, FLOW_NO_DATA, 0, 0, false, false };
static const transaction_profile_t reverse_profile = { 0, FLOW_REVERSE, FLOW_NO_DATA, 0, 0, false, false };

const transaction_profile_t *transaction_profile(char kind)
{
    size_t i;
    if (kind <= isoBeg || kind >= isoEnd) return NULL;
    for (i = 0; i < sizeof(profiles)/sizeof(profiles[0]); ++i) {
        if (kind == profiles[i].kind) return &profiles[i];
        if (kind == profiles[i].confirmation) return &confirm_profile;
        if (kind == profiles[i].reversal) return &reverse_profile;
    }
    return NULL;
}

bool transaction_is_financial_type(const transaction_t *tx)
{
    const transaction_profile_t *p = tx ? transaction_profile(tx->c_iso_msg_type) : NULL;
    return p && p->role == FLOW_PAYMENT;
}

char transaction_followup_kind(const transaction_t *source, bool confirmation)
{
    const transaction_profile_t *p = source ? transaction_profile(source->c_iso_msg_type) : NULL;
    if (!p || p->role != FLOW_PAYMENT) return isoBeg;
    return confirmation ? p->confirmation : p->reversal;
}

bool transaction_can_confirm(const transaction_t *source)
{
    const transaction_profile_t *p = source ? transaction_profile(source->c_iso_msg_type) : NULL;
    return p && p->role == FLOW_PAYMENT && !source->result.reversed &&
        source->result.communication_error == COMM_ERR_SUCCESSFUL &&
        source->result.action_code == 0 && (!p->require_rrn || source->reference.rrn[0]);
}

bool transaction_should_it_be_reversed(const transaction_t *tx)
{
    if (!transaction_is_financial_type(tx)) return false;
    switch (tx->result.communication_error) {
    case COMM_ERR_SUCCESSFUL: return tx->result.action_code == 91;
    case COMM_ERR_RECEIVEERROR:
    case COMM_ERR_RECEIVETIMEOUT:
    case COMM_ERR_BADFORMAT: return true;
    default: return false;
    }
}

bool transaction_flow_encode(payment_exchange_t *exchange, transaction_t *tx,
                             hps_byte_buffer_t *message)
{
    if (!exchange || !tx || !message) return false;
    if (!transaction_profile(tx->c_iso_msg_type) || payment_switch.pack(exchange, message, tx) < 0 ||
        message->length == 0u || message->length > message->capacity) {
        tx->result.communication_error = COMM_ERR_BADFORMAT;
        tx->result.action_code = -1;
        return false;
    }
    return true;
}

bool transaction_flow_decode(payment_exchange_t *exchange, transaction_t *tx,
                             const uint8_t *payload, int size)
{
    if (!tx) return false;
    tx->result.communication_error = COMM_ERR_SUCCESSFUL;
    if (!exchange || !payload || size <= 0 ||
        payment_switch.unpack(exchange, payload, size, tx) < 0 ||
        !payment_switch.matches(exchange)) {
        tx->result.communication_error = COMM_ERR_BADFORMAT;
        tx->result.action_code = -1;
        return false;
    }
    return true;
}
