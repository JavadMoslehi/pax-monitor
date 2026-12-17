#include "pal/device/pal_model.h"

pal_model_features_t pal_model_features_make(int model)
{
    pal_model_features_t features = { false, false, false, false };
    switch (model) {
    case DEVICE_MODEL_D210_COLOR:
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S90_COLOR:
    case DEVICE_MODEL_S80_COLOR:
    case DEVICE_MODEL_S58_COLOR:
    case DEVICE_MODEL_S80_COLOR_GPRS:
        features.color = true;
        break;
    default:
        break;
    }
    features.fixed_link = model == DEVICE_MODEL_D210_COLOR ||
        model == DEVICE_MODEL_S910_MONO || model == DEVICE_MODEL_S910_COLOR;
    features.reconnect_before_followup = model == DEVICE_MODEL_S910_COLOR;
    features.reconnect_on_low_power = model == DEVICE_MODEL_D210_COLOR ||
        model == DEVICE_MODEL_S910_MONO || model == DEVICE_MODEL_S90_COLOR ||
        model == DEVICE_MODEL_S90_MONO || model == DEVICE_MODEL_S58_COLOR ||
        model == DEVICE_MODEL_S58_MONO;
    return features;
}
