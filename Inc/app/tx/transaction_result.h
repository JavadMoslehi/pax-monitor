#ifndef APP_TRANSACTION_RESULT_H
#define APP_TRANSACTION_RESULT_H

#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_types_limits.h"

typedef struct {
    int action_code;
    int communication_error;
    hps_cstr_field(authorization_code, 6);
    bool reversed;
} transaction_result_t;

#endif /* APP_TRANSACTION_RESULT_H */
