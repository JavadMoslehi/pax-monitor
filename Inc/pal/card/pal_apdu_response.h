#ifndef PAL_CARD_PAL_APDU_RESPONSE_H
#define PAL_CARD_PAL_APDU_RESPONSE_H
#include "hps/container/hps_fixed_vec.h"


#ifdef __cplusplus
extern "C" {
#endif

#define RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH 512
//====================================================================================================================
typedef struct {
    unsigned short LenOut;
    hps_vec_storage(DataOut, unsigned char, RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
    unsigned char SWA;
    unsigned char SWB;
} response_apdu;
#ifdef __cplusplus
}
#endif

#endif
