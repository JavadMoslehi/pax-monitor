#ifndef HPS_ISO8583_ISO8583_MTI_TYPE_H
#define HPS_ISO8583_ISO8583_MTI_TYPE_H
#include "hps/container/hps_fixed_vec.h"

#include "hps/iso8583/iso8583_format.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    hps_vec_storage(digits, uint8_t, 4);
    iso8583_format_t format;
} iso8583_mti_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_ISO8583_MTI_TYPE_H */
