#ifndef PAL_WIFI_CONNECTION_CONFIG_H
#define PAL_WIFI_CONNECTION_CONFIG_H

typedef struct tagWifiConfig {
	char			local_ip_address[15 + 1];
	char			sub_network_mask[15 + 1];
	char			gate_way[15 + 1];
	char			dns1[15 + 1];
	char			dns2[15 + 1];
	char			ssid[21/*31*/ + 1];
	char			password[63 + 1];
	unsigned char   secure_mode_status;
} wifi_connection_config;

#endif /* PAL_WIFI_CONNECTION_CONFIG_H */
