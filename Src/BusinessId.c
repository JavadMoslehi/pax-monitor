#include "../Inc/BusinessId.h"

static void merchant_resetId(Merchant* m)          { if (m) memset(m->id, 0, sizeof(m->id)); }
static void merchant_resetName(Merchant* m)        { if (m) memset(m->name, 0, sizeof(m->name)); }
static void merchant_resetAddress(Merchant* m)     { if (m) memset(m->address, 0, sizeof(m->address)); }
static void merchant_resetPhoneNumber(Merchant* m) { if (m) memset(m->phoneNumber, 0, sizeof(m->phoneNumber)); }
static void merchant_resetPostalcode(Merchant* m)  { if (m) memset(m->postalCode, 0, sizeof(m->postalCode)); }
static void merchant_setId(Merchant* m, char* v)          { if (m && v) { memset(m->id, 0, sizeof(m->id)); strncpy(m->id, v, MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH); } }
static char* merchant_getId(Merchant* m)                  { return m ? m->id : NULL; }
static void merchant_setName(Merchant* m, char* v)        { if (m && v) { memset(m->name, 0, sizeof(m->name)); strncpy(m->name, v, MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH); } }
static char* merchant_getName(Merchant* m)                { return m ? m->name : NULL; }
static void merchant_setAddress(Merchant* m, char* v)     { if (m && v) { memset(m->address, 0, sizeof(m->address)); strncpy(m->address, v, MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH); } }
static char* merchant_getAddress(Merchant* m)             { return m ? m->address : NULL; }
static void merchant_setPhoneNumber(Merchant* m, char* v) { if (m && v) { memset(m->phoneNumber, 0, sizeof(m->phoneNumber)); strncpy(m->phoneNumber, v, MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH); } }
static char* merchant_getPhoneNumber(Merchant* m)         { return m ? m->phoneNumber : NULL; }
static void merchant_setPostalCode(Merchant* m, char* v)  { if (m && v) { memset(m->postalCode, 0, sizeof(m->postalCode)); strncpy(m->postalCode, v, MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH); } }
static char* merchant_getPostalCode(Merchant* m)          { return m ? m->postalCode : NULL; }

//-----------------------------------------------------------------------------------------------------------------------------------------------
void businessId_resetTerminalId(BusinessId* thisBusinessId) {
	memset(thisBusinessId->terminalId, 0, sizeof(thisBusinessId->terminalId));
}
void businessId_resetMerchantId(BusinessId* thisBusinessId) {
	merchant_resetId(&thisBusinessId->merchant);
}
void businessId_resetMerchantName(BusinessId* thisBusinessId) {
	merchant_resetName(&thisBusinessId->merchant);
}
void businessId_resetMerchantAddress(BusinessId* thisBusinessId) {
	merchant_resetAddress(&thisBusinessId->merchant);
}
void businessId_resetMerchantPhoneNumber(BusinessId* thisBusinessId) {
	merchant_resetPhoneNumber(&thisBusinessId->merchant);
}
void businessId_resetMerchantPostalCode(BusinessId* thisBusinessId) {
	merchant_resetPostalcode(&thisBusinessId->merchant);
}
void businessId_reset(BusinessId* thisBusinessId) {
	businessId_resetTerminalId(thisBusinessId);
	businessId_resetMerchantId(thisBusinessId);
	businessId_resetMerchantName(thisBusinessId);
	businessId_resetMerchantAddress(thisBusinessId);
	businessId_resetMerchantPhoneNumber(thisBusinessId);
	businessId_resetMerchantPostalCode(thisBusinessId);
}
void businessIdArray_reset(BusinessId businessId[], int businessIdLength) {
	int i;
	for (i = 0; i < businessIdLength; i++) {
		businessId_reset(&businessId[i]);
	}
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
void businessId_setTerminalId(BusinessId* thisBusinessId, char* terminalId) {
	if (!thisBusinessId)
		return;
	if (!terminalId)
		return;
	strncpy(thisBusinessId->terminalId, terminalId, sizeof(thisBusinessId->terminalId) - 1);
}
char* businessId_getTerminalId(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(char*)NULL;
	return thisBusinessId->terminalId;
}
void businessId_setMerchantId(BusinessId* thisBusinessId, char* merchantId) {
	if (!thisBusinessId)
		return;
	if (!merchantId)
		return;
	 merchant_setId(&thisBusinessId->merchant, merchantId);
}
char* businessId_getMerchantId(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(char*)NULL;
	return merchant_getId(&thisBusinessId->merchant);
}

void businessId_setMerchantName(BusinessId* thisBusinessId, char* merchantName) {
	if (!thisBusinessId)
		return;
	if (!merchantName)
		return;
	merchant_setName(&thisBusinessId->merchant,merchantName);
}
char* businessId_getMerchantName(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(char*)NULL;
	return merchant_getName(&thisBusinessId->merchant);
}

void businessId_setMerchantAddress(BusinessId* thisBusinessId, char* merchantAddress) {
	if (!thisBusinessId)
		return;
	if (!merchantAddress)
		return;
	merchant_setAddress(&thisBusinessId->merchant, merchantAddress);
}
char* businessId_getMerchantAddress(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(char*)NULL;
	return merchant_getAddress(&thisBusinessId->merchant);
}

void businessId_setMerchantPhoneNumber(BusinessId* thisBusinessId, char* merchantPhoneNumber) {
	if (!thisBusinessId)
		return;
	if (!merchantPhoneNumber)
		return;
	 merchant_setPhoneNumber(&thisBusinessId->merchant,merchantPhoneNumber);
}
char* businessId_getMerchantPhoneNumber(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(char*)NULL;
	return merchant_getPhoneNumber(&thisBusinessId->merchant);
}

void businessId_setMerchantPostalCode(BusinessId* thisBusinessId, char* merchantPostalCode) {
	if (!thisBusinessId)
		return;
	if (!merchantPostalCode)
		return;
	 merchant_setPostalCode(&thisBusinessId->merchant,merchantPostalCode);
}
char* businessId_getMerchantPostalCode(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(char*)NULL;
	return merchant_getPostalCode(&thisBusinessId->merchant);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
char* businessId_toString(BusinessId* thisBusinessId, char* outputString) {
	sprintf(outputString,
		"BusinessId[[terminalId: %s], [Merchant[[id: %s], [name: %s], [address: %s], [phoneNumber: %s], [postalCode: %s]]]]",
		businessId_getTerminalId(thisBusinessId),
		businessId_getMerchantId(thisBusinessId),
		businessId_getMerchantName(thisBusinessId),
		businessId_getMerchantAddress(thisBusinessId),
		businessId_getMerchantPhoneNumber(thisBusinessId),
		businessId_getMerchantPostalCode(thisBusinessId));
	return outputString;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------


