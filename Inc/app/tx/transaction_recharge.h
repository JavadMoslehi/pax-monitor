#ifndef APP_TRANSACTION_RECHARGE_H
#define APP_TRANSACTION_RECHARGE_H

#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_types_limits.h"

#include "app/tx/simcard_operator.h"

typedef struct {
    simcard_operator operator_type;
    hps_cstr_field(mobile_number, 11);
    hps_cstr_field(voucher_pin, MAXIMUM_NUMBER_OF_NORMAL_CHARGE_CODE);
    hps_cstr_field(voucher_serial, MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE);
    hps_cstr_field(voucher_amount, MAXIMUM_NUMBER_OF_AMOUNT);
} transaction_recharge_t;

#endif /* APP_TRANSACTION_RECHARGE_H */
