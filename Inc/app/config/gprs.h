#ifndef APP_CONFIG_GPRS_H
#define APP_CONFIG_GPRS_H


typedef struct {
	char apn[16 + 1];
	char host_ip[16 + 1];
	unsigned short host_port;
	unsigned short localPort;
	char reserved[29];
	unsigned char saved_setup_type; /* Explicit network selection stored by the setup wizard. */
} Gprs;

#endif /* APP_CONFIG_GPRS_H */
