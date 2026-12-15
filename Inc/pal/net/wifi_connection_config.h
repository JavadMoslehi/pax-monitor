#ifndef PAL_WIFI_CONNECTION_CONFIG_H
#define PAL_WIFI_CONNECTION_CONFIG_H
#include "hps/string/hps_fixed_str.h"

typedef struct tagWifiConfig {
	hps_cstr_field(local_ip_address, 15);
	hps_cstr_field(sub_network_mask, 15);
	hps_cstr_field(gate_way, 15);
	hps_cstr_field(dns1, 15);
	hps_cstr_field(dns2, 15);
	hps_cstr_field(ssid, 32);
	hps_cstr_field(password, 63);
	unsigned char   secure_mode_status;
} wifi_connection_config_t;

#endif /* PAL_WIFI_CONNECTION_CONFIG_H */
