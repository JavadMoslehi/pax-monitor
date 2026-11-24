#ifndef _COMMUNICATION_PORT_H
#define _COMMUNICATION_PORT_H

//=============================================================================================================
#include <posapi.h>
#include "../Inc/Debug.h"
//============================================================================================================


 
//=================================================================================================================================
/* Legacy communicationPort_usb_* macros removed — use LOG_INIT / LOG_DBG / LOG_HEX from Inc/Debug.h */

//=================================================================================================================================















































//=============================================================================================================










#define PORT_COM1			0
#define PORT_COM2			1
#define PORT_RS_485			RS485
#define PORT_PINPAD			PINPAD
#define PORT_IC			IC_COMMPORT
#define PORT_USB_DEV		COM_USB
//=============================================================================================================
#define PORT_BAUDRATE_000600	600
#define PORT_BAUDRATE_001200	1200
#define PORT_BAUDRATE_002400	2400
#define PORT_BAUDRATE_004800	4800
#define PORT_BAUDRATE_009600	9600
#define PORT_BAUDRATE_014400	14400
#define PORT_BAUDRATE_019200	19200
#define PORT_BAUDRATE_028800	28800
#define PORT_BAUDRATE_038400	38400
#define PORT_BAUDRATE_057600	57600
#define PORT_BAUDRATE_115200	115200
#define PORT_BAUDRATE_230400	230400

//=============================================================================================================
#define PORT_DATA_BIT_5			5
#define PORT_DATA_BIT_6			6
#define PORT_DATA_BIT_7			7
#define PORT_DATA_BIT_8			8
//=============================================================================================================
#define PORT_DATA_PARITY_METHOD_7			7
#define PORT_DATA_PARITY_METHOD_8			8
//=============================================================================================================
#define PORT_PARITY_METHOD_NO			'n'
//=============================================================================================================
#define PORT_STOP_BIT_1					1
//=============================================================================================================
typedef struct {
	unsigned char channelNumber;
	unsigned int baudRate;
	unsigned char dataBits;
	unsigned char parityMethod;
	unsigned char stopBit;
	unsigned int timeOutOnMilliSeconds;
}CommunicationPort;
//=============================================================================================================
void communicationPort_setChannelNumber(CommunicationPort *thisCommunicationPort, unsigned char channelNumber);
void communicationPort_setBaudRate(CommunicationPort *thisCommunicationPort, unsigned int baudRate);
void communicationPort_setDataBits(CommunicationPort *thisCommunicationPort, unsigned char dataBits);
void communicationPort_setParityMethod(CommunicationPort *thisCommunicationPort, unsigned char parityMethod);
void communicationPort_setStopBit(CommunicationPort *thisCommunicationPort, unsigned char stopBit);
void communicationPort_setTimeOut(CommunicationPort *thisCommunicationPort, unsigned int timeOut);
char* communicationPort_getAttribute(CommunicationPort *thisCommunicationPort, char* outputAttribute);

unsigned char communicationPort_open(CommunicationPort *thisCommunicationPort);
unsigned char communicationPort_close(CommunicationPort *thisCommunicationPort);
unsigned char communicationPort_sendByte(CommunicationPort *thisCommunicationPort, unsigned char inputByte);
unsigned char communicationPort_recieveByte(CommunicationPort *thisCommunicationPort, unsigned char *OutputByte);
unsigned char communicationPort_sendByteArray(CommunicationPort *thisCommunicationPort, unsigned char *inputByteArray, unsigned short inputByteArrayLength);
int communicationPort_recieveByteArray(CommunicationPort *thisCommunicationPort, unsigned char *outputByteArray, unsigned short outputByteArrayLength);
unsigned char communicationPort_reset(CommunicationPort *thisCommunicationPort);
//=============================================================================================================

//=============================================================================================================

//=============================================================================================================
#endif



