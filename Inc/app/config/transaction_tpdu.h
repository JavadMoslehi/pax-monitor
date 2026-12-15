#ifndef APP_CONFIG_TRANSACTION_TPDU_H
#define APP_CONFIG_TRANSACTION_TPDU_H
#include "hps/string/hps_fixed_str.h"

typedef struct transaction_tpdu_s {
		hps_cstr_field(sale_and_balance, 4);
		hps_cstr_field(bill_payment, 4);
		hps_cstr_field(charge, 4);
		hps_cstr_field(topup, 4);
		hps_cstr_field(vas, 4);
} transaction_tpdu_t;

#endif /* APP_CONFIG_TRANSACTION_TPDU_H */
