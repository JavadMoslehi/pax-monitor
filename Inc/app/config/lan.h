#ifndef APP_CONFIG_LAN_H
#define APP_CONFIG_LAN_H
#include "hps/string/hps_fixed_str.h"


typedef struct {
	hps_cstr_field(host_ip, 16);
	hps_cstr_field(local_ip, 16);
	unsigned short host_port;
	hps_cstr_field(broadcast_ip_address, 15);
	hps_cstr_field(sub_network_mask, 15);
	unsigned short local_port;
} ethernet_settings_t;

#endif /* APP_CONFIG_LAN_H */
