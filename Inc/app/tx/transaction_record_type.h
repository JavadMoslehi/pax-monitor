#ifndef APP_TX_TRANSACTION_RECORD_TYPE_H
#define APP_TX_TRANSACTION_RECORD_TYPE_H

#include "hps/time/hps_datetime_type.h"
#include "app/tx/tx_op_type.h"
#include "app/tx/tx_status.h"
#include "app/tx/tx_rec_terminal_id_text.h"
#include "app/tx/tx_rec_merchant_id_text.h"
#include "app/tx/tx_rec_masked_pan_text.h"
#include "app/tx/tx_rec_amount_text.h"
#include "app/tx/tx_rec_balance_text.h"
#include "app/tx/tx_rec_rrn_text.h"
#include "app/tx/tx_rec_auth_code_text.h"
#include "app/tx/tx_rec_response_code_text.h"
#include "app/tx/tx_rec_bill_id_text.h"
#include "app/tx/tx_rec_pay_id_text.h"
#include "app/tx/tx_rec_sale_id_text.h"
#include "app/tx/tx_rec_voucher_serial_text.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct transaction_record_s {
    tx_op_type_t   op;
    tx_status_t    status;

    uint32_t       stan;
    int32_t        action_code;
    int32_t        comm_error;
    int16_t        shift_id;
    bool           reversed;
    
    
    hps_cstr_field(terminal_id, tx_rec_terminal_id_text_t);
    hps_cstr_field(merchant_id, tx_rec_merchant_id_text_t);
    hps_cstr_field(masked_pan, tx_rec_masked_pan_text_t);

    hps_cstr_field(amount, tx_rec_amount_text_t);
    hps_cstr_field(balance, tx_rec_balance_text_t);

    hps_cstr_field(rrn, tx_rec_rrn_text_t);
    hps_cstr_field(auth_code, tx_rec_auth_code_text_t);
    hps_cstr_field(response_code, tx_rec_response_code_text_t);

    hps_cstr_field(bill_id, tx_rec_bill_id_text_t);
    hps_cstr_field(pay_id, tx_rec_pay_id_text_t);
    hps_cstr_field(sale_id, tx_rec_sale_id_text_t);
    hps_cstr_field(voucher_serial, tx_rec_voucher_serial_text_t);

    hps_datetime_t gregorian_dt;
    hps_datetime_t solar_dt;
} transaction_record_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_TX_TRANSACTION_RECORD_TYPE_H */
