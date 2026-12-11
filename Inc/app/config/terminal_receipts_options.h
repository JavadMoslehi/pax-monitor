#ifndef APP_CONFIG_TERMINAL_RECEIPTS_OPTIONS_H
#define APP_CONFIG_TERMINAL_RECEIPTS_OPTIONS_H

#include "hps/base/hps_stdint.h"

typedef struct terminal_receipts_options_s {
        uint8_t customer_mode;
        uint8_t merchant_mode;
        uint8_t bill_mode;
} terminal_receipts_options_t;

#endif /* APP_CONFIG_TERMINAL_RECEIPTS_OPTIONS_H */
