#ifndef APP_QR_H
#define APP_QR_H
#include "hps/string/hps_fixed_str.h"

typedef struct {
    hps_cstr_field(mobile_number1, 11);
    hps_cstr_field(mobile_number2, 11);
    unsigned char generation_receipt_kind;
} qr_code_t;

#endif /* APP_QR_H */
