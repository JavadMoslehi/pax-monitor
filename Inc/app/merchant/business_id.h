#ifndef BUSINESS_ID_H
#define BUSINESS_ID_H
#include "hps/string/hps_fixed_str.h"

#include "app/merchant/merchant.h"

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
    hps_cstr_field(terminal_id, 8);
    Merchant merchant;
} business_id_t;

void  business_id_reset_terminal_id(business_id_t *thisBusinessId);
void  business_id_reset_merchant_id(business_id_t *thisBusinessId);
void  business_id_reset_merchant_name(business_id_t *thisBusinessId);
void  business_id_reset_merchant_address(business_id_t *thisBusinessId);
void  business_id_reset_merchant_phone_number(business_id_t *thisBusinessId);
void  business_id_reset_merchant_postal_code(business_id_t *thisBusinessId);
void  business_id_reset(business_id_t *thisBusinessId);
void  business_id_array_reset(business_id_t businessId[], int business_id_length);

void  business_id_set_terminal_id(business_id_t *thisBusinessId, char *terminal_id);
char *business_id_get_terminal_id(business_id_t *thisBusinessId);
void  business_id_set_merchant_id(business_id_t *thisBusinessId, char *merchant_id);
char *business_id_get_merchant_id(business_id_t *thisBusinessId);
void  business_id_set_merchant_name(business_id_t *thisBusinessId, char *merchant_name);
char *business_id_get_merchant_name(business_id_t *thisBusinessId);
void  business_id_set_merchant_address(business_id_t *thisBusinessId, char *merchant_address);
char *business_id_get_merchant_address(business_id_t *thisBusinessId);
void  business_id_set_merchant_phone_number(business_id_t *thisBusinessId, char *merchant_phone_number);
char *business_id_get_merchant_phone_number(business_id_t *thisBusinessId);
void  business_id_set_merchant_postal_code(business_id_t *thisBusinessId, char *merchant_postal_code);
char *business_id_get_merchant_postal_code(business_id_t *thisBusinessId);

char *business_id_to_string(business_id_t *thisBusinessId, char *output_string);

#ifdef __cplusplus
}
#endif

#endif /* BUSINESS_ID_H */
