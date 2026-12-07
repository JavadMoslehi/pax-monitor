#ifndef BUSINESS_ID_H
#define BUSINESS_ID_H

#include <stdio.h>
#include "merchant/merchant.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BUSINESS_ID_MAXIMUM_TERMINAL_ID_LENGTH              8
#define BUSINESS_ID_MAXIMUM_MERCHANT_ID_LENGTH              MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH
#define BUSINESS_ID_MAXIMUM_MERCHANT_NAME_LENGTH            MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH
#define BUSINESS_ID_MAXIMUM_MERCHANT_ADDRESS_LENGTH         MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH
#define BUSINESS_ID_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH    MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH
#define BUSINESS_ID_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH     MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH

#define BUSINESS_ID_MAXIMUM_SUB_COUNT                       20

#define BUSINESS_ID_INDEX_OF_SUB_0   0
#define BUSINESS_ID_INDEX_OF_SUB_1   1
#define BUSINESS_ID_INDEX_OF_SUB_2   2
#define BUSINESS_ID_INDEX_OF_SUB_3   3
#define BUSINESS_ID_INDEX_OF_SUB_4   4
#define BUSINESS_ID_INDEX_OF_SUB_5   5
#define BUSINESS_ID_INDEX_OF_SUB_6   6
#define BUSINESS_ID_INDEX_OF_SUB_7   7
#define BUSINESS_ID_INDEX_OF_SUB_8   8
#define BUSINESS_ID_INDEX_OF_SUB_9   9
#define BUSINESS_ID_INDEX_OF_SUB_10  10
#define BUSINESS_ID_INDEX_OF_SUB_11  11
#define BUSINESS_ID_INDEX_OF_SUB_12  12
#define BUSINESS_ID_INDEX_OF_SUB_13  13
#define BUSINESS_ID_INDEX_OF_SUB_14  14
#define BUSINESS_ID_INDEX_OF_SUB_15  15
#define BUSINESS_ID_INDEX_OF_SUB_16  16
#define BUSINESS_ID_INDEX_OF_SUB_17  17
#define BUSINESS_ID_INDEX_OF_SUB_18  18
#define BUSINESS_ID_INDEX_OF_SUB_19  19

typedef struct {
    char     terminalId[8 + 1];
    Merchant merchant;
} BusinessId;

void  business_id_reset_terminal_id(BusinessId *thisBusinessId);
void  business_id_reset_merchant_id(BusinessId *thisBusinessId);
void  business_id_reset_merchant_name(BusinessId *thisBusinessId);
void  business_id_reset_merchant_address(BusinessId *thisBusinessId);
void  business_id_reset_merchant_phone_number(BusinessId *thisBusinessId);
void  business_id_reset_merchant_postal_code(BusinessId *thisBusinessId);
void  business_id_reset(BusinessId *thisBusinessId);
void  business_id_array_reset(BusinessId businessId[], int business_id_length);

void  business_id_set_terminal_id(BusinessId *thisBusinessId, char *terminalId);
char *business_id_get_terminal_id(BusinessId *thisBusinessId);
void  business_id_set_merchant_id(BusinessId *thisBusinessId, char *merchantId);
char *business_id_get_merchant_id(BusinessId *thisBusinessId);
void  business_id_set_merchant_name(BusinessId *thisBusinessId, char *merchant_name);
char *business_id_get_merchant_name(BusinessId *thisBusinessId);
void  business_id_set_merchant_address(BusinessId *thisBusinessId, char *merchant_address);
char *business_id_get_merchant_address(BusinessId *thisBusinessId);
void  business_id_set_merchant_phone_number(BusinessId *thisBusinessId, char *merchant_phone_number);
char *business_id_get_merchant_phone_number(BusinessId *thisBusinessId);
void  business_id_set_merchant_postal_code(BusinessId *thisBusinessId, char *merchant_postal_code);
char *business_id_get_merchant_postal_code(BusinessId *thisBusinessId);

char *business_id_to_string(BusinessId *thisBusinessId, char *output_string);

#ifdef __cplusplus
}
#endif

#endif /* BUSINESS_ID_H */
