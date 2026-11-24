#ifndef _DEBUG_H
#define _DEBUG_H
//==============================================================================================================================================
#include <stdbool.h>
#include <stdarg.h>
//#include "../Inc/Common.h"
#include"../Inc/Version.h"
#include "../Inc/CommonTypes.h"
//==============================================================================================================================================

#define DEBUG_MAXIMUM_LENGTH_BUFFER			2048
//==============================================================================================================================================
#ifndef RELEASE
	#define DEBUG_LEVEL
	#define COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	#define __LOCATION__	__FILE__, __func__, __LINE__
#endif
//==============================================================================================================================================
#ifdef DEBUG_LEVEL
	//------------------------------------------------------
	#define DEBUG_LEVEL_ON_BATTERY
	//------------------------------------------------------

	//------------------------------------------------------
	//#define DEBUG_LEVEL_ON_ISO8583
	//------------------------------------------------------
	#define DEBUG_LEVEL_ON_RECIEPT
	#ifdef DEBUG_LEVEL_ON_RECIEPT
		#define DEBUG_LEVEL_ON_DEMO_RECIEPT
		#define DEBUG_LEVEL_ON_PAPER_RECIEPT
	#endif

	//------------------------------------------------------

//#define DEBUG_LEVEL_ON_FILE_MANAGEMENT
#define DEBUG_LEVEL_ON_TERMINAL_CHANGING
#define DEBUG_LEVEL_ON_DO_MANAGEMENT
#define DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
#define DEBUG_LEVEL_ON_PICC_READER
#define DEBUG_LEVEL_ON_ICC_READER
#define DEBUG_LEVEL_ON_PRINTER
//#define DEBUG_LEVEL_ON_TRANSACTION
//#define DEBUG_LEVEL_ON_NET
//#define DEBUG_LEVEL_ON_SCREEN
#define DEBUG_LEVEL_ON_CUSTOMER
//#define DEBUG_LEVEL_ON_TERMINAL_CONFIG
#define DEBUG_LEVEL_ON_TERMINAL
#define DEBUG_LEVEL_ON_DATE_TIME
#define DEBUG_LEVEL_ON_TMS
#define DEBUG_LEVEL_ON_TLV
#define DEBUG_LEVEL_ON_EVENT_MANAGEMENT

	#ifdef DEBUG_LEVEL_ON_NET
		#define DEBUG_LEVEL_ON_NET_ETHENET
		#define DEBUG_LEVEL_ON_NET_HDLC
		#define DEBUG_LEVEL_ON_NET_GPRS
		#define DEBUG_LEVEL_ON_NET_WIFI
		#define DEBUG_LEVEL_ON_NET_WIRELESS
		#define DEBUG_LEVEL_ON_NET_SSL
	#endif


#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
	//#define DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
#endif


#if ((defined (DEBUG_LEVEL_ON_PICC_READER)) || (defined (DEBUG_LEVEL_ON_ICC_READER)))
#define DEBUG_LEVEL_ON_SMART_CARD_APDU
#endif

#ifdef DEBUG_LEVEL_ON_PICC_READER
	#define DEBUG_LEVEL_ON_KAHROBA
	//#define DEBUG_LEVEL_ON_SIMORQ_EPURSE
#endif

#ifdef DEBUG_LEVEL_ON_ICC_READER

#endif

	//------------------------------------------------------
#endif
//==============================================================================================================================================
#ifdef DEBUG_LEVEL
	//===================================================================================
	#ifdef DEBUG_LEVEL_ON_BATTERY
		#define DEBUG_LEVEL_ON_BATTERY_VALUE	true
	#else 
		#define DEBUG_LEVEL_ON_BATTERY_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
	#ifdef DEBUG_LEVEL_ON_NET
	#define DEBUG_LEVEL_ON_NET_VALUE	true
	#else 
	#define DEBUG_LEVEL_ON_NET_VALUE	false
	#endif	
	//-----------------------------------------------------------------------------------
	#if ((DEBUG_LEVEL_ON_NET_VALUE) && (defined DEBUG_LEVEL_ON_WIFI))
	#define DEBUG_LEVEL_ON_WIFI_VALUE	true
	#else 
	#define DEBUG_LEVEL_ON_WIFI_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
#if ((DEBUG_LEVEL_ON_NET_VALUE) && (defined DEBUG_LEVEL_ON_NET_WIRELESS))
#define DEBUG_LEVEL_ON_NET_WIRELESS_VALUE	true
#else 
#define DEBUG_LEVEL_ON_NET_WIRELESS_VALUE	false
#endif
	//-----------------------------------------------------------------------------------
#if ((DEBUG_LEVEL_ON_NET_VALUE) && (defined DEBUG_LEVEL_ON_NET_SSL))
#define DEBUG_LEVEL_ON_NET_SSL_VALUE	true
#else 
#define DEBUG_LEVEL_ON_NET_SSL_VALUE	false
#endif
	//-----------------------------------------------------------------------------------
	#ifdef DEBUG_LEVEL_ON_PICC_READER
		#define DEBUG_LEVEL_ON_PICC_READER_VALUE	true
	#else
		#define DEBUG_LEVEL_ON_PICC_READER_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
	#if ((DEBUG_LEVEL_ON_PICC_READER_VALUE) && (defined DEBUG_LEVEL_ON_KAHROBA))
		#define DEBUG_LEVEL_ON_KAHROBA_VALUE	true
	#else
		#define DEBUG_LEVEL_ON_KAHROBA_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
	#ifdef DEBUG_LEVEL_ON_ISO8583
		#define DEBUG_LEVEL_ON_ISO8583_VALUE	true
	#else
		#define DEBUG_LEVEL_ON_ISO8583_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
	#ifdef DEBUG_LEVEL_ON_RECIEPT
		#define DEBUG_LEVEL_ON_RECIEPT_VALUE	true
	#else
		#define DEBUG_LEVEL_ON_RECIEPT_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
	#if ((DEBUG_LEVEL_ON_RECIEPT_VALUE) && (defined DEBUG_LEVEL_ON_DEMO_RECIEPT))
	#define DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE	true
	#else
	#define DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
	#if ((DEBUG_LEVEL_ON_RECIEPT_VALUE) && (defined DEBUG_LEVEL_ON_PAPER_RECIEPT))
	#define DEBUG_LEVEL_ON_PAPER_RECIEPT_VALUE	true
	#else
	#define DEBUG_LEVEL_ON_PAPER_RECIEPT_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
	#ifdef DEBUG_LEVEL_ON_TRANSACTION
		#define DEBUG_LEVEL_ON_TRANSACTION_VALUE		true
	#else
		#define DEBUG_LEVEL_ON_TRANSACTION_VALUE	false
	#endif
	//-----------------------------------------------------------------------------------
	#ifdef DEBUG_LEVEL_ON_CUSTOMER
		#define DEBUG_LEVEL_ON_CUSTOMER_VALUE		true
	#else
		#define DEBUG_LEVEL_ON_CUSTOMER_VALUE	false
	#endif
	//===================================================================================
	#ifdef DEBUG_LEVEL_ON_PRINTER
	#define DEBUG_LEVEL_ON_PRINTER_VALUE		true
	#else
	#define DEBUG_LEVEL_ON_PRINTER_VALUE	false
	#endif
	//===================================================================================
	#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	#define DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE		true
	#else
	#define DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE		false
	#endif
	//===================================================================================

#ifdef DEBUG_LEVEL_ON_DO_MANAGEMENT
#define DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE		true
#else
#define DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE		false
#endif

	//===================================================================================
	#ifdef DEBUG_LEVEL_ON_TMS
		#define DEBUG_LEVEL_ON_TMS_VALUE		true
	#else
		#define DEBUG_LEVEL_ON_TMS_VALUE		false
	#endif
	//===================================================================================

	//===================================================================================
#ifdef DEBUG_LEVEL_ON_FILE_MANAGEMENT
#define DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE		true
#else
#define DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE		false
#endif
	//===================================================================================
#ifdef DEBUG_LEVEL_ON_DATE_TIME
#define DEBUG_LEVEL_ON_DATE_TIME_VALUE		true
#else
#define DEBUG_LEVEL_ON_DATE_TIME_VALUE		false
#endif
		//===================================================================================
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG_TIME
#define DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE		true
#else
#define DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE		false
#endif
//===================================================================================
#ifdef DEBUG_LEVEL_ON_EVENT_MANAGEMENT
#define DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE		true
#else
#define DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE		false
#endif
//===================================================================================
#ifdef DEBUG_LEVEL_ON_TERMINAL
#define DEBUG_LEVEL_ON_TERMINAL_VALUE		true
#else
#define DEBUG_LEVEL_ON_TERMINAL_VALUE		false
#endif


	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
#else
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	#define DEBUG_LEVEL_ON_BATTERY_VALUE			false
	#define DEBUG_LEVEL_ON_NET_VALUE				false
	#define DEBUG_LEVEL_ON_WIFI_VALUE				false
	#define DEBUG_LEVEL_ON_PICC_READER_VALUE		false
	#define DEBUG_LEVEL_ON_KAHROBA_VALUE			false
	#define DEBUG_LEVEL_ON_ISO8583_VALUE			false
	#define DEBUG_LEVEL_ON_RECIEPT_VALUE			false
	#define DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE		false
	#define DEBUG_LEVEL_ON_PAPER_RECIEPT_VALUE		false
	#define DEBUG_LEVEL_ON_TRANSACTION_VALUE		false
	#define DEBUG_LEVEL_ON_CUSTOMER_VALUE			false
	#define DEBUG_LEVEL_ON_PRINTER_VALUE			false
	#define DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE	false
	#define DEBUG_LEVEL_ON_TMS_VALUE				false
	#define DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE	false
	#define DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE		false
	#define DEBUG_LEVEL_ON_NET_WIRELESS_VALUE		false
	#define DEBUG_LEVEL_ON_NET_SSL_VALUE			false
	#define DEBUG_LEVEL_ON_DATE_TIME_VALUE			false
	#define DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE	false
	#define DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE	false
	#define DEBUG_LEVEL_ON_TERMINAL_VALUE			false

	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
	//===================================================================================
#endif

	
//==============================================================================================================================================
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define DEBUG_FUNC_NAME __func__
#elif (defined(__GNUC__) || defined(__clang__)) && !defined(__STRICT_ANSI__)
#  define DEBUG_FUNC_NAME __func__
#elif defined(_MSC_VER)
#  define DEBUG_FUNC_NAME __FUNCTION__
#else
#  define DEBUG_FUNC_NAME ""
#endif

typedef void (*debug_log_fn_t)(bool enabled, const char* fmt, ...);

void           debug_log_v(bool enabled, const char* file, const char* func, long line,
                           const char* title, const char* fmt, va_list args);
debug_log_fn_t debug_log_at(const char* file, const char* func, long line);

/* Legacy-compatible entry point (const-correct: silences 300+ compiler warnings) */
void debug_sendToPort(bool debugLevel, const char* thisFile, const char* thisFunction,
                      long thisLine, const char* title, const char* description, ...);

/* Pure C89 short logger (no C99 variadic macros needed):
 *   LOG_DBG(DEBUG_LEVEL_ON_NET_VALUE, "ret=%d", ret);
 */
#define LOG_DBG debug_log_at(__FILE__, DEBUG_FUNC_NAME, __LINE__)

#endif /* !_DEBUG_H */
