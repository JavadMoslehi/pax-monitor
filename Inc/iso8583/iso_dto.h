#ifndef ISO8583_ISO_DTO_H
#define ISO8583_ISO_DTO_H

/*
 * iso_dto.h -- Switch-level ISO 8583 Message DTO & Multi-Switch Adapter Contract.
 *
 * Completely decoupled from persistent `transaction_record_t`.
 * Each payment switch (ECD, SEP, BehPardakht, ...) implements `switch_adapter_ops_t`.
 */

#include "hps/base/hps_common.h"
#include "hps/iso8583/iso8583_types.h"
#include "tx/transaction_record.h"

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
    iso_u32_t    stan;
    char         local_time[ISO_DTO_LOCAL_TIME_LEN + 1];
    char         local_date[ISO_DTO_LOCAL_DATE_LEN + 1];
    char         pan[ISO_DTO_PAN_LEN + 1];
    char         track2[ISO_DTO_TRACK2_LEN + 1];
    iso_u8_t     pin_block[ISO_DTO_PIN_BLOCK_BYTES];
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
    iso_u8_t     de48[ISO_DTO_DE48_CAP];
    size_t       de48_len;
    iso_u8_t     de55[ISO_DTO_DE55_CAP];
    size_t       de55_len;
    iso_u8_t     de63[ISO_DTO_DE63_CAP];
    size_t       de63_len;
} iso_dto_t;

void iso_dto_init(iso_dto_t *dto, tx_op_type_t op);
void iso_dto_clear_sensitive(iso_dto_t *dto);
void iso_dto_apply_record_fields(iso_dto_t *dto, const transaction_record_t *rec);
void iso_dto_update_record_from_response(const iso_dto_t *dto, transaction_record_t *rec);

typedef struct switch_adapter_ops_s {
    const char *switch_name;
    hps_status (*initialize)(void *ctx);
    hps_status (*encode)(void *ctx, const transaction_record_t *rec,
                         const iso_dto_t *ephemeral_in, iso_dto_t *out_iso);
    hps_status (*decode)(void *ctx, const iso_dto_t *in_iso,
                         transaction_record_t *out_rec);
    void       (*deinitialize)(void *ctx);
} switch_adapter_ops_t;

typedef struct switch_adapter_s {
    const switch_adapter_ops_t *ops;
    void                       *ctx;
} switch_adapter_t;

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_ISO_DTO_H */
