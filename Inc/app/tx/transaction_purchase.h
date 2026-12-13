#ifndef APP_TRANSACTION_PURCHASE_H
#define APP_TRANSACTION_PURCHASE_H

#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_types_limits.h"

typedef struct {
    hps_cstr_field(sale_id, MAXIMUM_NUMBER_OF_SALE_ID);
    hps_cstr_field(quantity, 2);
    hps_cstr_field(tip, MAXIMUM_NUMBER_OF_AMOUNT);
    hps_cstr_field(invoice_number, 7);
    hps_cstr_field(customer_id, 8);
    hps_cstr_field(user_id, 8);
} transaction_purchase_t;

#endif /* APP_TRANSACTION_PURCHASE_H */
