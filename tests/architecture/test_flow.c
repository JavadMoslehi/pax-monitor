#include <assert.h>
#include "service/transaction_flow.h"
#include "service/payment_exchange.h"
#include "app/tx/transaction.h"
#include "app/terminal/followup_queue.h"
#include "pal/storage/pal_storage.h"
#include "app/tx/transaction_storage.h"

static int connects, closes, pins, writes, silent, visible, fail_write, blocked;
bool m_force_disconnect;
bool followup_allowed(void) { return !blocked; }
int net_connect(void) { ++connects; return true; }
void net_disconnect(void) { ++closes; }
void common_encrypt_pin(transaction_t *tx) { (void)tx; ++pins; }
bool ui_show_dialog(int kind,int n,...) { (void)kind; (void)n; return false; }
int net_send(transaction_t *tx)
{
    ++visible;
    tx->result.communication_error = fail_write ? COMM_ERR_SENDINGFAILED : COMM_ERR_SUCCESSFUL;
    return !fail_write;
}
int net_send_in_background(transaction_t *tx) { (void)tx; ++silent; return true; }
static file_management f;
file_management *file_management_open_file(const char *p) { (void)p; return &f; }
file_management *file_management_create_file(const char *p) { (void)p; return &f; }
void file_management_close_file(file_management *p) { assert(p == &f); }
int transaction_storage_size(void) { return 1; }
int transaction_storage_write_pending(file_management *p,const transaction_t *tx)
{ assert(p == &f && transaction_is_financial_type(tx)); ++writes; return 1; }

bool terminal_has_pending_transactions(void) { return false; }
int main(void)
{
    static const char cases[][3] = {
        {isoSale,isoPurchaseConfirm,isoPurchaseReversal},
        {isoSalewID,isoPurchaseConfirm,isoPurchaseReversal},
        {isoDirectCharge,isoTopupConfirm,isoTopupReversal},
        {isoNormalCharge,isoVoucherConfirm,isoVoucherReversal},
        {isoBillPayment,isoBillConfirm,isoBillReversal}
    };
    static const char other[] = {isoBalanceInquiry,isoBillPaymentInq,isoManagement};
    unsigned i;
    transaction_t tx = {0};
    for (i=0;i<sizeof(cases)/sizeof(cases[0]);++i) {
        tx.c_iso_msg_type = cases[i][0];
        assert(transaction_send(&tx,false));
        assert(transaction_followup_kind(&tx,true) == cases[i][1]);
        assert(transaction_followup_kind(&tx,false) == cases[i][2]);
        tx.result.action_code = 91;
        assert(transaction_should_it_be_reversed(&tx) && !transaction_can_confirm(&tx));
        tx.result.action_code = 0;
        tx.reference.rrn[0] = '1';
        assert(transaction_can_confirm(&tx) && !transaction_should_it_be_reversed(&tx));
        tx.c_iso_msg_type = cases[i][1];
        assert(transaction_send(&tx,true) && !transaction_is_financial_type(&tx));
        tx.c_iso_msg_type = cases[i][2];
        assert(transaction_send(&tx,true) && !transaction_is_financial_type(&tx));
    }
    assert(writes==5 && pins==5 && connects==5 && visible==10 && silent==5);
    blocked = 1;
    tx.c_iso_msg_type = isoSale;
    assert(!transaction_send(&tx,false));
    for (i=0;i<sizeof(other);++i) {
        tx.c_iso_msg_type = other[i];
        assert(transaction_send(&tx,false));
        assert(!transaction_can_confirm(&tx) && !transaction_should_it_be_reversed(&tx));
        assert(transaction_followup_kind(&tx,true)==isoBeg);
    }
    assert(pins==6 && writes==5 && connects==8 && visible==13 && silent==5);
    tx.c_iso_msg_type = isoBeg;
    assert(!transaction_send(&tx,false) && connects==8);
    fail_write = 1;
    tx.c_iso_msg_type = isoManagement;
    assert(!transaction_send(&tx,false) && visible==14);
    tx.c_iso_msg_type = isoSale;
    blocked = 0;
    assert(!transaction_send(&tx,false) && visible==16 && writes==5);
    return 0;
}
