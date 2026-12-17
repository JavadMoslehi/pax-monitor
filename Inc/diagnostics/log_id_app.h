#ifndef APP_LOG_ID_APP_H
#define APP_LOG_ID_APP_H

#ifdef __cplusplus
extern "C" {
#endif

enum {
	LOG_ID_APP       = 0u,
	LOG_ID_NET       = 1u,
	LOG_ID_GPRS      = 2u,
	LOG_ID_WIFI      = 3u,
	LOG_ID_SSL       = 4u,
	LOG_ID_ECD       = 5u,
	LOG_ID_ISO       = 6u,
	LOG_ID_TXN       = 7u,
	LOG_ID_CUSTOMER  = 8u,
	LOG_ID_TERMINAL  = 9u,
	LOG_ID_TERM_CHG  = 10u,
	LOG_ID_MGMT      = 11u,
	LOG_ID_CONFIG    = 12u,
	LOG_ID_EVENT     = 13u,
	LOG_ID_RECEIPT   = 14u,
	LOG_ID_DEMO_RCPT = 15u,
	LOG_ID_PRINTER   = 16u,
	LOG_ID_CARD      = 17u,
	LOG_ID_TLV       = 18u,
	LOG_ID_TMS       = 19u,
	LOG_ID_FILE      = 20u,
	LOG_ID_BATTERY   = 21u,
	LOG_ID_UI        = 22u,
	LOG_ID_COUNT     = 23u
};

#ifdef __cplusplus
}
#endif

#endif /* APP_LOG_ID_APP_H */
