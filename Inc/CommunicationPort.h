#ifndef _COMMUNICATION_PORT_H
#define _COMMUNICATION_PORT_H

//=============================================================================================================
#include <posapi.h>
#include "../Inc/Debug.h"
//============================================================================================================


 
//=================================================================================================================================
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_open() {																		\
	PortOpen(COM_USB, "9600,8,n,1");																		\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_character_sendAsCharacter(descriptionString, inputCharacter, endOfDescriptionString) {								\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s%c%s\n", descriptionString, (char)(inputCharacter), endOfDescriptionString);						\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_character_sendAsDecimal(descriptionString, inputCharacter, endOfDescriptionString) {								\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s%d%s\n", descriptionString, (int)(inputCharacter), endOfDescriptionString);						\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_character_sendAsHexaDecimal(descriptionString, inputCharacter, endOfDescriptionString) {			\
	char outputString[1024] = {0};																			\
	sprintf(outputString,"%s%02X%s\n", descriptionString, (char)inputCharacter, endOfDescriptionString);					\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_characterArray_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, inputCharacter, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s0x%02X%s\n", indexDescription, (int)(indexValue), valueDescription, (char)inputCharacter, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_characterArray_sendElementAsCharacter(indexDescription, indexValue, valueDescription, inputCharacter, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s%c%s\n", indexDescription, (int)(indexValue), valueDescription, (char)inputCharacter, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}
//-------------------------------------------------------------------------------------------------------------



#define communicationPort_usb_unsignedCharArray_sendAsHexaDecimal(descriptionString, inputArray, inputArrayLength, endOfDescriptionString) {											\
	unsigned char outputString[1024 + 1] = { 0 };															\
	memset(outputString, 0, sizeof(outputString));														\
	sprintf((char*)outputString, "%s", descriptionString);															\
	int i;																									\
	for (i = 0; i < inputArrayLength; i++) {																\
		unsigned char temporary[10] = { 0 };																\
		sprintf((char*)temporary, "%02X ", (unsigned char)inputArray[i]);										\
		strcat((char*)outputString, (char*)temporary);																	\
	}																										\
	strcat((char*)outputString, (char*)endOfDescriptionString);															\
	strcat((char*)outputString, "\n");																				\
	PortSends(COM_USB, outputString, (unsigned short)strlen((char*)outputString));									\
}


//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_short_sendAsDecimal(descriptionString, inputShort, endOfDescriptionString) {				\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s%hd%s\n", descriptionString, (short)(inputShort), endOfDescriptionString);	\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_unsignedShort_sendAsDecimal(descriptionString, inputShort, endOfDescriptionString) {				\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s%hu%s\n", descriptionString, (short)(inputShort), endOfDescriptionString);	\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_short_sendAsHexaDecimal(descriptionString, inputShort, endOfDescriptionString) {								\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s%04X%s\n", descriptionString, (short)inputShort, endOfDescriptionString);											\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_unsignedShort_sendAsHexaDecimal(descriptionString, inputShort, endOfDescriptionString) {								\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s%04hX%s\n", descriptionString, (unsigned short)inputShort, endOfDescriptionString);											\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//---------------------------------------------------------------------------------------------------
#define communicationPort_usb_short_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, inputShort, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s0x%04X%s\n", indexDescription, (int)(indexValue), valueDescription, (short)inputShort, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_unsignedShortArray_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, integerValue, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s0x%04hX%s\n", indexDescription, (int)(indexValue), valueDescription, (unsigned short)integerValue, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_int_sendAsDecimal(descriptionString, inputInteger, endOfDescriptionString) {				\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s%d%s\n", descriptionString, (int)(inputInteger), endOfDescriptionString);	\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_integer_sendAsHexaDecimal(descriptionString, inputInteger, endOfDescriptionString) {				\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s0x%08X%s\n", descriptionString, (int)(inputInteger), endOfDescriptionString);	\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_integerArray_sendElementAsDecimal(indexDescription, indexValue, valueDescription, integerValue, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s%d%s\n", indexDescription, (int)(indexValue), valueDescription, (int)integerValue, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_integerArray_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, integerValue, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s0x%08X%s\n", indexDescription, (int)(indexValue), valueDescription, (int)integerValue, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_longLong_sendAsDecimal(description, inputLongLong, endOfDescription) {				\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s%lld%s\n", description, (long long)(inputLongLong), endOfDescription);	\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_longLong_sendAsHexaDecimal(description, inputLongLong, endOfDescription) {				\
	char outputString[1024] = {0};															\
	sprintf(outputString,"%s0x%016X%s\n", description, (long long)(inputLongLong), endOfDescription);	\
	PortSends(COM_USB, outputString, (unsigned short)strlen(outputString));									\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_longLongArray_sendElementAsDecimal(indexDescription, indexValue, valueDescription, longLongValue, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s%lld%s\n", indexDescription, (int)(indexValue), valueDescription, (long long)longLongValue, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_longLongArray_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, longLongValue, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s0x%016X%s\n", indexDescription, (int)(indexValue), valueDescription, (long long)longLongValue, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_string_send(description, inputString, endOfDescription) {				\
	char string[1024] = { 0 };																		\
	sprintf(string, "%s%s%s\n", description, inputString, endOfDescription);						\
	PortSends(COM_USB, (unsigned char*)string, (unsigned short)strlen(string));										\
}
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_stringArray_sendElement(indexDescription, indexValue, valueDescription, stringValue, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																								\
	sprintf(stringOfInteger,"%s%d%s%s%s\n", indexDescription, (int)(indexValue), valueDescription, stringValue, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																	\
}

//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_stringBidimensionalArray_sendElement(index1Description, index1Value, valueDescription,index2Description, index2Value, stringValue, endOfDescription) {		\
	char stringOfInteger[1024] = {0};																																			\
	sprintf(stringOfInteger,"%s%d%s%d%s%s%s\n", index1Description, (int)(index1Value), index2Description, (int)index2Value, valueDescription, stringValue, endOfDescription);	\
	PortSends(COM_USB, stringOfInteger, (unsigned short)strlen(stringOfInteger));																								\
}
//-------------------------------------------------------------------------------------------------------------
#else
#define communicationPort_usb_open() ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_character_sendAsCharacter(descriptionString, inputCharacter, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_character_sendAsDecimal(descriptionString, inputCharacter, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_character_sendAsHexaDecimal(descriptionString, inputCharacter, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_characterArray_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, inputCharacter, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_characterArray_sendElementAsCharacter(indexDescription, indexValue, valueDescription, inputCharacter, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_unsignedCharArray_sendAsHexaDecimal(descriptionString, inputArray, inputArrayLength, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_short_sendAsDecimal(descriptionString, inputShort, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_unsignedShort_sendAsDecimal(descriptionString, inputShort, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_short_sendAsHexaDecimal(descriptionString, inputShort, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_unsignedShort_sendAsHexaDecimal(descriptionString, inputShort, endOfDescriptionString);
//---------------------------------------------------------------------------------------------------
#define communicationPort_usb_short_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, inputShort, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_unsignedShortArray_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, integerValue, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_int_sendAsDecimal(descriptionString, inputInteger, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_integer_sendAsHexaDecimal(descriptionString, inputInteger, endOfDescriptionString) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_integerArray_sendElementAsDecimal(indexDescription, indexValue, valueDescription, integerValue, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_integerArray_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, integerValue, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_longLong_sendAsDecimal(description, inputLongLong, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_longLong_sendAsHexaDecimal(description, inputLongLong, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_longLongArray_sendElementAsDecimal(indexDescription, indexValue, valueDescription, longLongValue, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_longLongArray_sendElementAsHexaDecimal(indexDescription, indexValue, valueDescription, longLongValue, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_string_send(description, inputString, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_stringArray_sendElement(indexDescription, indexValue, valueDescription, stringValue, endOfDescription) ;
//-------------------------------------------------------------------------------------------------------------
#define communicationPort_usb_stringBidimensionalArray_sendElement(index1Description, index1Value, valueDescription,index2Description, index2Value, stringValue, endOfDescription) ;
#endif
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



