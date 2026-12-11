#ifndef HPS_UI_HPS_INPUT_MODE_H
#define HPS_UI_HPS_INPUT_MODE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_input_mode_e {
    HPS_INPUT_DIGITS = 0,   /* '0'..'9' only */
    HPS_INPUT_DECIMAL,      /* '0'..'9' + '.' (IP address or decimal) */
    HPS_INPUT_AMOUNT,       /* '0'..'9' + '00' + optional thousands grouping */
    HPS_INPUT_ALPHA,        /* T9 multi-tap letters ('a'..'z', 'A'..'Z') */
    HPS_INPUT_ALNUM,        /* T9 multi-tap letters + digits */
    HPS_INPUT_CUSTOM_POLICY /* any character accepted by `char_policy` */
} hps_input_mode_t;

#define HPS_INPUT_MODE_ITEMS(item_) \
    item_(HPS_INPUT_DIGITS, "HPS_INPUT_DIGITS") \
    item_(HPS_INPUT_DECIMAL, "HPS_INPUT_DECIMAL") \
    item_(HPS_INPUT_AMOUNT, "HPS_INPUT_AMOUNT") \
    item_(HPS_INPUT_ALPHA, "HPS_INPUT_ALPHA") \
    item_(HPS_INPUT_ALNUM, "HPS_INPUT_ALNUM") \
    item_(HPS_INPUT_CUSTOM_POLICY, "HPS_INPUT_CUSTOM_POLICY")

HPS_ENUM_DECLARE(hps_input_mode_t, hps_input_mode, HPS_INPUT_MODE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_INPUT_MODE_H */
