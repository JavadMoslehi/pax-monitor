////#ifndef TRANSACTION_DTO_H
////#define TRANSACTION_DTO_H
////
////#include "ecd_core_types.h"
////
////#ifdef __cplusplus
////extern "C" {
////#endif
////
////
////typedef enum ecd_txn_op_type_e {
////    TXN_OP_NONE = 0,
////    TXN_OP_GET_TERMINAL_INFO,   /* 0800 / 990000 / Func 995 */
////    TXN_OP_GET_TERMINAL_KEYS,   /* 0800 / 990000 / Func 996 */
////    TXN_OP_BALANCE_INQUIRY,     /* 0100 / 310000 / Func 108 */
////    TXN_OP_PURCHASE,            /* 0200 / 000000 / Func 200 */
////    TXN_OP_PURCHASE_CONFIRM,    /* 0220 / 000000 / Func 215 */
////    TXN_OP_PURCHASE_REVERSAL,   /* 0420 / 000000 / Func 400 */
////    TXN_OP_TOPUP,               /* 0200 / 500000 / Func 284 */
////    TXN_OP_TOPUP_CONFIRM,       /* 0220 / 500000 / Func 215 */
////    TXN_OP_TOPUP_REVERSAL,      /* 0420 / 500000 / Func 400 */
////    TXN_OP_VOUCHER,             /* 0200 / 500000 / Func 282 */
////    TXN_OP_VOUCHER_CONFIRM,     /* 0220 / 500000 / Func 215 */
////    TXN_OP_VOUCHER_REVERSAL,    /* 0420 / 500000 / Func 400 */
////    TXN_OP_BILL,                /* 0200 / 500000 / Func 280 */
////    TXN_OP_BILL_CONFIRM,        /* 0220 / 500000 / Func 215 */
////    TXN_OP_BILL_REVERSAL        /* 0420 / 500000 / Func 400 */
////} ecd_txn_op_type_t;
////
////typedef ecd_txn_op_type_t txn_op_type_t;
////
////typedef struct ecd_transaction_dto_s {
////    txn_op_type_t op;
////
////    char      terminal_id[9];
////    char      merchant_id[16];
////    char      serial_number[24];
////    char      pos_code[3];
////    char      nii[4];
////    char      entry_mode[4];
////    char      conn_type[4];
////    char      lang_code[4];
////    char      app_info[32];
////    char      device_info[32];
////    char      terminal_ip[20];
////
////    ecd_u32_t stan;
////    char      local_time[7];
////    char      local_date[5];
////    char      orig_date_yyyymmdd[9];
////
////    char      pan[20];
////    char      track2[40];
////    ecd_u8_t  pin_block[8];
////    bool      has_pin_block;
////
////    char      amount[13];
////    char      avail_balance[16];
////    char      ledger_balance[16];
////
////    char      operator_code[8];
////    char      mobile_number[16];
////    char      bill_id[19];
////    char      pay_id[19];
////    char      sale_id[32];
////
////    char      response_code[4];
////    char      rrn[13];
////    char      auth_code[7];
////
////    char      out_mac_key_hex[33];
////    char      out_mac_kcv_hex[17];
////    char      out_pin_key_hex[33];
////    char      out_pin_kcv_hex[17];
////    char      out_data_key_hex[33];
////    char      out_data_kcv_hex[17];
////    char      out_merchant_name[64];
////    char      out_merchant_phone[24];
////    char      out_postal_code[16];
////    char      out_switch_ip[20];
////    char      out_switch_port[8];
////
////    char      out_voucher_serial[24];
////    char      out_voucher_pin[24];
////
////    char      raw_de48[640];
////} ecd_transaction_dto_t;
////typedef ecd_transaction_dto_t transaction_dto_t;
////
////void txndto_init(transaction_dto_t *dto, txn_op_type_t op);
////void txndto_clear_sensitive(transaction_dto_t *dto);
////bool txndto_extract_pan_from_track2(const char *track2, char *out_pan, size_t out_cap);
////
////#ifdef __cplusplus
////}
////#endif
////
////#endif /* TRANSACTION_DTO_H */
//
//#ifndef TRANSACTION_DTO_H
//#define TRANSACTION_DTO_H
//
//#include <stdbool.h>
///* Include the project header that defines ecd_u8_t and ecd_u32_t here. */
//
///* C89-compatible compile-time assertion: a false condition gives a negative array size. */
//#define TXN_STATIC_ASSERT(name, cond) \
//    typedef char txn_static_assert_##name[(cond) ? 1 : -1]
//#define CSTR_CAP(len_) (len_ + sizeof('\0'))
///*
// * Field limits.
// *
// *   *_LEN       maximum number of characters stored in a text field
// *   *_SIZE      buffer size = *_LEN + 1 (room for the terminating NUL)
// *   *_BYTES     length of a raw binary value in bytes
// *   *_HEX_LEN   hex-text length of a binary value (2 * *_BYTES)
// *
// * Every buffer keeps the size it had before, so the memory layout of each
// * field is unchanged; only the magic numbers became named constants.
// * Enumerators are integer constant expressions, so they work in array
// * bounds in C89/C99 (unlike "static const int").
// */
//enum txn_dto_limits_s {
//    /* terminal and merchant */
//    TXN_TERMINAL_ID_LEN = 8,                              /* DE41 */
//    TXN_TERMINAL_ID_SIZE = TXN_TERMINAL_ID_LEN + 1,
//    TXN_MERCHANT_ID_LEN = 15,                             /* DE42 */
//    TXN_MERCHANT_ID_SIZE = TXN_MERCHANT_ID_LEN + 1,
//    TXN_SERIAL_NUMBER_LEN = 23,
//    TXN_SERIAL_NUMBER_SIZE = TXN_SERIAL_NUMBER_LEN + 1,
//    TXN_POS_CODE_LEN = 2,
//    TXN_POS_CODE_SIZE = TXN_POS_CODE_LEN + 1,
//    TXN_NII_LEN = 3,                              /* DE24 */
//    TXN_NII_SIZE = TXN_NII_LEN + 1,
//    TXN_ENTRY_MODE_LEN = 3,                              /* DE22 */
//    TXN_ENTRY_MODE_SIZE = TXN_ENTRY_MODE_LEN + 1,
//    TXN_CONN_TYPE_LEN = 3,
//    TXN_CONN_TYPE_SIZE = TXN_CONN_TYPE_LEN + 1,
//    TXN_LANG_CODE_LEN = 3,
//    TXN_LANG_CODE_SIZE = TXN_LANG_CODE_LEN + 1,
//    TXN_APP_INFO_LEN = 31,
//    TXN_APP_INFO_SIZE = TXN_APP_INFO_LEN + 1,
//    TXN_DEVICE_INFO_LEN = 31,
//    TXN_DEVICE_INFO_SIZE = TXN_DEVICE_INFO_LEN + 1,
//    TXN_TERMINAL_IP_LEN = 19,                             /* dotted IPv4 needs 15 */
//    TXN_TERMINAL_IP_SIZE = TXN_TERMINAL_IP_LEN + 1,
//
//    /* trace and time */
//    TXN_STAN_DIGITS = 6,                              /* DE11 */
//    TXN_STAN_MAX = 999999,
//    TXN_LOCAL_TIME_LEN = 6,                              /* DE12, hhmmss */
//    TXN_LOCAL_TIME_SIZE = TXN_LOCAL_TIME_LEN + 1,
//    TXN_LOCAL_DATE_LEN = 4,                              /* DE13, MMDD */
//    TXN_LOCAL_DATE_SIZE = TXN_LOCAL_DATE_LEN + 1,
//    TXN_ORIG_DATE_LEN = 8,                              /* yyyymmdd */
//    TXN_ORIG_DATE_SIZE = TXN_ORIG_DATE_LEN + 1,
//
//    /* card data (sensitive) */
//    TXN_PAN_LEN = 19,                             /* DE2, up to 19 digits */
//    TXN_PAN_SIZE = TXN_PAN_LEN + 1,
//    TXN_TRACK2_LEN = 39,                             /* DE35, ISO maximum is 37 */
//    TXN_TRACK2_SIZE = TXN_TRACK2_LEN + 1,
//    TXN_PIN_BLOCK_BYTES = 8,                              /* DE52, binary */
//
//    /* amounts */
//    TXN_AMOUNT_LEN = 12,                             /* DE4 */
//    TXN_AMOUNT_SIZE = TXN_AMOUNT_LEN + 1,
//    TXN_BALANCE_LEN = 15,                             /* avail_balance, ledger_balance */
//    TXN_BALANCE_SIZE = TXN_BALANCE_LEN + 1,
//
//    /* service data */
//    TXN_OPERATOR_CODE_LEN = 7,
//    TXN_OPERATOR_CODE_SIZE = TXN_OPERATOR_CODE_LEN + 1,
//    TXN_MOBILE_NUMBER_LEN = 15,
//    TXN_MOBILE_NUMBER_SIZE = TXN_MOBILE_NUMBER_LEN + 1,
//    TXN_BILL_ID_LEN = 18,
//    TXN_BILL_ID_SIZE = TXN_BILL_ID_LEN + 1,
//    TXN_PAY_ID_LEN = 18,
//    TXN_PAY_ID_SIZE = TXN_PAY_ID_LEN + 1,
//    TXN_SALE_ID_LEN = 31,
//    TXN_SALE_ID_SIZE = TXN_SALE_ID_LEN + 1,
//
//    /* response */
//    TXN_RESPONSE_CODE_LEN = 3,                              /* DE39 is 2 chars, 1 spare */
//    TXN_RESPONSE_CODE_SIZE = TXN_RESPONSE_CODE_LEN + 1,
//    TXN_RRN_LEN = 12,                             /* DE37 */
//    TXN_RRN_SIZE = TXN_RRN_LEN + 1,
//    TXN_AUTH_CODE_LEN = 6,                              /* DE38 */
//    TXN_AUTH_CODE_SIZE = TXN_AUTH_CODE_LEN + 1,
//
//    /* keys returned by the host (sensitive) */
//    TXN_KEY_BYTES = 16,
//    TXN_KEY_HEX_LEN = TXN_KEY_BYTES * 2,
//    TXN_KEY_HEX_SIZE = TXN_KEY_HEX_LEN + 1,
//    TXN_KCV_BYTES = 8,
//    TXN_KCV_HEX_LEN = TXN_KCV_BYTES * 2,
//    TXN_KCV_HEX_SIZE = TXN_KCV_HEX_LEN + 1,
//
//    /* terminal information returned by the host */
//    TXN_MERCHANT_NAME_LEN = 63,
//    TXN_MERCHANT_NAME_SIZE = TXN_MERCHANT_NAME_LEN + 1,
//    TXN_MERCHANT_PHONE_LEN = 23,
//    TXN_MERCHANT_PHONE_SIZE = TXN_MERCHANT_PHONE_LEN + 1,
//    TXN_POSTAL_CODE_LEN = 15,
//    TXN_POSTAL_CODE_SIZE = TXN_POSTAL_CODE_LEN + 1,
//    TXN_SWITCH_IP_LEN = 19,
//    TXN_SWITCH_IP_SIZE = TXN_SWITCH_IP_LEN + 1,
//    TXN_SWITCH_PORT_LEN = 7,                              /* 5 digits are enough */
//    TXN_SWITCH_PORT_SIZE = TXN_SWITCH_PORT_LEN + 1,
//
//    /* voucher */
//    TXN_VOUCHER_SERIAL_LEN = 23,
//    TXN_VOUCHER_SERIAL_SIZE = TXN_VOUCHER_SERIAL_LEN + 1,
//    TXN_VOUCHER_PIN_LEN = 23,
//    TXN_VOUCHER_PIN_SIZE = TXN_VOUCHER_PIN_LEN + 1,
//
//    /* raw binary DE48: not a string, no terminating NUL, length kept separately */
//    TXN_DE48_RAW_BYTES = 640
//};
//
///* Guards against someone shrinking a constant below what the field needs. */
//TXN_STATIC_ASSERT(terminal_id_is_8, TXN_TERMINAL_ID_LEN == 8);
//TXN_STATIC_ASSERT(pan_fits_19_digits, TXN_PAN_LEN >= 19);
//TXN_STATIC_ASSERT(track2_fits_37, TXN_TRACK2_LEN >= 37);
//TXN_STATIC_ASSERT(amount_fits_12, TXN_AMOUNT_LEN >= 12);
//TXN_STATIC_ASSERT(response_code_fits, TXN_RESPONSE_CODE_LEN >= 2);
//TXN_STATIC_ASSERT(rrn_is_12, TXN_RRN_LEN == 12);
//TXN_STATIC_ASSERT(auth_code_is_6, TXN_AUTH_CODE_LEN == 6);
//TXN_STATIC_ASSERT(pin_block_is_8, TXN_PIN_BLOCK_BYTES == 8);
//TXN_STATIC_ASSERT(stan_fits_ecd_u32, TXN_STAN_MAX == 999999);
//
//typedef enum txn_op_type_e {
//    TXN_OP_NONE = 0,
//    TXN_OP_GET_TERMINAL_INFO,   /* 0800 / 990000 / Func 995 */
//    TXN_OP_GET_TERMINAL_KEYS,   /* 0800 / 990000 / Func 996 */
//    TXN_OP_BALANCE_INQUIRY,     /* 0100 / 310000 / Func 108 */
//    TXN_OP_PURCHASE,            /* 0200 / 000000 / Func 200 */
//    TXN_OP_PURCHASE_CONFIRM,    /* 0220 / 000000 / Func 215 */
//    TXN_OP_PURCHASE_REVERSAL,   /* 0420 / 000000 / Func 400 */
//    TXN_OP_TOPUP,               /* 0200 / 500000 / Func 284 */
//    TXN_OP_TOPUP_CONFIRM,       /* 0220 / 500000 / Func 215 */
//    TXN_OP_TOPUP_REVERSAL,      /* 0420 / 500000 / Func 400 */
//    TXN_OP_VOUCHER,             /* 0200 / 500000 / Func 282 */
//    TXN_OP_VOUCHER_CONFIRM,     /* 0220 / 500000 / Func 215 */
//    TXN_OP_VOUCHER_REVERSAL,    /* 0420 / 500000 / Func 400 */
//    TXN_OP_BILL,                /* 0200 / 500000 / Func 280 */
//    TXN_OP_BILL_CONFIRM,        /* 0220 / 500000 / Func 215 */
//    TXN_OP_BILL_REVERSAL        /* 0420 / 500000 / Func 400 */
//} txn_op_type_t;
//
//typedef struct ecd_transaction_dto_s {
//    txn_op_type_t op;
//
//    char      terminal_id[TXN_TERMINAL_ID_SIZE];
//    char      merchant_id[TXN_MERCHANT_ID_SIZE];
//    char      serial_number[TXN_SERIAL_NUMBER_SIZE];
//    char      pos_code[TXN_POS_CODE_SIZE];
//    char      nii[TXN_NII_SIZE];
//    char      entry_mode[TXN_ENTRY_MODE_SIZE];
//    char      conn_type[TXN_CONN_TYPE_SIZE];
//    char      lang_code[TXN_LANG_CODE_SIZE];
//    char      app_info[TXN_APP_INFO_SIZE];
//    char      device_info[TXN_DEVICE_INFO_SIZE];
//    char      terminal_ip[TXN_TERMINAL_IP_SIZE];
//
//    ecd_u32_t stan;
//    char      local_time[TXN_LOCAL_TIME_SIZE];
//    char      local_date[TXN_LOCAL_DATE_SIZE];
//    char      orig_date_yyyymmdd[TXN_ORIG_DATE_SIZE];
//
//    char      pan[TXN_PAN_SIZE];
//    char      track2[TXN_TRACK2_SIZE];
//    ecd_u8_t  pin_block[TXN_PIN_BLOCK_BYTES];
//    bool      has_pin_block;
//
//    char      amount[TXN_AMOUNT_SIZE];
//    char      avail_balance[TXN_BALANCE_SIZE];
//    char      ledger_balance[TXN_BALANCE_SIZE];
//
//    char      operator_code[TXN_OPERATOR_CODE_SIZE];
//    char      mobile_number[TXN_MOBILE_NUMBER_SIZE];
//    char      bill_id[TXN_BILL_ID_SIZE];
//    char      pay_id[TXN_PAY_ID_SIZE];
//    char      sale_id[TXN_SALE_ID_SIZE];
//
//    char      response_code[TXN_RESPONSE_CODE_SIZE];
//    char      rrn[TXN_RRN_SIZE];
//    char      auth_code[TXN_AUTH_CODE_SIZE];
//
//    char      out_mac_key_hex[TXN_KEY_HEX_SIZE];
//    char      out_mac_kcv_hex[TXN_KCV_HEX_SIZE];
//    char      out_pin_key_hex[TXN_KEY_HEX_SIZE];
//    char      out_pin_kcv_hex[TXN_KCV_HEX_SIZE];
//    char      out_data_key_hex[TXN_KEY_HEX_SIZE];
//    char      out_data_kcv_hex[TXN_KCV_HEX_SIZE];
//    char      out_merchant_name[TXN_MERCHANT_NAME_SIZE];
//    char      out_merchant_phone[TXN_MERCHANT_PHONE_SIZE];
//    char      out_postal_code[TXN_POSTAL_CODE_SIZE];
//    char      out_switch_ip[TXN_SWITCH_IP_SIZE];
//    char      out_switch_port[TXN_SWITCH_PORT_SIZE];
//
//    char      out_voucher_serial[TXN_VOUCHER_SERIAL_SIZE];
//    char      out_voucher_pin[TXN_VOUCHER_PIN_SIZE];
//
//    char      raw_de48[TXN_DE48_RAW_BYTES];
//    ecd_u32_t raw_de48_len;     /* number of valid bytes in raw_de48 */
//} ecd_transaction_dto_t;
//
//typedef ecd_transaction_dto_t transaction_dto_t;
//
//#endif /* TRANSACTION_DTO_H */




































































































#ifndef TRANSACTION_DTO_H
#define TRANSACTION_DTO_H

#include <stdbool.h>
#include "ecd_core_types.h"

/* C89-compatible compile-time assertion: a false condition gives a negative array size. */
#define TXN_STATIC_ASSERT(name, cond) \
    typedef char txn_static_assert_##name[(cond) ? 1 : -1]

/*
 * Buffer capacity of a C string that holds up to len_ characters, plus the
 * terminating NUL.
 *
 * Do NOT write this with sizeof('\0'): a character constant has type int in
 * C, so sizeof('\0') is 4 there and 1 only in C++. Plain int arithmetic gives
 * the same value in both languages and keeps the result an int, not size_t.
 */
#define ECD_CSTR_CAP(len_) ((len_) + 1)

 /*
  * Field limits.
  *
  *   *_LEN       maximum number of characters stored in a text field
  *   *_BYTES     length of a raw binary value in bytes
  *   *_HEX_LEN   hex-text length of a binary value (2 * *_BYTES)
  *
  * A text buffer is declared as CSTR_CAP(*_LEN). At call sites use
  * sizeof(dto->field) for the size, so the declaration stays the single
  * source of truth.
  *
  * Enumerators are integer constant expressions, so they work in array
  * bounds in C89/C99 (unlike "static const int").
  */
enum txn_dto_limits_e {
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
TXN_STATIC_ASSERT(ecd_cstr_cap_adds_one, ECD_CSTR_CAP(8) == 9);
TXN_STATIC_ASSERT(terminal_id_is_8, TXN_TERMINAL_ID_LEN == 8);
TXN_STATIC_ASSERT(pan_fits_19_digits, TXN_PAN_LEN >= 19);
TXN_STATIC_ASSERT(track2_fits_37, TXN_TRACK2_LEN >= 37);
TXN_STATIC_ASSERT(amount_fits_12, TXN_AMOUNT_LEN >= 12);
TXN_STATIC_ASSERT(response_code_fits, TXN_RESPONSE_CODE_LEN >= 2);
TXN_STATIC_ASSERT(rrn_is_12, TXN_RRN_LEN == 12);
TXN_STATIC_ASSERT(auth_code_is_6, TXN_AUTH_CODE_LEN == 6);
TXN_STATIC_ASSERT(pin_block_is_8, TXN_PIN_BLOCK_BYTES == 8);
TXN_STATIC_ASSERT(ecd_u8_is_1_byte, sizeof(ecd_u8_t) == 1);
TXN_STATIC_ASSERT(ecd_u32_has_4_bytes, sizeof(ecd_u32_t) >= 4);

typedef enum txn_op_type_e {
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
} txn_op_type_t;

#define ECD_CSTR_FIXED_DEFINE(name_, length_) char name_[ECD_CSTR_CAP(length_)]
#define ECD_ARRAY_FIXED_DEFINE(type_, name_, length_) type_ name_[length_]




typedef struct ecd_transaction_dto_s {
    txn_op_type_t op;

    

    char      terminal_id[ECD_CSTR_CAP(TXN_TERMINAL_ID_LEN)];
    char      merchant_id[ECD_CSTR_CAP(TXN_MERCHANT_ID_LEN)];
    char      serial_number[ECD_CSTR_CAP(TXN_SERIAL_NUMBER_LEN)];
    char      pos_code[ECD_CSTR_CAP(TXN_POS_CODE_LEN)];
    char      nii[ECD_CSTR_CAP(TXN_NII_LEN)];
    char      entry_mode[ECD_CSTR_CAP(TXN_ENTRY_MODE_LEN)];
    char      conn_type[ECD_CSTR_CAP(TXN_CONN_TYPE_LEN)];
    char      lang_code[ECD_CSTR_CAP(TXN_LANG_CODE_LEN)];
    char      app_info[ECD_CSTR_CAP(TXN_APP_INFO_LEN)];
    char      device_info[ECD_CSTR_CAP(TXN_DEVICE_INFO_LEN)];
    char      terminal_ip[ECD_CSTR_CAP(TXN_TERMINAL_IP_LEN)];

    ecd_u32_t stan;
    char      local_time[ECD_CSTR_CAP(TXN_LOCAL_TIME_LEN)];
    char      local_date[ECD_CSTR_CAP(TXN_LOCAL_DATE_LEN)];
    char      orig_date_yyyymmdd[ECD_CSTR_CAP(TXN_ORIG_DATE_LEN)];

    char      pan[ECD_CSTR_CAP(TXN_PAN_LEN)];
    char      track2[ECD_CSTR_CAP(TXN_TRACK2_LEN)];
    ecd_u8_t  pin_block[TXN_PIN_BLOCK_BYTES];
    bool      has_pin_block;

    char      amount[ECD_CSTR_CAP(TXN_AMOUNT_LEN)];
    char      avail_balance[ECD_CSTR_CAP(TXN_BALANCE_LEN)];
    char      ledger_balance[ECD_CSTR_CAP(TXN_BALANCE_LEN)];

    char      operator_code[ECD_CSTR_CAP(TXN_OPERATOR_CODE_LEN)];
    char      mobile_number[ECD_CSTR_CAP(TXN_MOBILE_NUMBER_LEN)];
    char      bill_id[ECD_CSTR_CAP(TXN_BILL_ID_LEN)];
    char      pay_id[ECD_CSTR_CAP(TXN_PAY_ID_LEN)];
    char      sale_id[ECD_CSTR_CAP(TXN_SALE_ID_LEN)];

    char      response_code[ECD_CSTR_CAP(TXN_RESPONSE_CODE_LEN)];
    char      rrn[ECD_CSTR_CAP(TXN_RRN_LEN)];
    char      auth_code[ECD_CSTR_CAP(TXN_AUTH_CODE_LEN)];

    char      out_mac_key_hex[ECD_CSTR_CAP(TXN_KEY_HEX_LEN)];
    char      out_mac_kcv_hex[ECD_CSTR_CAP(TXN_KCV_HEX_LEN)];
    char      out_pin_key_hex[ECD_CSTR_CAP(TXN_KEY_HEX_LEN)];
    char      out_pin_kcv_hex[ECD_CSTR_CAP(TXN_KCV_HEX_LEN)];
    char      out_data_key_hex[ECD_CSTR_CAP(TXN_KEY_HEX_LEN)];
    char      out_data_kcv_hex[ECD_CSTR_CAP(TXN_KCV_HEX_LEN)];
    char      out_merchant_name[ECD_CSTR_CAP(TXN_MERCHANT_NAME_LEN)];
    char      out_merchant_phone[ECD_CSTR_CAP(TXN_MERCHANT_PHONE_LEN)];
    char      out_postal_code[ECD_CSTR_CAP(TXN_POSTAL_CODE_LEN)];
    char      out_switch_ip[ECD_CSTR_CAP(TXN_SWITCH_IP_LEN)];
    char      out_switch_port[ECD_CSTR_CAP(TXN_SWITCH_PORT_LEN)];

    char      out_voucher_serial[ECD_CSTR_CAP(TXN_VOUCHER_SERIAL_LEN)];
    char      out_voucher_pin[ECD_CSTR_CAP(TXN_VOUCHER_PIN_LEN)];

    char      raw_de48[TXN_DE48_RAW_BYTES];
    ecd_u32_t raw_de48_len;     /* number of valid bytes in raw_de48 */
} ecd_transaction_dto_t;

typedef ecd_transaction_dto_t transaction_dto_t;

#endif /* TRANSACTION_DTO_H */
