#include "app/merchant/merchant.h"

void merchant_model_reset_id(Merchant *m)
{ if (m) hps_memset(m->id, 0, sizeof(m->id)); }

void merchant_model_reset_name(Merchant *m)
{ if (m) hps_memset(m->name, 0, sizeof(m->name)); }

void merchant_model_reset_address(Merchant *m)
{ if (m) hps_memset(m->address, 0, sizeof(m->address)); }

void merchant_model_reset_phone_number(Merchant *m)
{ if (m) hps_memset(m->phoneNumber, 0, sizeof(m->phoneNumber)); }

void merchant_model_reset_postal_code(Merchant *m)
{ if (m) hps_memset(m->postalCode, 0, sizeof(m->postalCode)); }

void merchant_model_set_id(Merchant *m, const char *v)
{ if (m && v) { hps_memset(m->id, 0, sizeof(m->id)); hps_cstr_copy_padded(m->id, v, MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH); } }

char *merchant_model_get_id(Merchant *m)
{ return m ? m->id : NULL; }

void merchant_model_set_name(Merchant *m, const char *v)
{ if (m && v) { hps_memset(m->name, 0, sizeof(m->name)); hps_cstr_copy_padded(m->name, v, MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH); } }

char *merchant_model_get_name(Merchant *m)
{ return m ? m->name : NULL; }

void merchant_model_set_address(Merchant *m, const char *v)
{ if (m && v) { hps_memset(m->address, 0, sizeof(m->address)); hps_cstr_copy_padded(m->address, v, MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH); } }

char *merchant_model_get_address(Merchant *m)
{ return m ? m->address : NULL; }

void merchant_model_set_phone_number(Merchant *m, const char *v)
{ if (m && v) { hps_memset(m->phoneNumber, 0, sizeof(m->phoneNumber)); hps_cstr_copy_padded(m->phoneNumber, v, MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH); } }

char *merchant_model_get_phone_number(Merchant *m)
{ return m ? m->phoneNumber : NULL; }

void merchant_model_set_postal_code(Merchant *m, const char *v)
{ if (m && v) { hps_memset(m->postalCode, 0, sizeof(m->postalCode)); hps_cstr_copy_padded(m->postalCode, v, MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH); } }

char *merchant_model_get_postal_code(Merchant *m)
{ return m ? m->postalCode : NULL; }
