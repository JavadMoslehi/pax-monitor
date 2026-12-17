#ifndef HAL_SETTINGS_H
#define HAL_SETTINGS_H
#include "hps/base/hps_common.h"

/* Bound once at link time. Values stay live when the operator changes settings. */
typedef enum hal_route_e {
    HAL_ROUTE_UNCHANGED, HAL_ROUTE_LAN, HAL_ROUTE_WIFI, HAL_ROUTE_CELLULAR
} hal_route_t;

typedef struct hal_settings_s {
    bool (*cellular)(void);
    bool (*compact)(void);
    unsigned int (*foreground)(void);
    unsigned int (*background)(void);
    void (*toggle_density)(void);
    hal_route_t (*route)(void);
} hal_settings_t;
extern const hal_settings_t hal_settings;
#endif
