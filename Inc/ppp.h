#ifndef __PPP_H__
#define __PPP_H__

#include "../Inc/CommonTypes.h"

#define PPP_ERR_NO_CHANNEL			-301
#define PPP_ERR_NO_MODEM			-302
#define PPP_ERR_CANNOT_CONFIGURE	-303
#define PPP_ERR_CANNOT_START		-304
#define PPP_ERR_CANNOT_CONNECT		-305
#define PPP_ERR_CONNECTION_REFUSED	-306
#define PPP_ERR_HOST_DOWN			-307
#define PPP_ERR_HOST_UNREACHABLE	-308
#define PPP_ERR_TIMEOUT				-309

#define PPP_ERR_OTHERERROR			-310
#define PPP_ERR_NOCARIER			-311
#define PPP_ERR_CONNECTFAILED   	-312


int ppp_Connect();
bool ppp_Disconnect();
int ppp_Send(void* Data,int Size);
int ppp_Receive(void* Data,int* Size);
void ppp_ShowStarting(void);

#endif
