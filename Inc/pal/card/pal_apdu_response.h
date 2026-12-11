#ifndef PAL_CARD_PAL_APDU_RESPONSE_H
#define PAL_CARD_PAL_APDU_RESPONSE_H


#ifdef __cplusplus
extern "C" {
#endif

#define RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH 512
//====================================================================================================================
typedef struct {
    unsigned short LenOut;
    unsigned char DataOut[RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH];
    unsigned char SWA;
    unsigned char SWB;
} response_apdu;
#ifdef __cplusplus
}
#endif

#endif
