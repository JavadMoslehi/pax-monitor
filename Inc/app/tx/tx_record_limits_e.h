#ifndef APP_TX_TX_RECORD_LIMITS_E_H
#define APP_TX_TX_RECORD_LIMITS_E_H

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

#ifdef __cplusplus
}
#endif

#endif /* APP_TX_TX_RECORD_LIMITS_E_H */
