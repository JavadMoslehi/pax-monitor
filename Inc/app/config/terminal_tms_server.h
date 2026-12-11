#ifndef APP_CONFIG_TERMINAL_TMS_SERVER_H
#define APP_CONFIG_TERMINAL_TMS_SERVER_H

#include "app/time/date_time_type.h"
#include "hps/base/hps_common.h"

typedef struct terminal_tms_server_s {
		DateTime lastConnectingDateTime;
		uint8_t today_try_count;
} terminal_tms_server_t;

#endif /* APP_CONFIG_TERMINAL_TMS_SERVER_H */
