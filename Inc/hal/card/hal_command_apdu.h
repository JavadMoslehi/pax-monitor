#ifndef _COMMAND_APDU_H_INCLUDED
#define _COMMAND_APDU_H_INCLUDED
//==================================================================================================
#include <posapi.h>
//============================================================================================================
#define COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH 512
typedef APDU_SEND CommandApdu;
//============================================================================================================
void commandApdu_reset(CommandApdu* thisCommandApdu);
CommandApdu* commandApdu_new();
void commandApdu_delete(CommandApdu* thisCommandApdu);
CommandApdu* commandApdu_createCase1(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2);
CommandApdu* commandApdu_createCase2(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputEpilogueDataLength);
CommandApdu* commandApdu_createCase3(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData);
CommandApdu* commandApdu_createCase4(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData, unsigned short inputEpilogueDataLength);
void commandApdu_debug(CommandApdu* commandApdu);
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
