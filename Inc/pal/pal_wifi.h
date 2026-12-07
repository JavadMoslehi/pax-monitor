#ifndef _WIFI_H__INCLUDED
#define _WIFI_H__INCLUDED


#include <posapi.h>
#include "app/primitive_types.h"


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

#define ERROR_WIFI_IS_NOTHING							WIFI_RET_OK
#define ERROR_WIFI_IS_DEVICE_ERROR						WIFI_RET_ERROR_NODEV
#define ERROR_WIFI_IS_WIFI_HAS_RESPONSE					WIFI_RET_ERROR_NORESPONSE
#define ERROR_WIFI_IS_WIFI_IS_NOT_OPEN					WIFI_RET_ERROR_NOTOPEN
#define ERROR_WIFI_IS_NOT_CONNECTED_TO_WIFI_INFORMATION	WIFI_RET_ERROR_NOTCONN
#define ERROR_WIFI_IS_PARAMETER_IS_NULL					WIFI_RET_ERROR_NULL
#define ERROR_WIFI_IS_PARAMETER_ERROR					WIFI_RET_ERROR_PARAMERROR
#define ERROR_WIFI_IS_STATUS_ERROR						WIFI_RET_ERROR_STATUSERROR

typedef ST_WEP_KEY WebSecureKey;
typedef ST_WIFI_AP WifiInformation;
typedef ST_WIFI_PARAM WifiParameter;
typedef struct tagWifiConfig {
	char			localIPAddress[15 + 1];
	char			subNetworkMask[15 + 1];
	char			gateWay[15 + 1];
	char			dns1[15 + 1];
	char			dns2[15 + 1];
	char			ssid[21/*31*/ + 1];
	char			password[63 + 1];
	unsigned char   secureModeStatus;
} WifiConnectionConfig;
//===================================================================================================
//int wifi_openWifiModule();
//int wifi_closeWifiModule();
//int wifi_scan(WifiInformation *outputWifiInformation, int numberOfWifiInformation);
//int wifi_connectToWifiInformation(WifiInformation* wifiInformation, WifiParameter* wifiParameter);
//int wifi_getCurrentStatusOfWifiInformation(WifiInformation* outputWifiInformation);
//int wifi_disConnectFromCurrentWifiInformation();
//===================================================================================================
int wifi_isConnectedWifiInformation();
int wifi_searchWifiInIdleMode(WifiConnectionConfig *ioConnectionConfig, unsigned char by_isDhcp, unsigned char *Level, unsigned char by_first, unsigned char flag_Hidden, unsigned char flag_Idel);
int wifi_searchNetwork(WifiConnectionConfig *ioConnectionConfig, unsigned char by_isDhcp, unsigned char *Level,  unsigned char by_first , unsigned char flag_Hidden, unsigned char flag_Idel);
void wifi_getWifiConnectionConfig(WifiConnectionConfig *o_sWIFI_CONN_PARAM);
int wifi_setWifiConnectionConfig(WifiConnectionConfig *i_sWIFI_CONN_PARAM);
int wifi_closeWifi(void);
int wifi_isEstablishedNetwork(void);
int wifi_powerOnWifi(unsigned char flag_Hidden, unsigned char i_flag_Search, unsigned char i_flag_Idel);
int wifi_initializeWifi(unsigned char i_flag_Search, unsigned char i_flag_Idel);
int wifi_refreshWifi(unsigned char mustBeSearched, unsigned char isInIdleMode);
int wifi_copyIPAddressFormatForWifi(unsigned char * destinationIpAddress, unsigned char *sourceIpAddress);
void wifi_resetWifiConnectionConfig(void);

typedef struct wifi_config_ops_s {
    bool (*load_config)(WifiConnectionConfig *out_cfg, unsigned char *out_dhcp_flag);
    bool (*save_config)(const WifiConnectionConfig *in_cfg);
    void (*reset_config)(void);
} wifi_config_ops_t;

void wifi_bindConfigOps(const wifi_config_ops_t *ops);

#endif

