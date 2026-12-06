#include "merchant/business_id.h"

void businessId_resetTerminalId(BusinessId *thisBusinessId) {
    if (thisBusinessId) memset(thisBusinessId->terminalId, 0, sizeof(thisBusinessId->terminalId));
}
void businessId_resetMerchantId(BusinessId *thisBusinessId)          { if (thisBusinessId) merchant_model_resetId(&thisBusinessId->merchant); }
void businessId_resetMerchantName(BusinessId *thisBusinessId)        { if (thisBusinessId) merchant_model_resetName(&thisBusinessId->merchant); }
void businessId_resetMerchantAddress(BusinessId *thisBusinessId)     { if (thisBusinessId) merchant_model_resetAddress(&thisBusinessId->merchant); }
void businessId_resetMerchantPhoneNumber(BusinessId *thisBusinessId) { if (thisBusinessId) merchant_model_resetPhoneNumber(&thisBusinessId->merchant); }
void businessId_resetMerchantPostalCode(BusinessId *thisBusinessId)  { if (thisBusinessId) merchant_model_resetPostalCode(&thisBusinessId->merchant); }

void businessId_reset(BusinessId *thisBusinessId) {
    if (!thisBusinessId) return;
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

void  businessId_setTerminalId(BusinessId *thisBusinessId, char *terminalId) {
    if (!thisBusinessId || !terminalId) return;
    strncpy(thisBusinessId->terminalId, terminalId, sizeof(thisBusinessId->terminalId) - 1);
}
char *businessId_getTerminalId(BusinessId *thisBusinessId) { return thisBusinessId ? thisBusinessId->terminalId : (char *)NULL; }

void  businessId_setMerchantId(BusinessId *thisBusinessId, char *merchantId)          { if (thisBusinessId && merchantId) merchant_model_setId(&thisBusinessId->merchant, merchantId); }
char *businessId_getMerchantId(BusinessId *thisBusinessId)                            { return thisBusinessId ? merchant_model_getId(&thisBusinessId->merchant) : (char *)NULL; }
void  businessId_setMerchantName(BusinessId *thisBusinessId, char *merchantName)      { if (thisBusinessId && merchantName) merchant_model_setName(&thisBusinessId->merchant, merchantName); }
char *businessId_getMerchantName(BusinessId *thisBusinessId)                          { return thisBusinessId ? merchant_model_getName(&thisBusinessId->merchant) : (char *)NULL; }
void  businessId_setMerchantAddress(BusinessId *thisBusinessId, char *merchantAddress){ if (thisBusinessId && merchantAddress) merchant_model_setAddress(&thisBusinessId->merchant, merchantAddress); }
char *businessId_getMerchantAddress(BusinessId *thisBusinessId)                       { return thisBusinessId ? merchant_model_getAddress(&thisBusinessId->merchant) : (char *)NULL; }
void  businessId_setMerchantPhoneNumber(BusinessId *thisBusinessId, char *v)          { if (thisBusinessId && v) merchant_model_setPhoneNumber(&thisBusinessId->merchant, v); }
char *businessId_getMerchantPhoneNumber(BusinessId *thisBusinessId)                   { return thisBusinessId ? merchant_model_getPhoneNumber(&thisBusinessId->merchant) : (char *)NULL; }
void  businessId_setMerchantPostalCode(BusinessId *thisBusinessId, char *v)           { if (thisBusinessId && v) merchant_model_setPostalCode(&thisBusinessId->merchant, v); }
char *businessId_getMerchantPostalCode(BusinessId *thisBusinessId)                    { return thisBusinessId ? merchant_model_getPostalCode(&thisBusinessId->merchant) : (char *)NULL; }

char *businessId_toString(BusinessId *thisBusinessId, char *outputString) {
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
