#ifndef APP_CONFIG_TERMINAL_SALES_OPTIONS_H
#define APP_CONFIG_TERMINAL_SALES_OPTIONS_H

#include "hps/base/hps_stdint.h"

typedef struct terminal_sales_options_s {
        uint8_t purchase_mode; /* terminal_purchase_mode_t */
        uint8_t purchase_id_is_national_id;
} terminal_sales_options_t;

#endif /* APP_CONFIG_TERMINAL_SALES_OPTIONS_H */
