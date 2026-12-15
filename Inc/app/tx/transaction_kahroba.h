#ifndef APP_TRANSACTION_KAHROBA_H
#define APP_TRANSACTION_KAHROBA_H
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"

#include "hps/base/hps_common.h"

typedef struct transaction_kahroba_s {
        hps_vec_storage(bin, uint8_t, 6 + 1);
        hps_vec_storage(last4_digits_of_pan, uint8_t, 4 + 1);
        hps_cstr_bytes_field(random_number, uint8_t, 8);
        hps_vec_storage(application_lable, uint8_t, 16 + 1);
        hps_vec_storage(application_id, uint8_t, 30 + 1);
        hps_vec_storage(application_cryptogram, uint8_t, 30 + 1);
        bool    pin_requirement;
} transaction_kahroba_t;

#endif /* APP_TRANSACTION_KAHROBA_H */
