#include "app/merchant/business_id.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"

void business_id_reset_terminal_id(business_id_t *thisBusinessId) {
    if (thisBusinessId) hps_memset(thisBusinessId->terminal_id, 0, sizeof(thisBusinessId->terminal_id));
}
void business_id_reset_merchant_id(business_id_t *thisBusinessId)          { if (thisBusinessId) merchant_model_reset_id(&thisBusinessId->merchant); }
void business_id_reset_merchant_name(business_id_t *thisBusinessId)        { if (thisBusinessId) merchant_model_reset_name(&thisBusinessId->merchant); }
void business_id_reset_merchant_address(business_id_t *thisBusinessId)     { if (thisBusinessId) merchant_model_reset_address(&thisBusinessId->merchant); }
void business_id_reset_merchant_phone_number(business_id_t *thisBusinessId) { if (thisBusinessId) merchant_model_reset_phone_number(&thisBusinessId->merchant); }
void business_id_reset_merchant_postal_code(business_id_t *thisBusinessId)  { if (thisBusinessId) merchant_model_reset_postal_code(&thisBusinessId->merchant); }

void business_id_reset(business_id_t *thisBusinessId) {
    if (!thisBusinessId) return;
    business_id_reset_terminal_id(thisBusinessId);
    business_id_reset_merchant_id(thisBusinessId);
    business_id_reset_merchant_name(thisBusinessId);
    business_id_reset_merchant_address(thisBusinessId);
    business_id_reset_merchant_phone_number(thisBusinessId);
    business_id_reset_merchant_postal_code(thisBusinessId);
}

void business_id_array_reset(business_id_t businessId[], int business_id_length) {
    int i;
    for (i = 0; i < business_id_length; i++) {
        business_id_reset(&businessId[i]);
    }
}

void  business_id_set_terminal_id(business_id_t *thisBusinessId, char *terminal_id) {
    if (!thisBusinessId || !terminal_id) return;
    hps_cstr_copy_padded(thisBusinessId->terminal_id, terminal_id, sizeof(thisBusinessId->terminal_id) - 1);
}
char *business_id_get_terminal_id(business_id_t *thisBusinessId) { return thisBusinessId ? thisBusinessId->terminal_id : (char *)NULL; }

void  business_id_set_merchant_id(business_id_t *thisBusinessId, char *merchant_id)          { if (thisBusinessId && merchant_id) merchant_model_set_id(&thisBusinessId->merchant, merchant_id); }
char *business_id_get_merchant_id(business_id_t *thisBusinessId)                            { return thisBusinessId ? merchant_model_get_id(&thisBusinessId->merchant) : (char *)NULL; }
void  business_id_set_merchant_name(business_id_t *thisBusinessId, char *merchant_name)      { if (thisBusinessId && merchant_name) merchant_model_set_name(&thisBusinessId->merchant, merchant_name); }
char *business_id_get_merchant_name(business_id_t *thisBusinessId)                          { return thisBusinessId ? merchant_model_get_name(&thisBusinessId->merchant) : (char *)NULL; }
void  business_id_set_merchant_address(business_id_t *thisBusinessId, char *merchant_address){ if (thisBusinessId && merchant_address) merchant_model_set_address(&thisBusinessId->merchant, merchant_address); }
char *business_id_get_merchant_address(business_id_t *thisBusinessId)                       { return thisBusinessId ? merchant_model_get_address(&thisBusinessId->merchant) : (char *)NULL; }
void  business_id_set_merchant_phone_number(business_id_t *thisBusinessId, char *v)          { if (thisBusinessId && v) merchant_model_set_phone_number(&thisBusinessId->merchant, v); }
char *business_id_get_merchant_phone_number(business_id_t *thisBusinessId)                   { return thisBusinessId ? merchant_model_get_phone_number(&thisBusinessId->merchant) : (char *)NULL; }
void  business_id_set_merchant_postal_code(business_id_t *thisBusinessId, char *v)           { if (thisBusinessId && v) merchant_model_set_postal_code(&thisBusinessId->merchant, v); }
char *business_id_get_merchant_postal_code(business_id_t *thisBusinessId)                    { return thisBusinessId ? merchant_model_get_postal_code(&thisBusinessId->merchant) : (char *)NULL; }

char *business_id_to_string(business_id_t *thisBusinessId, char *output_string) {
    hps_cstr_format_unbounded(output_string,
        "BusinessId[[terminalId: %s], [Merchant[[id: %s], [name: %s], [address: %s], [phoneNumber: %s], [postalCode: %s]]]]",
        business_id_get_terminal_id(thisBusinessId),
        business_id_get_merchant_id(thisBusinessId),
        business_id_get_merchant_name(thisBusinessId),
        business_id_get_merchant_address(thisBusinessId),
        business_id_get_merchant_phone_number(thisBusinessId),
        business_id_get_merchant_postal_code(thisBusinessId));
    return output_string;
}
