#include "app/tx/transaction.h"
#include "app/config/terminal_config.h"
#include "app/protocol/iso8583_message_kind.h"
#include <assert.h>

int main(void)
{
    static const int types[] = { isoSale, isoSalewID, isoNormalCharge, isoDirectCharge, isoBillPayment };
    transaction_t tx = {0};
    unsigned i;
    int mode;
    for (i = 0; i < sizeof(types)/sizeof(types[0]); ++i) {
        for (mode = TERMINAL_DEBUG_HOLD_0220; mode <= TERMINAL_DEBUG_DROP_0210; ++mode) {
            terminal_config_set_debug_followup((enum terminal_debug_followup)mode);
            tx.c_iso_msg_type = isoBalanceInquiry;
            assert(!transaction_is_financial_type(&tx));
            tx.c_iso_msg_type = isoManagement;
            assert(!transaction_is_financial_type(&tx));
            tx.c_iso_msg_type = isoBillPaymentInq;
            assert(!transaction_is_financial_type(&tx));
            tx.c_iso_msg_type = types[i];
            assert(transaction_is_financial_type(&tx));
            terminal_config_debug_begin();
            assert(terminal_config_debug_followup() == TERMINAL_DEBUG_OFF);
            assert((int)terminal_config_debug_current() == mode);
            terminal_config_debug_end();
            terminal_config_debug_begin();
            assert(terminal_config_debug_current() == TERMINAL_DEBUG_OFF);
        }
    }
    return 0;
}
