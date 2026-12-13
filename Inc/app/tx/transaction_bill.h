#ifndef APP_TRANSACTION_BILL_H
#define APP_TRANSACTION_BILL_H

#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_types_limits.h"

typedef struct {
    hps_cstr_field(bill_id, MAXIMUM_NUMBER_OF_BIIL_ID);
    hps_cstr_field(payment_id, MAXIMUM_NUMBER_OF_PAY_ID);
} transaction_bill_t;

#endif /* APP_TRANSACTION_BILL_H */
