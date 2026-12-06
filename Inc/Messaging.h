#ifndef __MESSAGING_H__
#define __MESSAGING_H__
#include "../Inc/Common.h"
#include "PrimitiveTypes.h"

void msg_GetErrorMessage(int nErrorCode, const char** pMsg1, const char** pMsg2, const char** pMsg3);

const char* msg_GetErrorMessage2(int nErrorCode);
#endif
