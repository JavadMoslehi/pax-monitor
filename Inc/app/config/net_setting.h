#ifndef APP_CONFIG_NET_SETTING_H
#define APP_CONFIG_NET_SETTING_H

#include "app/config/gprs.h"
#include "app/config/hdlc.h"
#include "app/config/lan.h"
#include "app/config/wifi.h"

typedef struct {
	unsigned char connection_type;
	unsigned char simcard_status;
	unsigned char auto_change_connection_type_status;
	unsigned char ssl_status;
	cellular_settings_t gprs;
	dialup_settings_t hdlc;
	ethernet_settings_t lan;
	wifi_settings_t wifi;
} network_settings_t;

#endif /* APP_CONFIG_NET_SETTING_H */
