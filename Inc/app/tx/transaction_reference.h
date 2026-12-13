#ifndef APP_TRANSACTION_REFERENCE_H
#define APP_TRANSACTION_REFERENCE_H

#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_types_limits.h"

typedef struct {
    int stan;
    hps_cstr_field(rrn, MAXIMUM_NUMBER_OF_REFERENCE_NUMBER);
} transaction_reference_t;

#endif /* APP_TRANSACTION_REFERENCE_H */
