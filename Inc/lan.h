#ifndef __LAN_H__
#define __LAN_H__
#include "../Inc/CommonTypes.h"

#define LAN_ERR_NO_CHANNEL			-201
#define LAN_ERR_NO_ETHERNET			-202
#define LAN_ERR_CANNOT_CONFIGURE	-203
#define LAN_ERR_CANNOT_START		-204
#define LAN_ERR_CANNOT_CONNECT		-205
#define LAN_ERR_CONNECTION_REFUSED	-206
#define LAN_ERR_HOST_DOWN			-207
#define LAN_ERR_HOST_UNREACHABLE	-208
#define LAN_ERR_TIMEOUT				-209


int lan_Connect();
bool lan_Disconnect();

int lan_Send(void* Data,int Size);
int lan_Receive(void* Data,int* Size);
void lan_ShowStarting(void);
#endif
