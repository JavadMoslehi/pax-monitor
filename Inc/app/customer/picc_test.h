#ifndef APP_PICC_TEST_H
#define APP_PICC_TEST_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	PICC_NOT_OK,
	PICC_OK,
	PICC_NOT_EXIST,
	PICC_CANCELED,
}picc_test;

#define PICC_TEST_ITEMS(item_) \
    item_(PICC_NOT_OK, "PICC_NOT_OK") \
    item_(PICC_OK, "PICC_OK") \
    item_(PICC_NOT_EXIST, "PICC_NOT_EXIST") \
    item_(PICC_CANCELED, "PICC_CANCELED")

HPS_ENUM_DECLARE(picc_test, picc_test, PICC_TEST_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_PICC_TEST_H */
