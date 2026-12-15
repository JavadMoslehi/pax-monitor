#ifndef APP_CONFIG_TRANSACTION_SETTING_H
#define APP_CONFIG_TRANSACTION_SETTING_H
#include "hps/string/hps_fixed_str.h"

#include "app/config/transaction_tpdu.h"

typedef struct {
	hps_cstr_field(pin_block_key, 32);
	hps_cstr_field(mac_key, 32);
	hps_cstr_field(data_key, 32);
	hps_cstr_field(testKey, 32);
	transaction_tpdu_t tpdu;
	unsigned char special_tpdu_status;
	unsigned char sending_confirmation_before_paper_recipt_status;
} transaction_settings_t;//is for terminalConfig

#endif /* APP_CONFIG_TRANSACTION_SETTING_H */
