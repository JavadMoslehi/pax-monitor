#ifndef PAL_MODEL_H
#define PAL_MODEL_H
#include "hps/base/hps_bool_type.h"

/* Stable IDs retained for the existing settings and reporting code. */
#define DEVICE_MODEL_D210_COLOR     1
#define DEVICE_MODEL_S910_COLOR     2
#define DEVICE_MODEL_S910_MONO      3
#define DEVICE_MODEL_S80_COLOR      4
#define DEVICE_MODEL_S80_MONO       5
#define DEVICE_MODEL_S90_MONO       6
#define DEVICE_MODEL_S90_COLOR      7
#define DEVICE_MODEL_S58_MONO       8
#define DEVICE_MODEL_S58_COLOR      9
#define DEVICE_MODEL_UNKNOWN        10
#define DEVICE_MODEL_S80_COLOR_GPRS 11
#define DEVICE_MODEL_S80_MONO_GPRS  12

typedef struct pal_model_features_s {
    bool color;
    bool fixed_link;
    bool reconnect_before_followup;
    bool reconnect_on_low_power;
} pal_model_features_t;

pal_model_features_t pal_model_features_make(int model);
#endif
