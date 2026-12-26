#ifndef MERCHANT_MODEL_H
#define MERCHANT_MODEL_H

#include "hps/string/hps_fixed_str.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "app/merchant/merchant_limits.h"

#include "app/merchant/merchant_id_text.h"
#include "app/merchant/merchant_name_text.h"
#include "app/merchant/merchant_address_text.h"
#include "app/merchant/merchant_phone_number_text.h"
#include "app/merchant/merchant_postal_code_text.h"

#include "app/merchant/merchant_type.h"

void merchant_model_reset_id(Merchant *m);
void merchant_model_reset_name(Merchant *m);
void merchant_model_reset_address(Merchant *m);
void merchant_model_reset_phone_number(Merchant *m);
void merchant_model_reset_postal_code(Merchant *m);

void merchant_model_set_id(Merchant *m, const char *v);
char *merchant_model_get_id(Merchant *m);
void merchant_model_set_name(Merchant *m, const char *v);
char *merchant_model_get_name(Merchant *m);
void merchant_model_set_address(Merchant *m, const char *v);
char *merchant_model_get_address(Merchant *m);
void merchant_model_set_phone_number(Merchant *m, const char *v);
char *merchant_model_get_phone_number(Merchant *m);
void merchant_model_set_postal_code(Merchant *m, const char *v);
char *merchant_model_get_postal_code(Merchant *m);

#ifdef __cplusplus
}
#endif

#endif /* MERCHANT_MODEL_H */
