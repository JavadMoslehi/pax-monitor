
#ifndef _ECR_H__INCLUDED
#define _ECR_H__INCLUDED

#include "../Inc/Common.h"
#include "../Inc/Utility.h"
#include "../Inc/net.h"
#include "../Inc/EventManagement.h"
#include "../Inc/FontManagement.h"



#define SERIAL_PORT_INDEX_START			0
#define SERIAL_PORT_COM_1				SERIAL_PORT_INDEX_START + 0
#define SERIAL_PORT_COM_2				SERIAL_PORT_INDEX_START + 2
#define SERIAL_PORT_COM_3				SERIAL_PORT_INDEX_START + 3
#define SERIAL_PORT_COM_5				SERIAL_PORT_INDEX_START + 5
#define SERIAL_PORT_COM_11				SERIAL_PORT_INDEX_START + 11
#define SERIAL_PORT_COM_7			    SERIAL_PORT_INDEX_START + 7

// error code definition
#define CRP_ERROR_BASE	                            0
#define CRP_SUCCESSFUL						        CRP_ERROR_BASE + 0
#define CRP_ERR_INVALIDSIGNATURE			        CRP_ERROR_BASE + 1
#define CRP_ERR_INVALIDTAG					        CRP_ERROR_BASE + 2
#define CRP_ERR_INVALIDTAGLENGTH			        CRP_ERROR_BASE + 3
#define CRP_ERR_INVALIDMESSAGE				        CRP_ERROR_BASE + 4
#define CRP_ERROR_CONNECTION				        CRP_ERROR_BASE + 5
#define CRP_INVALID_BITMAP					        CRP_ERROR_BASE + 6
#define CRP_USER_CANCELED					        CRP_ERROR_BASE + 7
#define CRP_SYSTEM_RESPONSED				        CRP_ERROR_BASE + 8
#define	CRP_CONNECTION_TYPE_ERROR			        CRP_ERROR_BASE + 9
#define	CRP_FILE_OPEN_ERROR					        CRP_ERROR_BASE + 10
#define	CRP_FILE_WRITE_ERROR				        CRP_ERROR_BASE + 11
#define	CRP_FILE_READ_ERROR					        CRP_ERROR_BASE + 12
#define	CRP_FILE_SEEK_ERROR					        CRP_ERROR_BASE + 13
#define	CRP_FILE_CLOSE_ERROR				        CRP_ERROR_BASE + 14
#define CRP_CREATE_CONNECTION_ERROR			        CRP_ERROR_BASE + 15
#define CRP_USER_BACK_KEY					        CRP_ERROR_BASE + 16
#define CRP_RCV_ACK					                CRP_ERROR_BASE + 17
#define CRP_UNSUCCESSFUL							CRP_ERROR_BASE - 1

#define CRM_CASHIER_REPONSE_OK                      1
#define CRM_CASHIER_REPONSE_NOK                     2
#define CRM_CASHIER_REPONSE_TIMEOUT                 3

//cash connection types possible values
#define ECR_CONNECTION_ETHERNET						1
#define ECR_CONNECTION_SERIAL						2
#define ECR_CONNECTION_USB							3
#define ECR_CONNECTION_UNKNOWN						4

#define ECR_MAX_MSG_SIZE							1024*1+512
#define MAX_ADD_COUNT								20

//ECR Error Definitions
#define ECR_SUCCESSFUL								0x00
#define ECR_ERR_SENDINGBUFFER_NOTNULL				0x01
#define ECR_ERR_INVALID_CHANNEL_NUMBER				0x02
#define ECR_ERR_CHANNEL_NOT_OPEN					0x03
#define ECR_ERR_SENDINGBUFFER_ERROR					0x04
#define ECR_ERR_NO_AVLBLE_PHYSICAL_PORTS			0x05

typedef struct TAuth_Data {
	char Auth_SERIAL[12 + 1];
	char Auth_MERCHNT_COUNT[2 + 1];   
	char Auth_MERCHANT[15 + 1];
	char Auth_TERMINAL[8 + 1];
	char Auth_TYPE[2 + 1]; //1+1 //v2.2.30-PF990622
	char Auth_AMOUNT[12 + 1];
	char Auth_ID[18 + 1];
	char Auth_SETTEL_COUNT[2 + 1];
	char Auth_SETTEL_NO[18 + 1];
	char Auth_SERVICE_COUNT[2 + 1];
	char Auth_SERVICE_NO[18 + 1];
	char Auth_TASHIM_COUNT[2 + 1];
	char Auth_TASHIM_AMOUNT[12 + 1];
	char Auth_BANK_CODE[2 + 1];
	char Auth_BILL_ID[20 + 1];
	char Auth_PAY_ID[20 + 1];
	char Auth_ADD_DATA_1[128 + 1];
	/*
	char Auth_ADD_DATA_2[25+1];
	char Auth_ADD_DATA_3[25+1];
	*/

	char Auth_ADD_COUNT[2 + 1];
	char Auth_ADD_DATA[MAX_ADD_COUNT][40 + 1];


} TAuth_Data;

typedef struct TAuth_Calc {
	int Auth_STX;
	char Auth_DATA[17 + 1];   
    int Auth_ETX;
    char Auth_LRC;    
} TAuth_Calc;


#define MAX_SERIAL_LEN	           12
#define MAX_MERCHNT_COUNT_LEN	   2
#define MAX_MERCHANT_LEN	       15
#define MAX_TERMINAL_LEN	       8
#define MAX_TYPE_LEN	           2 
#define MAX_AMOUNT_LEN	           12
#define MAX_ID_LEN	               18
#define MAX_SETTEL_COUNT_LEN	   2
#define MAX_SETTEL_NO_LEN	       18
#define MAX_SERVICE_COUNT_LEN	   2
#define MAX_SERVICE_NO_LEN	       18
#define MAX_TASHIM_COUNT_LEN	   2
#define MAX_TASHIM_AMOUNT_LEN	   12
#define MAX_BANK_CODE_LEN		   2
#define MAX_BILL_ID_LEN			   20
#define MAX_PAY_ID_LEN			   20
#define MAX_ADD_DATA	           40
#define MAX_ADD_DATA_LEN		   2
#define MAX_ADD_COUNT_LEN	       2
#define MAX_ADD_DATA_LARGE	       128 //v2.2.30-PF990622

#define SERIAL                     1 
#define MERCHNT_COUNT              2   
#define MERCHANT                   3
#define TERMINAL                   4
#define TYPE                       5
#define ECRAMOUNT                  6
#define ID                         7
#define SETTEL_COUNT               8
#define SETTEL_NO                  9
#define SERVICE_COUNT              10
#define SERVICE_NO                 11
#define TASHIM_COUNT               12
#define TASHIM_AMOUNT              13
#define BANK_CODE                  14
#define BILL_ID                    15
#define PAY_ID                     16
#define ADD_COUNT                  17
#define LEN_ADD_DATA_1			   18
#define ADD_DATA_1				   19
#define LEN_ADD_DATA_2		       20
#define ADD_DATA_2				   21
#define LEN_ADD_DATA_3		       22
#define ADD_DATA_3			       23


#define STX                        0x02   
//#define ETX                        0x04 

unsigned short ecr_ReceiveSerial(void);
int ecr_CloseSerial(unsigned char i_byPortIndex);
int ecr_OpenSerial(unsigned char i_byPortIndex);
int ecr_ResetSerial(unsigned short i_byPortIndex);
void ecr_ConfigurateSerialPort(unsigned char i_byPortIndex);
int ecr_Generate_Buffer_Send_Data( Transaction* pTranInfo);
int ecr_Generate_Buffer_Send_Encrypted_Data( Transaction* pTranInfo);
int ecr_SendError(unsigned char* i_ErrorNo);
int ecr_PCPOS(void);
int ecr_LanInit(void);
int ecr_Parser_Rahan(char* i_Data);
int ecr_SendData(unsigned char* i_pbyData, unsigned long* io_pdwDataLen);
//LAN
long* ethState;
char ipGet[17];
char ipGet2[17];
char maskGet[17];
char maskGet2[17];
char gwGet[17];
char dnsGet[17];
int ethLink; 		
int netAddrlen;
char ip_server[15];
char mask_server[15];
short port_server;

NET_SOCKADDR_IN servAddr;
//ENDOFLAN
char Attr[12];
/*int  bAddData; 
int  bAddData_2;
int  bAddData_3;*/


#endif

