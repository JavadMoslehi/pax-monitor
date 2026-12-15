#ifndef APP_CONFIG_TERMINAL_BUSINESS_IDS_H
#define APP_CONFIG_TERMINAL_BUSINESS_IDS_H

#include "app/merchant/business_id.h"

typedef struct terminal_business_ids_s {
		//-----------------
		business_id_t main;
		//-----------------
		business_id_t sub[BUSINESS_ID_MAXIMUM_SUB_COUNT];
		int sub_length;
		//-----------------
		business_id_t charge;
		//-----------------
} terminal_business_ids_t;

#endif /* APP_CONFIG_TERMINAL_BUSINESS_IDS_H */
