#ifndef _RESPONSE_APDU_H
#define _RESPONSE_APDU_H
//====================================================================================================================

#include <posapi.h>
#include<stdbool.h>
//====================================================================================================================
#define RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH 512
//====================================================================================================================
typedef APDU_RESP response_apdu;
//====================================================================================================================
void response_apdu_reset(response_apdu* thisResponseApdu);
response_apdu* response_apdu_new();
void response_apdu_delete(response_apdu* thisResponseApdu);
void response_apdu_parse(response_apdu* thisResponseApdu, unsigned short* outputDataLength, unsigned char* output_data, unsigned char* outputSw1, unsigned char* outputSw2);
bool response_apdu_is_ok(response_apdu* thisResponseApdu);
char* response_apdu_get_description_of_sw1_sw2(response_apdu* thisResponseApdu, char* output_string);
void response_apdu_debug(response_apdu* thisResponseApdu);
//====================================================================================================================

#endif

