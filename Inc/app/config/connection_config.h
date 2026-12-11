#ifndef APP_CONFIG_CONNECTION_CONFIG_H
#define APP_CONFIG_CONNECTION_CONFIG_H

#include "app/config/net_setting.h"

typedef struct connectionConfig
{
	char sale_and_balancetpdu[5 + 1];
	net_setting netSetting;
}connection_config;

#endif /* APP_CONFIG_CONNECTION_CONFIG_H */
