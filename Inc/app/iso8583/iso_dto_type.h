#ifndef APP_ISO8583_ISO_DTO_TYPE_H
#define APP_ISO8583_ISO_DTO_TYPE_H
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"

#include "hps/base/hps_common.h"
#include "app/tx/tx_op_type.h"
#include "app/iso8583/iso_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct iso_dto_s {
    tx_op_type_t op;
    hps_cstr_field(mti, ISO_DTO_MTI_LEN);
    hps_cstr_field(proc_code, ISO_DTO_PROC_CODE_LEN);
    hps_cstr_field(func_code, ISO_DTO_FUNC_CODE_LEN);
    hps_cstr_field(nii, ISO_DTO_NII_LEN);
    hps_cstr_field(entry_mode, ISO_DTO_ENTRY_MODE_LEN);
    hps_cstr_field(terminal_id, ISO_DTO_TERMINAL_ID_LEN);
    hps_cstr_field(merchant_id, ISO_DTO_MERCHANT_ID_LEN);
    hps_cstr_field(serial_number, ISO_DTO_SERIAL_LEN);
    uint32_t    stan;
    hps_cstr_field(local_time, ISO_DTO_LOCAL_TIME_LEN);
    hps_cstr_field(local_date, ISO_DTO_LOCAL_DATE_LEN);
    hps_cstr_field(pan, ISO_DTO_PAN_LEN);
    hps_cstr_field(track2, ISO_DTO_TRACK2_LEN);
    hps_vec_storage(pin_block, uint8_t, ISO_DTO_PIN_BLOCK_BYTES);
    bool         has_pin_block;
    hps_cstr_field(amount, ISO_DTO_AMOUNT_LEN);
    hps_cstr_field(avail_balance, ISO_DTO_BALANCE_LEN);
    hps_cstr_field(ledger_balance, ISO_DTO_BALANCE_LEN);
    hps_cstr_field(bill_id, ISO_DTO_BILL_ID_LEN);
    hps_cstr_field(pay_id, ISO_DTO_PAY_ID_LEN);
    hps_cstr_field(sale_id, ISO_DTO_SALE_ID_LEN);
    hps_cstr_field(mobile_number, ISO_DTO_MOBILE_LEN);
    hps_cstr_field(operator_code, ISO_DTO_OPERATOR_LEN);
    hps_cstr_field(response_code, ISO_DTO_RESPONSE_CODE_LEN);
    hps_cstr_field(rrn, ISO_DTO_RRN_LEN);
    hps_cstr_field(auth_code, ISO_DTO_AUTH_CODE_LEN);
    hps_cstr_field(mac_key_hex, ISO_DTO_KEY_HEX_LEN);
    hps_cstr_field(mac_kcv_hex, ISO_DTO_KCV_HEX_LEN);
    hps_cstr_field(pin_key_hex, ISO_DTO_KEY_HEX_LEN);
    hps_cstr_field(pin_kcv_hex, ISO_DTO_KCV_HEX_LEN);
    hps_cstr_field(data_key_hex, ISO_DTO_KEY_HEX_LEN);
    hps_cstr_field(data_kcv_hex, ISO_DTO_KCV_HEX_LEN);
    hps_vec_storage(de48, uint8_t, ISO_DTO_DE48_CAP);
    size_t       de48_len;
    hps_vec_storage(de55, uint8_t, ISO_DTO_DE55_CAP);
    size_t       de55_len;
    hps_vec_storage(de63, uint8_t, ISO_DTO_DE63_CAP);
    size_t       de63_len;
} iso_dto_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_ISO8583_ISO_DTO_TYPE_H */
