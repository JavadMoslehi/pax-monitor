#ifndef _MESSAGING_H
#define _MESSAGING_H

void msg_GetErrorMessage(int nErrorCode, const char** pMsg1, const char** pMsg2, const char** pMsg3);
const char* msg_GetErrorMessage2(int nErrorCode);

#endif
