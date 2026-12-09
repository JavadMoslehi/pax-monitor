#ifndef ISO8583_FIELD_H
#define ISO8583_FIELD_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_standard.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16_t      number;
    const uint8_t *data;
    uint16_t      length;
    bool          owned;
} iso8583_field_t;

#if HPS_C_IS_C99
#define ISO8583_FIELD_INIT(number_, data_, length_, owned_) \
    { .number = (number_), .data = (data_), .length = (length_), .owned = (owned_) }
#else
#define ISO8583_FIELD_INIT(number_, data_, length_, owned_) \
    { (number_), (data_), (length_), (owned_) }
#endif

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_FIELD_H */
