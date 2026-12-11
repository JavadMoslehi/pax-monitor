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

#include "hal/connection_type.h"

#include "hal/net_transport_proto.h"

#include "hal/net_socket.h"

/* ==========================================================================
 * Thread-Safe HPS Network Ops Adapter (brand-agnostic, usable across POS/Linux)
 * ========================================================================== */
const hps_net_ops_t *pal_net_ops_get(void);

/* Backward-compatible vtable typedef */
#include "hal/network_ops.h"

const network_ops_t *network_ops_get(void);

#include "hal/net_endpoint.h"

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
