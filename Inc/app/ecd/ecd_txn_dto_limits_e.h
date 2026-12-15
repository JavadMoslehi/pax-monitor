#ifndef APP_ECD_ECD_TXN_DTO_LIMITS_E_H
#define APP_ECD_ECD_TXN_DTO_LIMITS_E_H

#ifdef __cplusplus
extern "C" {
#endif

enum ecd_txn_dto_limits_e {
    /* Terminal & network */
    ECD_TERMINAL_ID_LEN     = 8,    /* DE41 */
    ECD_MERCHANT_ID_LEN     = 15,   /* DE42 */
    ECD_SERIAL_NUMBER_LEN   = 23,
    ECD_POS_CODE_LEN        = 2,
    ECD_NII_LEN             = 3,    /* DE24 */
    ECD_ENTRY_MODE_LEN      = 3,    /* DE22 */
    ECD_CONN_TYPE_LEN       = 3,
    ECD_LANG_CODE_LEN       = 3,
    ECD_APP_INFO_LEN        = 31,
    ECD_DEVICE_INFO_LEN     = 31,
    ECD_IP_ADDR_LEN         = 19,

    /* Trace & time */
    ECD_STAN_DIGITS         = 6,    /* DE11 */
    ECD_STAN_MAX            = 999999,
    ECD_LOCAL_TIME_LEN      = 6,    /* DE12 hhmmss */
    ECD_LOCAL_DATE_LEN      = 4,    /* DE13 MMDD */
    ECD_ORIG_DATE_LEN       = 8,    /* YYYYMMDD */

    /* Card data (sensitive) */
    ECD_PAN_LEN             = 19,   /* DE2 */
    ECD_TRACK2_LEN          = 39,   /* DE35 */
    ECD_PIN_BLOCK_BYTES     = 8,    /* DE52 binary */

    /* Amounts */
    ECD_AMOUNT_LEN          = 12,   /* DE4 */
    ECD_BALANCE_LEN         = 15,

    /* Service data */
    ECD_OPERATOR_CODE_LEN   = 7,
    ECD_MOBILE_NUMBER_LEN   = 15,
    ECD_BILL_ID_LEN         = 18,
    ECD_PAY_ID_LEN          = 18,
    ECD_SALE_ID_LEN         = 31,

    /* Response */
    ECD_RESPONSE_CODE_LEN   = 3,    /* DE39 */
    ECD_RRN_LEN             = 12,   /* DE37 */
    ECD_AUTH_CODE_LEN       = 6,    /* DE38 */

    /* Host keys (sensitive) */
    ECD_KEY_BYTES           = 16,
    ECD_KEY_HEX_LEN         = ECD_KEY_BYTES * 2,
    ECD_KCV_BYTES           = 16, /* Maximum received KCV, including the CBC padding block. */
    ECD_KCV_HEX_LEN         = ECD_KCV_BYTES * 2,

    /* Host terminal info */
    ECD_MERCHANT_NAME_LEN   = 63,
    ECD_MERCHANT_PHONE_LEN  = 23,
    ECD_POSTAL_CODE_LEN     = 15,
    ECD_SWITCH_PORT_LEN     = 7,

    /* Voucher */
    ECD_VOUCHER_CODE_LEN    = 23,

    /* Unified raw DE48 byte vector */
    ECD_DE48_RAW_CAP        = 640
};

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_TXN_DTO_LIMITS_E_H */
