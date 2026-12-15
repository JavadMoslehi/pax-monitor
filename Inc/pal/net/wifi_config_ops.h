#ifndef PAL_WIFI_CONFIG_OPS_H
#define PAL_WIFI_CONFIG_OPS_H

#include "hps/base/hps_bool_type.h"
#include "pal/net/wifi_connection_config.h"

typedef struct wifi_config_ops_s {
    bool (*load_config)(wifi_connection_config_t *out_cfg, unsigned char *out_dhcp_flag);
    bool (*save_config)(const wifi_connection_config_t *in_cfg);
    void (*reset_config)(void);
} wifi_config_ops_t;

#endif /* PAL_WIFI_CONFIG_OPS_H */
