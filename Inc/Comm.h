#ifndef __COMM_H__
#define __COMM_H__

#include "PrimitiveTypes.h"

#define COMM_ERR_SUCCESSFUL		(0)
#define COMM_ERR_BUSY			(-101)
#define COMM_ERR_NODIALTONE		(-102)
#define COMM_ERR_NOSERVER		(-103)
#define COMM_ERR_NOSETTING		(-104)
#define COMM_ERR_SENDINGFAILED	(-105)
#define COMM_ERR_RECEIVETIMEOUT	(-106)
#define COMM_ERR_RECEIVEERROR	(-107)
#define COMM_ERR_NOTIMPLEMENTED	(-108)
#define COMM_ERR_BADFORMAT		(-109)


#define TYPE_OIL	1
#define TYPE_GAS	2

bool m_Connected;
int com_LastCommunicationError;

int com_Connect();
bool com_Disconnect();
int com_Send(void* Data,int Size);
int com_Receive(void* Data,int* Size);

bool com_ReceiveForce(void* Data,int Size);

void com_GetErrorMessage(int nErrorCode, const char** pMsg1, const char** pMsg2, const char** pMsg3);

void com_ShowStarting(void);

#ifndef LAN_ERR_NO_CHANNEL
#define LAN_ERR_NO_CHANNEL          -201
#define LAN_ERR_NO_ETHERNET         -202
#define LAN_ERR_CANNOT_CONFIGURE    -203
#define LAN_ERR_CANNOT_START        -204
#define LAN_ERR_CANNOT_CONNECT      -205
#define LAN_ERR_CONNECTION_REFUSED  -206
#define LAN_ERR_HOST_DOWN           -207
#define LAN_ERR_HOST_UNREACHABLE    -208
#define LAN_ERR_TIMEOUT             -209
#endif

#ifndef PPP_ERR_NO_CHANNEL
#define PPP_ERR_NO_CHANNEL          -301
#define PPP_ERR_NO_MODEM            -302
#define PPP_ERR_CANNOT_CONFIGURE    -303
#define PPP_ERR_CANNOT_START        -304
#define PPP_ERR_CANNOT_CONNECT      -305
#define PPP_ERR_CONNECTION_REFUSED  -306
#define PPP_ERR_HOST_DOWN           -307
#define PPP_ERR_HOST_UNREACHABLE    -308
#define PPP_ERR_TIMEOUT             -309
#define PPP_ERR_OTHERERROR          -310
#define PPP_ERR_NOCARIER            -311
#define PPP_ERR_CONNECTFAILED       -312
#endif

#endif


