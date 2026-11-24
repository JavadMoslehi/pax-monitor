#ifndef TRANSACTION_DTO_H
#define TRANSACTION_DTO_H

#include "ecd_core_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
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

typedef struct {
    txn_op_type_t op;

    char      terminal_id[9];
    char      merchant_id[16];
    char      serial_number[24];
    char      pos_code[3];
    char      nii[4];
    char      entry_mode[4];
    char      conn_type[4];
    char      lang_code[4];
    char      app_info[32];
    char      device_info[32];
    char      terminal_ip[20];

    ecd_u32_t stan;
    char      local_time[7];
    char      local_date[5];
    char      orig_date_yyyymmdd[9];

    char      pan[20];
    char      track2[40];
    ecd_u8_t  pin_block[8];
    bool      has_pin_block;

    char      amount[13];
    char      avail_balance[16];
    char      ledger_balance[16];

    char      operator_code[8];
    char      mobile_number[16];
    char      bill_id[19];
    char      pay_id[19];
    char      sale_id[32];

    char      response_code[4];
    char      rrn[13];
    char      auth_code[7];

    char      out_mac_key_hex[33];
    char      out_mac_kcv_hex[17];
    char      out_pin_key_hex[33];
    char      out_pin_kcv_hex[17];
    char      out_data_key_hex[33];
    char      out_data_kcv_hex[17];
    char      out_merchant_name[64];
    char      out_merchant_phone[24];
    char      out_postal_code[16];
    char      out_switch_ip[20];
    char      out_switch_port[8];

    char      out_voucher_serial[24];
    char      out_voucher_pin[24];

    char      raw_de48[640];
} transaction_dto_t;

void txndto_init(transaction_dto_t *dto, txn_op_type_t op);
void txndto_clear_sensitive(transaction_dto_t *dto);
bool txndto_extract_pan_from_track2(const char *track2, char *out_pan, size_t out_cap);

#ifdef __cplusplus
}
#endif

#endif /* TRANSACTION_DTO_H */
