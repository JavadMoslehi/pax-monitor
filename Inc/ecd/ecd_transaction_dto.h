#ifndef TRANSACTION_DTO_H
#define TRANSACTION_DTO_H

#include <stdbool.h>
#include "ecd_core_types.h"
#include "ecd_fixed_field.h"

/*
 * Field limits.
 *
 *   *_LEN       maximum number of characters stored in a text field
 *   *_BYTES     length of a raw binary value in bytes
 *   *_HEX_LEN   hex-text length of a binary value (2 * *_BYTES)
 *
 * A text field is declared with ECD_CSTR_FIXED_DEFINE(name, *_LEN),
 * binary data with ECD_ARRAY_FIXED_DEFINE(type, name, *_BYTES). At call sites use
 * sizeof(dto->field) for the size, so the declaration stays the single
 * source of truth.
 *
 * Enumerators are integer constant expressions, so they work in array
 * bounds in C89/C99 (unlike "static const int").
 */
enum txn_dto_limits_s {
    /* terminal and merchant */
    TXN_TERMINAL_ID_LEN = 8,                              /* DE41 */
    TXN_MERCHANT_ID_LEN = 15,                             /* DE42 */
    TXN_SERIAL_NUMBER_LEN = 23,
    TXN_POS_CODE_LEN = 2,
    TXN_NII_LEN = 3,                                      /* DE24 */
    TXN_ENTRY_MODE_LEN = 3,                               /* DE22 */
    TXN_CONN_TYPE_LEN = 3,
    TXN_LANG_CODE_LEN = 3,
    TXN_APP_INFO_LEN = 31,
    TXN_DEVICE_INFO_LEN = 31,
    TXN_TERMINAL_IP_LEN = 19,                             /* dotted IPv4 needs 15 */

    /* trace and time */
    TXN_STAN_DIGITS = 6,                                  /* DE11 */
    TXN_STAN_MAX = 999999,
    TXN_LOCAL_TIME_LEN = 6,                               /* DE12, hhmmss */
    TXN_LOCAL_DATE_LEN = 4,                               /* DE13, MMDD */
    TXN_ORIG_DATE_LEN = 8,                                /* yyyymmdd */

    /* card data (sensitive) */
    TXN_PAN_LEN = 19,                                     /* DE2, up to 19 digits */
    TXN_TRACK2_LEN = 39,                                  /* DE35, ISO maximum is 37 */
    TXN_PIN_BLOCK_BYTES = 8,                              /* DE52, binary */

    /* amounts */
    TXN_AMOUNT_LEN = 12,                                  /* DE4 */
    TXN_BALANCE_LEN = 15,                                 /* avail_balance, ledger_balance */

    /* service data */
    TXN_OPERATOR_CODE_LEN = 7,
    TXN_MOBILE_NUMBER_LEN = 15,
    TXN_BILL_ID_LEN = 18,
    TXN_PAY_ID_LEN = 18,
    TXN_SALE_ID_LEN = 31,

    /* response */
    TXN_RESPONSE_CODE_LEN = 3,                            /* DE39 is 2 chars, 1 spare */
    TXN_RRN_LEN = 12,                                     /* DE37 */
    TXN_AUTH_CODE_LEN = 6,                                /* DE38 */

    /* keys returned by the host (sensitive) */
    TXN_KEY_BYTES = 16,
    TXN_KEY_HEX_LEN = TXN_KEY_BYTES * 2,
    TXN_KCV_BYTES = 8,
    TXN_KCV_HEX_LEN = TXN_KCV_BYTES * 2,

    /* terminal information returned by the host */
    TXN_MERCHANT_NAME_LEN = 63,
    TXN_MERCHANT_PHONE_LEN = 23,
    TXN_POSTAL_CODE_LEN = 15,
    TXN_SWITCH_IP_LEN = 19,
    TXN_SWITCH_PORT_LEN = 7,                              /* 5 digits are enough */

    /* voucher */
    TXN_VOUCHER_SERIAL_LEN = 23,
    TXN_VOUCHER_PIN_LEN = 23,

    /* raw binary DE48: not a string, no terminating NUL, length kept separately */
    TXN_DE48_RAW_BYTES = 640
};

/* Guards against a wrong macro or a constant shrunk below what the field needs. */
ECD_STATIC_ASSERT(cstr_cap_adds_one,   ECD_CSTR_CAP(8) == 9);
ECD_STATIC_ASSERT(terminal_id_is_8,    TXN_TERMINAL_ID_LEN == 8);
ECD_STATIC_ASSERT(pan_fits_19_digits,  TXN_PAN_LEN >= 19);
ECD_STATIC_ASSERT(track2_fits_37,      TXN_TRACK2_LEN >= 37);
ECD_STATIC_ASSERT(amount_fits_12,      TXN_AMOUNT_LEN >= 12);
ECD_STATIC_ASSERT(response_code_fits,  TXN_RESPONSE_CODE_LEN >= 2);
ECD_STATIC_ASSERT(rrn_is_12,           TXN_RRN_LEN == 12);
ECD_STATIC_ASSERT(auth_code_is_6,      TXN_AUTH_CODE_LEN == 6);
ECD_STATIC_ASSERT(pin_block_is_8,      TXN_PIN_BLOCK_BYTES == 8);
ECD_STATIC_ASSERT(ecd_u8_is_1_byte,    sizeof(ecd_u8_t) == 1);
ECD_STATIC_ASSERT(ecd_u32_has_4_bytes, sizeof(ecd_u32_t) >= 4);

typedef enum ecd_transaction_op_type_e {
    TXN_OP_NONE = 0,
    TXN_OP_GET_TERMINAL_INFO,   /* 0800 / 990000 / Func 995 */
    TXN_OP_GET_TERMINAL_KEYS,   /* 0800 / 990000 / Func 996 */
    TXN_OP_BALANCE_INQUIRY,     /* 0100 / 310000 / Func 108 */
    TXN_OP_PURCHASE,            /* 0200 / 000000 / Func 200 */
    TXN_OP_PURCHASE_CONFIRM,    /* 0220 / 000000 / Func 215 */
    TXN_OP_PURCHASE_REVERSAL,   /* 0420 / 000000 / Func 400 */
    TXN_OP_TOPUP,               /* 0200 / 500000 / Func 284 */
    TXN_OP_TOPUP_CONFIRM,       /* 0220 / 500000 / Func 215 */
    TXN_OP_TOPUP_REVERSAL,      /* 0420 / 500000 / Func 400 */
    TXN_OP_VOUCHER,             /* 0200 / 500000 / Func 282 */
    TXN_OP_VOUCHER_CONFIRM,     /* 0220 / 500000 / Func 215 */
    TXN_OP_VOUCHER_REVERSAL,    /* 0420 / 500000 / Func 400 */
    TXN_OP_BILL,                /* 0200 / 500000 / Func 280 */
    TXN_OP_BILL_CONFIRM,        /* 0220 / 500000 / Func 215 */
    TXN_OP_BILL_REVERSAL        /* 0420 / 500000 / Func 400 */
} ecd_transaction_op_type_t;
typedef ecd_transaction_op_type_t txn_op_type_t;

typedef struct ecd_transaction_dto_s {
    txn_op_type_t op;

    ECD_CSTR_FIXED_DEFINE(terminal_id, TXN_TERMINAL_ID_LEN);
    ECD_CSTR_FIXED_DEFINE(merchant_id, TXN_MERCHANT_ID_LEN);
    ECD_CSTR_FIXED_DEFINE(serial_number, TXN_SERIAL_NUMBER_LEN);
    ECD_CSTR_FIXED_DEFINE(pos_code, TXN_POS_CODE_LEN);
    ECD_CSTR_FIXED_DEFINE(nii, TXN_NII_LEN);
    ECD_CSTR_FIXED_DEFINE(entry_mode, TXN_ENTRY_MODE_LEN);
    ECD_CSTR_FIXED_DEFINE(conn_type, TXN_CONN_TYPE_LEN);
    ECD_CSTR_FIXED_DEFINE(lang_code, TXN_LANG_CODE_LEN);
    ECD_CSTR_FIXED_DEFINE(app_info, TXN_APP_INFO_LEN);
    ECD_CSTR_FIXED_DEFINE(device_info, TXN_DEVICE_INFO_LEN);
    ECD_CSTR_FIXED_DEFINE(terminal_ip, TXN_TERMINAL_IP_LEN);

    ecd_u32_t stan;
    ECD_CSTR_FIXED_DEFINE(local_time, TXN_LOCAL_TIME_LEN);
    ECD_CSTR_FIXED_DEFINE(local_date, TXN_LOCAL_DATE_LEN);
    ECD_CSTR_FIXED_DEFINE(orig_date_yyyymmdd, TXN_ORIG_DATE_LEN);

    ECD_CSTR_FIXED_DEFINE(pan, TXN_PAN_LEN);
    ECD_CSTR_FIXED_DEFINE(track2, TXN_TRACK2_LEN);
    ECD_ARRAY_FIXED_DEFINE(ecd_u8_t, pin_block, TXN_PIN_BLOCK_BYTES);
    bool      has_pin_block;

    ECD_CSTR_FIXED_DEFINE(amount, TXN_AMOUNT_LEN);
    ECD_CSTR_FIXED_DEFINE(avail_balance, TXN_BALANCE_LEN);
    ECD_CSTR_FIXED_DEFINE(ledger_balance, TXN_BALANCE_LEN);

    ECD_CSTR_FIXED_DEFINE(operator_code, TXN_OPERATOR_CODE_LEN);
    ECD_CSTR_FIXED_DEFINE(mobile_number, TXN_MOBILE_NUMBER_LEN);
    ECD_CSTR_FIXED_DEFINE(bill_id, TXN_BILL_ID_LEN);
    ECD_CSTR_FIXED_DEFINE(pay_id, TXN_PAY_ID_LEN);
    ECD_CSTR_FIXED_DEFINE(sale_id, TXN_SALE_ID_LEN);

    ECD_CSTR_FIXED_DEFINE(response_code, TXN_RESPONSE_CODE_LEN);
    ECD_CSTR_FIXED_DEFINE(rrn, TXN_RRN_LEN);
    ECD_CSTR_FIXED_DEFINE(auth_code, TXN_AUTH_CODE_LEN);

    ECD_CSTR_FIXED_DEFINE(out_mac_key_hex, TXN_KEY_HEX_LEN);
    ECD_CSTR_FIXED_DEFINE(out_mac_kcv_hex, TXN_KCV_HEX_LEN);
    ECD_CSTR_FIXED_DEFINE(out_pin_key_hex, TXN_KEY_HEX_LEN);
    ECD_CSTR_FIXED_DEFINE(out_pin_kcv_hex, TXN_KCV_HEX_LEN);
    ECD_CSTR_FIXED_DEFINE(out_data_key_hex, TXN_KEY_HEX_LEN);
    ECD_CSTR_FIXED_DEFINE(out_data_kcv_hex, TXN_KCV_HEX_LEN);
    ECD_CSTR_FIXED_DEFINE(out_merchant_name, TXN_MERCHANT_NAME_LEN);
    ECD_CSTR_FIXED_DEFINE(out_merchant_phone, TXN_MERCHANT_PHONE_LEN);
    ECD_CSTR_FIXED_DEFINE(out_postal_code, TXN_POSTAL_CODE_LEN);
    ECD_CSTR_FIXED_DEFINE(out_switch_ip, TXN_SWITCH_IP_LEN);
    ECD_CSTR_FIXED_DEFINE(out_switch_port, TXN_SWITCH_PORT_LEN);

    ECD_CSTR_FIXED_DEFINE(out_voucher_serial, TXN_VOUCHER_SERIAL_LEN);
    ECD_CSTR_FIXED_DEFINE(out_voucher_pin, TXN_VOUCHER_PIN_LEN);

    ECD_ARRAY_FIXED_DEFINE(char, raw_de48, TXN_DE48_RAW_BYTES);
    ecd_u32_t raw_de48_len;     /* number of valid bytes in raw_de48 */
} ecd_transaction_dto_t;

typedef ecd_transaction_dto_t transaction_dto_t;

#endif /* TRANSACTION_DTO_H */
