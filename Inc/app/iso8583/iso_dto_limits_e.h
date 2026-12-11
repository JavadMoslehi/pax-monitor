#ifndef APP_ISO8583_ISO_DTO_LIMITS_E_H
#define APP_ISO8583_ISO_DTO_LIMITS_E_H

#ifdef __cplusplus
extern "C" {
#endif

enum iso_dto_limits_e {
    ISO_DTO_MTI_LEN           = 4,
    ISO_DTO_PROC_CODE_LEN     = 6,
    ISO_DTO_FUNC_CODE_LEN     = 3,
    ISO_DTO_TERMINAL_ID_LEN   = 8,
    ISO_DTO_MERCHANT_ID_LEN   = 15,
    ISO_DTO_SERIAL_LEN        = 23,
    ISO_DTO_NII_LEN           = 3,
    ISO_DTO_ENTRY_MODE_LEN    = 3,
    ISO_DTO_LOCAL_TIME_LEN    = 6,
    ISO_DTO_LOCAL_DATE_LEN    = 4,
    ISO_DTO_PAN_LEN           = 19,
    ISO_DTO_TRACK2_LEN        = 39,
    ISO_DTO_PIN_BLOCK_BYTES   = 8,
    ISO_DTO_AMOUNT_LEN        = 12,
    ISO_DTO_BALANCE_LEN       = 15,
    ISO_DTO_RRN_LEN           = 12,
    ISO_DTO_AUTH_CODE_LEN     = 6,
    ISO_DTO_RESPONSE_CODE_LEN = 3,
    ISO_DTO_BILL_ID_LEN       = 18,
    ISO_DTO_PAY_ID_LEN        = 18,
    ISO_DTO_SALE_ID_LEN       = 31,
    ISO_DTO_MOBILE_LEN        = 15,
    ISO_DTO_OPERATOR_LEN      = 7,
    ISO_DTO_KEY_HEX_LEN       = 32,
    ISO_DTO_KCV_HEX_LEN       = 16,
    ISO_DTO_DE48_CAP          = 640,
    ISO_DTO_DE55_CAP          = 512,
    ISO_DTO_DE63_CAP          = 512
};

#ifdef __cplusplus
}
#endif

#endif /* APP_ISO8583_ISO_DTO_LIMITS_E_H */
