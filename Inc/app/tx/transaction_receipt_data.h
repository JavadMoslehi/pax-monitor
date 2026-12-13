#ifndef APP_TRANSACTION_RECEIPT_DATA_H
#define APP_TRANSACTION_RECEIPT_DATA_H

#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"

typedef struct {
    int print_type;
    bool secondary_print;
    bool is_test;
    int picc_status;
    short shift_number;
    hps_cstr_field(pos_id, 12);
} transaction_receipt_data_t;

#endif /* APP_TRANSACTION_RECEIPT_DATA_H */
