#ifndef APP_QR_H
#define APP_QR_H

typedef struct {
    char          mobile_number1[11 + 1];
    char          mobile_number2[11 + 1];
    unsigned char generation_receipt_kind;
} Qr;

#endif /* APP_QR_H */
