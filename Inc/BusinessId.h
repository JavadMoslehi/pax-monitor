#ifndef _BUSINESSID_H
#define _BUSINESSID_H


#include <stdio.h>
#include <string.h>
#include "hps/hps_fixed_str.h"
#include <hps/hps_fixed_vec.h>
#define MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH            15
#define MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH          32
#define MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH       32
#define MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH  18
#define MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH   10
typedef struct merchant_s {
    hps_cstr_field(id, MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH);
    hps_cstr_field(name, MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH);
    hps_cstr_field(address, MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH);
    hps_cstr_field(phoneNumber, MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH);
    hps_cstr_field(postalCode, MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH);
} merchant_t;

typedef merchant_t Merchant;



//-----------------------------------------------------------------------------------------------------------------------------------------------
#define BUSINESS_ID_MAXIMUM_TERMINAL_ID_LENGTH				8
#define BUSINESS_ID_MAXIMUM_MERCHANT_ID_LENGTH				MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH
#define BUSINESS_ID_MAXIMUM_MERCHANT_NAME_LENGTH			MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH
#define BUSINESS_ID_MAXIMUM_MERCHANT_ADDRESS_LENGTH			MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH
#define BUSINESS_ID_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH	MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH
#define BUSINESS_ID_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH		MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH
//-----------------------------------------------------------------------------------------------------------------------------------------------
#define BUSINESS_ID_MAXIMUM_SUB_COUNT						20
//-----------------------------------------------------------------------------------------------------------------------------------------------
#define BUSINESS_ID_INDEX_OF_SUB_0							0
#define BUSINESS_ID_INDEX_OF_SUB_1							1
#define BUSINESS_ID_INDEX_OF_SUB_2							2
#define BUSINESS_ID_INDEX_OF_SUB_3							3
#define BUSINESS_ID_INDEX_OF_SUB_4							4
#define BUSINESS_ID_INDEX_OF_SUB_5							5
#define BUSINESS_ID_INDEX_OF_SUB_6							6	
#define BUSINESS_ID_INDEX_OF_SUB_7							7	
#define BUSINESS_ID_INDEX_OF_SUB_8							8	
#define BUSINESS_ID_INDEX_OF_SUB_9							9	
#define BUSINESS_ID_INDEX_OF_SUB_10							10
#define BUSINESS_ID_INDEX_OF_SUB_11							11
#define BUSINESS_ID_INDEX_OF_SUB_12							12
#define BUSINESS_ID_INDEX_OF_SUB_13							13
#define BUSINESS_ID_INDEX_OF_SUB_14							14
#define BUSINESS_ID_INDEX_OF_SUB_15							15
#define BUSINESS_ID_INDEX_OF_SUB_16							16
#define BUSINESS_ID_INDEX_OF_SUB_17							17
#define BUSINESS_ID_INDEX_OF_SUB_18							18
#define BUSINESS_ID_INDEX_OF_SUB_19							19
//-----------------------------------------------------------------------------------------------------------------------------------------------
typedef struct {
	char terminalId[8 + 1];
	Merchant merchant;
} BusinessId;
//-----------------------------------------------------------------------------------------------------------------------------------------------
void businessId_resetTerminalId(BusinessId* thisBusinessId);
void businessId_resetMerchantId(BusinessId* thisBusinessId);
void businessId_resetMerchantName(BusinessId* thisBusinessId);
void businessId_resetMerchantAddress(BusinessId* thisBusinessId);
void businessId_resetMerchantPhoneNumber(BusinessId* thisBusinessId);
void businessId_resetMerchantPostalCode(BusinessId* thisBusinessId);
void businessId_reset(BusinessId* thisBusinessId);
void businessIdArray_reset(BusinessId businessId[], int businessIdLength);
//-----------------------------------------------------------------------------------------------------------------------------------------------
void businessId_setTerminalId(BusinessId* thisBusinessId, char* terminalId);
char* businessId_getTerminalId(BusinessId* thisBusinessId);
void businessId_setMerchantId(BusinessId* thisBusinessId, char* merchantId);
char* businessId_getMerchantId(BusinessId* thisBusinessId);
void businessId_setMerchantName(BusinessId* thisBusinessId, char* merchantName);
char* businessId_getMerchantName(BusinessId* thisBusinessId);
void businessId_setMerchantAddress(BusinessId* thisBusinessId, char* merchantAddress);
char* businessId_getMerchantAddress(BusinessId* thisBusinessId);
void businessId_setMerchantPhoneNumber(BusinessId* thisBusinessId, char* merchantPhoneNumber);
char* businessId_getMerchantPhoneNumber(BusinessId* thisBusinessId);
void businessId_setMerchantPostalCode(BusinessId* thisBusinessId, char* merchantPostalCode);
char* businessId_getMerchantPostalCode(BusinessId* thisBusinessId);
//-----------------------------------------------------------------------------------------------------------------------------------------------
char* businessId_toString(BusinessId* thisBusinessId, char* outputString);
//-----------------------------------------------------------------------------------------------------------------------------------------------


#endif
