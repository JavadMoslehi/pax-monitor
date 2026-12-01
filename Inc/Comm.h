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

void com_GetErrorMessage(int nErrorCode,int* pMsg1,int* pMsg2,int* pMsg3);

void com_ShowStarting(void);
#endif


