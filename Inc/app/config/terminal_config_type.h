#ifndef APP_CONFIG_TERMINAL_CONFIG_TYPE_H
#define APP_CONFIG_TERMINAL_CONFIG_TYPE_H

#include "app/config/terminal_business_ids.h"
#include "app/config/terminal_configuration_server.h"
#include "app/config/terminal_tms_server.h"
#include "app/config/sharing.h"
#include "app/config/transaction_setting.h"
#include "app/config/net_setting.h"
#include "app/config/business_setting.h"
#include "app/config/support_setting.h"
#include "app/config/terminal_options.h"
#include "hps/time/hps_datetime_type.h"
#include "app/tx/qr.h"
#include "hal/card/pinpad_setting.h"
#include "hal/device/hardware_specification.h"
#include "hps/base/hps_common.h"

/* Independently owned terminal settings used by the application. */
extern business_setting g_terminal_business_settings;
extern transaction_setting g_terminal_transaction_settings;
extern net_setting g_terminal_network_settings;
extern support_setting g_terminal_support_settings;
extern Qr g_terminal_qr;
extern int g_terminal_merchant_password;
extern unsigned char g_terminal_menu_status[9 + 1];
extern terminal_options_t g_terminal_options;
extern unsigned char g_terminal_pc_pos_connection_type;
extern unsigned char g_terminal_pc_pos_status;
extern unsigned char g_terminal_external_device;
extern unsigned short g_terminal_u_ecr_port;
extern unsigned char g_terminal_sleep_status;
extern unsigned char g_terminal_two_line_status;
extern unsigned char g_terminal_receipt_sign_status;
extern int g_terminal_receipt_sign_lines;
extern char g_terminal_additional_data[150];
extern char g_terminal_advertising_text[192];
extern sharing g_terminal_sharings[5];
extern char g_terminal_config_update_date_time[12 + 1];

#endif /* APP_CONFIG_TERMINAL_CONFIG_TYPE_H */
