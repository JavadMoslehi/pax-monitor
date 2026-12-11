#ifndef APP_CONFIG_TERMINAL_OPTIONS_H
#define APP_CONFIG_TERMINAL_OPTIONS_H

#include "app/config/terminal_display_options.h"
#include "app/config/terminal_receipts_options.h"
#include "app/config/terminal_pinpad_options.h"
#include "app/config/terminal_sales_options.h"
#include "hps/base/hps_stdint.h"

typedef struct {
    terminal_display_options_t display;
    terminal_receipts_options_t receipts;
    terminal_pinpad_options_t pinpad;
    terminal_sales_options_t sales;
} terminal_options_t;

#endif /* APP_CONFIG_TERMINAL_OPTIONS_H */
