#ifndef APP_MERCHANT_MERCHANT_NAME_TEXT_H
#define APP_MERCHANT_MERCHANT_NAME_TEXT_H

#include "hps/string/hps_fixed_str.h"
#include "app/merchant/merchant_limits.h"

#ifdef __cplusplus
extern "C" {
#endif

hps_cstr_declare(merchant_name_text, MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH);

#ifdef __cplusplus
}
#endif

#endif /* APP_MERCHANT_MERCHANT_NAME_TEXT_H */
