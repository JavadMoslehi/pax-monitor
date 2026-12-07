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

enum tx_record_limits_e {
    TX_REC_TERMINAL_ID_LEN    = 8,
    TX_REC_MERCHANT_ID_LEN    = 15,
    TX_REC_MASKED_PAN_LEN     = 19,
    TX_REC_AMOUNT_LEN         = 12,
    TX_REC_BALANCE_LEN        = 15,
    TX_REC_RRN_LEN            = 12,
    TX_REC_AUTH_CODE_LEN      = 6,
    TX_REC_RESPONSE_CODE_LEN  = 3,
    TX_REC_BILL_ID_LEN        = 18,
    TX_REC_PAY_ID_LEN         = 18,
    TX_REC_SALE_ID_LEN        = 19,
    TX_REC_VOUCHER_SERIAL_LEN = 19
};

typedef enum tx_op_type_e {
    TX_OP_NONE = 0,
    TX_OP_GET_TERMINAL_INFO,
    TX_OP_GET_TERMINAL_KEYS,
    TX_OP_BALANCE_INQUIRY,
    TX_OP_PURCHASE,
    TX_OP_PURCHASE_CONFIRM,
    TX_OP_PURCHASE_REVERSAL,
    TX_OP_TOPUP,
    TX_OP_TOPUP_CONFIRM,
    TX_OP_TOPUP_REVERSAL,
    TX_OP_VOUCHER,
    TX_OP_VOUCHER_CONFIRM,
    TX_OP_VOUCHER_REVERSAL,
    TX_OP_BILL,
    TX_OP_BILL_CONFIRM,
    TX_OP_BILL_REVERSAL
} tx_op_type_t;

typedef enum tx_status_e {
    TX_STATUS_NEW = 0,
    TX_STATUS_SENT,
    TX_STATUS_APPROVED,
    TX_STATUS_DECLINED,
    TX_STATUS_REVERSED,
    TX_STATUS_COMM_ERROR
} tx_status_t;

typedef struct transaction_record_s {
    tx_op_type_t   op;
    tx_status_t    status;

    uint32_t       stan;
    int32_t        action_code;
    int32_t        comm_error;
    int16_t        shift_id;
    bool           reversed;
    
    
    hps_cstr_field(terminal_id, TX_REC_TERMINAL_ID_LEN);
    hps_cstr_field(merchant_id, TX_REC_MERCHANT_ID_LEN);
    hps_cstr_field(masked_pan, TX_REC_MASKED_PAN_LEN);

    hps_cstr_field(amount, TX_REC_AMOUNT_LEN);
    hps_cstr_field(balance, TX_REC_BALANCE_LEN);

    hps_cstr_field(rrn, TX_REC_RRN_LEN);
    hps_cstr_field(auth_code, TX_REC_AUTH_CODE_LEN);
    hps_cstr_field(response_code, TX_REC_RESPONSE_CODE_LEN);


    hps_cstr_field(bill_id, TX_REC_BILL_ID_LEN);
    hps_cstr_field(pay_id, TX_REC_PAY_ID_LEN);
    hps_cstr_field(sale_id, TX_REC_SALE_ID_LEN);
    hps_cstr_field(voucher_serial, TX_REC_VOUCHER_SERIAL_LEN);

    hps_datetime_t gregorian_dt;
    hps_datetime_t solar_dt;
} transaction_record_t;

void transaction_record_init(transaction_record_t *rec, tx_op_type_t op);
bool transaction_record_is_approved(const transaction_record_t *rec);
void transaction_record_mask_pan(const char *raw_pan, char *out_masked, size_t out_cap);

#ifdef __cplusplus
}
#endif

#endif /* TX_TRANSACTION_RECORD_H */
