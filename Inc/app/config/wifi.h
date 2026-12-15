#ifndef APP_CONFIG_WIFI_H
#define APP_CONFIG_WIFI_H
#include "hps/string/hps_fixed_str.h"


typedef struct {
	hps_cstr_field(local_ip, 16);
	unsigned short local_port;

	hps_cstr_field(ssid, 31);
	hps_cstr_field(password, 63);

	hps_cstr_field(subnet_mask, 16);
	hps_cstr_field(gate_way, 16);

	hps_cstr_field(dns1, 16);
	hps_cstr_field(dns2, 16);
	int encrypted_mode;
	int encrypted_index;
	int dhcp_flag;
	hps_cstr_field(reseved, 29);
} wifi_settings_t;

#endif /* APP_CONFIG_WIFI_H */
