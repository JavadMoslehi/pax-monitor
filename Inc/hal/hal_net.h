#ifndef _NET_H__INCLUDED
#define _NET_H__INCLUDED

#include "app/primitive_types.h"
#include "app/transaction_types.h"
#include "hps/net/hps_net.h"
#include "pal/sdk/wl.h"
#include "pal/sdk/ssl.h"
#include "pal/sdk/Wifi.h"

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
} net_transport_proto;

typedef hps_net_handle_t net_socket_t;

/* ==========================================================================
 * Thread-Safe HPS Network Ops Adapter (brand-agnostic, usable across POS/Linux)
 * ========================================================================== */
const hps_net_ops_t *pal_net_ops_get(void);

/* Backward-compatible vtable typedef */
typedef struct network_ops_s {
    int32_t (*init)(void);
    int32_t (*preconnect)(bool allow_fallback);
    int32_t (*connect)(void);
    void    (*disconnect)(void);
    void    (*cleanup)(void);

    int32_t (*connect_tcp)(const char *ip, uint16_t port, bool bind_lan);
    int32_t (*connect_ssl)(const char *ip, uint16_t port, bool init_ssl);
    int32_t (*connect_endpoint)(const char *ip, uint16_t port, net_transport_proto proto,
                                bool bind_lan, bool init_ssl);

    int32_t (*send_raw)(net_socket_t sock, net_transport_proto proto, const uint8_t *data, int32_t len);
    int32_t (*recv_raw)(net_socket_t sock, net_transport_proto proto, uint8_t *buf, int32_t max_buf);
    int32_t (*send_framed)(net_socket_t sock, net_transport_proto proto, const uint8_t *payload, int32_t len);
    int32_t (*recv_framed)(net_socket_t sock, net_transport_proto proto, uint8_t *buf, int32_t max_buf);
} network_ops_t;

const network_ops_t *network_ops_get(void);

typedef struct net_endpoint_s {
    const char       *ip;
    uint16_t          port;
    net_transport_proto proto;
    bool              bind_lan_if;
    bool              init_ssl;
} net_endpoint_t;

#define NET_ENDPOINT_INIT(ipcstr_, portval_, proto_, bind_lan_if_, init_ssl_) \
    { (ipcstr_), (portval_), (proto_), (bind_lan_if_), (init_ssl_) }

int  mdm_dial(void);
int  mdm_send(unsigned char *p_data, int len);
int  mdm_recv(unsigned char *buffer, unsigned short *p_buff_len);
void mdm_hangup(void);

const char *net_connection_type_name(unsigned char type);
int  net_init(void);
int  net_refresh(void);
int  net_preconnect(bool b_change_connection);
int  net_connect(void);
int  net_send(Transaction *transaction);
int  net_send_in_background(Transaction *pti);
void net_disconnect(void);
void net_cleanup(void);
void net_post_disconnect(void);
void net_post_disconnect_new(void);

int  net_lan_check(void);


int  net_connect_tcp(const char *ip, unsigned short port, bool bindLanIf);
int  net_connect_ssl(const char *ip, unsigned short port, bool initSsl);
int  net_connect_endpoint(const char *ip, unsigned short port, net_transport_proto proto,
                         bool bindLanIf, bool initSsl);
int  net_connect_to_endpoint(const net_endpoint_t *endpnt);
int  net_send_raw(int sock, net_transport_proto proto, const unsigned char *data, int len);
int  net_recv_raw(int sock, net_transport_proto proto, unsigned char *buf, int maxBuf);
int  net_send_framed(int sock, net_transport_proto proto, const unsigned char *payload, int payloadLen);
int  net_recv_framed(int sock, net_transport_proto proto, unsigned char *buf, int maxBuf);
int  net_recv_framed_tcp(int sock, unsigned char *buf, int maxBuf);
int  net_recv_framed_tcp(int sock, unsigned char *buf, int maxBuf);


/* Communication error codes */
#ifndef COMM_ERR_SUCCESSFUL
#define COMM_ERR_SUCCESSFUL      0
#define COMM_ERR_NOSERVER        1
#define COMM_ERR_SENDINGFAILED   2
#define COMM_ERR_RECEIVEERROR    3
#define COMM_ERR_RECEIVETIMEOUT  4
#define COMM_ERR_BADFORMAT       5
#define COMM_ERR_NOTIMPLEMENTED  6
#define COMM_ERR_BUSY            7
#define COMM_ERR_NODIALTONE      8
#define COMM_ERR_NOSETTING       9
#endif


/* PPP & LAN error codes */
#define PPP_ERR_CANNOT_CONFIGURE 100
#define PPP_ERR_CANNOT_CONNECT 101
#define PPP_ERR_CANNOT_START 102
#define PPP_ERR_CONNECTFAILED 103
#define PPP_ERR_CONNECTION_REFUSED 104
#define PPP_ERR_HOST_DOWN 105
#define PPP_ERR_HOST_UNREACHABLE 106
#define PPP_ERR_NOCARIER 107
#define PPP_ERR_NO_CHANNEL 108
#define PPP_ERR_NO_MODEM 109
#define PPP_ERR_OTHERERROR 110
#define PPP_ERR_TIMEOUT 111
#define LAN_ERR_CANNOT_CONFIGURE 200
#define LAN_ERR_CANNOT_CONNECT 201
#define LAN_ERR_CANNOT_START 202
#define LAN_ERR_CONNECTION_REFUSED 203
#define LAN_ERR_HOST_DOWN 204
#define LAN_ERR_HOST_UNREACHABLE 205
#define LAN_ERR_NO_CHANNEL 206
#define LAN_ERR_NO_ETHERNET 207
#define LAN_ERR_TIMEOUT 208

extern int _netSock;
extern int _netConnect2Management;
extern bool g_sim_card;
extern bool m_auto_change_connection;
extern int net_sock;
extern int new_socket;
extern bool m_force_disconnect;

#ifdef __cplusplus
}
#endif

#endif /* _NET_H__INCLUDED */
