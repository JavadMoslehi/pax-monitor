#ifndef HAL_SETTINGS_H
#define HAL_SETTINGS_H
#include "hps/base/hps_common.h"

/* Bound once at link time. Values stay live when the operator changes settings. */
typedef struct hal_settings_s {
    bool (*cellular)(void);
    bool (*compact)(void);
    unsigned int (*foreground)(void);
    unsigned int (*background)(void);
    void (*toggle_density)(void);
} hal_settings_t;
extern const hal_settings_t hal_settings;
#endif
