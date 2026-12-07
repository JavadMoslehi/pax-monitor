#ifndef MERCHANT_MODEL_H
#define MERCHANT_MODEL_H

#include <string.h>
#include "hps/string/hps_fixed_str.h"

#ifdef __cplusplus
extern "C" {
#endif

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

static inline void  merchant_model_reset_id(Merchant *m)          { if (m) memset(m->id, 0, sizeof(m->id)); }
static inline void  merchant_model_reset_name(Merchant *m)        { if (m) memset(m->name, 0, sizeof(m->name)); }
static inline void  merchant_model_reset_address(Merchant *m)     { if (m) memset(m->address, 0, sizeof(m->address)); }
static inline void  merchant_model_reset_phone_number(Merchant *m) { if (m) memset(m->phoneNumber, 0, sizeof(m->phoneNumber)); }
static inline void  merchant_model_reset_postal_code(Merchant *m)  { if (m) memset(m->postalCode, 0, sizeof(m->postalCode)); }

static inline void  merchant_model_set_id(Merchant *m, const char *v)          { if (m && v) { memset(m->id, 0, sizeof(m->id)); strncpy(m->id, v, MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH); } }
static inline char *merchant_model_get_id(Merchant *m)                         { return m ? m->id : NULL; }
static inline void  merchant_model_set_name(Merchant *m, const char *v)        { if (m && v) { memset(m->name, 0, sizeof(m->name)); strncpy(m->name, v, MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH); } }
static inline char *merchant_model_get_name(Merchant *m)                       { return m ? m->name : NULL; }
static inline void  merchant_model_set_address(Merchant *m, const char *v)     { if (m && v) { memset(m->address, 0, sizeof(m->address)); strncpy(m->address, v, MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH); } }
static inline char *merchant_model_get_address(Merchant *m)                    { return m ? m->address : NULL; }
static inline void  merchant_model_set_phone_number(Merchant *m, const char *v) { if (m && v) { memset(m->phoneNumber, 0, sizeof(m->phoneNumber)); strncpy(m->phoneNumber, v, MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH); } }
static inline char *merchant_model_get_phone_number(Merchant *m)                { return m ? m->phoneNumber : NULL; }
static inline void  merchant_model_set_postal_code(Merchant *m, const char *v)  { if (m && v) { memset(m->postalCode, 0, sizeof(m->postalCode)); strncpy(m->postalCode, v, MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH); } }
static inline char *merchant_model_get_postal_code(Merchant *m)                 { return m ? m->postalCode : NULL; }

#ifdef __cplusplus
}
#endif

#endif /* MERCHANT_MODEL_H */
