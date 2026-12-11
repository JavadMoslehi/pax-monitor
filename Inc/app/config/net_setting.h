#ifndef APP_CONFIG_NET_SETTING_H
#define APP_CONFIG_NET_SETTING_H

#include "app/config/gprs.h"
#include "app/config/hdlc.h"
#include "app/config/lan.h"
#include "app/config/wifi.h"

typedef struct {
	unsigned char connectionType;
	unsigned char simcard_status;
	unsigned char auto_change_connection_type_status;
	unsigned char ssl_status;
	Gprs gprs;
	Hdlc hdlc;
	Lan lan;
	Wifi wifi;
} net_setting;

#endif /* APP_CONFIG_NET_SETTING_H */
