#ifndef HAL_WIFI_UI_H
#define HAL_WIFI_UI_H
#include "hps/base/hps_common.h"
typedef enum wifi_ui_event_e {
    WIFI_UI_OPEN_ERROR,
    WIFI_UI_SCANNING,
    WIFI_UI_NO_NETWORK,
    WIFI_UI_CONNECTING,
    WIFI_UI_CONNECT_ERROR,
    WIFI_UI_LINK_ERROR,
    WIFI_UI_SAVE_ERROR
} wifi_ui_event_t;

/* The list is borrowed only during select. SDK types stay inside the port. */
typedef void (*wifi_read_ssid_fn)(const void *, int, char *, size_t);
typedef struct wifi_ui_s {
    int (*select)(const void *, int, wifi_read_ssid_fn);
    bool (*password)(char *);
    int (*notify)(wifi_ui_event_t, int);
} wifi_ui_t;

extern const wifi_ui_t wifi_ui;
#endif
