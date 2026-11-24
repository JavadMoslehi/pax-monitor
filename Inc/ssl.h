#ifndef SSL_H__INCLUDED
#define SSL_H__INCLUDED
//==================================================================================================
#include "../Inc/Common.h"
#include "../Inc/sslapi.h"
//==================================================================================================
void ssl_Init();
int ssl_Connect(char* szAddr, short nPort);
int ssl_Send(char* pData, int cData);
int ssl_Recv(char* pBuffer, int cBuffer);
int ssl_disconnect();
//#define _SAMAN
//==================================================================================================
#endif
