#ifndef APP_CONFIG_MANAGEMENT_CENTER_H
#define APP_CONFIG_MANAGEMENT_CENTER_H

#include "hps/time/hps_datetime_type.h"

typedef struct management_center {
    char tpdu[5];
    char transaction_telephone[16];
    char transaction_ip[16 + 1];
    char transaction_port[5 + 1];
    char response[800];
    char tmp_min_amount[12 + 1];
    unsigned char update_status;
    char tms_telephone[16 + 1];
    char tms_ip[16 + 1];
    unsigned short tms_port;
    char tms_username[16 + 1];
    char tms_password[16 + 1];
    char month_day_hour_minute_string_of_last_connection[8 + 1];
    hps_datetime_t lastConnet;
    char management_code[12];
    char advertising_text[192];
} management_center;

#endif /* APP_CONFIG_MANAGEMENT_CENTER_H */
