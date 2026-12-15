#ifndef APP_CONFIG_SHIFT_TYPE_H
#define APP_CONFIG_SHIFT_TYPE_H
#include "hps/string/hps_fixed_str.h"

#include "app/time/date_time.h"

typedef struct {
	hps_cstr_field(shift_code, 3);
	short    shift_number;
	hps_datetime_t startGregorianDateTime;
	hps_datetime_t endGregorianDateTime;
	int      number_of_total_transactions;
	int      number_of_purchase_transactions;
	int      number_of_charge_transactions;
	int      number_of_bill_transactions;
	hps_cstr_field(amount_of_purchase_transactions, 12);
	hps_cstr_field(amount_of_charge_transactions, 12);
	hps_cstr_field(amount_of_bill_transactions, 12);
} terminal_shift_t;

#endif /* APP_CONFIG_SHIFT_TYPE_H */
