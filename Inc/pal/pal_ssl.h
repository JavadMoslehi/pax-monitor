#ifndef SSL_H__INCLUDED
#define SSL_H__INCLUDED
#include "pal/sdk/sslapi.h"
extern int handleOfSslSocket;
void ssl_init(void);
int ssl_connect(char* szAddr, short n_port);
int ssl_send(char* p_data, int c_data);
int ssl_recv(char* pBuffer, int c_buffer);
int ssl_disconnect(void);
#endif /* SSL_H__INCLUDED */
