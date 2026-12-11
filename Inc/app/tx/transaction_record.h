#include "hps/string/hps_fixed_str.h"
#ifndef TX_TRANSACTION_RECORD_H
#define TX_TRANSACTION_RECORD_H

/*
 * transaction_record.h -- Persistent, switch-agnostic Transaction Record.
 *
 * Architectural boundary:
 *   - Stores ONLY non-sensitive persistent fields (masked PAN, STAN, RRN,
 *     AuthCode, Amount, Status, Timestamps).
 *   - Sensitive authorization data (PIN block, full Track2, host keys) belong
 *     strictly to ephemeral per-switch `iso_dto_t` (`Inc/iso8583/iso_dto.h`).
 *   - Standards: Strict ISO C99..C23, zero heap, zero SDK dependency.
 */

#include "hps/base/hps_common.h"
#include "hps/time/hps_datetime.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "app/tx/tx_record_limits_e.h"

#include "app/tx/tx_op_type.h"

#include "app/tx/tx_status.h"

#include "app/tx/tx_rec_terminal_id_text.h"
#include "app/tx/tx_rec_merchant_id_text.h"
#include "app/tx/tx_rec_masked_pan_text.h"
#include "app/tx/tx_rec_amount_text.h"
#include "app/tx/tx_rec_balance_text.h"
#include "app/tx/tx_rec_rrn_text.h"
#include "app/tx/tx_rec_auth_code_text.h"
#include "app/tx/tx_rec_response_code_text.h"
#include "app/tx/tx_rec_bill_id_text.h"
#include "app/tx/tx_rec_pay_id_text.h"
#include "app/tx/tx_rec_sale_id_text.h"
#include "app/tx/tx_rec_voucher_serial_text.h"

#include "app/tx/transaction_record_type.h"

void transaction_record_init(transaction_record_t *rec, tx_op_type_t op);
bool transaction_record_is_approved(const transaction_record_t *rec);
void transaction_record_mask_pan(const char *raw_pan, char *out_masked, size_t out_cap);

#ifdef __cplusplus
}
#endif

#endif /* TX_TRANSACTION_RECORD_H */
