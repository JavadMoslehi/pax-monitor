
#include "../Inc/Common.h"
#include "pal/pal_serial.h"

int ser_OpenPort(void)
{
	const char* pFormat = "19200,8,n,1";
	unsigned char uRet = pal_serial_open(0, (unsigned char*)pFormat);
	
	return (uRet == 0x00);
}

void ser_ClosePort(void)
{
	pal_serial_close(0);
}

void ser_Config(void)
{
	/*
	comInit_t t;
	t.type = COM_INIT_TYPE_UART;
	t.level = COM_INIT_LEVEL_1;
	comUartInit_t init;
	init.dataSize = COM_DATASIZE_8;
	init.parity = COM_PARITY_NONE;
	init.rBufferSize = init.sBufferSize = 0;
	init.speed = COM_BAUD_19200;
	init.stopBits = COM_STOP_1;
	
	t.init.uartInit = &init;
		
	comSetPortParameters(hCom,COM_MODIF_PARAM_TEMPORARY,&t);
	*/
}

void ser_Write(char* bData)
{
	pal_serial_send(0, (unsigned char*)bData, strlen(bData));
}

int ser_ReadChar(char* buffer)
{
	unsigned char uRet = pal_serial_recv(0, (unsigned char*)buffer, 32, 1 MINUTES);
	if (uRet >= 0x00) {
		if (uRet < 32)
			buffer[uRet] = '\0';
	}
	return (uRet >= 0x00);
}

bool ser_ReadCharWait(char* buffer,int Timeout)
{
	//struct TIMEOUT_STRUCT to;
	Timer to;
	timer_start(&to, Timeout);
	//to_Start(&to,Timeout);
	
	//while (!to_IsTimedOut(&to))
	while (!timer_isTimedOut(&to))
	{
		if (ser_ReadChar(buffer))
		{
			return true;
		}
	}
	return false;
}

bool ser_ReadBuffer(char* buffer,int length,int Timeout)
{
	int i;
	for(i = 0;i < length;i++)
	{
		if (!ser_ReadCharWait(buffer + i,Timeout))
		{
			return false;
		}
	}
	return true;
}

void ser_ClearReadBuffer(void)
{
	char c;
	while (ser_ReadChar(&c));
}
