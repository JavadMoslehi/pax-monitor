#ifndef _ISO_8583_MESSAGE_H_
#define _ISO_8583_MESSAGE_H_
//==================================================================================================
#include <string.h>
#include "../Inc/Common.h"
#include <posapi.h>
#include "../Inc/Customer.h"

//==================================================================================================
typedef unsigned char	uint8;
typedef unsigned char	byte;     //< 0x00..0xFF
typedef unsigned short	word;    //< 0x0000..0xFFFF*
typedef unsigned long	card;
//==================================================================================================
enum eIso {
	isoBeg,///<start sentinel
    isoBalanceInquiry,
    isoSale,
    isoSalewID,
    isoBillPaymentInq,
    isoBillPayment,
	isoNormalCharge,
    isoVerify,
    isoReversal,
    isoReversalCharge,
	isoManagement,
	isoVerifyCharge,
	isoDirectCharge,
	isoParmissSale,
    isoOilInq,
    isoOilBalance,
	isoOilSale,
	isoOilEstelam,
    isoGasMenu,
	isoGasAmount,
	isoGasSale,
	isoQRGenerate,
	isoQRLastInquiry,
	isoQR10LastInquiry,
	isoIsacoInquiry,
	isoIsacoFinancial,
	isoIsacoVerify,
	isoFuelStationInquiryTheLast10Transactions,
	isoFuelFinancial,
	isoFuelVerify,
	isoTermeCardInquiry,
	isoTermeCardFinancial,
	isoEmvFinancial,
	isoEmvVerify,
	isoEmvReversal,
	isoSubsidy,
	isoKishLoverFirstMarketFinancial,
	isoKishLoverFirstMarketVerify,
	isoKishLoverFirstMarketReversal,
	isoKishLoverSecondMarketInquiery,
	isoKishLoverSecondMarketFinancial,
	isoKishLoverSecondMarketVerify,
	isoKishLoverSecondMarketReversal,
	isoKishLoverFirstMarketInquiry,
	isoEnd///<end sentinel
};


/** \weakgroup SYSBUF Safe buffer structure
 * This structure is used to fill a memory in a safe manner.
 * The memory buffer is reserved before calling the constructor bufInit() function.
 * When filling this memory space a checking is performed whether there is enough space available
 * The structure members should be never accessed directly (treated like private class members).
 * A set of functions are provided to perform the operations on a buffer
 *
 *The parameter convention in the functions below:
 * - buf: pointer to sBuffer structure to perform an operation
 * - dat: pointer to data to be copied inside the buffer
 * - len: length of the data to be copied; two values have special meaning:
 *   - len==-1 means: strlen(dat) bytes will be copied
 *   - len==0 means: same as -1 and one more byte set by zero
 *   - pos moved by strlen(dat) bytes in both cases
 * - num: number of bytes to be set (starting from the pos offset)
 *
 * The negative return value means an error (not enough space)
 * otherwise, the current buffer position is returned
 * \test tcab0009.c
 * @{
*/
//buffer descriptor
typedef struct sBuffer {
	unsigned char *data;                  // buffer containing the data
	unsigned short numberOfBytesInData;       // number of bytes in the buffer
	unsigned short currentPosition;
} Iso8583Message;

int iso8583Message_packMessage(Iso8583Message* iso8583Message, Transaction* transaction);
int iso8583Message_unpackMessage(const unsigned char* res, int len, Transaction* pti);
void iso8583Message_initialize(Iso8583Message* thisIso8583Message, unsigned char *inputArray, unsigned short inputArrayLength);
void iso8583Message_reset(Iso8583Message* buf);
int bin2hex(char* hex, const byte* bin, int len);
int hex2bin(byte* bin, const char* hex, int len);
//int bcd2num(byte* bin, card* num, int len) ;
int bin2hex(char* hex, const byte* bin, int len);
byte dec2num(card* num, const char* dec, byte len);
bool isThisRecievingTransactionForThisSendingTransaction();
unsigned char num2dec(char* dec, card num, unsigned char  len);
unsigned char num2hex(char* hex, card num, unsigned char  len);
#endif

