#ifndef APP_CONFIG_TERMINAL_CONFIGURATION_SERVER_H
#define APP_CONFIG_TERMINAL_CONFIGURATION_SERVER_H

#include "hps/time/hps_datetime_type.h"
#include "hps/base/hps_common.h"

typedef struct terminal_configuration_server_s {
		hps_datetime_t lastConnectionDateTime;
		bool need_to_connect_today;
		uint8_t today_try_count;
		
} terminal_configuration_server_t;

#endif /* APP_CONFIG_TERMINAL_CONFIGURATION_SERVER_H */
