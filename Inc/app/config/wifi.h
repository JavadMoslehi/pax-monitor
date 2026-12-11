#ifndef APP_CONFIG_WIFI_H
#define APP_CONFIG_WIFI_H


typedef struct {
	char local_ip[16 + 1];
	unsigned short localPort;

	char ssid[32];
	char password[64];

	char subnet_mask[16 + 1];
	char gate_way[16 + 1];

	char dns1[16 + 1];
	char dns2[16 + 1];
	int encrypted_mode;
	int encrypted_index;
	int dhcp_flag;
	char reseved[30];
} Wifi;

#endif /* APP_CONFIG_WIFI_H */
