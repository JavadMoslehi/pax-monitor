#ifndef APP_ECD_TXN_OP_TYPE_H
#define APP_ECD_TXN_OP_TYPE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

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

#define TXN_OP_TYPE_ITEMS(item_) \
    item_(TXN_OP_NONE, "TXN_OP_NONE") \
    item_(TXN_OP_GET_TERMINAL_INFO, "TXN_OP_GET_TERMINAL_INFO") \
    item_(TXN_OP_GET_TERMINAL_KEYS, "TXN_OP_GET_TERMINAL_KEYS") \
    item_(TXN_OP_BALANCE_INQUIRY, "TXN_OP_BALANCE_INQUIRY") \
    item_(TXN_OP_PURCHASE, "TXN_OP_PURCHASE") \
    item_(TXN_OP_PURCHASE_CONFIRM, "TXN_OP_PURCHASE_CONFIRM") \
    item_(TXN_OP_PURCHASE_REVERSAL, "TXN_OP_PURCHASE_REVERSAL") \
    item_(TXN_OP_TOPUP, "TXN_OP_TOPUP") \
    item_(TXN_OP_TOPUP_CONFIRM, "TXN_OP_TOPUP_CONFIRM") \
    item_(TXN_OP_TOPUP_REVERSAL, "TXN_OP_TOPUP_REVERSAL") \
    item_(TXN_OP_VOUCHER, "TXN_OP_VOUCHER") \
    item_(TXN_OP_VOUCHER_CONFIRM, "TXN_OP_VOUCHER_CONFIRM") \
    item_(TXN_OP_VOUCHER_REVERSAL, "TXN_OP_VOUCHER_REVERSAL") \
    item_(TXN_OP_BILL, "TXN_OP_BILL") \
    item_(TXN_OP_BILL_CONFIRM, "TXN_OP_BILL_CONFIRM") \
    item_(TXN_OP_BILL_REVERSAL, "TXN_OP_BILL_REVERSAL")

HPS_ENUM_DECLARE(txn_op_type_t, txn_op_type, TXN_OP_TYPE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_TXN_OP_TYPE_H */
