#ifndef APP_CUSTOMER_RESULT_H
#define APP_CUSTOMER_RESULT_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	CUSTOMER_OK,
	CUSTOMER_NOK,
	CUSTOMER_FAIL
} customer_result_t;

#define CUSTOMER_RESULT_ITEMS(item_) \
    item_(CUSTOMER_OK, "CUSTOMER_OK") \
    item_(CUSTOMER_NOK, "CUSTOMER_NOK") \
    item_(CUSTOMER_FAIL, "CUSTOMER_FAIL")

HPS_ENUM_DECLARE(customer_result_t, customer_result, CUSTOMER_RESULT_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_CUSTOMER_RESULT_H */
