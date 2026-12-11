#ifndef APP_TRANSACTION_KAHROBA_H
#define APP_TRANSACTION_KAHROBA_H

#include "hps/base/hps_common.h"

typedef struct transaction_kahroba_s {
        uint8_t bin[6 + 1];
        uint8_t last4_digits_of_pan[4 + 1];
        uint8_t random_number[8 + 1];
        uint8_t application_lable[16 + 1];
        uint8_t application_id[30 + 1];
        uint8_t application_cryptogram[30 + 1];
        bool    pin_requirement;
} transaction_kahroba_t;

#endif /* APP_TRANSACTION_KAHROBA_H */
