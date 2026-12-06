#ifndef _RESPONSE_APDU_H
#define _RESPONSE_APDU_H
//====================================================================================================================

#include <posapi.h>
#include<stdbool.h>
//====================================================================================================================
#define RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH 512
//====================================================================================================================
typedef APDU_RESP ResponseApdu;
//====================================================================================================================
void responseApdu_reset(ResponseApdu* thisResponseApdu);
ResponseApdu* responseApdu_new();
void responseApdu_delete(ResponseApdu* thisResponseApdu);
void responseApdu_parse(ResponseApdu* thisResponseApdu, unsigned short* outputDataLength, unsigned char* outputData, unsigned char* outputSw1, unsigned char* outputSw2);
bool responseApdu_isOk(ResponseApdu* thisResponseApdu);
char* responseApdu_getDescriptionOfSw1Sw2(ResponseApdu* thisResponseApdu, char* outputString);
void responseApdu_debug(ResponseApdu* thisResponseApdu);
//====================================================================================================================

#endif

