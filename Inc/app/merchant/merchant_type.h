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
    hps_cstr_field(id, MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH);
    hps_cstr_field(name, MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH);
    hps_cstr_field(address, MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH);
    hps_cstr_field(phoneNumber, MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH);
    hps_cstr_field(postalCode, MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH);
} merchant_t;
typedef merchant_t Merchant;

#ifdef __cplusplus
}
#endif

#endif /* APP_MERCHANT_MERCHANT_TYPE_H */
