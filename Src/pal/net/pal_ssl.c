#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"
#include <posapi.h>
#include "pal/sdk/sslapi.h"
#include "app/base/primitive_types.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "pal/sdk/UI.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
#include "pal/monitor/pal_clock.h"
#include "pal/sdk/ssl.h"
//=================================================================================================================================
int handleOfSslSocket = -1;
static int ssl_open(char *remote_addr, unsigned short remote_port, unsigned short local_port, long flag) {
	int s;
	int ret;
	struct net_sockaddr_in peer;

	hps_zero_obj(peer);
	if (0 != SockAddrSet((struct net_sockaddr*)&peer, remote_addr, remote_port)) {
		return -1;
	}
	if (0 > (s = NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0))) {
		return s;
	}
	Netioctl(s, CMD_IO_SET, 0);
	Netioctl(s, CMD_TO_SET, 6*1000);
	switch (terminal_config_get_connection_type()) {
	case CONNECTION_TYPE_LAN:
		RouteSetDefault(0);
		Netioctl(s, CMD_IF_SET, 0);
		break;
	case CONNECTION_TYPE_WIFI:
		RouteSetDefault(PAL_NET_ROUTE_WIFI);
		break;
	case CONNECTION_TYPE_GPRS:
		RouteSetDefault(PAL_NET_ROUTE_CELLULAR);
		break;
	default:
		break;
	}
	if (0 > (ret = NetConnect(s, (struct net_sockaddr*)&peer, sizeof(peer)))) {
		NetCloseSocket(s);
		return ret;
	}
	return s;
}
//static int ssl_send(int s, void* buf, int size) {
static int ssl_sending_data(int s, void* buf, int size) {
	int ret;
	if (0 > (ret = NetSend(s, buf, size, 0))) {
		//Handle ERROR
	}
	return ret;
}
static int ssl_recieve_data(int s, void* buf, int size) {
	int ret;
	if (0 > (ret = NetRecv(s, buf, size, 0))) {
		//Handle ERROR
	}
	return ret;
}
static int ssl_close(int s) {
	NetCloseSocket(s);
	return 0;
}

typedef SSL_NET_OPS network_operate_set;
network_operate_set networkOperateSet = {
	ssl_open,
	ssl_sending_data,
	ssl_recieve_data,
	ssl_close
};
//=================================================================================================================================
static int ssl_get_system_time(SYSTEM_TIME_T *t) {
#define BCD2I(v) ((((v)>>4) & 0xf)*10 + ((v) & 0xf))
	hps_vec_storage(tm, unsigned char, 7);

	pal_clock_read_bcd(tm);

	t->year = 2000 + BCD2I(tm[0]);
	t->month = BCD2I(tm[1]);
	t->day = BCD2I(tm[2]);
	t->hour = BCD2I(tm[3]);
	t->min = BCD2I(tm[4]);
	t->sec = BCD2I(tm[5]);
	t->zone.hour = 3;
	t->zone.min = 30;

	return 0;
}
static int ssl_get_random(unsigned char* buf, int len) {
	uchar value[8];
	int i;

	while (len > 0) {
		PciGetRandom(value);
		for (i = 0; i < 8 && len > 0; i++, len--, buf++) {
			*buf = value[i];
		}
	}
	return 0;
}
typedef SSL_SYS_OPS ssl_system_operation_set;
ssl_system_operation_set sslSystemOperationSet = {
	0, //ssl_getSystemTime,
	0, //ssl_getRandom,
	0,
	0
};
//==================================================================================================
static char _k_2[] = {
"MIIDNTCCAh2gAwIBAgIBADANBgkqhkiG9w0BAQUFADBeMQswCQYDVQQGEwJJUjEP\n"	// 1
"MA0GA1UECBMGVEVIUkFOMQwwCgYDVQQHEwNJU0MxDDAKBgNVBAoTA2lzYzELMAkG\n"	// 2
"A1UECxMCSVQxFTATBgNVBAMTDFNTTEJTSUxBTlBPUzAeFw0xMDA2MDgxMTU1MTla\n"	// 3
"Fw0yMDA2MDUxMTU1MTlaMF4xCzAJBgNVBAYTAklSMQ8wDQYDVQQIEwZURUhSQU4x\n"	// 4
"DDAKBgNVBAcTA0lTQzEMMAoGA1UEChMDaXNjMQswCQYDVQQLEwJJVDEVMBMGA1UE\n"	// 5
"AxMMU1NMQlNJTEFOUE9TMIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA\n"	// 6
"zGP8f5nCtaA529t5N9uW/0ae9bo9bvQabwJPH9zm0tM+8ElNNoo1ZoeKgUr8b2vs\n"	// 7
"idpmrEEJLkN4aCp04j/PaLMjg0Ug7saM61Vy93Prw0GBj4ydYoBboTqt9I4kSRov\n"	// 8
"R2GOW4KwhNUWf+YlfcGKyCTRVw+X7c0d07rHEhYqj+V6oKVUULytfihGeLgQRDER\n"	// 9
"IvSZ+5qFsAeNjAuOJ+sG5V8X4I/sUDQ+KoCQdmfHLJTySpMDM6CG9lM8LS50Q5Xj\n"	//10
"SzymxmYE/VJnLU805kVUWKvYua+mAzadA4NcaLfbE8o8rr1K6wQLtHbVRoYKqdH7\n"	//11
"wiAPfT2pioi3HB39FpYd6QIDAQABMA0GCSqGSIb3DQEBBQUAA4IBAQAkkmBiyyQ1\n"	//12
"WgT/MV515mZI54UHokiAW3w1KXqb9XmCKGhQ1lMy4YmkxbcfAU/ZI158dLswuPYi\n"	//13
"O3Gqi21v0lGj5IYG+SuX2GyvG0uO9knVjM9Pf+ZVRNNdKlIhbKENUJ17EX29XuyH\n"	//14
"ORNJmqn2tCo2nvuV64DY4r45DI+rJV4mz1uSoNQg6SBu8ESI/MEs4BBLNqV/jw+B\n"	//15
"cimWA4yF7ov6b3YxDVI/0y4JQQjecgdih2Bmwa2mb5VUgFKWNzno1UnT7Uk3LsV4\n"	//16
"OMxUlY7ucSuHPa2fjijo7SiZETHOIeFYK4dVDec49PUdfDrauK/mSKbgrmHmzR/u\n"	//17
"TIw58H5bQ7kN\n"														//18
};
void ssl_init() {
	SslSetNetOps(&networkOperateSet);
	SslSetSysOps(&sslSystemOperationSet); 
}
int ssl_connect(char* szAddr, short n_port) {
	LOG_DBG(LOG_MOD_SSL, "szAddr: %s", szAddr);
	LOG_DBG(LOG_MOD_SSL, "nPort: %hd", n_port);

	int ret;
	hps_cstr_field(k_buff, 2047);
	
	SSL_BUF_T certificate[2];
	//DEBUG("ssl connect");

	if (handleOfSslSocket < 0) {
		LOG_MARK(LOG_MOD_SSL);
		ssl_init();
		if (0 > (handleOfSslSocket = SslCreate())) {
			LOG_MARK(LOG_MOD_SSL);

			ret = handleOfSslSocket;
			goto err;
		}
		if (0 >= (ret = SslDecodePem(_k_2, hps_cstr_length(_k_2), (char*)k_buff, 2048))) {
			LOG_MARK(LOG_MOD_SSL);
			goto err;
		}
		certificate[0].size = ret;
		certificate[0].ptr = k_buff;
		if (ret = SslCertsSet(handleOfSslSocket, certificate, 1, 0, 0, 0, 0)) {
			LOG_MARK(LOG_MOD_SSL);
			goto err;
		}
	}
	if (0 > (ret = SslConnect(handleOfSslSocket, szAddr, n_port, 0, 0))) {
		if (ret == -ERR_SSL_CONNECTED) {
			LOG_MARK(LOG_MOD_SSL);
			ret = 0;
		}
		else {
			LOG_MARK(LOG_MOD_SSL);
			goto err;
		}
	}
	LOG_MARK(LOG_MOD_SSL);
	return 0;
err:
	if (handleOfSslSocket >= 0) {
		LOG_MARK(LOG_MOD_SSL);
		SslClose(handleOfSslSocket);
		handleOfSslSocket = -1;
	}
	LOG_DBG(LOG_MOD_SSL, "ret: %d", ret);
	return ret;
}
/////////////////////////////PAx Functions/////////////////
/*
static char pos_cert_pem[] = {
"MIIDNTCCAh2gAwIBAgIBADANBgkqhkiG9w0BAQUFADBeMQswCQYDVQQGEwJJUjEP\n"	// 1
"MA0GA1UECBMGVEVIUkFOMQwwCgYDVQQHEwNJU0MxDDAKBgNVBAoTA2lzYzELMAkG\n"	// 2
"A1UECxMCSVQxFTATBgNVBAMTDFNTTEJTSUxBTlBPUzAeFw0xMDA2MDgxMTU1MTla\n"	// 3
"Fw0yMDA2MDUxMTU1MTlaMF4xCzAJBgNVBAYTAklSMQ8wDQYDVQQIEwZURUhSQU4x\n"	// 4
"DDAKBgNVBAcTA0lTQzEMMAoGA1UEChMDaXNjMQswCQYDVQQLEwJJVDEVMBMGA1UE\n"	// 5
"AxMMU1NMQlNJTEFOUE9TMIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA\n"	// 6
"zGP8f5nCtaA529t5N9uW/0ae9bo9bvQabwJPH9zm0tM+8ElNNoo1ZoeKgUr8b2vs\n"	// 7
"idpmrEEJLkN4aCp04j/PaLMjg0Ug7saM61Vy93Prw0GBj4ydYoBboTqt9I4kSRov\n"	// 8
"R2GOW4KwhNUWf+YlfcGKyCTRVw+X7c0d07rHEhYqj+V6oKVUULytfihGeLgQRDER\n"	// 9
"IvSZ+5qFsAeNjAuOJ+sG5V8X4I/sUDQ+KoCQdmfHLJTySpMDM6CG9lM8LS50Q5Xj\n"	//10
"SzymxmYE/VJnLU805kVUWKvYua+mAzadA4NcaLfbE8o8rr1K6wQLtHbVRoYKqdH7\n"	//11
"wiAPfT2pioi3HB39FpYd6QIDAQABMA0GCSqGSIb3DQEBBQUAA4IBAQAkkmBiyyQ1\n"	//12
"WgT/MV515mZI54UHokiAW3w1KXqb9XmCKGhQ1lMy4YmkxbcfAU/ZI158dLswuPYi\n"	//13
"O3Gqi21v0lGj5IYG+SuX2GyvG0uO9knVjM9Pf+ZVRNNdKlIhbKENUJ17EX29XuyH\n"	//14
"ORNJmqn2tCo2nvuV64DY4r45DI+rJV4mz1uSoNQg6SBu8ESI/MEs4BBLNqV/jw+B\n"	//15
"cimWA4yF7ov6b3YxDVI/0y4JQQjecgdih2Bmwa2mb5VUgFKWNzno1UnT7Uk3LsV4\n"	//16
"OMxUlY7ucSuHPa2fjijo7SiZETHOIeFYK4dVDec49PUdfDrauK/mSKbgrmHmzR/u\n"	//17
"TIw58H5bQ7kN\n"														//18
};
static int net_send(int net_hd, void *buf, int size)
{
	int ret;
	ret  = NetSend(net_hd, buf, size, 0);

	if (ret < 0)
	{
		switch (ret)
		{
		case NET_ERR_TIMEOUT:
			return -ERR_SSL_TIMEOUT;
		default:
			return ret;

		}
	}

	return ret;
}

static int net_recv(int net_hd, void *buf, int size)
{
	int ret = NetRecv(net_hd, buf, size, 0);

	if (ret < 0)
	{
		switch (ret)
		{
		case NET_ERR_TIMEOUT:
			return -ERR_SSL_TIMEOUT;
		default:
			return ret;
		}
	}

	return ret;
}

static int net_close(int net_hd)
{
	NetCloseSocket(net_hd);

	return 0;
}
SSL_NET_OPS  s80_ssl_ops=
{
	NULL,
	net_send,
	net_recv,
	net_close
};
static int net_open(char *remote_addr, short remote_port, short local_port, long flag)
{
	int iSocket;
	int iError; 
	struct net_sockaddr addr;

	iSocket = NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0);

	if (iSocket < 0)
	{
		return iSocket;	// FAIL
	}

	memset(&addr, 0, sizeof(addr));
	iError = SockAddrSet(&addr, remote_addr, remote_port);
	if (iError < 0)
	{
		NetCloseSocket(iSocket);
		return iError;
	}
	Netioctl(iSocket, CMD_TO_SET,  6*1000);
	iError = NetConnect(iSocket, &addr, sizeof(addr));

	if (iError < 0)
	{
		NetCloseSocket(iSocket);

		switch (iError)
		{
		case NET_ERR_TIMEOUT:
			return -ERR_SSL_TIMEOUT;
		case NET_ERR_RST:
			return -ERR_SSL_NET;
		default:
			return iError;
		}
	}
	return iSocket;
}
int OurServCertAck(CERT_INVAL_CODE reason)
{
	int ret;

	if(reason == CERT_ISSUER)
	{
		ret = 0;//ignore, conintue;
	}
	else
	{
		ret = -1;
	}

	return ret;

}
BYTE g_byInitSSL=true;
hps_cstr_define(g_pos_cer_buf, 2047);

int ssl_Connect(char* szAddr, short nPort) {
	int ret;
	int length;
	SSL_BUF_T  pos_cert;
	SSL_BUF_T  pos_certs[2];
	hps_cstr_define(szLen, 49);
	hps_cstr_define(szMessageCaption, 49);
	hps_cstr_define(szMessage, 49);

	{
		SSL_SYS_OPS s80_ssl_sys;
		s80_ssl_ops.net_open = net_open;
		SslSetNetOps(&s80_ssl_ops);
		memset(&s80_ssl_sys, 0, sizeof(SSL_SYS_OPS));
		s80_ssl_sys.ServCertAck = OurServCertAck;
		SslSetSysOps(&s80_ssl_sys);	

		g_byInitSSL = false;
	}

	length = SslDecodePem(pos_cert_pem, strlen(pos_cert_pem),
		g_pos_cer_buf, sizeof(g_pos_cer_buf));


	if (length <= 0)
	{
		return -1;
	}
	pos_cert.size = length;
	pos_cert.ptr = g_pos_cer_buf;
	
	handleOfSslSocket = SslCreate();
	
	if (handleOfSslSocket < 0)
	{
		return -1;
	}
	
	pos_certs[0] = pos_cert;
	//pos_certs[1] = pos_ca;
	
	ret = SslCertsSet(handleOfSslSocket, 0, 0, NULL, pos_certs, 1, NULL);

	ret = SslConnect(handleOfSslSocket, szAddr, nPort, 0, 0);
	
	if (ret < 0)
	{
		SslClose(handleOfSslSocket);
		return ret;
	}

	return 0;

}*/

/*int ssl_Send(char* pData, int cData) {
	int ret = SslSend(handleOfSslSocket, pData, cData);

	if (ret < 0) {
		//DEBUGDWORD(ret);
	}
	return ret;
}*/
int ssl_send(char *data, int length) {
    int sent = 0;

    if (!data || length <= 0) return -1;
    while (sent < length) {
        const int remaining = length - sent;
        const int got = SslSend(handleOfSslSocket, data + sent, remaining);
        if (got <= 0 || got > remaining) {
            return got < 0 ? got : -1;
        }
        sent += got;
    }
    return sent;
}

int ssl_recv(char *buffer, int capacity) {
    int received = 0;
    int expected = 2;
    int timeouts = 0;

    if (!buffer || capacity < 3) return -1;
    while (received < expected) {
        const int remaining = expected - received;
        const int got = SslRecv(handleOfSslSocket, buffer + received, remaining);
        if (got == -13 && ++timeouts < 2) {
            continue;
        }
        if (got <= 0 || got > remaining) {
            return got < 0 ? got : -1;
        }
        timeouts = 0;
        received += got;
        if (expected == 2 && received == 2) {
            expected = 2 + (int)(unsigned char)buffer[0] * 256 + (int)(unsigned char)buffer[1];
            if (expected <= 2 || expected > capacity) {
                return -1;
            }
        }
    }
    return received;
}


int ssl_disconnect() {
	if (handleOfSslSocket != -1) {
		SslClose(handleOfSslSocket);
		handleOfSslSocket = -1;
	}
	return true;
}

