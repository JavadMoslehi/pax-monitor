#ifndef APP_CONFIG_TRANSACTION_TPDU_H
#define APP_CONFIG_TRANSACTION_TPDU_H

typedef struct transaction_tpdu_s {
		char sale_and_balance[5];
		char bill_payment[5];
		char charge[5];
		char topup[5];
		char vas[5];
} transaction_tpdu_t;

#endif /* APP_CONFIG_TRANSACTION_TPDU_H */
