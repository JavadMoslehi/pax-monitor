#ifndef PAL_NET_PAL_TMS_H
#define PAL_NET_PAL_TMS_H

#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CONN_TYPE_MODEM		1
#define CONN_TYPE_ETHERNET	2
#define CONN_TYPE_PPP		3
#define CONN_TYPE_GPRS		4
#define CONN_TYPE_WIFI		5

typedef struct pal_tms_request_s {
    uint8_t connection_type;
    uint16_t port;
    const char *server;
    const char *local_ip;
    const char *mask;
    const char *gateway;
    const char *apn;
    const char *ssid;
    const char *wifi_password;
    const char *dial_prefix;
    const char *telephone;
    const char *username;
    const char *password;
} pal_tms_request_t;

int pal_tms_download(const pal_tms_request_t *request);

#ifdef __cplusplus
}
#endif

#endif
