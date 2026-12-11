#include "app/protocol/tms_comm_params.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hps/memory/hps_mempool.h"
#include "pal/pal_system.h"

HPS_BUFFER_POOL_DEFINE(tms_small_pool, 128u, 24u)
HPS_BUFFER_POOL_DEFINE(tms_large_pool, 1024u, 4u)
static hps_slab_pool_t s_tms_slab;
static bool            s_tms_slab_ready = false;
static hps_slab_pool_t *tms_slab_get(void) {
    if (!s_tms_slab_ready) {
        hps_mempool *classes[2];
        classes[0] = tms_small_pool_raw();
        classes[1] = tms_large_pool_raw();
        if (hps_slab_pool_init(&s_tms_slab, classes, 2u) == HPS_OK) {
            s_tms_slab_ready = true;
        }
    }
    return &s_tms_slab;
}
static void *tms_pool_malloc(size_t sz) { return hps_slab_pool_malloc(tms_slab_get(), sz); }
static void  tms_pool_free(void *p)     { (void)hps_slab_pool_free(tms_slab_get(), p); }


#define CONN_TYPE_MODEM		1
#define CONN_TYPE_ETHERNET	2
#define CONN_TYPE_PPP		3
#define CONN_TYPE_GPRS		4
#define CONN_TYPE_WIFI		5

int tms_communication_parameters_set_default_config(tms_communication_parameters* thisTmsCommunicationParameters, uint8_t connectionType) {
	if (!thisTmsCommunicationParameters)return -1;
	hps_memset(thisTmsCommunicationParameters, 0, sizeof(tms_communication_parameters));
	switch (connectionType) {
	case CONN_TYPE_MODEM:
		thisTmsCommunicationParameters->bCommMode = 1;
		break;
	case CONN_TYPE_ETHERNET:
		thisTmsCommunicationParameters->bCommMode = 2;
		break;
	case CONN_TYPE_PPP:
		thisTmsCommunicationParameters->bCommMode = 5;
		break;
	case CONN_TYPE_GPRS:
		thisTmsCommunicationParameters->bCommMode = 3;
		break;
	case CONN_TYPE_WIFI:
		thisTmsCommunicationParameters->bCommMode = 6;
		break;
	}

	thisTmsCommunicationParameters->psAppName = (uint8_t*)tms_pool_malloc(2);
	hps_memset(thisTmsCommunicationParameters->psAppName, 0, 2);
	thisTmsCommunicationParameters->bLoadType = 0xFF;
	thisTmsCommunicationParameters->psProtocol = 0x00;


	thisTmsCommunicationParameters->psTermID = (uint8_t*)tms_pool_malloc(32);
	hps_memset(thisTmsCommunicationParameters->psTermID, 0, 32);
	pal_system_read_sn(thisTmsCommunicationParameters->psTermID); // set terminal hadware serial number to this field

	if (thisTmsCommunicationParameters->bCommMode == 1) {// PSTN
		uint8_t by_tel_no_counter = 0;

		thisTmsCommunicationParameters->tUnion.tModem.psTelNo = (uint8_t*)tms_pool_malloc(1024);
		hps_memset(thisTmsCommunicationParameters->tUnion.tModem.psTelNo, 0, 1024);
		hps_memcpy(thisTmsCommunicationParameters->tUnion.tModem.psTelNo, "81093000", 8);

		thisTmsCommunicationParameters->tUnion.tModem.ptModPara = (COMM_PARA*)tms_pool_malloc(sizeof(COMM_PARA));
		/*		thisTmsCommunicationParameters->tUnion.tModem.ptModPara->DP = 0x00;
				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->CHDT = 0x20;
				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->DT1 = 20;

				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->DT2 = 0xff;// time out

				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->HT = 70;
				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->WT = 5;
				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->SSETUP = 0xFF;
				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->DTIMES = 1;
				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->TimeOut = 65;
				thisTmsCommunicationParameters->tUnion.tModem.ptModPara->AsMode = 0x70;
		*/
		hps_memcpy(thisTmsCommunicationParameters->tUnion.tModem.ptModPara, "\x00\x00\x14\x0a\x46\x08\x43\x02\x06\x00", sizeof(COMM_PARA));
		thisTmsCommunicationParameters->tUnion.tModem.bTimeout = 60;
	}
	else if (thisTmsCommunicationParameters->bCommMode == 2) {// ethernet
		thisTmsCommunicationParameters->tUnion.tLAN.psLocal_IP_Addr = (uint8_t*)tms_pool_malloc(21);
		hps_memset(thisTmsCommunicationParameters->tUnion.tLAN.psLocal_IP_Addr, 0, 21);
		//		strcpy((char*)thisTmsCommunicationParameters->tUnion.tLAN.psLocal_IP_Addr, "192.168.001.001"); // terminal IP address

		thisTmsCommunicationParameters->tUnion.tLAN.wLocalPortNo = 5050;// port value

		thisTmsCommunicationParameters->tUnion.tLAN.psRemote_IP_Addr = (uint8_t*)tms_pool_malloc(21);
		hps_memset(thisTmsCommunicationParameters->tUnion.tLAN.psRemote_IP_Addr, 0, 21);

		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tLAN.psRemote_IP_Addr, m_managementCenter.tms_ip/*"212.80.31.134"*/); // remote IP address

		thisTmsCommunicationParameters->tUnion.tLAN.wRemotePortNo = m_managementCenter.tms_port/*9000*/; // remote port number

		thisTmsCommunicationParameters->tUnion.tLAN.psSubnetMask = (uint8_t*)tms_pool_malloc(21);
		hps_memset(thisTmsCommunicationParameters->tUnion.tLAN.psSubnetMask, 0, 21);

		//		strcpy((char*)thisTmsCommunicationParameters->tUnion.tLAN.psSubnetMask, "255.255.255.000"); // subnet mask

		thisTmsCommunicationParameters->tUnion.tLAN.psGatewayAddr = (uint8_t*)tms_pool_malloc(21);
		hps_memset(thisTmsCommunicationParameters->tUnion.tLAN.psGatewayAddr, 0, 21);

		//		strcpy((char*)thisTmsCommunicationParameters->tUnion.tLAN.psGatewayAddr, "001.001.001.001"); // gateway

		if (hps_cstr_compare("255.255.255.255", terminalConfig.netSetting.lan.sub_network_mask) == 0) {
			EthGet((char*)thisTmsCommunicationParameters->tUnion.tLAN.psLocal_IP_Addr, (char*)thisTmsCommunicationParameters->tUnion.tLAN.psSubnetMask, (char*)thisTmsCommunicationParameters->tUnion.tLAN.psGatewayAddr, 0, 0);
		}
		else {
			hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tLAN.psLocal_IP_Addr, terminalConfig.netSetting.lan.local_ip); // terminal IP address
			hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tLAN.psSubnetMask, terminalConfig.netSetting.lan.sub_network_mask); // subnet mask
			hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tLAN.psGatewayAddr, terminalConfig.netSetting.lan.broadcast_ip_address); // gateway
		}
	}
	else if (thisTmsCommunicationParameters->bCommMode == 3) {// GPRS
		thisTmsCommunicationParameters->tUnion.tGPRS.psAPN = (uint8_t*)tms_pool_malloc(100);
		hps_memset(thisTmsCommunicationParameters->tUnion.tGPRS.psAPN, 0, 100);
		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tGPRS.psAPN, terminalConfig.netSetting.gprs.apn); // APN name

		thisTmsCommunicationParameters->tUnion.tGPRS.psUserName = (uint8_t*)tms_pool_malloc(100);
		hps_memset(thisTmsCommunicationParameters->tUnion.tGPRS.psUserName, 0, 100);
		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tGPRS.psUserName, ""); //user name

		thisTmsCommunicationParameters->tUnion.tGPRS.psPasswd = (uint8_t*)tms_pool_malloc(100);
		hps_memset(thisTmsCommunicationParameters->tUnion.tGPRS.psPasswd, 0, 100);

		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tGPRS.psPasswd, ""); // ppassword

		thisTmsCommunicationParameters->tUnion.tGPRS.psIP_Addr = (uint8_t*)tms_pool_malloc(21);
		hps_memset(thisTmsCommunicationParameters->tUnion.tGPRS.psIP_Addr, 0, 21);

		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tGPRS.psIP_Addr, m_managementCenter.tms_ip); // remote IP adress

		thisTmsCommunicationParameters->tUnion.tGPRS.nPortNo = m_managementCenter.tms_port; // port value

		thisTmsCommunicationParameters->tUnion.tGPRS.psPIN_CODE = (uint8_t*)tms_pool_malloc(21);
		hps_memset(thisTmsCommunicationParameters->tUnion.tGPRS.psPIN_CODE, 0, 21);

		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tGPRS.psPIN_CODE, ""); // GPRS SIM CARD PINcode

		thisTmsCommunicationParameters->tUnion.tGPRS.psAT_CMD = (uint8_t*)tms_pool_malloc(100);
		hps_memset(thisTmsCommunicationParameters->tUnion.tGPRS.psAT_CMD, 0, 100);

	}
	else if (thisTmsCommunicationParameters->bCommMode == 5) {// PPP
		uint8_t by_tel_no_counter = 0;

		thisTmsCommunicationParameters->tUnion.tPPP.psTelNo = (uint8_t*)tms_pool_malloc(1024);
		hps_memset(thisTmsCommunicationParameters->tUnion.tPPP.psTelNo, 0, 1024);

		hps_cstr_append_unbounded((char*)thisTmsCommunicationParameters->tUnion.tPPP.psTelNo, m_managementCenter.management_code);
		hps_cstr_append_unbounded((char*)thisTmsCommunicationParameters->tUnion.tPPP.psTelNo, m_managementCenter.tms_telephone/*"81093000"*/);

		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara = (COMM_PARA*)tms_pool_malloc(sizeof(COMM_PARA));
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->DP = 0;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->CHDT = 0x20;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->DT1 = 20;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->DT2 = 50;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->HT = 70;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->WT = 5;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->SSETUP = 0xE7;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->DTIMES = 1;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->TimeOut = 65;
		thisTmsCommunicationParameters->tUnion.tPPP.ptModPara->AsMode = 0xF0;

		//	memcpy(thisTmsCommunicationParameters->tUnion.tPPP.ptModPara, "\x00\x00\x14\x0a\x46\x08\x43\x02\x06\x00", sizeof(COMM_PARA));
		thisTmsCommunicationParameters->tUnion.tPPP.psUserName = (uint8_t*)tms_pool_malloc(100);
		hps_memset(thisTmsCommunicationParameters->tUnion.tPPP.psUserName, 0, 100);
		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tPPP.psUserName, m_managementCenter.tms_username/*(char*)"user"*/); // PPP user name

		thisTmsCommunicationParameters->tUnion.tPPP.psPasswd = (uint8_t*)tms_pool_malloc(100);
		hps_memset(thisTmsCommunicationParameters->tUnion.tPPP.psPasswd, 0, 100);
		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tPPP.psPasswd, m_managementCenter.tms_password/*"test"*/); // PPP password

		thisTmsCommunicationParameters->tUnion.tPPP.psIP_Addr = (uint8_t*)tms_pool_malloc(21);
		hps_memset(thisTmsCommunicationParameters->tUnion.tPPP.psIP_Addr, 0, 21);
		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tPPP.psIP_Addr, m_managementCenter.tms_ip/*"172.016.001.090"*/); // PPP remote IP address

		thisTmsCommunicationParameters->tUnion.tPPP.nPortNo = m_managementCenter.tms_port/*9000*/; // port value

	}
	else if (thisTmsCommunicationParameters->bCommMode == 6) {// WI-FI

		thisTmsCommunicationParameters->tUnion.tWIFI.Wifi_SSID = (uint8_t*)tms_pool_malloc(100);
		hps_memset(thisTmsCommunicationParameters->tUnion.tWIFI.Wifi_SSID, 0, 100);
		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tWIFI.Wifi_SSID, terminalConfig.netSetting.wifi.ssid); // user name

		thisTmsCommunicationParameters->tUnion.tWIFI.psPasswd = (uint8_t*)tms_pool_malloc(100);
		hps_memset(thisTmsCommunicationParameters->tUnion.tWIFI.psPasswd, 0, 100);
		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tWIFI.psPasswd, terminalConfig.netSetting.wifi.password); // wifi password

		thisTmsCommunicationParameters->tUnion.tWIFI.Remote_IP_Addr = (uint8_t*)tms_pool_malloc(21);
		hps_memset(thisTmsCommunicationParameters->tUnion.tWIFI.Remote_IP_Addr, 0, 21);
		hps_cstr_copy_unbounded((char*)thisTmsCommunicationParameters->tUnion.tWIFI.Remote_IP_Addr, m_managementCenter.tms_ip/*"172.016.001.090"*/); // PPP remote IP address

		thisTmsCommunicationParameters->tUnion.tWIFI.RemotePortNo = m_managementCenter.tms_port/*9000*/; // port value

		thisTmsCommunicationParameters->tUnion.tWIFI.Encryption_Mode = 4;
	}
	return 0;
}
static inline void tms_communication_parameters_free_object_memory(void* object) {
	if (object) { tms_pool_free(object); }
}
void tms_communication_parameters_free_default_config_memory(tms_communication_parameters* thisTmsCommunicationParameters) {
	tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->psAppName);
	tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->psTermID);
	switch (thisTmsCommunicationParameters->bCommMode) {
	case 1:
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tModem.psTelNo);		
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tModem.ptModPara);
	break;
	case 2:
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tLAN.psLocal_IP_Addr);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tLAN.psRemote_IP_Addr);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tLAN.psSubnetMask);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tLAN.psGatewayAddr);
		break;
	case 3:
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tGPRS.psAPN);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tGPRS.psUserName);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tGPRS.psPasswd);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tGPRS.psIP_Addr);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tGPRS.psPIN_CODE);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tGPRS.psAT_CMD);
		break;
	case 5:
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tPPP.psTelNo);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tPPP.psUserName);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tPPP.psPasswd);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tPPP.psIP_Addr);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tPPP.ptModPara);
		break;
	case 6:
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tWIFI.Wifi_SSID);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tWIFI.psPasswd);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tWIFI.Local_IP);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tWIFI.Remote_IP_Addr);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tWIFI.SubnetMask);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tWIFI.GatewayAddr);
		tms_communication_parameters_free_object_memory(thisTmsCommunicationParameters->tUnion.tWIFI.Dns1);
		break;
	}



	//if (thisTmsCommunicationParameters->bCommMode == 1) {
	//	if (thisTmsCommunicationParameters->tUnion.tModem.psTelNo)
	//		free(thisTmsCommunicationParameters->tUnion.tModem.psTelNo);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tModem.ptModPara)
	//		free(thisTmsCommunicationParameters->tUnion.tModem.ptModPara);
	//}
	//else if (thisTmsCommunicationParameters->bCommMode == 2) {
	//	if (thisTmsCommunicationParameters->tUnion.tLAN.psLocal_IP_Addr)
	//		free(thisTmsCommunicationParameters->tUnion.tLAN.psLocal_IP_Addr);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tLAN.psRemote_IP_Addr)
	//		free(thisTmsCommunicationParameters->tUnion.tLAN.psRemote_IP_Addr);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tLAN.psSubnetMask)
	//		free(thisTmsCommunicationParameters->tUnion.tLAN.psSubnetMask);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tLAN.psGatewayAddr)
	//		free(thisTmsCommunicationParameters->tUnion.tLAN.psGatewayAddr);
	//}
	//else if (thisTmsCommunicationParameters->bCommMode == 3) {
	//	if (thisTmsCommunicationParameters->tUnion.tGPRS.psAPN)
	//		free(thisTmsCommunicationParameters->tUnion.tGPRS.psAPN);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tGPRS.psUserName)
	//		free(thisTmsCommunicationParameters->tUnion.tGPRS.psUserName);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tGPRS.psPasswd)
	//		free(thisTmsCommunicationParameters->tUnion.tGPRS.psPasswd);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tGPRS.psIP_Addr)
	//		free(thisTmsCommunicationParameters->tUnion.tGPRS.psIP_Addr);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tGPRS.psPIN_CODE)
	//		free(thisTmsCommunicationParameters->tUnion.tGPRS.psPIN_CODE);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tGPRS.psAT_CMD)
	//		free(thisTmsCommunicationParameters->tUnion.tGPRS.psAT_CMD);
	//}
	//else if (thisTmsCommunicationParameters->bCommMode == 5) {
	//	if (thisTmsCommunicationParameters->tUnion.tPPP.psTelNo)
	//		free(thisTmsCommunicationParameters->tUnion.tPPP.psTelNo);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tPPP.psUserName)
	//		free(thisTmsCommunicationParameters->tUnion.tPPP.psUserName);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tPPP.psPasswd)
	//		free(thisTmsCommunicationParameters->tUnion.tPPP.psPasswd);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tPPP.psIP_Addr)
	//		free(thisTmsCommunicationParameters->tUnion.tPPP.psIP_Addr);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tPPP.ptModPara)
	//		free(thisTmsCommunicationParameters->tUnion.tPPP.ptModPara);
	//}
	//else if (thisTmsCommunicationParameters->bCommMode == 6) {
	//	if (thisTmsCommunicationParameters->tUnion.tWIFI.Wifi_SSID)
	//		free(thisTmsCommunicationParameters->tUnion.tWIFI.Wifi_SSID);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tWIFI.psPasswd)
	//		free(thisTmsCommunicationParameters->tUnion.tWIFI.psPasswd);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tWIFI.Local_IP)
	//		free(thisTmsCommunicationParameters->tUnion.tWIFI.Local_IP);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tWIFI.Remote_IP_Addr)
	//		free(thisTmsCommunicationParameters->tUnion.tWIFI.Remote_IP_Addr);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tWIFI.SubnetMask)
	//		free(thisTmsCommunicationParameters->tUnion.tWIFI.SubnetMask);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tWIFI.GatewayAddr)
	//		free(thisTmsCommunicationParameters->tUnion.tWIFI.GatewayAddr);
	// 
	//	if (thisTmsCommunicationParameters->tUnion.tWIFI.Dns1)
	//		free(thisTmsCommunicationParameters->tUnion.tWIFI.Dns1);
	//}
}
//uint8_t tms_getConnectionType() {
uint8_t tms_communication_parameters_get_connection_type() {
	uint8_t by_connection_type;
	switch (terminal_config_get_connection_type()) {
	case CONNECTION_TYPE_GPRS:
		by_connection_type = CONN_TYPE_GPRS;
		break;

	case CONNECTION_TYPE_HDLC:
		by_connection_type = CONN_TYPE_PPP;
		break;

	case CONNECTION_TYPE_LAN:
		by_connection_type = CONN_TYPE_ETHERNET;
		break;

	case CONNECTION_TYPE_WIFI:
		by_connection_type = CONN_TYPE_WIFI;
		break;

	default:
		switch (deviceModel) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			by_connection_type = CONN_TYPE_GPRS;
			break;
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			by_connection_type = CONN_TYPE_ETHERNET;
			break;
		}
		break;
	}
	return by_connection_type;
}
