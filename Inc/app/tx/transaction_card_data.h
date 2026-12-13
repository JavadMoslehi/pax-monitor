#ifndef APP_TRANSACTION_CARD_DATA_H
#define APP_TRANSACTION_CARD_DATA_H

#include "hps/base/hps_common.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_types_limits.h"

typedef struct {
    hps_cstr_field(track2, 39);
    hps_cstr_field(encrypted_pin, 16);
} transaction_card_data_t;

#endif /* APP_TRANSACTION_CARD_DATA_H */
