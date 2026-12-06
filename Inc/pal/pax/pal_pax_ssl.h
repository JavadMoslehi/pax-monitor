#ifndef SSL_H__INCLUDED
#define SSL_H__INCLUDED
#include "pal/pax/sdk/sslapi.h"
extern int handleOfSslSocket;
void ssl_Init(void);
int ssl_Connect(char* szAddr, short nPort);
int ssl_Send(char* pData, int cData);
int ssl_Recv(char* pBuffer, int cBuffer);
int ssl_disconnect(void);
#endif /* SSL_H__INCLUDED */
