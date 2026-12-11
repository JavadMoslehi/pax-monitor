#ifndef APP_ISO8583_SWITCH_ADAPTER_H
#define APP_ISO8583_SWITCH_ADAPTER_H

#include "app/iso8583/switch_adapter_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct switch_adapter_s {
    const switch_adapter_ops_t *ops;
    void                       *ctx;
} switch_adapter_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_ISO8583_SWITCH_ADAPTER_H */
