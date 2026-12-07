#ifndef ECD_TRANSACTION_DTO_H
#define ECD_TRANSACTION_DTO_H

#include "hps/container/hps_containers.h"
#include "hps/iso8583/iso8583_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Domain-specific character policy for ISO Track 2 (digits, '=', 'D', 'd', ';', '?') */
bool ecd_char_track2(char ch);

/*
 * Field length constants (single source of truth).
 * Compile-time integer constants for fixed-capacity HPS fields (C99).
 */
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
    ECD_KCV_BYTES           = 8,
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

/* Compile-time contract checks */
HPS_STATIC_ASSERT(ecd_tid_is_8,         ECD_TERMINAL_ID_LEN == 8);
HPS_STATIC_ASSERT(ecd_mid_is_15,        ECD_MERCHANT_ID_LEN == 15);
HPS_STATIC_ASSERT(ecd_pan_fits_19,      ECD_PAN_LEN >= 19);
HPS_STATIC_ASSERT(ecd_track2_fits_37,   ECD_TRACK2_LEN >= 37);
HPS_STATIC_ASSERT(ecd_pin_block_is_8,   ECD_PIN_BLOCK_BYTES == 8);
HPS_STATIC_ASSERT(ecd_key_hex_is_32,    ECD_KEY_HEX_LEN == 32);

/* ======================================================================
 * Policy-Enforced HPS Field Types
 * Each type validates its allowed alphabet/bounds automatically!
 * ====================================================================== */
HPS_STR_FIXED_DEFINE(ecd_terminal_id,     ECD_TERMINAL_ID_LEN,    hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_merchant_id,     ECD_MERCHANT_ID_LEN,    hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_serial_number,   ECD_SERIAL_NUMBER_LEN,  hps_char_identifier)
HPS_STR_FIXED_DEFINE(ecd_pos_code,        ECD_POS_CODE_LEN,       hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_nii,             ECD_NII_LEN,            hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_entry_mode,      ECD_ENTRY_MODE_LEN,     hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_conn_type,       ECD_CONN_TYPE_LEN,      hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_lang_code,       ECD_LANG_CODE_LEN,      hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_app_info,        ECD_APP_INFO_LEN,       hps_char_printable)
HPS_STR_FIXED_DEFINE(ecd_device_info,     ECD_DEVICE_INFO_LEN,    hps_char_printable)
HPS_STR_FIXED_DEFINE(ecd_ip_addr,         ECD_IP_ADDR_LEN,        hps_char_ipv4)

HPS_STR_FIXED_DEFINE(ecd_local_time,      ECD_LOCAL_TIME_LEN,     hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_local_date,      ECD_LOCAL_DATE_LEN,     hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_orig_date,       ECD_ORIG_DATE_LEN,      hps_char_digit)

HPS_STR_FIXED_DEFINE(ecd_pan,             ECD_PAN_LEN,            hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_track2,          ECD_TRACK2_LEN,         ecd_char_track2)
HPS_ARRAY_FIXED_DEFINE(ecd_pin_block,     iso_u8_t, ECD_PIN_BLOCK_BYTES, NULL)

HPS_STR_FIXED_DEFINE(ecd_amount,          ECD_AMOUNT_LEN,         hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_balance,         ECD_BALANCE_LEN,        hps_char_digit)

HPS_STR_FIXED_DEFINE(ecd_operator_code,   ECD_OPERATOR_CODE_LEN,  hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_mobile_number,   ECD_MOBILE_NUMBER_LEN,  hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_bill_id,         ECD_BILL_ID_LEN,        hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_pay_id,          ECD_PAY_ID_LEN,         hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_sale_id,         ECD_SALE_ID_LEN,        hps_char_printable)

HPS_STR_FIXED_DEFINE(ecd_response_code,   ECD_RESPONSE_CODE_LEN,  hps_char_alnum)
HPS_STR_FIXED_DEFINE(ecd_rrn,             ECD_RRN_LEN,            hps_char_alnum)
HPS_STR_FIXED_DEFINE(ecd_auth_code,       ECD_AUTH_CODE_LEN,      hps_char_alnum)

HPS_STR_FIXED_DEFINE(ecd_key_hex,         ECD_KEY_HEX_LEN,        hps_char_hex)
HPS_STR_FIXED_DEFINE(ecd_kcv_hex,         ECD_KCV_HEX_LEN,        hps_char_hex)

HPS_STR_FIXED_DEFINE(ecd_merchant_name,   ECD_MERCHANT_NAME_LEN,  hps_char_any)
HPS_STR_FIXED_DEFINE(ecd_merchant_phone,  ECD_MERCHANT_PHONE_LEN, hps_char_phone)
HPS_STR_FIXED_DEFINE(ecd_postal_code,     ECD_POSTAL_CODE_LEN,    hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_switch_port,     ECD_SWITCH_PORT_LEN,    hps_char_digit)
HPS_STR_FIXED_DEFINE(ecd_voucher_code,    ECD_VOUCHER_CODE_LEN,   hps_char_alnum)

/* Unified (data + length) container for raw DE48 bytes — no separate raw_de48_len! */
HPS_VEC_FIXED_DEFINE(ecd_raw_de48,        char, ECD_DE48_RAW_CAP, NULL)

typedef enum ecd_txn_op_type_e {
    TXN_OP_NONE = 0,
    TXN_OP_GET_TERMINAL_INFO,   /* 0800 / 990000 / Func 995 */
    TXN_OP_GET_TERMINAL_KEYS,   /* 0800 / 990000 / Func 996 */
    TXN_OP_BALANCE_INQUIRY,     /* 0100 / 310000 / Func 108 */
    TXN_OP_PURCHASE,            /* 0200 / 000000 / Func 200 */
    TXN_OP_PURCHASE_CONFIRM,    /* 0220 / 000000 / Func 215 */
    TXN_OP_PURCHASE_REVERSAL,   /* 0420 / 000000 / Func 400 */
    TXN_OP_TOPUP,               /* 0200 / 500000 / Func 284 */
    TXN_OP_TOPUP_CONFIRM,       /* 0220 / 500000 / Func 215 */
    TXN_OP_TOPUP_REVERSAL,      /* 0420 / 000000 / Func 400 */
    TXN_OP_VOUCHER,             /* 0200 / 500000 / Func 282 */
    TXN_OP_VOUCHER_CONFIRM,     /* 0220 / 500000 / Func 215 */
    TXN_OP_VOUCHER_REVERSAL,    /* 0420 / 500000 / Func 400 */
    TXN_OP_BILL,                /* 0200 / 500000 / Func 280 */
    TXN_OP_BILL_CONFIRM,        /* 0220 / 500000 / Func 215 */
    TXN_OP_BILL_REVERSAL        /* 0420 / 500000 / Func 400 */
} txn_op_type_t;

typedef struct ecd_transaction_dto_s {
    txn_op_type_t op;

    /* Terminal & network metadata */
    ecd_terminal_id      terminal_id;
    ecd_merchant_id      merchant_id;
    ecd_serial_number    serial_number;
    ecd_pos_code         pos_code;
    ecd_nii              nii;
    ecd_entry_mode       entry_mode;
    ecd_conn_type        conn_type;
    ecd_lang_code        lang_code;
    ecd_app_info         app_info;
    ecd_device_info      device_info;
    ecd_ip_addr          terminal_ip;

    /* Timing & trace */
    iso_u32_t            stan;
    ecd_local_time       local_time;
    ecd_local_date       local_date;
    ecd_orig_date        orig_date_yyyymmdd;

    /* Card & security (sensitive) */
    ecd_pan              pan;
    ecd_track2           track2;
    ecd_pin_block        pin_block;
    bool                 has_pin_block;

    /* Financial amounts */
    ecd_amount           amount;
    ecd_balance          avail_balance;
    ecd_balance          ledger_balance;

    /* Service-specific request fields */
    ecd_operator_code    operator_code;
    ecd_mobile_number    mobile_number;
    ecd_bill_id          bill_id;
    ecd_pay_id           pay_id;
    ecd_sale_id          sale_id;

    /* Response fields from switch */
    ecd_response_code    response_code;
    ecd_rrn              rrn;
    ecd_auth_code        auth_code;

    /* Config / key download response (0810) */
    ecd_key_hex          out_mac_key_hex;
    ecd_kcv_hex          out_mac_kcv_hex;
    ecd_key_hex          out_pin_key_hex;
    ecd_kcv_hex          out_pin_kcv_hex;
    ecd_key_hex          out_data_key_hex;
    ecd_kcv_hex          out_data_kcv_hex;
    ecd_merchant_name    out_merchant_name;
    ecd_merchant_phone   out_merchant_phone;
    ecd_postal_code      out_postal_code;
    ecd_ip_addr          out_switch_ip;
    ecd_switch_port      out_switch_port;

    /* Voucher response */
    ecd_voucher_code     out_voucher_serial;
    ecd_voucher_code     out_voucher_pin;

    /* Unified raw DE48 container (data + length invariant) */
    ecd_raw_de48         raw_de48;
} ecd_transaction_dto_t;

typedef ecd_transaction_dto_t transaction_dto_t;

void txndto_init(transaction_dto_t *dto, txn_op_type_t op);
void txndto_clear_sensitive(transaction_dto_t *dto);
void txndto_clear_keys(transaction_dto_t *dto);
bool txndto_extract_pan_from_track2(const char *HPS_RESTRICT track2, char *HPS_RESTRICT out_pan, size_t out_cap);

#ifdef __cplusplus
}
#endif

#endif /* ECD_TRANSACTION_DTO_H */
