#ifndef _COMMAND_APDU_H_INCLUDED
#define _COMMAND_APDU_H_INCLUDED
//==================================================================================================
#include <posapi.h>
//============================================================================================================
#define COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH 512
typedef APDU_SEND command_apdu;
//============================================================================================================
void command_apdu_reset(command_apdu* thisCommandApdu);
command_apdu* command_apdu_new();
void command_apdu_delete(command_apdu* thisCommandApdu);
command_apdu* command_apdu_create_case1(command_apdu* thisCommandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2);
command_apdu* command_apdu_create_case2(command_apdu* thisCommandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_epilogue_data_length);
command_apdu* command_apdu_create_case3(command_apdu* thisCommandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData);
command_apdu* command_apdu_create_case4(command_apdu* thisCommandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData, unsigned short input_epilogue_data_length);
void command_apdu_debug(command_apdu* commandApdu);
//====================================================================================================================



























//*------------------------------------------------------------
//* FileName: apdu.h
//* Author: masoud
//* Date: 2017-11-21
//------------------------------------------------------------*/
////#include "include.h"
//unsigned char authenticatePED_part1(int SrcKeyIdx, int KeySetVer, int DivType, unsigned char Mode, unsigned char * Uid, unsigned char * EncRndB, unsigned char * EncSessionKey);
//unsigned char authenticatePED_part2(unsigned char * EncRndA);
//unsigned char checkAPDU(ResponseApdu* response, unsigned char SW12);
//unsigned char trancievePICCAPDU(unsigned char CLA, unsigned char INS, unsigned char P1, unsigned char P2, unsigned char* Data, unsigned char Lc, unsigned char Le, ResponseApdu* response, unsigned short expectedSW12);
//unsigned char trancieveDESPICCAPDU(unsigned char INS, unsigned char* Data, unsigned char Lc, unsigned char autoAF, ResponseApdu* response, unsigned short expectedSW12);
////==========================================================================================================

//============================================================================================================
#endif
