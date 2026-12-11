#ifndef APP_ISO8583_ISO_DTO_TYPE_H
#define APP_ISO8583_ISO_DTO_TYPE_H

#include "hps/base/hps_common.h"
#include "app/tx/tx_op_type.h"
#include "app/iso8583/iso_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct iso_dto_s {
    tx_op_type_t op;
    char         mti[ISO_DTO_MTI_LEN + 1];
    char         proc_code[ISO_DTO_PROC_CODE_LEN + 1];
    char         func_code[ISO_DTO_FUNC_CODE_LEN + 1];
    char         nii[ISO_DTO_NII_LEN + 1];
    char         entry_mode[ISO_DTO_ENTRY_MODE_LEN + 1];
    char         terminal_id[ISO_DTO_TERMINAL_ID_LEN + 1];
    char         merchant_id[ISO_DTO_MERCHANT_ID_LEN + 1];
    char         serial_number[ISO_DTO_SERIAL_LEN + 1];
    uint32_t    stan;
    char         local_time[ISO_DTO_LOCAL_TIME_LEN + 1];
    char         local_date[ISO_DTO_LOCAL_DATE_LEN + 1];
    char         pan[ISO_DTO_PAN_LEN + 1];
    char         track2[ISO_DTO_TRACK2_LEN + 1];
    uint8_t     pin_block[ISO_DTO_PIN_BLOCK_BYTES];
    bool         has_pin_block;
    char         amount[ISO_DTO_AMOUNT_LEN + 1];
    char         avail_balance[ISO_DTO_BALANCE_LEN + 1];
    char         ledger_balance[ISO_DTO_BALANCE_LEN + 1];
    char         bill_id[ISO_DTO_BILL_ID_LEN + 1];
    char         pay_id[ISO_DTO_PAY_ID_LEN + 1];
    char         sale_id[ISO_DTO_SALE_ID_LEN + 1];
    char         mobile_number[ISO_DTO_MOBILE_LEN + 1];
    char         operator_code[ISO_DTO_OPERATOR_LEN + 1];
    char         response_code[ISO_DTO_RESPONSE_CODE_LEN + 1];
    char         rrn[ISO_DTO_RRN_LEN + 1];
    char         auth_code[ISO_DTO_AUTH_CODE_LEN + 1];
    char         mac_key_hex[ISO_DTO_KEY_HEX_LEN + 1];
    char         mac_kcv_hex[ISO_DTO_KCV_HEX_LEN + 1];
    char         pin_key_hex[ISO_DTO_KEY_HEX_LEN + 1];
    char         pin_kcv_hex[ISO_DTO_KCV_HEX_LEN + 1];
    char         data_key_hex[ISO_DTO_KEY_HEX_LEN + 1];
    char         data_kcv_hex[ISO_DTO_KCV_HEX_LEN + 1];
    uint8_t     de48[ISO_DTO_DE48_CAP];
    size_t       de48_len;
    uint8_t     de55[ISO_DTO_DE55_CAP];
    size_t       de55_len;
    uint8_t     de63[ISO_DTO_DE63_CAP];
    size_t       de63_len;
} iso_dto_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_ISO8583_ISO_DTO_TYPE_H */
