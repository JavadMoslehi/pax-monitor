#ifndef APP_CONFIG_CONNECTION_CONFIG_H
#define APP_CONFIG_CONNECTION_CONFIG_H
#include "hps/string/hps_fixed_str.h"

#include "app/config/net_setting.h"

typedef struct connectionConfig
{
	hps_cstr_field(sale_and_balancetpdu, 5);
	network_settings_t netSetting;
}connection_config;

#endif /* APP_CONFIG_CONNECTION_CONFIG_H */
