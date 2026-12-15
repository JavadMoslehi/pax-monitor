#ifndef APP_CONFIG_TERMINAL_CONFIG_TYPE_H
#define APP_CONFIG_TERMINAL_CONFIG_TYPE_H
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"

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
extern transaction_settings_t g_terminal_transaction_settings;
extern network_settings_t g_terminal_network_settings;
extern support_setting g_terminal_support_settings;
extern qr_code_t g_terminal_qr;
extern int g_terminal_merchant_password;
extern hps_vec_storage(g_terminal_menu_status, unsigned char, 9 + 1);
extern terminal_options_t g_terminal_options;
extern unsigned char g_terminal_pc_pos_connection_type;
extern unsigned char g_terminal_pc_pos_status;
extern unsigned char g_terminal_external_device;
extern unsigned short g_terminal_u_ecr_port;
extern unsigned char g_terminal_sleep_status;
extern unsigned char g_terminal_two_line_status;
extern unsigned char g_terminal_receipt_sign_status;
extern int g_terminal_receipt_sign_lines;
hps_cstr_extern(g_terminal_additional_data, 149);
hps_cstr_extern(g_terminal_advertising_text, 191);
extern sharing g_terminal_sharings[5];
hps_cstr_extern(g_terminal_config_update_date_time, 12);

#endif /* APP_CONFIG_TERMINAL_CONFIG_TYPE_H */
