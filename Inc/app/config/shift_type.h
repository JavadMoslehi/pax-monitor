#ifndef APP_CONFIG_SHIFT_TYPE_H
#define APP_CONFIG_SHIFT_TYPE_H

#include "app/time/date_time.h"

typedef struct {
	char     shift_code[3 + 1];
	short    shift_number;
	hps_datetime_t startGregorianDateTime;
	hps_datetime_t endGregorianDateTime;
	int      number_of_total_transactions;
	int      number_of_purchase_transactions;
	int      number_of_charge_transactions;
	int      number_of_bill_transactions;
	char     amount_of_purchase_transactions[12 + 1];
	char     amount_of_charge_transactions[12 + 1];
	char     amount_of_bill_transactions[12 + 1];
} Shift;

#endif /* APP_CONFIG_SHIFT_TYPE_H */
