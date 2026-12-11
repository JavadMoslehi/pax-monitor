#ifndef APP_CONFIG_LAN_H
#define APP_CONFIG_LAN_H


typedef struct {
	char host_ip[16 + 1];
	char local_ip[16 + 1];
	unsigned short host_port;
	char broadcast_ip_address[15 + 1];
	char sub_network_mask[15 + 1];
	unsigned short localPort;
} Lan;

#endif /* APP_CONFIG_LAN_H */
