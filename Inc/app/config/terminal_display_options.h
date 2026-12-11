#ifndef APP_CONFIG_TERMINAL_DISPLAY_OPTIONS_H
#define APP_CONFIG_TERMINAL_DISPLAY_OPTIONS_H

#include "hps/base/hps_stdint.h"

typedef struct terminal_display_options_s {
        uint8_t compact_mode;
        uint8_t language;
} terminal_display_options_t;

#endif /* APP_CONFIG_TERMINAL_DISPLAY_OPTIONS_H */
