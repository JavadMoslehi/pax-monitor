#ifndef APP_CONFIG_TRANSACTION_SETTING_H
#define APP_CONFIG_TRANSACTION_SETTING_H

#include "app/config/transaction_tpdu.h"

typedef struct {
	int current_trace_number;
	char pin_block_key[32 + 1];
	char mac_key[32 + 1];
	char data_key[32 + 1];
	char testKey[32 + 1];
	transaction_tpdu_t tpdu;
	unsigned char special_tpdu_status;
	unsigned char sending_confirmation_before_paper_recipt_status;
} transaction_setting;//is for terminalConfig

#endif /* APP_CONFIG_TRANSACTION_SETTING_H */
