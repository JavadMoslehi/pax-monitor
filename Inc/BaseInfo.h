#ifndef __BASEINFO__H__
#define __BASEINFO__H__
#include "PrimitiveTypes.h"

void baseinfo_WaitForInformation(void);
bool baseinfo_ReadInformation(char* type,char* bData,int* length);
bool baseinfo_ProcessInformation(int type,char* bData,int length);
void baseinfo_WriteAck(void);
void baseinfo_WriteNak(void);

char pv_CalculateCRC(char* bData,int length);
#endif
