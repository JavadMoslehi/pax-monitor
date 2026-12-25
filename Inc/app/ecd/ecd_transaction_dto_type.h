#ifndef APP_ECD_ECD_TRANSACTION_DTO_TYPE_H
#define APP_ECD_ECD_TRANSACTION_DTO_TYPE_H

#include "app/tx/venon.h"
#include "app/ecd/ecd_terminal_id.h"
#include "app/ecd/ecd_merchant_id.h"
#include "app/ecd/ecd_serial_number.h"
#include "app/ecd/ecd_pos_code.h"
#include "app/ecd/ecd_nii.h"
#include "app/ecd/ecd_entry_mode.h"
#include "app/ecd/ecd_conn_type.h"
#include "app/ecd/ecd_lang_code.h"
#include "app/ecd/ecd_app_info.h"
#include "app/ecd/ecd_device_info.h"
#include "app/ecd/ecd_ip_addr.h"
#include "app/ecd/ecd_local_time.h"
#include "app/ecd/ecd_local_date.h"
#include "app/ecd/ecd_orig_date.h"
#include "app/ecd/ecd_pan.h"
#include "app/ecd/ecd_track2.h"
#include "app/ecd/ecd_pin_block.h"
#include "app/ecd/ecd_amount.h"
#include "app/ecd/ecd_balance.h"
#include "app/ecd/ecd_operator_code.h"
#include "app/ecd/ecd_mobile_number.h"
#include "app/ecd/ecd_bill_id.h"
#include "app/ecd/ecd_pay_id.h"
#include "app/ecd/ecd_sale_id.h"
#include "app/ecd/ecd_response_code.h"
#include "app/ecd/ecd_rrn.h"
#include "app/ecd/ecd_auth_code.h"
#include "app/ecd/ecd_key_hex.h"
#include "app/ecd/ecd_kcv_hex.h"
#include "app/ecd/ecd_merchant_name.h"
#include "app/ecd/ecd_merchant_phone.h"
#include "app/ecd/ecd_postal_code.h"
#include "app/ecd/ecd_switch_port.h"
#include "app/ecd/ecd_voucher_code.h"
#include "app/ecd/ecd_raw_de48.h"
#include "app/ecd/txn_op_type.h"

#ifdef __cplusplus
extern "C" {
#endif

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
    uint32_t            stan;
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
    venon_t              venon;
    venon_registration_t venon_registration;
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

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_TRANSACTION_DTO_TYPE_H */
