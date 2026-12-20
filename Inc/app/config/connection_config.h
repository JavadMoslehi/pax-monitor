#ifndef APP_CONFIG_CONNECTION_CONFIG_H
#define APP_CONFIG_CONNECTION_CONFIG_H
#include "hps/string/hps_fixed_str.h"

#include "app/config/net_setting.h"

typedef struct connectionConfig
{
	hps_cstr_field(sale_and_balancetpdu, 5);
	network_settings_t netSetting;
}connection_config;

connection_config get_connection_config(void);
connection_config get_test_unit_connection_config(void);
void set_connection_config(connection_config config);

#endif /* APP_CONFIG_CONNECTION_CONFIG_H */
