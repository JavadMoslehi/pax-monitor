#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_debug.h"

#ifndef RELEASE

/* Used inside transaction_debug_at, where the original call site is available. */
#define transaction_debug_text(label_, member_, redact_) \
    do { \
        const char *const field_text_ = (const char *)transaction->member_; \
        if (field_text_[0] != '\0') { \
            if (redact_) { \
                debug_log_emit(LOG_LVL_DBG, LOG_MOD_TXN, file, function, line, \
                               "%s <present>", (label_)); \
            } else { \
                hps_cstr_field(display_, 63); \
                size_t index_; \
                for (index_ = 0u; index_ + 1u < sizeof(display_) && \
                     index_ < sizeof(transaction->member_) && field_text_[index_] != '\0'; ++index_) { \
                    const unsigned char ch_ = (unsigned char)field_text_[index_]; \
                    display_[index_] = ch_ >= 32u && ch_ < 127u ? (char)ch_ : '?'; \
                } \
                display_[index_] = '\0'; \
                debug_log_emit(LOG_LVL_DBG, LOG_MOD_TXN, file, function, line, \
                               "%s=%s", (label_), display_); \
            } \
        } \
    } while (0)

static void transaction_debug_date(const char *label, const hps_datetime_t *date,
                                   const char *file, const char *function, long line)
{
    if (date->year != 0u) {
        debug_log_emit(LOG_LVL_DBG, LOG_MOD_TXN, file, function, line,
                       "%s=%04d-%02d-%02d %02d:%02d:%02d", label,
                       (int)date->year, (int)date->month, (int)date->day,
                       (int)date->hour, (int)date->minute, (int)date->second);
    }
}

void transaction_debug_at(const char *label, const transaction_t *transaction,
                          const char *file, const char *function, long line)
{
    if (transaction == NULL) {
        return;
    }
    if (!label || label[0] == '\0') {
        label = "Transaction";
    }

    debug_log_emit(LOG_LVL_DBG, LOG_MOD_TXN, file, function, line,
                   "%s type:%u process:%d stan:%d response_code:%d communication_error:%d reversed:%u",
                   label, (unsigned int)(unsigned char)transaction->c_iso_msg_type,
                   transaction->process_code, transaction->reference.stan,
                   transaction->result.action_code, transaction->result.communication_error,
                   (unsigned int)transaction->result.reversed);
    debug_log_emit(LOG_LVL_DBG, LOG_MOD_TXN, file, function, line,
                   "%s print_type:%d secondary_print:%u test:%u shift:%d picc:%d operator:%d pin_required:%u",
                   label, transaction->receipt.print_type, (unsigned int)transaction->receipt.secondary_print,
                   (unsigned int)transaction->receipt.is_test, (int)transaction->receipt.shift_number,
                   transaction->receipt.picc_status, (int)transaction->service.recharge.operator_type,
                   (unsigned int)transaction->kahroba.pin_requirement);

    transaction_debug_date("gregorian", &transaction->date_time.gregorian, file, function, line);
    transaction_debug_date("solar", &transaction->date_time.solar, file, function, line);

    transaction_debug_text("terminal_id", terminal_id, false);
    transaction_debug_text("merchant_id", merchant_id, false);
    transaction_debug_text("amount", amount, false);
    transaction_debug_text("rrn", reference.rrn, false);
    transaction_debug_text("authorization_code", result.authorization_code, false);
    transaction_debug_text("pos_id", receipt.pos_id, false);
    transaction_debug_text("purchase_id", service.purchase.sale_id, true);
    transaction_debug_text("purchase_quantity", service.purchase.quantity, false);
    transaction_debug_text("purchase_tip", service.purchase.tip, false);
    transaction_debug_text("invoice_number", service.purchase.invoice_number, true);
    transaction_debug_text("customer_id", service.purchase.customer_id, true);
    transaction_debug_text("user_id", service.purchase.user_id, true);
    transaction_debug_text("available_balance", service.balance.available, false);
    transaction_debug_text("withdrawable_balance", service.balance.withdrawable, false);
    transaction_debug_text("ledger_balance", service.balance.ledger, false);
    transaction_debug_text("mobile_number", service.recharge.mobile_number, true);
    transaction_debug_text("voucher_amount", service.recharge.voucher_amount, false);
    transaction_debug_text("voucher_pin", service.recharge.voucher_pin, true);
    transaction_debug_text("voucher_serial", service.recharge.voucher_serial, true);
    transaction_debug_text("bill_id", service.bill.bill_id, true);
    transaction_debug_text("payment_id", service.bill.payment_id, true);
    transaction_debug_text("track2", card.track2, true);
    transaction_debug_text("encrypted_pin", card.encrypted_pin, true);
    transaction_debug_text("kahroba_bin", kahroba.bin, true);
    transaction_debug_text("kahroba_pan_last4", kahroba.last4_digits_of_pan, true);
    transaction_debug_text("kahroba_random_number", kahroba.random_number, true);
    transaction_debug_text("kahroba_application_label", kahroba.application_lable, false);
    transaction_debug_text("kahroba_application_id", kahroba.application_id, false);
    transaction_debug_text("kahroba_application_cryptogram", kahroba.application_cryptogram, true);
}
#undef transaction_debug_text

#endif /* RELEASE */
