#ifndef _MERCHANT_H
#define _MERCHANT_H
//-----------------------------------------------------------------------------------------------------------------------------------------------
#include <stdio.h>
#include <string.h>
//-----------------------------------------------------------------------------------------------------------------------------------------------
#define MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH						15
#define MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH					32
#define MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH				32
#define MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH			18
#define MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH			10
//-----------------------------------------------------------------------------------------------------------------------------------------------
typedef struct Merchant {
	char id[MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH + 1];
	char name[MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH + 1];
	char address[MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH + 1];
	char phoneNumber[MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH + 1];
	char postalCode[MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH + 1];
} Merchant;
//-----------------------------------------------------------------------------------------------------------------------------------------------
void merchant_reset(Merchant* thisMerchant);
void merchant_resetId(Merchant* thisMerchant);
void merchant_resetName(Merchant* thisMerchant);
void merchant_resetAddress(Merchant* thisMerchant);
void merchant_resetPhoneNumber(Merchant* thisMerchant);
void merchant_resetPostalcode(Merchant* thisMerchant);
//-----------------------------------------------------------------------------------------------------------------------------------------------
void merchant_setId(Merchant* thisMerchant, char* id);
char* merchant_getId(Merchant* thisMerchant);
void merchant_setName(Merchant* thisMerchant, char* name);
char* merchant_getName(Merchant* thisMerchant);
void merchant_setAddress(Merchant* thisMerchant, char* address);
char* merchant_getAddress(Merchant* thisMerchant);
void merchant_setPhoneNumber(Merchant* thisMerchant, char* phoneNumber);
char* merchant_getPhoneNumber(Merchant* thisMerchant);
void merchant_setPostalCode(Merchant* thisMerchant, char* postalCode);
char* merchant_getPostalCode(Merchant* thisMerchant);
//-----------------------------------------------------------------------------------------------------------------------------------------------
char* merchant_toString(Merchant* thisMerchant, char* outputString);
//-----------------------------------------------------------------------------------------------------------------------------------------------


#endif
