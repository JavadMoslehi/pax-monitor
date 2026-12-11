#ifndef APP_CONFIG_TERMINAL_PINPAD_OPTIONS_H
#define APP_CONFIG_TERMINAL_PINPAD_OPTIONS_H

#include "hps/base/hps_stdint.h"

typedef struct terminal_pinpad_options_s {
        uint8_t pin_entry_mode;
        uint8_t magstripe_enabled;
        uint8_t pin_entry_on_both_devices;
} terminal_pinpad_options_t;

#endif /* APP_CONFIG_TERMINAL_PINPAD_OPTIONS_H */
