#ifndef _NET_H__INCLUDED
#define _NET_H__INCLUDED
//==================================================================================================
#include "../Inc/Common.h"
#include "../Inc/wl.h"
#include "../Inc/ssl.h"
#include "../Inc/Wifi.h"
#include "../Inc/ECR.h"
#include "arabic_farsi_api.h"
#include "../Inc/Utility.h"
#include "../Inc/Display.h"

//==================================================================================================



int mdm_dial();
int mdm_send(unsigned char* pData, int len );
int mdm_recv(unsigned char* buffer, unsigned short* pBuffLen);
void mdm_hangup(void);

int net_init(void);
int net_preconnect(bool bChangeConnection);
int net_connect(void);
int net_send(Transaction* transaction);
int net_send_inBackground( Transaction* pti);
void net_disconnect(void);
void net_cleanup(void);
void net_postDisconnect(void);
void net_postDisconnect_new(void);

int net_ECR_SendData(unsigned char* i_pbyData , unsigned long* io_pdwDataLen);
int net_ECR_ReceiveData_(unsigned char* o_pbyData , unsigned long * o_pdwDataLen , unsigned long i_dwMaxDataLen);
int net_LanCheck(void);

int net_ECR_pcposReset(void);
int net_ECR_pcposResetLan(void);

typedef enum {
	NET_PROTO_TCP = 0,
	NET_PROTO_SSL = 1
} NetTransportProto;

int net_connectTcp(const char* ip, unsigned short port, bool bindLanIf);
int net_connectEndpoint(const char* ip, unsigned short port, NetTransportProto proto,
                        bool bindLanIf, bool initSsl);
int net_recvFramedTcp(int sock, unsigned char* buf, int maxBuf);

extern int _netSock;
extern int _netConnect2Management;
#endif

