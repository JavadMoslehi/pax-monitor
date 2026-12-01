#ifndef __MESSAGING_H__
#define __MESSAGING_H__
#include "../Inc/Common.h"
#include "PrimitiveTypes.h"

void msg_GetErrorMessage(int nErrorCode,int* pMsg1,int* pMsg2,int* pMsg3);

int msg_GetErrorMessage2(int nErrorCode);
int msg_GetErrorMessage_Fuel(int nErrorCode);
#endif
