#ifndef APP_TRANSACTION_BALANCE_H
#define APP_TRANSACTION_BALANCE_H

#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_types_limits.h"

typedef struct {
    hps_cstr_field(available, MAXIMUM_NUMBER_OF_AMOUNT);
    hps_cstr_field(withdrawable, MAXIMUM_NUMBER_OF_AMOUNT);
    hps_cstr_field(ledger, MAXIMUM_NUMBER_OF_AMOUNT);
} transaction_balance_t;

#endif /* APP_TRANSACTION_BALANCE_H */
