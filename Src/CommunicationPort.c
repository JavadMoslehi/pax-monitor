#include "../Inc/CommunicationPort.h"
#include "pal/pal_serial.h"
//=============================================================================================================
void communicationPort_setChannelNumber(CommunicationPort *thisCommunicationPort, unsigned char channelNumber) {
	thisCommunicationPort->channelNumber = channelNumber;
}
void communicationPort_setBaudRate(CommunicationPort *thisCommunicationPort, unsigned int baudRate) {
	thisCommunicationPort->baudRate = baudRate;
}
void communicationPort_setDataBits(CommunicationPort *thisCommunicationPort, unsigned char dataBits) {
	switch (dataBits) {
	case PORT_DATA_BIT_7:
		thisCommunicationPort->dataBits = dataBits;
		break;
	case PORT_DATA_BIT_5:
	case PORT_DATA_BIT_6:
	case PORT_DATA_BIT_8:
	default:
		thisCommunicationPort->dataBits = dataBits;
		break;
	}
}
void communicationPort_setParityMethod(CommunicationPort *thisCommunicationPort, unsigned char parityMethod) {
	thisCommunicationPort->parityMethod = parityMethod;
}
void communicationPort_setStopBit(CommunicationPort *thisCommunicationPort, unsigned char stopBit) {
	thisCommunicationPort->stopBit = stopBit;
}
void communicationPort_setTimeOut(CommunicationPort *thisCommunicationPort, unsigned int timeOut) {
	thisCommunicationPort->timeOutOnMilliSeconds = timeOut;
}
char* communicationPort_getAttribute(CommunicationPort *thisCommunicationPort, char* outputAttribute) {
	sprintf(outputAttribute,
		"%d,%d,%c,%d",
		thisCommunicationPort->baudRate,
		thisCommunicationPort->dataBits,
		thisCommunicationPort->parityMethod,
		thisCommunicationPort->stopBit);
	return outputAttribute;
}
unsigned char communicationPort_open(CommunicationPort *thisCommunicationPort) {
	unsigned char portAttribute[16 + 1];
	memset(portAttribute, 0, sizeof(portAttribute));
	communicationPort_getAttribute(thisCommunicationPort, portAttribute);
	return pal_serial_open(thisCommunicationPort->channelNumber, portAttribute);
}

unsigned char communicationPort_close(CommunicationPort *thisCommunicationPort) {
	return pal_serial_close(thisCommunicationPort->channelNumber);
}
unsigned char communicationPort_sendByte(CommunicationPort *thisCommunicationPort, unsigned char inputByte) {
	return pal_serial_send_byte(thisCommunicationPort->channelNumber, inputByte);
}
unsigned char communicationPort_recieveByte(CommunicationPort *thisCommunicationPort, unsigned char *OutputByte) {
	return pal_serial_recv_byte(thisCommunicationPort->channelNumber, OutputByte, thisCommunicationPort->timeOutOnMilliSeconds);
}
unsigned char communicationPort_sendByteArray(CommunicationPort *thisCommunicationPort, unsigned char *inputByteArray, unsigned short inputByteArrayLength) {
	return pal_serial_send(thisCommunicationPort->channelNumber, inputByteArray, inputByteArrayLength);
}
int communicationPort_recieveByteArray(CommunicationPort *thisCommunicationPort, unsigned char *outputByteArray, unsigned short outputByteArrayLength) {
	return pal_serial_recv(thisCommunicationPort->channelNumber, outputByteArray, outputByteArrayLength, (unsigned short)thisCommunicationPort->timeOutOnMilliSeconds);
}
unsigned char communicationPort_reset(CommunicationPort *thisCommunicationPort) {
	return pal_serial_reset(thisCommunicationPort->channelNumber);
}



















