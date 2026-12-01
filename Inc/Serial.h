
#ifndef __SERIAL_H__
#define __SERIAL_H__

#include "PrimitiveTypes.h"

unsigned long hCom;


int ser_OpenPort(void);
void ser_ClosePort(void);
void ser_Config(void);
void ser_Write(char* bData);
int ser_ReadChar(char* buffer);
bool ser_ReadCharWait(char* buffer,int Timeout);
bool ser_ReadBuffer(char* buffer,int length,int Timeout);
void ser_ClearReadBuffer(void);
#endif
