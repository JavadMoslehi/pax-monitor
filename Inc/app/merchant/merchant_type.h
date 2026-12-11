#ifndef APP_MERCHANT_MERCHANT_TYPE_H
#define APP_MERCHANT_MERCHANT_TYPE_H

#include "app/merchant/merchant_id_text.h"
#include "app/merchant/merchant_name_text.h"
#include "app/merchant/merchant_address_text.h"
#include "app/merchant/merchant_phone_number_text.h"
#include "app/merchant/merchant_postal_code_text.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct merchant_s {
    hps_cstr_field(id, merchant_id_text_t);
    hps_cstr_field(name, merchant_name_text_t);
    hps_cstr_field(address, merchant_address_text_t);
    hps_cstr_field(phoneNumber, merchant_phone_number_text_t);
    hps_cstr_field(postalCode, merchant_postal_code_text_t);
} merchant_t;
typedef merchant_t Merchant;

#ifdef __cplusplus
}
#endif

#endif /* APP_MERCHANT_MERCHANT_TYPE_H */
