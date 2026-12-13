#ifndef PAL_MONITOR_PAL_TERMINAL_CAPABILITIES_H
#define PAL_MONITOR_PAL_TERMINAL_CAPABILITIES_H

#include "hps/base/hps_bool_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct pal_terminal_capabilities_s {
    bool has_modem;
    bool has_ethernet;
    bool has_cellular;
    bool has_wifi;
    bool has_contactless;
    bool has_contact;
} pal_terminal_capabilities_t;

unsigned char pal_system_get_model(void);
pal_terminal_capabilities_t pal_system_get_capabilities(pal_terminal_capabilities_t *out);

#ifdef __cplusplus
}
#endif

#endif
