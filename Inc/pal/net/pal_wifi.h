#ifndef _WIFI_H__INCLUDED
#define _WIFI_H__INCLUDED


#include "app/base/primitive_types.h"


#define  STATIC_IP								1
#define  DHCP_IP								0

#define WIFI_STATUS_RET_OK						0
#define WIFI_STATUS_ERROR_NOT_OPEN				-3
#define WIFI_STATUS_GET_ENCRIPTION				WIFI_STATUS_RET_OK + 1
#define WIFI_STATUS_ERROR_NOT_CONNECT			-4
#define WIFI_STATUS_ERROR_CONN_APP				-10


#define WIFI_SIGNAL_STRENGTH_IS_LESS_THAN_NEGATIVE_80_DB								1
#define WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_80DB_AND_LESS_THAN_NEGATIVE_60_DB	2
#define WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_60DB									3


#include "pal/net/wifi_connection_config.h"
//===================================================================================================
//int wifi_openWifiModule();
//int wifi_closeWifiModule();
//int wifi_scan(WifiInformation *outputWifiInformation, int numberOfWifiInformation);
//int wifi_connectToWifiInformation(WifiInformation* wifiInformation, WifiParameter* wifiParameter);
//int wifi_getCurrentStatusOfWifiInformation(WifiInformation* outputWifiInformation);
//int wifi_disConnectFromCurrentWifiInformation();
//===================================================================================================
int wifi_is_connected_wifi_information();
int wifi_search_wifi_in_idle_mode(wifi_connection_config *ioConnectionConfig, unsigned char by_is_dhcp, unsigned char *Level, unsigned char by_first, unsigned char flag_hidden, unsigned char flag_idel);
int wifi_search_network(wifi_connection_config *ioConnectionConfig, unsigned char by_is_dhcp, unsigned char *Level,  unsigned char by_first , unsigned char flag_hidden, unsigned char flag_idel);
void wifi_get_wifi_connection_config(wifi_connection_config *o_sWIFI_CONN_PARAM);
int wifi_set_wifi_connection_config(wifi_connection_config *i_sWIFI_CONN_PARAM);
int wifi_close_wifi(void);
int wifi_close_wifi_module(void);
int wifi_dis_connect_from_current_wifi_information(void);
int pal_wifi_resume(void);
int wifi_is_established_network(void);
int wifi_power_on_wifi(unsigned char flag_hidden, unsigned char i_flag_search, unsigned char i_flag_idel);
int wifi_initialize_wifi(unsigned char i_flag_search, unsigned char i_flag_idel);
int wifi_refresh_wifi(unsigned char must_be_searched, unsigned char is_in_idle_mode);
int wifi_copy_ip_address_format_for_wifi(unsigned char * destination_ip_address, unsigned char *source_ip_address);
void wifi_reset_wifi_connection_config(void);

#include "pal/net/wifi_config_ops.h"

void wifi_bind_config_ops(const wifi_config_ops_t *ops);

#endif

