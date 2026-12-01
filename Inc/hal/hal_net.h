#ifndef _NET_H__INCLUDED
#define _NET_H__INCLUDED

#include "PrimitiveTypes.h"
#include "TransactionTypes.h"
#include "hps/hps_net.h"
#include "wl.h"
#include "ssl.h"
#include "Wifi.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LAN,
    PPP,
    GPRS
} ConnectionType;

typedef enum {
    NET_PROTO_TCP = HPS_NET_PROTO_TCP,
    NET_PROTO_SSL = HPS_NET_PROTO_TLS
} NetTransportProto;

typedef hps_net_handle_t net_socket_t;

/* ==========================================================================
 * Thread-Safe HPS Network Ops Adapter (brand-agnostic, usable across POS/Linux)
 * ========================================================================== */
const hps_net_ops_t *pal_pax_net_ops_get(void);

/* Backward-compatible vtable typedef */
typedef struct network_ops_s {
    int32_t (*init)(void);
    int32_t (*preconnect)(bool allow_fallback);
    int32_t (*connect)(void);
    void    (*disconnect)(void);
    void    (*cleanup)(void);

    int32_t (*connect_tcp)(const char *ip, uint16_t port, bool bind_lan);
    int32_t (*connect_ssl)(const char *ip, uint16_t port, bool init_ssl);
    int32_t (*connect_endpoint)(const char *ip, uint16_t port, NetTransportProto proto,
                                bool bind_lan, bool init_ssl);

    int32_t (*send_raw)(net_socket_t sock, NetTransportProto proto, const uint8_t *data, int32_t len);
    int32_t (*recv_raw)(net_socket_t sock, NetTransportProto proto, uint8_t *buf, int32_t max_buf);
    int32_t (*send_framed)(net_socket_t sock, NetTransportProto proto, const uint8_t *payload, int32_t len);
    int32_t (*recv_framed)(net_socket_t sock, NetTransportProto proto, uint8_t *buf, int32_t max_buf);
} network_ops_t;

const network_ops_t *network_ops_get(void);

typedef struct net_endpoint_s {
    const char       *ip;
    uint16_t          port;
    NetTransportProto proto;
    bool              bind_lan_if;
    bool              init_ssl;
} net_endpoint_t;

#define NET_ENDPOINT_INIT(ipcstr_, portval_, proto_, bind_lan_if_, init_ssl_) \
    { (ipcstr_), (portval_), (proto_), (bind_lan_if_), (init_ssl_) }

int  mdm_dial(void);
int  mdm_send(unsigned char *pData, int len);
int  mdm_recv(unsigned char *buffer, unsigned short *pBuffLen);
void mdm_hangup(void);

int  net_init(void);
int  net_Refresh(void);
int  net_preconnect(bool bChangeConnection);
int  net_connect(void);
int  net_send(Transaction *transaction);
int  net_send_inBackground(Transaction *pti);
void net_disconnect(void);
void net_cleanup(void);
void net_postDisconnect(void);
void net_postDisconnect_new(void);

int  net_ECR_SendData(unsigned char *i_pbyData, unsigned long *io_pdwDataLen);
int  net_ECR_ReceiveData_(unsigned char *o_pbyData, unsigned long *o_pdwDataLen, unsigned long i_dwMaxDataLen);
int  net_LanCheck(void);

int  net_ECR_pcposReset(void);
int  net_ECR_pcposResetLan(void);

int  net_connectTcp(const char *ip, unsigned short port, bool bindLanIf);
int  net_connectSsl(const char *ip, unsigned short port, bool initSsl);
int  net_connectEndpoint(const char *ip, unsigned short port, NetTransportProto proto,
                         bool bindLanIf, bool initSsl);
int  net_connect_to_endpoint(const net_endpoint_t *endpnt);
int  net_sendRaw(int sock, NetTransportProto proto, const unsigned char *data, int len);
int  net_recvRaw(int sock, NetTransportProto proto, unsigned char *buf, int maxBuf);
int  net_sendFramed(int sock, NetTransportProto proto, const unsigned char *payload, int payloadLen);
int  net_recvFramed(int sock, NetTransportProto proto, unsigned char *buf, int maxBuf);
int  net_recv_framed_tcp(int sock, unsigned char *buf, int maxBuf);
int  net_recvFramedTcp(int sock, unsigned char *buf, int maxBuf);

extern int _netSock;
extern int _netConnect2Management;

#ifdef __cplusplus
}
#endif

#endif /* _NET_H__INCLUDED */
