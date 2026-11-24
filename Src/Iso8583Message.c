#include "../Inc/Iso8583Message.h"
#include "MonitorEcdBridge.h"

// mehran's addition comes right here
#define _TEMP_BUFF_SIZE			1024

#define _LEN_TPDU				5
#define _LEN_MSG_TYPE			2
#define _LEN_MSG_BMP			8
#define _LEN_PAN				19
#define _LEN_PRCCDE				3
#define _LEN_AMT				12
#define _LEN_SEQ_NUM			3
#define _LEN_DATETIME			14	
#define _LEN_EXP_DATE			4
#define _LEN_ENT_MODE			2
#define _LEN_NII				4
#define _LEN_TRACK2				37
#define _LEN_RRN				12
#define _LEN_AUTHID_RES			6
#define _LEN_RESCDE				2
#define _LEN_TERMINALID			8
#define _LEN_MERCHANTID			15
#define _LEN_PINBLK				8
#define _LEN_LLLVAR				3
#define _LEN_INVNUM				6
#define _LEN_CHARGE				18
#define _LEN_SALEID				30
#define _LEN_BILLID				20
#define _LEN_PMTID				20
#define _LEN_LLVAR				2
#define _LEN_TRN_NAME			11
#define _LEN_KEY				8
#define _LEN_MAC				8
#define _LEN_MACBLK				16
#define _LEN_FIELD7				10
#define _LEN_FIELD56			29
#define _LEN_FIELD44			2
//==================================================================================================
TransactionUniqueData thisSendingTransactionUniqueData;
TransactionUniqueData thisRecievingTransactionUniqueData;
//==================================================================================================

#ifndef VERIFY
#define VERIFY(CND) (CND)
#endif

#ifndef CHECK
#define CHECK(CND,LBL) if (!(CND)) goto LBL;
#endif

typedef struct sPmfRecord {
    unsigned char _isoTraTyp;
    char*	_isoTrnNme;
    char*	_isoPrcCde;
    char*	_isoReqMsgId;
    char*	_isoResMsgId;
    char*	_isoReqFid;
    char*	_isoResFid;
} tPmfRecord;

//New Iso
//Iso without RRN

static tPmfRecord dftPmf[] = {
	{isoBalanceInquiry,		"\x92\x91\xa8\x9f\x20\xfd\xa2\xf8\x9b\xf8\xf5",						"310000",	"0100",	"0110",	"3,11,22,24,25,35,41,42,52",						"3,4,11,12,13,24,37,38,39,41"				}, //isoBalanceInquiry
	//=================================================================================================================================================================================================================================
	{isoSale,				"\xa2\xfe\xa4\xa1",													"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSale	
	//=================================================================================================================================================================================================================================
	{isoSalewID,			"\xf9\xa8\x91\xf7\xaa\x91\x93\xa2\xfe\xa4\xa1",						"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSalewID	
	//=================================================================================================================================================================================================================================
	{isoBillPaymentInq,		"\xad\x93\xec\x20\x96\xa1\x90\xa2\xa4\x95",							"190000",	"0100",	"0110",	"3,11,22,24,25,35,41,42,63",						"3,4,11,12,13,24,37,38,39,41,63"				}, //isoBillPaymentInq
	{isoBillPayment,		"\xad\x93\xec\x20\x96\xa1\x90\xa2\xa4\x95",							"170000",	"0200",	"0210",	"3,4,11,12,13,22,24,25,35,37,41,42,52,54,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41,54"}, //isoBillPayment
	//=================================================================================================================================================================================================================================
	{isoNormalCharge,				"\xa6\xa4\x91\xaa",													"150000",	"0200",	"0210",	"3,4,11,12,13,22,24,25,35,41,42,48,52,62,63",		"3,4,11,12,13,24,37,38,39,41,42,60"				}, //isoNormalCharge	
	//=================================================================================================================================================================================================================================
	{isoVerify,				"\xf9\xfe\xa2\xfe\xfe\x91\x97",										"000000",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoVerify
	//=================================================================================================================================================================================================================================
	{isoReversal,			"Reversal",															"000000",	"0400",	"0410",	"3,4,11,22,24,25,35,41,42,52,62,63",				"3,11,12,13,24,39,41"							}, //isoReversal	
	//=================================================================================================================================================================================================================================
	{isoReversalCharge,		"\xa6\xa4\x91\xaa",													"150000",	"0400",	"0410",	"3,4,11,12,13,22,24,25,35,41,42,48,52,62,63",		"3,4,11,12,13,24,37,38,39,41"					}, //isoReversalCharge
	//=================================================================================================================================================================================================================================
	{isoManagement,			"\x96\xfe\xa4\xfe\xa2\xf5",											"999999",	"0300",	"0310",	"3,11,22,24,25,35,41,42,52,60",						"3,12,13,61"},
	//=================================================================================================================================================================================================================================
	{isoVerifyCharge,		"\xf9\xfe\xa2\xfe\xfe\x91\x97",										"000000",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoVerify
	//=================================================================================================================================================================================================================================
	{isoDirectCharge,		"\xf4\xfe\xec\x97\xa8\xf5\x20\xa6\xa4\x91\xaa\x20\xa2\xfe\xa4\xa1",	"930000",	"0200",	"0210",	"3,4,11,12,13,22,24,25,35,41,42,48,52,61,62,63",	"3,4,11,12,13,24,37,38,39,41,42,60"				}, //isoDirectCharge
	//=================================================================================================================================================================================================================================
	{isoParmissSale,		"\xa7\xfe\xf5\xa4\x91\x95\x20\xf6\x90\xa4\x91\xa8\xee\x97",			"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,60,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoParmissSale
	//=================================================================================================================================================================================================================================
	{isoOilInq,				"\x96\xa1\xf8\xa8\x20\xa2\xfe\xa4\xa1",								"330000",	"0100",	"0110",	"3,11,22,24,25,35,37,41,42,48,52,63",				"3,4,11,22,24,25,35,37,39,41,42,48,52,62,63"	}, //isoOilInq 
	{isoOilBalance,			"\x96\xa1\xf8\xa8\x20\xfd\xa2\xf8\x9b\xf8\xf5",						"340000",	"0100",	"0110",	"3,11,22,24,25,35,37,41,42,48,52,63",				"3,4,11,22,24,25,35,37,39,41,42,48,52,62,63"	}, //isoOilBalance
	{isoOilSale,			"\xa2\xfe\xa4\xa1",													"170005",	"0200",	"0210",	"3,4,11,22,24,25,35,37,41,42,48,52,63",				"3,4,11,12,13,24,37,38,39,41,42"				}, //isoOilSale 
	{isoOilEstelam,			"\xa2\xfe\xa4\xa1\x20\xf4\xf2\xe3\x97\xa8\x90",						"190007",	"0100",	"0110",	"3,11,22,24,25,35,41,42,48,52",						"3,4,11,22,24,25,35,37,39,41,42,48,52"			}, //isoOilEstelam 
	{isoGasMenu,			"\x96\xa1\xf8\xa8\x20\xa2\xfe\xa4\xa1",								"190004",	"0100",	"0110",	"3,11,22,24,25,35,37,41,42,52,63",					"3,4,11,22,24,25,35,37,39,41,42,52,63"			},
	{isoGasAmount,			"\x96\xa1\xf8\xa8\x20\xa2\xfe\xa4\xa1",								"190038",	"0100",	"0110",	"3,11,22,24,25,35,37,41,42,48,52,63",				"3,4,11,22,24,25,35,37,39,41,42,52"			},
	{isoGasSale,			"\xa2\xfe\xa4\xa1",													"190004",	"0200",	"0210",	"3,4,11,22,24,25,35,37,41,42,48,52",				"3,4,11,12,13,24,37,38,39,41,42,46"				}, //isoGasSale 
	//=================================================================================================================================================================================================================================
	{isoQRGenerate,			"\x52\x51\x20\x91\x93\x20\xa2\xfe\xa4\xa1",							"999001",	"0100",	"0110",	"2,3,4,11,12,13,37,41,42,48",						"2,3,4,11,12,13,37,39,41,42,48,61"				}, //isoQRGenerate
	{isoQRLastInquiry,		"\xa4\xa1\x8d\x20\xf4\xf2\xe3\x97\xa8\x90",							"999002",	"0100",	"0110",	"2,3,4,11,12,13,37,41,42,48",						"2,3,4,11,12,13,37,39,41,42,48"					}, //isoQRLastInquiry
	{isoQR10LastInquiry,	"\xa4\xa1\x8d\x20\x80\x81\x20\xf4\xf2\xe3\x97\xa8\x90",				"999003",	"0100",	"0110",	"2,3,4,11,12,13,37,41,42,48",						"2,3,4,11,12,13,37,39,41,42,48"					}, //isoQR10LastInquiry
	//=================================================================================================================================================================================================================================
	{ isoIsacoInquiry,		"\x92\x91\xa8\x9f\x20\xfd\xa2\xf8\x9b\xf8\xf5",						"190002",	"0100",	"0110",	"3,11,12,13,37,41,42,48",							"3,4,11,12,13,37,41,42,48" }, //isoIsacoInquiry
	//{isoIsacoFinancial,		"\xa2\xfe\xa4\xa1",													"170002",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,48,52,62,63",				"3,4,11,12,13,22,24,25,38,39,41"				}, //isoIsacoFinancial
	{ isoIsacoFinancial,		"\xa2\xfe\xa4\xa1",													"170002",	"0200",	"0210",	"3,4,11,22,24,25,35,37,41,42,48,52,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41" }, //isoIsacoFinancial
	//{isoIsacoVerify,		"\xf9\xfe\xa2\xfe\xfe\x91\x97",										"170002",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoIsacoVerify
	{ isoIsacoVerify,		"\xf9\xfe\xa2\xfe\xfe\x91\x97",										"170002",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41" }, //isoIsacoVerify
	//=================================================================================================================================================================================================================================
	{ isoFuelStationInquiryTheLast10Transactions,	"\xa4\xa1\x8d\x20\x80\x81\x20\xf4\xf2\xe3\x97\xa8\x90",				/*"999003"*/"100020",	"0100",	"0110",	"2,3,4,11,12,13,37,41,42,48",						"2,3,4,11,12,13,37,39,41,42,48" }, //isoFuelStationInquiryTheLast10Transactions
	//=================================================================================================================================================================================================================================
	{ isoFuelFinancial,		"\x28\x96\xa1\xf8\xa8\x29\xa2\xfe\xa4\xa1",							"100020",	"0200",	"0210",	"3,4,7,11,12,13,22,24,25,35,41,42,48,52,62,63",				"3,4,11,12,13,24,37,38,39,41,42,48" }, //isoFuel
	{ isoFuelVerify,		"\xf9\xfe\xa2\xfe\xfe\x91\x97",										"100020",	"0220",	"0230",	"3,4,7,11,12,13,22,24,25,35,37,41,42,48,62,63",			"3,4,11,12,13,22,24,25,37,38,39,41,42,48" }, //isoVerify
	//=================================================================================================================================================================================================================================
	{ isoTermeCardInquiry,	"\x92\x91\xa8\x9f\x20\xfd\xa2\xf8\x9b\xf8\xf5",						"100023",	"0100",	"0110",	"3,11,12,13,22,24,25,35,41,42,48,52",					"3,4,11,12,13,24,37,38,39,41" }, //isoBalanceTermeh
	{ isoTermeCardFinancial,"\xa2\xfe\xa4\xa1",													"100022",	"0200",	"0210",	"3,4,11,12,13,22,24,25,35,41,42,48,52,62,63",			"3,4,11,12,13,22,24,25,38,39,41" }, //isoSaleTermeh
	//=================================================================================================================================================================================================================================
	{isoEmvFinancial,		"\xa2\xfe\xa4\xa1",												"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,55,56,61,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41,63"		}, //isoEmv
	{isoEmvVerify,			"\xf9\xfe\xa2\xfe\xfe\x91\x97",									"000000",	"0220",	"0230",	"2,3,4,11,12,13,14,22,24,25,37,38,41,42,44,55,61,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"			}, //isoVerify
	{isoEmvReversal,		"Reversal",														"000000",	"0400",	"0410",	"2,3,4,11,14,22,24,25,41,42,55,56,62",						"3,4,11,12,13,24,37,38,39,41"				}, //isoReversal	
	//=================================================================================================================================================================================================================================
	{isoSubsidy,				"\xa2\xfe\xa4\xa1",												"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSale
	//=================================================================================================================================================================================================================================
	{isoKishLoverFirstMarketFinancial,	"\xa2\xfe\xa4\xa1",										"190034",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,48,52,62,63",				"3,4,11,12,13,22,24,25,35,37,39,41,42,48,52,62,63"				}, //isoSaleOfKishLoverFirstMarket
	{isoKishLoverFirstMarketVerify,		"\xf9\xfe\xa2\xfe\xfe\x91\x97",							"190034",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoKishLoverFirstMarketVerify
	{isoKishLoverFirstMarketReversal,	"Reversal",												"190034",	"0400",	"0410",	"3,4,11,22,24,25,35,41,42,48,52,62,63",				"3,11,12,13,24,39,41"							}, //isoKishLoverFirstMarketReversal
	//=================================================================================================================================================================================================================================
	{isoKishLoverSecondMarketInquiery,	"\xf4\xf2\xe3\x97\xa8\x90",								"190034",	"0100",	"0110",	"3,7,11,12,13,35,41,42,48",							"3,7,11,12,13,35,37,39,41,42,48"						}, //isoKishLoverSecondMarketInquiery
	//3,4,7,11,12,13,35,37,39,41,42,48
	//0011 0010 0011 1000 0000 0000 0000 0000 0010 1010 1100 0001 0000 0000 0000 0000
	{isoKishLoverSecondMarketFinancial,	"\xa2\xfe\xa4\xa1",										"190034",	"0200",	"0210",	"3,4,7,11,12,13,22,24,25,35,41,42,48,52,62,63",				"3,4,7,11,12,13,22,24,25,37,38,39,41,48"				}, //isoKishLoverSecondMarketFinancial
	{isoKishLoverSecondMarketVerify,	"\xf9\xfe\xa2\xfe\xfe\x91\x97",							"190034",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoKishLoverSecondMarketVerify
	{isoKishLoverSecondMarketReversal,	"Reversal",												"190034",	"0400",	"0410",	"3,4,7,11,12,13,22,24,25,35,41,42,48,52,62,63",				"3,4,7,11,12,13,24,39,41"							}, //isoKishLoverSecondMarketReversal
	//=================================================================================================================================================================================================================================
	//request: 3 7 11 12 13 22 24 25 35 41 42 48 61 62(age darim) 63
	{isoKishLoverFirstMarketInquiry,	"\xf4\xf2\xe3\x97\xa8\x90",								"190035",	"0100",	"0110",	"3,7,11,12,13,35,41,42,48",							"3,7,11,12,13,35,37,39,41,42,48"						}, //isoKishLoverSecondMarketInquiery
	//=================================================================================================================================================================================================================================
};


int m_trn;
char _F63[512];

/** Fill the reserved memory space by zeroes and reset the current position.
 * \param buf (M) pointer to buffer descriptor
 * \pre
 *    - buf!=0
 * \return N/A
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
**/
void iso8583Message_reset(Iso8583Message* thisIso8583Message) {
    VERIFY(thisIso8583Message);
    VERIFY(thisIso8583Message->data);
    VERIFY(thisIso8583Message->numberOfBytesInData);

    memset(thisIso8583Message->data, 0, thisIso8583Message->numberOfBytesInData);
	thisIso8583Message->currentPosition = 0;
}

/** Initialise the buffer buf of size dim; the memory space pointed to by ptr should be reserved before calling this function.
 * This method should be called before using a buffer.
 * \param buf (O) pointer to buffer descriptor to be initialized
 * \param ptr (I) pointer to a piece of memory reserved for buffer operations
 * \param dim (I) the size of the memory space pointed to by the pointer ptr (buffer dimension)
 * \pre
 *    - buf!=0
 *    - ptr!=0
 *    - dim!=0
 * \return N/A
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
*/

void iso8583Message_initialize(Iso8583Message* thisIso8583Message, unsigned char *inputArray, unsigned short inputArrayLength) {
    VERIFY(thisIso8583Message);
    VERIFY(inputArray);
    VERIFY(inputArrayLength);

	thisIso8583Message->data = inputArray;
	thisIso8583Message->numberOfBytesInData = inputArrayLength;
	thisIso8583Message->currentPosition = 0;

	iso8583Message_reset(thisIso8583Message);
}

/** Return buffer dimension,i.e. the maximum number of bytes reserved in buffer memory space. 
 * This value is defined during buffer initialisation.
 * \param buf (I) pointer to buffer descriptor
 * \pre
 *    - buf!=0
 * \return buffer dimension
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
*/
unsigned short iso8583Message_getNumberOfBytesInData(const Iso8583Message* thisIso8583Message) {
    VERIFY(thisIso8583Message);
    VERIFY(thisIso8583Message->numberOfBytesInData);
    return thisIso8583Message->numberOfBytesInData;
}

/** Return buffer pointer,i.e. the pointer to the reserved space defined during buffer initialisation.
 * \param buf (I) pointer to buffer descriptor
 * \pre
 *    - buf!=0
 * \return pointer to the buffer data
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
*/
const unsigned char* iso8583Message_getData(const Iso8583Message *thisIso8583Message) {
    VERIFY(thisIso8583Message);
    VERIFY(thisIso8583Message->data);
    return thisIso8583Message->data;
}

/** Return the number of bytes already filled. 
 * The buffer length is updated by bufSet, bufIns, bufApp, bufCpy functions and can be set to zero by bufReset function. 
 * \param buf (I) pointer to buffer descriptor
 * \pre
 *    - buf!=0
 * \return current buffer position
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
**/
unsigned short iso8583Message_getCurrentPosition(const Iso8583Message *thisIso8583Message) {
    VERIFY(thisIso8583Message);
    return thisIso8583Message->currentPosition;
}

/** Set num bytes of the reserved memory space to the value val starting from the current position.
 * The current position is moved by num bytes.
 * \param buf (M) pointer to buffer descriptor
 * \param val (I) the value that is assigned to the next num bytes in the buffer
 * \param num (I) number of bytes to be set
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
**/
int bufSet(Iso8583Message *thisIso8583Message, unsigned char val, unsigned short num) {
	VERIFY(thisIso8583Message);
	VERIFY(thisIso8583Message->data);
	VERIFY(thisIso8583Message->numberOfBytesInData);

	CHECK(thisIso8583Message->currentPosition + num <= thisIso8583Message->numberOfBytesInData, lblKO);
	memset(thisIso8583Message->data + thisIso8583Message->currentPosition, val, num);
	thisIso8583Message->currentPosition += num;
	return thisIso8583Message->currentPosition;

lblKO:
	return -1;
}

/** Insert len bytes before the position ofs and copy the content of dat into it.
 * The current position is moved by len bytes.
 * \param buf (M) pointer to buffer descriptor
 * \param ofs (I) the offset within the buffer where to insert the data
 * \param dat (I) pointer to the data to be inserted
 * \param len (I) number of bytes to be inserted
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
*/

//int bufIns(Iso8583Message *thisIso8583Message, unsigned short insertionOffset, const unsigned char *dataToBeInserted, int numberOfBytesToBeInserted) {
int iso8583Message_insertData(Iso8583Message* thisIso8583Message, unsigned short insertionOffset, const unsigned char* dataToBeInserted, int numberOfBytesToBeInserted) {
	unsigned short number;
	VERIFY(thisIso8583Message);
	VERIFY(thisIso8583Message->data);
	VERIFY(thisIso8583Message->numberOfBytesInData);
	VERIFY(insertionOffset <= thisIso8583Message->currentPosition);

	number = (unsigned short)numberOfBytesToBeInserted;//number of bytes from dat to operate
	if (numberOfBytesToBeInserted <= 0) {//calculate it if a special case
		VERIFY(numberOfBytesToBeInserted >= -1);
		number = (unsigned short)strlen((char*)dataToBeInserted);
	}

	CHECK(thisIso8583Message->currentPosition + number <= thisIso8583Message->numberOfBytesInData, lblKO);//is there enough space?
	if (!numberOfBytesToBeInserted) {//special case: add zero at the end
		VERIFY(insertionOffset == thisIso8583Message->currentPosition);//adding ending zero is valid only in case of append
		CHECK(thisIso8583Message->currentPosition + number < thisIso8583Message->numberOfBytesInData, lblKO);
	}

	if (insertionOffset != thisIso8583Message->currentPosition) {//if not at the end, the data will be inserted
		memmove(thisIso8583Message->data + insertionOffset + number, thisIso8583Message->data + insertionOffset, thisIso8583Message->currentPosition - insertionOffset);
	}

	memcpy(thisIso8583Message->data + insertionOffset, dataToBeInserted, number);//now perform the copy operation
	thisIso8583Message->currentPosition += number;//and move current position
	if (!numberOfBytesToBeInserted) {//for the special case append zero
		VERIFY(thisIso8583Message->currentPosition < thisIso8583Message->numberOfBytesInData);
		thisIso8583Message->data[thisIso8583Message->currentPosition] = 0;
	}
	return thisIso8583Message->currentPosition;
lblKO:
	return -1;
}

/** Write len bytes at the position ofs, overwriting any existing data
 * The current position is updated when written bytes
 * go beyond the original position
 * \param buf (M) pointer to buffer descriptor
 * \param ofs (I) the offset within the buffer where to write the data
 * \param dat (I) pointer to the data to be written
 * \param len (I) number of bytes to be written
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; -1 if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
*/
int bufOwr(Iso8583Message *buf, word ofs, const unsigned char * dat, int len) {
    int ret;
    word oldPos;

    VERIFY(buf);

    oldPos = buf->currentPosition;
    buf->currentPosition = ofs;

    ret = iso8583Message_insertData(buf, ofs, dat, len);
    CHECK(ret != -1, lblKO);

    if(oldPos > buf->currentPosition) {
        buf->currentPosition = oldPos;
    }

    return buf->currentPosition;

  lblKO:
    // bufIns failed : restore the original position
    buf->currentPosition = oldPos;
    return -1;
}

/** Delete len bytes from the position ofs.
 * The current position is moved by len bytes.
 * \param buf (M) pointer to buffer descriptor
 * \param ofs (I) the starting offset of data to be deleted
 * \param len (I) number of bytes to be deleted, if zero then delete all
 * \pre
 *    - buf!=0
 * \return current buffer position
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcgs0021.c
*/
int bufDel(Iso8583Message *buf, word ofs, int len) {
	VERIFY(buf);
	VERIFY(buf->data);
	VERIFY(buf->numberOfBytesInData);
	VERIFY(ofs <= buf->currentPosition);
	VERIFY(len >= 0);

	if (len == 0 || (ofs + len > buf->currentPosition)) {    //"erase" all after ofs
		buf->currentPosition = ofs;
		return buf->currentPosition;
	}

	memmove(buf->data + ofs, buf->data + ofs + len, buf->currentPosition - ofs - len);
	buf->currentPosition -= len;
	return buf->currentPosition;
}

/** Append len bytes to the end of the buffer and copy the content of dat into it. 
 * The current position is moved by len bytes.
 * \param buf (M) pointer to buffer descriptor
 * \param dat (I) pointer to the data to be appended
 * \param len (I) number of bytes to be appended
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
*/

int iso8583Message_append(Iso8583Message* thisIso8583Message, const unsigned char *data, int lengthOfData) {
	return iso8583Message_insertData(thisIso8583Message, thisIso8583Message->currentPosition, data, lengthOfData);
}

/** Append the content of src buffer to dst buffer. 
 * The current dst position is moved by the length of src buffer.
 * \param dst (M) pointer to destination buffer descriptor
 * \param src (I) pointer to the source buffer to be appended
 * \pre
 *    - dst!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
*/
int bufCat(Iso8583Message * dst, Iso8583Message * src) {
    return iso8583Message_insertData(dst, dst->currentPosition, iso8583Message_getData(src), iso8583Message_getCurrentPosition(src));
}

/** Just call bufReset and bufApp functions.
 * \param buf (M) pointer to buffer descriptor
 * \param dat (I) pointer to the data to be appended
 * \param len (I) number of bytes to be appended
 * \pre
 *    - buf!=0
 * \return current buffer position if OK; negative if overflow
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0009.c
*/
int bufCpy(Iso8583Message * buf, const unsigned char  * dat, int len) {
	iso8583Message_reset(buf);
    return iso8583Message_append(buf, dat, len);
}

int bufGet(Iso8583Message * buf, unsigned char * dat) {
    VERIFY(buf);
    VERIFY(dat);
    VERIFY(buf->data);
    memcpy(dat, buf->data, buf->currentPosition);
    return buf->currentPosition;
}

//get number of digits in the numeric value based on base
static unsigned char getNumLen(card num, unsigned char  base) {
	unsigned char  ret;

    ret = 0;
    while (num) {
        ret++;
        num /= base;
    }
    return ret;
}

/** Convert a numeric value num into a decimal string dec of length len. 
 * The zero value of len means that the length is to be calculated as the number of decimal digits in num.
 * If the argument len is too small, zero is returned; otherwise the number of characters converted is returned.
 * \param dec (O) Destination zero-ended string to be filled by (len+1) characters. 
 * \param num (I) Numeric value to be converted.
 * \param len (I) Number of characters in the destination.
 * \pre dec!=0
 * \remark len is too small, i.e. the number of decimal digits in num is more than len
 * \return
 *    - strlen(dec) if OK.
 *    - 0 otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */
unsigned char num2dec(char* dec, card num, unsigned char  len) {
	unsigned char  ret;                   //to be returned: number of characters processed
	unsigned char  idx;                   //current index

	VERIFY(dec);

	//normally len is the length of the acceptor
	//if len is large, destination is zero padded from left
	if (!len) {                  //calculate len to be equal to the number of decimal digits in num
		len = getNumLen(num, 10);
		if (!len) {
			len = 1;            //zero should be converted to "0"
		}
	}

	ret = len;                  //number of bytes processed is returned
	idx = len;
	dec[idx] = 0;
	while (idx--) {              //fill dec from right to left
		dec[idx] = (char)((num % 10) + '0');
		num /= 10;
	}
	CHECK(!num, lblKO);         //error: len too small
	return ret;
lblKO:
	return 0;
}

/** Pad the string str to length abs(len) by the character chr.
 * It is right padded if len>0 and left padded otherwise.
 * The function returns the length of the resulted padded string, strlen(str).
 * \param str (I/O) The original input string; the padded output string replaces it
 * \param len (I) Number of characters in the padded string.
 *        The negative value indicates left padding, the positive value provides
 *        right padding.
 *        It is the absolute value abs(len) that is the real length of resulting string
 * \param chr (I) Pad character
 * \pre 
 *    - str!=0
 *    - len!=0
 * \return  
 *    - the length of the result string strlen(str)
 * \sa Header: pri\\pri.h
 * \sa Source: pri\\fmt.c
 * \test tcab0024.c
*/
int fmtPad(char *str, int len, char chr) {
	int dim;                    //the initial string length
	char *ptr;                  //points to the start of padding
	char dir;                   //pad direction (left or right)

	VERIFY(str);
	VERIFY(len != 0);

	dir = 'r';
	if (len < 0) {               //left pad?
		dir = 'l';
		len = -len;
	}
	str[len] = 0;

	dim = strlen(str);
	if (dim >= len)
		return dim;             //string is long enough - nothing to pad

	ptr = str;                  //ptr will pont to the start of padding
	if (dir == 'l')
		memmove(str + len - dim, str, dim); //left padding: move characters to the right
	else
		ptr += dim;             //right padding: move the padding pointer to the end of the string

	memset(ptr, chr, len - dim);    //now pad dim characters chr starting from ptr

	return strlen(str);
}

static unsigned char chr2nib(char chr) { //convert hexadecimal character to nibble
    switch (chr) {
      case '0':
      case '1':
      case '2':
      case '3':
      case '4':
      case '5':
      case '6':
      case '7':
      case '8':
      case '9':
          return (unsigned char) (chr - '0');
      case 'A':
      case 'B':
      case 'C':
      case 'D':
      case 'E':
      case 'F':
          return (unsigned char) (chr - 'A' + 10);
      case 'a':
      case 'b':
      case 'c':
      case 'd':
      case 'e':
      case 'f':
          return (unsigned char) (chr - 'a' + 10);
      default:
          break;
    }
    return 0x10;                //KO
}

static char nib2chr(unsigned char  nib) { //convert nibble to hexadecimal character
    VERIFY(nib <= 0x0F);
    if(nib < 10)
        return (char) ('0' + nib);
    return (char) ('A' + (nib - 10));
}

/** Convert a binary buffer bin of length len  into a hexadecimal string hex. 
 * The return value is always len*2.
 * \param hex (O) Destination zero-ended string to be filled by (2*len+1) characters. 
 * \param bin (I) Pointer to the binary buffer to be converted.
 * \param len (O) Number of bytes to convert.
 * \pre
 *    - hex!=0
 *    - bin!=0
 *    - len!=0
 * \remark no
 * \return  
 *    - strlen(hex). There is no possibility of errors: any input data are acceptable.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */

int bin2hex(char* hex, const unsigned char *bin, int len) {
	int ret;                    //to be returned: number of characters processed
	unsigned char  tmp;

	VERIFY(hex);
	VERIFY(bin);
	VERIFY(len);
	//normally len is the number of characters to get from source string
	//if(!len) len= strlen((char *)bin); //is not allowed
	ret = len + len;            //each byte is converted into 2 characters


	while (len--) {
		tmp = *bin++;									//get a byte			
		*hex++ = nib2chr((unsigned char)(tmp / 16));    //convert first nibble
		*hex++ = nib2chr((unsigned char)(tmp % 16));    //convert second nibble
	}
	*hex = 0;
	return ret;
}

/** Convert a hexadecimal string hex into a binary buffer bin of length len. 
 * The zero value of len means that the length is to be calculated as the strlen(hex).
 * The spaces and tabs at the beginning of hex are not allowed.
 * If operation is performed successfully, the number of bytes converted is returned.
 * In case of invalid input (invalid character) zero value is returned.
 * \param bin (O) Pointer to the buffer to be filled.
 * \param hex (I) Source string containing hexadecimal digits only.
 * \param len (I) Number of characters in the destination.
 * \pre
 *    - bin!=0
 *    - hex!=0
 * \remark 
 *        - The length of hex is not even in case of len==0.
 *        - hex contains an invalid character (non-hexadecimal digit).
 * \return
 *    - number of bytes written into bin if OK.
 *    - 0 otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */
int hex2bin(unsigned char *bin, const char* hex, int len) {
	int ret;                    //to be returned: number of characters processed
	unsigned char  tmp;

	VERIFY(bin);
	VERIFY(hex);

	//if non-zero, len is the length of acceptor buffer bin
	if (!len) {                  //calcualte length if missing
		len = strlen(hex);
		//CHECK(len % 2 == 0, lblKO); //there should be 2 source characters for each output byte
		//len /= 2;
	}
	ret = 0;
	while (len--) {
		tmp = chr2nib(*hex++);  //get first nibble
		if (tmp >= 0x10)
			break;
		*bin = (unsigned char)(tmp << 4);

		tmp = chr2nib(*hex++);  //get second nibble
		CHECK(tmp < 0x10, lblKO);
		*bin |= tmp;

		bin++;
		ret++;
	}
	return ret;
lblKO:
	return 0;
}

/** Convert a decimal string dec of length len into a numeric value num. 
 * The zero value of len means that the length is to be calculated as the strlen(dec).
 * The spaces and tabs at the beginning of dec are ignored.
 * If operation is performed successfully, the number of characters converted is returned.
 * In case of invalid input (empty string, too long string, invalid character) zero value is returned.
 * \param       dec (I) Source string containing decimal digits only.
 * \param num (O) Pointer to the result numeric value.
 * \param len (I) Number of characters in the destination.
 * \pre 
 *    - num!=0
 *    - dec!=0
 * \remarks
 *    - dec contains blank characters only.
 *        - dec contains an invalid character (non-decimal digit).
 *        - dec is too long (i.e. it is not in the card range 00000000..FFFFFFFF).
 * \return 
 *    - number of characters processed from dec if OK.
 *    - 0 otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */
unsigned char dec2num(card* num, const char* dec, unsigned char  len) {
	unsigned char  ret;                   //to be returned: number of characters processed
	unsigned char  tmp;

	VERIFY(num);
	VERIFY(dec);

	//normally len is the number of characters to get from source string
	if (!len)
		len = (unsigned char)strlen(dec);   //calcualte length if missing

	ret = 0;
	*num = 0;
	while ((*dec == ' ') || (*dec == '\t')) {    //skip blank characters
		dec++;
		ret++;
		CHECK(len, lblKO);      //the input is empty
		len--;
	}

	while (*dec) {               //main loop: perform the conversion
		if (*dec < '0')
			break;
		if (*dec > '9')
			break;
		tmp = chr2nib(*dec++);  //convert one more character
		VERIFY(tmp <= 10);
		CHECK(tmp < 10, lblKO); //validity check
		CHECK(*num <= 0xFFFFFFFFL / 10, lblKO); //dec exceeds 0xFFFFFFFFL
		CHECK(!((*num == 0xFFFFFFFFL / 10) && (tmp > 5)), lblKO);   //dec exceeds 0xFFFFFFFFL
		*num *= 10;             //OK, we can shift it left
		*num += tmp;            //OK, let us do it
		ret++;                  //one more digit processed
		len--;
		if (!len)
			break;
	}

	return ret;
lblKO:
	return 0;
}

/** Convert a numeric value num into a hexadecimal string hex of length len. 
 * The zero value of len means that the length is to be calculated as the number of hexadecimal digits in num.
 * If the argument len is too small, zero is returned; otherwise the number of characters converted is returned.
 * \param hex (O) Destination zero-ended string to be filled by (len+1) characters. 
 * \param num (I) Numeric value to be converted.
 * \param       len (I) Number of characters in the destination.
 * \pre hex!=0
 * \remark len too small, i.e. the number of hexadecimal digits in num is more than len.
 * \return
 *    - strlen(hex) if OK.
 *    - 0 otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 * \test tcab0004.c
 */
unsigned char num2hex(char *hex, card num, unsigned char  len) {
	unsigned char  ret;                   //to be returned: number of characters processed
	unsigned char  idx;                   //current index

	VERIFY(hex);

	//normally len is the length of the acceptor
	//if len is large, destination is zero padded from left
	if (!len) {                  //calculate len to be equal to the number of hexadecimal digits in num
		len = getNumLen(num, 16);
		if (!len)
			len = 1;            //zero should be convertod to "0"
	}

	ret = len;
	idx = len;
	hex[idx] = 0;
	while (idx--) {              //fill hex from right to left
		hex[idx] = (unsigned char)(num % 16);
		if (hex[idx] < 10)
			hex[idx] += (char) '0';
		else
			hex[idx] += (char)('A' - 10);
		num /= 16;
	}
	CHECK(!num, lblKO);         //error: len is too small
	return ret;
lblKO:
	return 0;
}

/** Tests the bit number idx in buf. Bits are numbered from left to right starting from 1.
 * \param buf (I) Binary buffer containing a bitmap.
 * \param       idx (I) Related bit number.
 * \return  
 *    - zero if the related bit is off.
 *    - non-zero otherwise.
 * \header sys\\sys.h
 * \source sys\\tbx.c
 */
unsigned char bitTest(const unsigned char *buf, unsigned char idx) {
	VERIFY(buf);
	VERIFY(idx);
	idx--;
	while (idx >= 8) {
		buf++;
		idx -= 8;
	}
	return ((*buf) >> (7 - idx)) & 0x01;
}

/** Switch on the bit number idx in buf. Bits are numbered from left to right starting from 1.
 * \param buf (I) Binary buffer containing a bitmap.
 * \param idx (I) Related bit number.
 * \return N/A
 * \header sys\\sys.h
 * \source sys\\tbx.c
 */
void bitOn(unsigned char * buf, unsigned char  idx) {
	VERIFY(buf);
	VERIFY(idx);
	idx--;
	while (idx >= 8) {
		buf++;
		idx -= 8;
	}
	*buf |= (0x01 << (7 - idx));
}
void bitOff(uint8_t* buf, unsigned char idx) {
	unsigned char index = idx / 8;   // Calculate the index of the byte containing the bit
	unsigned char bit = idx % 8;     // Calculate the idx of the bit within the byte
	buf[index] &= ~(1 << bit); // Clear the bit at the specified idx
}

static void justdes2(unsigned char * dst, const unsigned char * src, const unsigned char * key, int ctl) {
	unsigned long x;
	unsigned long c;
	unsigned long d;
	unsigned long r;
	unsigned long l;

    int i;

	static const unsigned long s[64] = { /* S-tables and permutation E combined */
		0xD8D8DBBC, 0xD737D1C1, 0x8B047441, 0x35A9E2FE,
		0x146E9560, 0x8A420CFB, 0xF8FBAF1F, 0xC7B4DD10,
		0x7A97A497, 0x4CFCFA1C, 0x456ADA86, 0xFAC710E9,
		0xE52149EF, 0x338D2004, 0x1E5580F1, 0xE04A2F3D,
		0x870A4E20, 0x28BE9C1F, 0x74D5E339, 0x8240BD00,
		0x6AA1ABC3, 0x3F55E2A8, 0xAF1F56BC, 0x51BB11CF,
		0xB7FC035E, 0xE00307B0, 0x08A3B44B, 0x3F786D67,
		0x09967CBC, 0x45EB7B47, 0xF3683962, 0x9C14C6D2,
		0x16452B42, 0xADDACEBA, 0x58F91ABC, 0x8B68B547,
		0xFAA36659, 0x47BF8901, 0x671AEBA9, 0x30C452AB,
		0x493893E1, 0x72C16866, 0xB7C78574, 0xCD1E6B9A,
		0xB6DCD49C, 0x9822B7FB, 0x89B07E43, 0x77B78644,
		0xA566F5DF, 0xD22D6AC3, 0xAF9A0423, 0x77B71BBC,
		0x81DC043E, 0xC8837314, 0x78659153, 0xAF782C7D,
		0x8C0F78A0, 0x0D3095EF, 0x7A506B8E, 0x8445D610,
		0x5223AB47, 0x724C0C34, 0x45AF54BC, 0x38DBF9CB
	};
	
	/* initial permutations IP and PC1 */
    l = r = c = d = 0;
    i = 7;
    do {
        x = src[i];
        l = l << 1 | (x & 1 << 0) | (x & 1 << 2) << 6 | (x & 1 << 4) << 12 | (x
                                                                              &
                                                                              1
                                                                              <<
                                                                              6)
            << 18;
        r = r << 1 | (x & 1 << 1) >> 1 | (x & 1 << 3) << 5 | (x & 1 << 5) << 11
            | (x & 1 << 7) << 17;
        x = key[i];
        c = c << 1 | (x & 1 << 7) << 17 | (x & 1 << 6) << 10 | (x & 1 << 5) << 3
            | (x & 1 << 4) >> 4;
        d = d << 1 | (x & 1 << 1) << 19 | (x & 1 << 2) << 10 | (x & 1 << 3) <<
            1;
    } while(--i >= 0);
    d |= c & 0x0F;
    c >>= 4;
    i = 24;
/* first round is special: one left shift on encipher, no shift en decipher */
    if(ctl != 0)
        goto startround;
  leftby1:
    c = c << 1 | ((c >> 27) & 1);
    d = d << 1 | ((d >> 27) & 1);
  startround:
/* a round - apply PC2, the S-boxes and permutation E */
    x = (s[((r >> 26 & 62) | (r & 1)) ^
           ((c >> 6 & 32) | (c >> 13 & 16) | (c >> 1 & 8) | (c >> 25 & 4) |
            (c >> 22 & 2) | (c >> 14 & 1))] & 0x00808202) ^ l;
    x ^= s[(r >> 23 & 63) ^
           ((c >> 20 & 32) | (c << 4 & 16) | (c >> 10 & 8) | (c >> 20 & 4) |
            (c >> 6 & 2)
            | (c >> 18 & 1))] & 0x40084010;
    x ^= s[(r >> 19 & 63) ^
           ((c & 32) | (c >> 5 & 16) | (c >> 13 & 8) | (c >> 22 & 4) |
            (c >> 1 & 2) | (c >> 20 & 1))] & 0x04010104;
    x ^= s[(r >> 15 & 63) ^
           ((c >> 7 & 32) | (c >> 17 & 16) | (c << 2 & 8) | (c >> 6 & 4) |
            (c >> 14 & 2) | (c >> 26 & 1))] & 0x80401040;
    x ^= s[(r >> 11 & 63) ^
           ((d >> 10 & 32) | (d & 16) | (d >> 22 & 8) | (d >> 17 & 4) |
            (d >> 8 & 2) | (d >> 1 & 1))] & 0x21040080;
    x ^= s[(r >> 7 & 63) ^
           ((d >> 21 & 32) | (d >> 12 & 16) | (d >> 2 & 8) | (d >> 9 & 4) |
            (d >> 22 & 2)
            | (d >> 8 & 1))] & 0x10202008;
    x ^= s[(r >> 3 & 63) ^
           ((d >> 7 & 32) | (d >> 3 & 16) | (d >> 14 & 8) | (d << 2 & 4) |
            (d >> 21 & 2) | (d >> 3 & 1))] & 0x02100401;
    x ^= s[((r & 31) | (r >> 26 & 32)) ^
           ((d >> 19 & 32) | (d >> 6 & 16) | (d >> 11 & 8) | (d >> 4 & 4) |
            (d >> 19 & 2)
            | (d >> 27 & 1))] & 0x08020820;
    l = r;
    r = x;
/* decide/perform key shifts */
    if((i & 7) == 0) {
        i -= 2;
        if(ctl == 0)
            goto leftby1;
        c = c >> 1 | (c & 1) << 27;
        d = d >> 1 | (d & 1) << 27;
        goto startround;
    }
    if(i != 6) {
        --i;
        if(ctl == 0) {
            c = c << 2 | (c >> 26 & 3);
            d = d << 2 | (d >> 26 & 3);
            goto startround;
        } else {
            c = c >> 2 | (c & 3) << 26;
            d = d >> 2 | (d & 3) << 26;
            goto startround;
        }
    }
/* final swap and permutations IP` */
    i = 7;
    do {
        *dst++ =
            (unsigned char) ((r & 1 << 0) | (r >> 6 & 1 << 2) | (r >> 12 & 1 << 4) |
                    (r >> 18 & 1 << 6) | (l << 1 & 1 << 1) | (l >> 5 & 1 << 3) |
                    (l >> 11 & 1 << 5) | (l >> 17 & 1 << 7));
        l >>= 1;
        r >>= 1;
    } while(--i >= 0);
}

/** Decrypt the binary array src using the key key and put the result into the buffer dst.
 * The standard DES algorithm is used for encryption.
 * \param dst (O) Destination binary buffer.
 * \param       src (I) Binary buffer to be encrypted.
 * \param       key (I) DES decryption key.
 * \pre 
 *    - dst!=0
 *    - src!=0
 *    - key!=0
 * \remark all the buffer are 8 bytes long.
 * \return no
 * \sa Header: sys\\sys.h
 * \sa Source: sys\\std.c
 * \test tcab0057.c
 */
void stdSED(unsigned char  * dst, unsigned char  * src, unsigned char  * key) {
    justdes2(dst, src, key, 1);
}

#define INIT_LEN 1024
//

//#define _Debug_PRT_ 
//#define _Debug_PRT_RES_ //test

#define MOVE res+=ret;pos+=ret;len-=ret;

/* Get Terminal Serial Number.
 * \param ser (O) Buffer to accept terminal serial number retrieved.
 * \remark
 *    - 16bit: not implemented.
 *    - 32bit: retrieve terminal serial number from an internal OS table.
 * \return non-negative value if OK; negative otherwise
 *
 * The length of serial number is 12 characters; 12+1 sharacters should be reserved in the ser buffer
 * \header sys\\sys.h
 * \source sys\\i32.c
 * \test tcab0050.c
 */
int getTrmSerNo(char* ser) {
	unsigned char serial[32];

	VERIFY(ser);

	memset(serial, 0, sizeof(serial));
	ReadSN(serial);
	strcpy(ser, (char*)serial);



	return 0;
}
static int getTok(char * tok, const char * buf, char sep) { //parse a token from the buffer separated by sep
	int idx = 0;

	while (*buf) {
		if (*buf == sep)
			break;
		*tok++ = *buf++;
		idx++;
		VERIFY(idx <= INIT_LEN);
	}
	*tok = 0;
	return idx;
}
int num2bcd(unsigned char * bin, card num, int len) {
	int ret;
	char dec[_TEMP_BUFF_SIZE];
	//=============================================================================================================================
	VERIFY(bin);
	//=============================================================================================================================
	memset(dec, 0, len * 2 + 1);
	//=============================================================================================================================


	ret = num2dec(dec, num, len * 2);
	CHECK(ret > 0, lblKO);
	//=============================================================================================================================
	fmtPad(dec, -(len * 2), '0');

	//=============================================================================================================================
	ret = hex2bin(bin, dec, len);
	CHECK(ret > 0, lblKO);

	//=============================================================================================================================
	return ret;
	//=============================================================================================================================
lblKO:
	return -1;
	//=============================================================================================================================
}
static int bcd2num(unsigned char * bin, card* num, int len) {
	int ret;
	char hex[_TEMP_BUFF_SIZE];

	VERIFY(bin);

	ret = bin2hex(hex, bin, len);
	CHECK(ret > 0, lblKO);
	ret = dec2num(num, hex, ret);
	CHECK(ret > 0, lblKO);

	return 0;
lblKO: 
	return -1;
}
void iso8583_debug(Iso8583Message *iso8583Message) {
#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
	int i;
	for (i = 0; i < iso8583Message->currentPosition; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("iso8583Message->data[", i, "]: ", iso8583Message->data[i], ",");
	}
	communicationPort_usb_int_sendAsDecimal("iso8583Message->numberOfBytesInData: ", iso8583Message->numberOfBytesInData, ", ");
	communicationPort_usb_int_sendAsDecimal("iso8583Message->currentPosition: ", iso8583Message->currentPosition, ", ");
#endif
}
static int reqTpdu(Iso8583Message* thisIso8583Message) {
	int ret;
	//unsigned char tpdu[_LEN_TPDU + 1];
	unsigned char* tpdu = (unsigned char*)malloc(sizeof(char) * 6);

	VERIFY(thisIso8583Message);
	/*
	* tpdu is consisted of 3 section;
	* byte 0; is always 0x60
	* byte 1,2; destination nii
	* byte 3,4; source nii
	*/

	if (m_trn == isoQRGenerate
		||
		m_trn == isoQRLastInquiry
		||
		m_trn == isoQR10LastInquiry
		||
		m_trn == isoFuelStationInquiryTheLast10Transactions
		||
		m_trn == isoOilInq
		||
		m_trn == isoOilBalance
		||
		m_trn == isoOilEstelam
		||
		m_trn == isoOilSale
		||
		m_trn == isoGasSale
		||
		m_trn == isoGasMenu
		||
		//Added by Moslehi
		m_trn == isoGasAmount
		//Added by Moslehi
		||
		(m_trn == isoSale && terminalConfig_getSpecialTpduStatus() == true)
		||
		((m_trn == isoVerify || m_trn == isoReversal) && terminalConfig.transactionSetting.specialTpduStatus == true)
		||
		m_trn == isoIsacoInquiry
		||
		m_trn == isoIsacoFinancial
		||
		m_trn == isoIsacoVerify
		||
		m_trn == isoFuelFinancial
		||
		m_trn == isoFuelVerify
		||
		m_trn == isoTermeCardInquiry
		||
		m_trn == isoTermeCardFinancial
		||
		m_trn == isoKishLoverFirstMarketFinancial
		||
		m_trn == isoKishLoverFirstMarketVerify
		||
		m_trn == isoKishLoverFirstMarketReversal
		||
		m_trn == isoKishLoverSecondMarketInquiery
		||
		m_trn == isoKishLoverSecondMarketFinancial
		||
		m_trn == isoKishLoverSecondMarketVerify
		||
		m_trn == isoKishLoverSecondMarketReversal
		||
		m_trn == isoKishLoverFirstMarketInquiry
		) {
		memcpy(tpdu, terminalConfig.transactionSetting.tpdu.vas, sizeof(terminalConfig.transactionSetting.tpdu.vas));
	}
	else if (m_trn == isoNormalCharge || m_trn == isoVerifyCharge || m_trn == isoReversalCharge) {
		memcpy(tpdu, terminalConfig.transactionSetting.tpdu.charge, sizeof(terminalConfig.transactionSetting.tpdu.charge));
	}
	else if (m_trn == isoDirectCharge) {
		memcpy(tpdu, terminalConfig.transactionSetting.tpdu.topup, sizeof(terminalConfig.transactionSetting.tpdu.topup));
	}
	else if (m_trn == isoManagement) {
		memcpy(tpdu, m_managementCenter.tpdu, sizeof(m_managementCenter.tpdu));
	}
	else if (m_trn == isoBillPayment || m_trn == isoBillPaymentInq) {
		memcpy(tpdu, terminalConfig.transactionSetting.tpdu.billPayment, sizeof(terminalConfig.transactionSetting.tpdu.billPayment));
	}
	else {
		memcpy(tpdu, terminalConfig.transactionSetting.tpdu.saleAndBalance, sizeof(terminalConfig.transactionSetting.tpdu.saleAndBalance));
	}
	



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < 5; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Tpdu[", i, "]: ", tpdu[i], ", ");
	}
#endif
	
	ret = iso8583Message_append(thisIso8583Message, tpdu, _LEN_TPDU);
	free(tpdu);
	CHECK(ret >= 0, lblKO);
	return 0;
lblKO:
	return -1;
}
static int reqMsgTypId(Iso8583Message* iso8583Message) {
	int ret;
	unsigned char msgTypId[_LEN_MSG_TYPE + 1];

	VERIFY(iso8583Message);
	memset(msgTypId, 0, _LEN_MSG_TYPE + 1);
	// BUGGY
	ret = hex2bin(msgTypId, dftPmf[m_trn - 1]._isoReqMsgId, _LEN_MSG_TYPE);
	CHECK(ret >= 0, lblKO);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	communicationPort_usb_string_send("Request msgTypId: ", dftPmf[m_trn - 1]._isoReqMsgId, ",");
#endif 

	ret = iso8583Message_append(iso8583Message, msgTypId, _LEN_MSG_TYPE);
	CHECK(ret >= 0, lblKO);





#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_MSG_TYPE; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request MessageTypeId[", i, "]: ", msgTypId[i], ", ");
	}
#endif 

	
	return 0;

lblKO:
	return -1;
}
static int unsignedChar_getValidBitNumber(unsigned char* input, int bitNumber) {
	if (!input) {
		return -1;
	}
	return (bitNumber % (sizeof(*input) * 8));
}
static int unsignedChar_setBitValueTo0(unsigned char* input, int bitNumber) {
	if (!input) {
		return -1;
	}
	if (bitNumber < 0) {
		return -2;
	}
	*input &= ~(1ULL << unsignedChar_getValidBitNumber(input, bitNumber));
	return 0;
}
static int reqBmp(Iso8583Message* req, unsigned char* bmp, Transaction* transaction) {
	int ret;
	unsigned char buf[128 + 1];
	char tok[2 + 1];
	char* data;

	VERIFY(req);

	memset(buf, 0, sizeof(buf));
	memset(bmp, 0, _LEN_MSG_BMP);

	// BUGGY
	strcpy((char*)buf, dftPmf[m_trn - 1]._isoReqFid);

	data = (char*)buf;

	while (*data) {
		unsigned char idx;
		ret = getTok(tok, data, ',');
		CHECK(ret >= 0, lblKO);
		data += ret + 1;

		bitOn(bmp, idx = (unsigned char)atoi(tok));
	}





	if ((m_trn == isoSale || m_trn == isoParmissSale || m_trn == isoOilSale || m_trn == isoGasSale) && (_discountIndex > 0 || strlen(transaction->field46) > 0)) {//v2.2.30-PF990622
		bitOn(bmp, 46);
	}
	else if ((m_trn == isoVerify || m_trn == isoReversal) && transaction->field46[0] > 0) {
		bitOn(bmp, 46);
	}
	else if (m_trn == isoEmvFinancial && transaction_kahroba_getPinRequirement(transaction) == false) {
		bitOff(bmp, 52);
	}



	//{
	//	if (transaction_isKahroba(transaction) && (transaction_kahroba_getPinRequirement(transaction) == false)) {
	//		unsignedChar_setBitValueTo0(&bmp[6], 3);//bit 52 should be set to 0 because pinRequirement is false
	//		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "in bit map field 52 set to 0 because pinRequirement is false", NULL);
	//	}
	//}



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_MSG_BMP; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request BitMap[", i, "]: ", bmp[i], ", ");
	}
#endif 


	ret = iso8583Message_append(req, bmp, _LEN_MSG_BMP);
	CHECK(ret >= 0, lblKO);
	return 0;
lblKO:
	return -1;
}


//static int reqPan(Iso8583Message* req, const char* sTrk2, int _IsoMsgType) {
static int reqPan(Iso8583Message* req, const Transaction* transaction) {
	unsigned char pan[16 + 1] = { 0 };
	VERIFY(req);
	if (transaction->cIsoMsgType == isoQRGenerate) {
		strcpy((char*)pan, "5022291073773838");
	}
	else {
		transaction_getCardNumber(transaction, pan);
	}
	unsigned char len;
	int ret = num2bcd(&len, strlen((char*)pan), 1);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, &len, 1);
	CHECK(ret >= 0, lblKO);

	char szBuffer[16 + 1] = { 0 };
	ret = hex2bin(szBuffer, pan, 8);
	CHECK(ret >= 0, lblKO);

	ret = iso8583Message_append(req, szBuffer, 8);
	CHECK(ret >= 0, lblKO);


#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	communicationPort_usb_string_send("Request Pan: ", szBuffer, ", ");
#endif 
	return 0;
lblKO:
	return -1;
}
static int reqPrcCde(Iso8583Message *req, Transaction *pti) {
	int ret;
	unsigned char prcCde[_LEN_PRCCDE + 1];

	VERIFY(req);
	
	if (m_trn == isoManagement) {
		char sPrcCde[_LEN_PRCCDE * 2 + 1];
		sprintf(sPrcCde, "%06d", pti->processCode);

		ret = hex2bin(prcCde, sPrcCde, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (terminalConfig.reserved[10] && (m_trn == isoVerify || m_trn == isoReversal)) {
		char sPrcCde[_LEN_PRCCDE * 2 + 1];
		sprintf(sPrcCde, "%06d", pti->processCode);

		ret = hex2bin(prcCde, sPrcCde, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if ((terminalConfig.reserved[10] ==1) && m_trn == isoSalewID) {
		char szBuffer[7];
		strcpy(szBuffer, "500000");
		pti->processCode = 500000;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoGasSale) {
		char szBuffer[7] = { 0 };
		if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_SILADR) {//silandri
			strcpy(szBuffer, "170004");
			pti->processCode = 170004;
		}
		else if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_BULK) {//balki
			strcpy(szBuffer, "170003");
			pti->processCode = 170003;
		}
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	//Added by Moslehi
	else if (m_trn == isoGasAmount) {
		char szBuffer[7] = { 0 };
		if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_SILADR) {//silandri
			strcpy(szBuffer, "190038");
			pti->processCode = 190038;
		}
		else if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_BULK) {//balki
			strcpy(szBuffer, "190038");
			pti->processCode = 190038;
		}
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	//Added by Moslehi
	else if (m_trn == isoOilBalance &&
		(
		Tran_Oil_Info->oilType == OILTYPE_FAMLIQGAS						||
		Tran_Oil_Info->oilType == OILTYPE_LIQGAS						||
		Tran_Oil_Info->oilType == OIL_TYPE_NON_SUBSIDIZED_LIQUEFIED_GAS	|| // Added by Abachi 
		Tran_Oil_Info->oilType == OIL_TYPE_AUTOMATIVE_LIQUID_GAS
		)
		) {//Gas
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "350000");
		pti->processCode = 350000;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoIsacoInquiry) {//IsoIsacoInquiry
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "190002");
		pti->processCode = 190002;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoIsacoFinancial || m_trn == isoIsacoVerify) {//IsoIsacoInquiry
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "170002");
		pti->processCode = 170002;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoFuelFinancial || m_trn == isoFuelVerify) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "100020");
		pti->processCode = 100020;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoTermeCardInquiry ) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "100023");
		pti->processCode = 100023;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoTermeCardFinancial) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "100022");
		pti->processCode = 100022;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (
		m_trn == isoKishLoverFirstMarketFinancial
		||
		m_trn == isoKishLoverFirstMarketVerify
		||
		m_trn == isoKishLoverFirstMarketReversal
		||
		m_trn == isoKishLoverSecondMarketInquiery
		||
		m_trn == isoKishLoverSecondMarketFinancial
		||
		m_trn == isoKishLoverSecondMarketVerify 
		||
		m_trn == isoKishLoverSecondMarketReversal
		) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "190034");
		pti->processCode = 190034;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoKishLoverFirstMarketInquiry) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "190035");
		pti->processCode = 190035;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}

	


	else {//for isoSubsidy
		if (terminalConfig.reserved[17] == 0x02 && m_trn == isoSale) {
			char szBuffer[6 + 1] = { 0 };
			strcpy(szBuffer, "500000");
			pti->processCode = 500000;
			ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
			CHECK(ret >= 0, lblKO);
		}
		else {
			ret = hex2bin(prcCde, dftPmf[m_trn - 1]._isoPrcCde, _LEN_PRCCDE);
			CHECK(ret >= 0, lblKO);

			pti->processCode = atoi(dftPmf[m_trn - 1]._isoPrcCde);
		}
	}
	ret = iso8583Message_append(req, prcCde, _LEN_PRCCDE);
	CHECK(ret >= 0, lblKO);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < 3; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request ProcessCode[", i, "]: ", prcCde[i], ", ");
	}
#endif 
	return 0;
lblKO:
	return -1;
}
static int reqAmount(Iso8583Message* req, char* amtReq) {
    int ret;
	char amt[_LEN_AMT/2 + 1];
    char amtTmp[_LEN_AMT + 1];

    VERIFY(req);

	memset(amt, 0, _LEN_AMT/2 + 1);
	memset(amtTmp, 0, _LEN_AMT + 1);

	sprintf(amtTmp, "%s", amtReq);
	hex2bin((unsigned char*)amt, amtTmp, _LEN_AMT / 2);

	ret = iso8583Message_append(req, (unsigned char *)amt, _LEN_AMT/2);
    CHECK(ret >= 0, lblKO);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	communicationPort_usb_string_send("Rquest Amount: ", amtTmp, ", ");
#endif 

    return 0;

lblKO:
	return -1;
}
static int reqCurrentDateTime(Iso8583Message *req, const Transaction* pti) {
	VERIFY(req);
	enum { size = 2+3 };
	int ret;
	
	char dateTime[_LEN_FIELD7 + 1] = { 0 };
	unsigned char date[size + 1] = { 0 };
	switch (pti->cIsoMsgType) {
	case isoKishLoverSecondMarketFinancial:
		strcpy(dateTime, pti->field07);
		break;
	default:
	{
		DateTime dt;
		//BUGGY: Check Date Time value
		//terminal_getDateTime(&dt);
		memset(&dt, 0, sizeof(dt));
		memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));
		sprintf(dateTime, "%02d%02d%02d%02d%02d", (int)dt.month, (int)dt.day, (int)dt.hour, (int)dt.minutes, (int)dt.seconds);
	}
		break;
	}


	ret = hex2bin(date, dateTime, size);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, date, size);
	CHECK(ret >= 0, lblKO);




#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_DATETIME; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request DateTime[", i, "]: ", date[i], ", ");
	}
#endif 




	return 0;
lblKO:
	return -1;
}
static int reqSequenceNumber(Iso8583Message *req, unsigned long traceNumber) {
	int ret;
	card stan;
	unsigned char seqNum[_LEN_SEQ_NUM + 1];
	
	VERIFY(req);
	
	memset(seqNum, 0, _LEN_SEQ_NUM + 1);
	
	stan = traceNumber;
	/*
	if (m_trn == isoReversal || m_trn == isoVerify) {
		// find original transaction seqnum
		stan = terminalConfig.currentTraceNumber;
	} else {
		//BUGGY
		stan = ++terminalConfig.currentTraceNumber;
	}
	*/
	thisSendingTransactionUniqueData.traceNumber = 0;
	thisSendingTransactionUniqueData.traceNumber = traceNumber;


	ret = num2bcd(seqNum, stan, _LEN_SEQ_NUM);
	CHECK(ret > 0, lblKO);
	
	ret = iso8583Message_append(req, seqNum, _LEN_SEQ_NUM);
	CHECK(ret >= 0, lblKO);
	



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < 3; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request TraceNumber[", i, "]: ", seqNum[i], ", ");
	}
#endif 


	return 0;
lblKO:
	return -1;
}
static int reqCurrentTime(Iso8583Message *req, const Transaction* pti) {
    enum {size = 3};
    int ret;
	char datTim[_LEN_DATETIME + 1] = { 0 };
	unsigned char  time[size + 1] = { 0 };
	DateTime dt;

    VERIFY(req);

	//BUGGY: Check Date Time value
	//terminal_getDateTime(&dt);
	memset(&dt, 0, sizeof(dt));
	memset(datTim, 0, sizeof(datTim));
	memset(time, 0, sizeof(time));

	memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));
	sprintf(datTim, "%02d%02d%02d%02d%02d", (int)dt.month, (int)dt.day, (int)dt.hour, (int)dt.minutes, (int)dt.seconds);

	ret = hex2bin(time, datTim + 4, size);
    CHECK(ret > 0, lblKO);
	
    ret = iso8583Message_append(req, time, size);
    CHECK(ret >= 0, lblKO);
	



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_DATETIME; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Time[", i, "]: ", time[i], ", ");
	}
#endif




	return 0;

lblKO:
	return -1;
}
static int reqCurrentDate(Iso8583Message *req, const Transaction* pti) {
	enum {size = 2};
	int ret;
	char datTim[_LEN_DATETIME + 1] = {0};
	unsigned char  date[size + 1] = {0};
	DateTime dt;

    VERIFY(req);
	memset(datTim , 0 , sizeof(datTim));
	//BUGGY: Check Date Time value
	//terminal_getDateTime(&dt);
	memset(&dt , 0 , sizeof(dt));
	memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));
	sprintf(datTim, "%02d%02d%02d%02d%02d", (int)dt.month, (int)dt.day, (int)dt.hour, (int)dt.minutes, (int)dt.seconds);

    ret = hex2bin(date, datTim, size);
    CHECK(ret > 0, lblKO);

    ret = iso8583Message_append(req, date, size);
    CHECK(ret >= 0, lblKO);




#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_DATETIME; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Date[", i, "]: ", date[i], ", ");
	}
#endif 




    return 0;
lblKO:
	return -1;
}
static int reqExpiryDate(Iso8583Message* req, const Transaction* transaction) {
	int ret;
	char expireDate[(_LEN_EXP_DATE / 2) + 1] = { 0 };
	VERIFY(req);
	size_t position = 16;

	//TODO: IMPORTANT to be removed, just for test
//    char *ptr = "1107";
//    mapPut(traExpDat, ptr, lenExpDat);

	////END
	memset(expireDate, 0, sizeof(expireDate));
	// BUGGY: exp Date Defaulted to "1107"
//expireDate[0] = 0x00;
//expireDate[1] = 0x00;
	hex2bin(expireDate, transaction->track2 + position + 1, (_LEN_EXP_DATE / 2));
	ret = iso8583Message_append(req, (byte*)expireDate, (_LEN_EXP_DATE / 2));
	CHECK(ret >= 0, lblKO);
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_EXP_DATE / 2; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Expire Date[", i, "]: ", expDat[i], ", ");
	}
#endif
	return 0;
lblKO:
	return -1;
}
static int reqEntryMode(Iso8583Message* req, const Transaction* transaction) {
	int ret;	
	unsigned char posEntMod[_LEN_ENT_MODE + 1];
	VERIFY(req);



	//char entMod;
	//// BUGGY 
	//entMod = 'M';
	///*
	// * pos entry mode;
	// * pos 0; always 0
	// * pos 1; always 0
	// * pos 2; ICC 5, manual pan entry 1, mag-stripe 2
	// * pos 3; unspesified 0, pin entry 1, no pin entry 2
	// * reference; hypercom message spec
	// */
	//posEntMod[0] = 0x00;
	//switch (entMod) {
	//case 'c': case 'C': //icc + pin entry
	//	posEntMod[1] = 0x51;//or 0x71
	//	break;
	//case 'M': case 'm'://mag + pin entry
	//	posEntMod[1] = 0x21;
	//	break;
	//default://unspecified
	//	posEntMod[1] = 0x00;
	//	break;
	//}

		/*
	 * pos entry mode;
	 * pos 0; always 0
	 * pos 1; always 0
	 * pos 2; ICC 5, manual pan entry 1, mag-stripe 2
	 * pos 3; unspesified 0, pin entry 1, no pin entry 2
	 * reference; hypercom message spec
	 */
	posEntMod[0] = 0x00;
	switch (transaction->cIsoMsgType) {
	case isoEmvFinancial:
	case isoEmvVerify:
	case isoEmvReversal:
		//posEntMod[1] = 0x71;
		
		switch (transaction_kahroba_getPinRequirement(transaction)) {
		case true:
			posEntMod[1] = 0x71;
			break;
		case false:
			posEntMod[1] = 0x72;
			break;
		}
		break;
	default:
		posEntMod[1] = 0x21;
		break;
	}

	ret = iso8583Message_append(req, posEntMod, _LEN_ENT_MODE);
	CHECK(ret >= 0, lblKO);





#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_ENT_MODE / 2; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Pos Entry Mode[", i, "]: ", posEntMod[i], ", ");
	}
#endif




	return 0;
lblKO:
	return -1;
}
static int reqNii(Iso8583Message *req) {
	int ret;
	unsigned char nii[(_LEN_NII / 2) + 1] = {0};
	
	VERIFY(req);
	// BUGGY: NII defaulted to "3300"
	/*
	strcpy(tpdutmp, "3300");
	dec2num(&num, tpdutmp, _LEN_NII);
	num2hex(tpdutmp, num, _LEN_NII);
	hex2bin(nii, tpdutmp, _LEN_NII/2);
	*/
	

	if (m_trn == isoQRGenerate
		||
		m_trn == isoQRLastInquiry
		||
		m_trn == isoQR10LastInquiry
		||
		m_trn == isoFuelStationInquiryTheLast10Transactions
		||
		m_trn == isoOilInq
		||
		m_trn == isoOilBalance
		||
		m_trn == isoOilEstelam
		||
		m_trn == isoOilSale
		||
		m_trn == isoGasSale
		||
		m_trn == isoGasMenu
		||
		(m_trn == isoSale && terminalConfig_getSpecialTpduStatus() == true)
		||
		((m_trn == isoVerify || m_trn == isoReversal) && (terminalConfig_getSpecialTpduStatus() == true))
		||
		m_trn == isoIsacoInquiry
		||
		m_trn == isoIsacoFinancial
		||
		m_trn == isoIsacoVerify
		||
		m_trn == isoFuelFinancial
		||
		m_trn == isoFuelVerify
		||
		m_trn == isoKishLoverFirstMarketFinancial
		||
		m_trn == isoKishLoverFirstMarketVerify
		||
		m_trn == isoKishLoverFirstMarketReversal
		||
		m_trn == isoKishLoverSecondMarketInquiery
		||
		m_trn == isoKishLoverSecondMarketFinancial
		||
		m_trn == isoKishLoverSecondMarketVerify
		||
		m_trn == isoKishLoverSecondMarketReversal
		) {

		nii[0] = terminalConfig.transactionSetting.tpdu.vas[1];
		nii[1] = terminalConfig.transactionSetting.tpdu.vas[2];
	}
	else if (m_trn == isoNormalCharge || m_trn == isoVerifyCharge || m_trn == isoReversalCharge) {
		nii[0] = terminalConfig.transactionSetting.tpdu.charge[1];
		nii[1] = terminalConfig.transactionSetting.tpdu.charge[2];
	}
	else if (m_trn == isoDirectCharge) {
		nii[0] = terminalConfig.transactionSetting.tpdu.topup[1];
		nii[1] = terminalConfig.transactionSetting.tpdu.topup[2];
	}
	else if (m_trn == isoManagement) {
		nii[0] = m_managementCenter.tpdu[1];
		nii[1] = m_managementCenter.tpdu[2];
	}
	else if (m_trn == isoBillPayment || m_trn == isoBillPaymentInq) {
		nii[0] = terminalConfig.transactionSetting.tpdu.billPayment[1];
		nii[1] = terminalConfig.transactionSetting.tpdu.billPayment[2];
	}
	else {//for isoSubsidy		
		nii[0] = terminalConfig.transactionSetting.tpdu.saleAndBalance[1];
		nii[1] = terminalConfig.transactionSetting.tpdu.saleAndBalance[2];
	}
	ret = iso8583Message_append(req, nii, (_LEN_NII / 2));
	CHECK(ret >= 0, lblKO);
	


#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_NII / 2; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Nni[", i, "]: ", nii[i], ", ");
	}
#endif
	return 0;

lblKO:
	return -1;
}
static int reqConditionCode(Iso8583Message *req, Transaction* thisTransaction) {
	int ret;
	byte cndCode[1 + 1];
	
	VERIFY(req);
	//cndCode[0] = 0x00;// pos condition code is always 0
	switch (thisTransaction->cIsoMsgType) {
	case isoEmvVerify:
		cndCode[0] = 0x06;
		break;
	default:
		cndCode[0] = 0x00;// pos condition code is always 0
		break;
	}
	
	ret = iso8583Message_append(req, cndCode, 1);
	CHECK(ret >= 0, lblKO);


#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < 1; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request ConditionCode[", i, "]: ", cndCode[i], ", ");
	}
#endif


	return 0;
lblKO:
	return -1;
}
static int reqTrack2(Iso8583Message* req, const Transaction* transaction) {
	int ret;
	int lenAsc;
	unsigned char len;
	char trk2[(_LEN_TRACK2 + 1) + 1] = { 0 };
	unsigned char trk2bin[_LEN_TRACK2] = { 0 };
	char* ptr = NULL;
	int lenTrk2bin = 0;

	VERIFY(req);

	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, "reqTrack2() 1, ", "transaction->track2: %s", transaction->track2);



	if (strlen(transaction->track2) <= 16 && (m_trn == isoBillPaymentInq/* || m_trn == isoOilInq*/)) {
		strcpy(trk2, "6219861021588636=20101002330771772454");
	}
	else if (transaction->cIsoMsgType == isoEmvFinancial || transaction->cIsoMsgType == isoEmvVerify || transaction->cIsoMsgType == isoEmvReversal) {
		strncpy(trk2, transaction->track2, _LEN_TRACK2);
	}
	else {
		strcpy(trk2, transaction->track2);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, "reqTrack2() 2, ", "trk2: %s", trk2);
	lenAsc = strlen(trk2);
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, "reqTrack2() 3, ", "lenAsc: %d", lenAsc);
	fmtPad(trk2, lenAsc + lenAsc % 2, '0');
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, "reqTrack2() 4, ", "trk2: %s", trk2);

	switch (transaction->cIsoMsgType) {
	case isoEmvFinancial:
	case isoEmvVerify:
	case isoEmvReversal:
		//ptr = strchr(trk2, 'D');
		break;
	default:
		ptr = strchr(trk2, '=');
		*ptr = 'D';
		break;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, "reqTrack2() 5, ", "trk2: %s", trk2);
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, "reqTrack2() 6, ", "lenAsc / 2 + lenAsc % 2: %d", lenAsc / 2 + lenAsc % 2);
	memset(trk2bin, 0, _LEN_TRACK2);
	lenTrk2bin = hex2bin(trk2bin, trk2, lenAsc / 2 + lenAsc % 2);
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, "reqTrack2() 7, ", "trk2bin: %s", trk2bin);
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, "reqTrack2() 7, ", "lenTrk2bin: %d", lenTrk2bin);
	CHECK(lenTrk2bin > 0, lblKO);



	ret = num2bcd(&len, lenAsc, 1);
	CHECK(ret > 0, lblKO);
	ret = iso8583Message_append(req, &len, 1);
	CHECK(ret >= 0, lblKO);
	ret = iso8583Message_append(req, trk2bin, lenTrk2bin);
	CHECK(ret >= 0, lblKO);
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_TRACK2; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Track2[", i, "]: ", trk2bin[i], ", ");
	}
#endif 
	return 0;
lblKO:
	return -1;
}
static int reqRetRefNum(Iso8583Message *req, const char *sRRN) {
	int ret;
	char rrn[_LEN_RRN + 1];

	VERIFY(req);
	//BUGGY:
	strcpy(rrn, sRRN);


	memset(thisSendingTransactionUniqueData.referenceNumber, 0, sizeof(thisSendingTransactionUniqueData.referenceNumber));
	memcpy(thisSendingTransactionUniqueData.referenceNumber, sRRN, MAXIMUM_NUMBER_OF_REFERENCE_NUMBER);

	//DEBUG(rrn);
	ret = iso8583Message_append(req, (byte*)rrn, _LEN_RRN);
	CHECK(ret >= 0, lblKO);




#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_RRN; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request rrn[", i, "]: ", rrn[i], ", ");
	}
#endif 




	return 0;
lblKO:
	return -1;
}
static int reqAutIdRes(Iso8583Message *req, const char *sAuthRefNo) {
	int ret;
	char autIdRes[_LEN_AUTHID_RES + 1];
	
	VERIFY(req);
	
	//BUGGY
	strcpy(autIdRes, sAuthRefNo);
	
	ret = iso8583Message_append(req, (byte*)autIdRes, _LEN_AUTHID_RES);
	CHECK(ret >= 0, lblKO);




#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_AUTHID_RES; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request authIdRes[", i, "]: ", autIdRes[i], ", ");
	}
#endif 


	return 0;
lblKO:
	return -1;
}
static int reqResCde(Iso8583Message *req) {
	int ret;
	byte resCde[_LEN_RESCDE + 1];
	
	VERIFY(req);

	//BUGGY: ResCde defaulted to 00
	memset(resCde, 0, _LEN_RESCDE + 1);
	
	ret = iso8583Message_append(req, resCde, _LEN_RESCDE);
	CHECK(ret >= 0, lblKO);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_RESCDE; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request authIdRes[", i, "]: ", resCde[i], ", ");
	}
#endif 





	return 0;
lblKO:
	return -1;
}
static int reqTerminalID(Iso8583Message *req, char *termID) {
	int ret;
	char terminalID[_LEN_TERMINALID + 1];

	VERIFY(req);

	memset(terminalID, 0, _LEN_TERMINALID + 1);

	//BUGGY: 
	//sprintf(terminalID, "%u", terminalConfig.TerminalID);
	if (m_trn == isoNormalCharge || m_trn == isoVerifyCharge || m_trn == isoReversalCharge|| m_trn == isoDirectCharge) {
		strcpy(terminalID, terminalConfig_getChargeTerminalId());
	}
	else if (m_trn == isoManagement) {
		strcpy(terminalID, "10000001");
	}
	else if (
		m_trn == isoVerify || m_trn == isoReversal
		||
		m_trn == isoKishLoverFirstMarketVerify || m_trn == isoKishLoverFirstMarketReversal
		||
		m_trn == isoKishLoverSecondMarketVerify || m_trn == isoKishLoverSecondMarketReversal
		) {
		//strcpy(terminalID, termID);//danger
		if (_CharityIndex > 0 && _CharityParentIndex > 0) {
			strcpy(terminalID, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szTerminalID);
		}
		else {
			//DEBUG("here2");
			if (terminalConfig.reserved[9] == 0x01) {
				//DEBUG("here1");
				//DEBUGDWORD(terminalConfig.reserved[8]);
				//DEBUGDWORD(terminalConfig.reserved[7]);
				strcpy(terminalID, projectOfCharity[(terminalConfig.reserved[8]) - 1].c[(terminalConfig.reserved[7]) - 1].szTerminalID);
			}
			else
				strcpy(terminalID, termID);
		}
	}
	else {
		if (_CharityIndex > 0 && _CharityParentIndex > 0) {
			strcpy(terminalID, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szTerminalID);
		}
		else {
			strcpy(terminalID, termID);
		}
	}






	//DEBUG(terminalID);

	//memset(thisSendingTransactionUniqueData.terminalId, 0, sizeof(terminalID));
	//memset(thisSendingTransactionUniqueData.terminalId, terminalID, MAXIMUM_NUMBER_OF_TERMINAL_ID);
	strcpy(thisSendingTransactionUniqueData.terminalId, terminalID);


	fmtPad(terminalID, _LEN_TERMINALID, ' ');
	ret = iso8583Message_append(req, (unsigned char *)terminalID, _LEN_TERMINALID);
	CHECK(ret >= 0, lblKO);





#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_TERMINALID; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request TerminalId[", i, "]: ", terminalID[i], ", ");
	}
#endif
	return 0;
lblKO:
	return -1;
}
static int reqMerchantID(Iso8583Message *req, char *reqMerchantID) {
	int ret;
	char merchantID[_LEN_MERCHANTID + 1];

	VERIFY(req);

	memset(merchantID, 0, _LEN_MERCHANTID + 1);

	//BUGGY:
	//sprintf(merchantID, "%u", terminalConfig.MerchantID);
	if (m_trn == isoNormalCharge || m_trn == isoVerifyCharge || m_trn == isoReversalCharge || m_trn == isoDirectCharge) {
		strcpy(merchantID, terminalConfig_getChargeMerchantId());
	}
	else if (m_trn == isoManagement) {
		strcpy(merchantID, "000000000000000");
	}
	else if (m_trn == isoVerify || m_trn == isoReversal
		||
		m_trn == isoKishLoverFirstMarketVerify || m_trn == isoKishLoverFirstMarketReversal
		||
		m_trn == isoKishLoverSecondMarketVerify || m_trn == isoKishLoverSecondMarketReversal
		) {
		//strcpy(merchantID, reqMerchantID);//danger
		if (_CharityIndex > 0 && _CharityParentIndex > 0) {
			strcpy(merchantID, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szMerchantID);
		}
		else {
			if (terminalConfig.reserved[9] == 0x01) {
				strcpy(merchantID, projectOfCharity[(terminalConfig.reserved[8]) - 1].c[(terminalConfig.reserved[7]) - 1].szMerchantID);
			}
			else {
				strcpy(merchantID, reqMerchantID); //990508MM
			}
		}
	}
	else {
		if (_CharityIndex > 0 && _CharityParentIndex > 0) {
			strcpy(merchantID, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szMerchantID);
		}
		else {
			strcpy(merchantID, reqMerchantID); //990508MM
		}
	}
	//DEBUG(merchantID);

	fmtPad(merchantID, _LEN_MERCHANTID, ' ');
	ret = iso8583Message_append(req, (unsigned char *)merchantID, _LEN_MERCHANTID);
	CHECK(ret >= 0, lblKO);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_MERCHANTID; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request MerchantId[", i, "]: ", merchantID[i], ", ");
	}
#endif 



	return 0;
lblKO:
	return -1;
}
static int reqField44(Iso8583Message* req, Transaction* thisTransaction) {
//	char field44[_LEN_FIELD44 + 1] = { 0 };
//	
//
//	unsigned char len;
//	int ret = num2bcd(&len, _LEN_FIELD44, 1);
//	CHECK(ret > 0, lblKO);
//
//	ret = iso8583Message_append(req, &len, 1);
//	CHECK(ret >= 0, lblKO);
//	
//	memcpy(field44, "\x30\x30", strlen("\x30\x30"));
//	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__,__func__, __LINE__, "reqField44() ", "field44: %s", field44);
//
//	ret = iso8583Message_append(req, (unsigned char*)field44, _LEN_FIELD44);
//	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__,__func__, __LINE__, NULL, "ret: %d", ret);
//	CHECK(ret >= 0, lblKO);
//	
//#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
//	communicationPort_usb_string_send("Rquest reqField44: ", reqField44, ", ");
//#endif
//	return 0;
//lblKO:
//	return -1;

	char field44[_LEN_FIELD44 + 1] = { 0 };
	unsigned char len;
	int ret = num2bcd(&len, _LEN_FIELD44, 1);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, &len, 1);
	CHECK(ret >= 0, lblKO);

	memcpy(field44, "\x30\x30", strlen("\x30\x30"));
	//char temp[2 + 1] = { 0 };
	//strcpy(temp, "00");
	//bin2hex(field44, temp, 2);
	//debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__,__func__, __LINE__, "reqField44() ", "field44: %s", field44);

	ret = iso8583Message_append(req, (unsigned char*)field44, _LEN_FIELD44);
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
	CHECK(ret >= 0, lblKO);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	communicationPort_usb_string_send("Rquest reqField44: ", reqField44, ", ");
#endif
	return 0;
lblKO:
	return -1;
}
static int reqPinBlk(Iso8583Message *req, const char *sPIN) {
	int ret;
	byte pinBlk[_LEN_PINBLK + 1]/*, pinReq*/;//the commented part are for pin check

	VERIFY(req);

	memset(pinBlk, 0, _LEN_PINBLK + 1);

	// BUGGY 
	//9E C8 17 FA 6A D5 4E C5
	ret = hex2bin(pinBlk, sPIN, _LEN_PINBLK);
	CHECK(ret >= 0, lblKO);


	ret = iso8583Message_append(req, pinBlk, _LEN_PINBLK);
	CHECK(ret >= 0, lblKO);





#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_PINBLK; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request PinBlock[", i, "]: ", pinBlk[i], ", ");
	}
#endif 





	return 0;
lblKO:
	return -1;
}
static int reqInvoiceNumber_beforeEmv(Iso8583Message* req, const Transaction* transaction) {
	int ret;
	byte len[_LEN_LLLVAR + 1];
	byte invNum[_LEN_INVNUM + 1];

	VERIFY(req);

	memset(invNum, 0, _LEN_INVNUM + 1);

	// BUGGY: INVNum defaulted to 1234
	strcpy((char*)invNum, "1234");

	fmtPad((char*)invNum, -_LEN_INVNUM, 0x30);
	ret = num2bcd(len, _LEN_INVNUM, _LEN_LLLVAR);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, len + 1, _LEN_LLLVAR - 1);
	CHECK(ret >= 0, lblKO);

	ret = iso8583Message_append(req, "000001", _LEN_INVNUM);
	CHECK(ret >= 0, lblKO);







#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		debugCharacterArrayElementAsHexaDecimalOnComUsbPort("Request Length[", i, "]: ", len[i], ", ");
	}
	for (i = 0; i < _LEN_INVNUM; i++) {
		debugCharacterArrayElementAsHexaDecimalOnComUsbPort("Request Invoice Number[", i, "]: ", invNum[i], ", ");
	}
#endif






	return 0;
lblKO:
	return -1;
}
static int reqInvoiceNumber(Iso8583Message* iso8583Message, const Transaction* transaction) {
	int ret;
	unsigned char len[_LEN_LLLVAR + 1];
	unsigned char invNum[_LEN_INVNUM + 1];

	VERIFY(iso8583Message);

	memset(len, 0, sizeof(len));
	memset(invNum, 0, sizeof(invNum));

	
	switch (transaction->cIsoMsgType) {
	case isoEmvFinancial:
	{
		sprintf(invNum, "%d", transaction->traceNumber);
		fmtPad((char*)invNum, -_LEN_INVNUM, 0x30);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
		communicationPort_usb_string_send("invNum: ", invNum, ",");
#endif

		ret = num2bcd(len, _LEN_INVNUM, _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(iso8583Message, len + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);		
		ret = iso8583Message_append(iso8583Message, invNum, _LEN_INVNUM);
		CHECK(ret >= 0, lblKO);
	}
	break;
	default:
	{
		//// BUGGY: INVNum defaulted to 1234
		//strcpy((char*)invNum, "1234");

		//fmtPad((char*)invNum, -_LEN_INVNUM, 0x30);
		//ret = num2bcd(len, _LEN_INVNUM, _LEN_LLLVAR);
		//CHECK(ret > 0, lblKO);
		//ret = iso8583Message_append(iso8583Message, len + 1, _LEN_LLLVAR - 1);
		//CHECK(ret >= 0, lblKO);
		//ret = iso8583Message_append(iso8583Message, "000001", _LEN_INVNUM);
		//CHECK(ret >= 0, lblKO);
		int ret;
		byte len[_LEN_LLLVAR + 1];
		byte invNum[_LEN_INVNUM + 1];

		VERIFY(iso8583Message);

		memset(invNum, 0, _LEN_INVNUM + 1);

		// BUGGY: INVNum defaulted to 1234
		strcpy((char*)invNum, "1234");

		fmtPad((char*)invNum, -_LEN_INVNUM, 0x30);
		ret = num2bcd(len, _LEN_INVNUM, _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(iso8583Message, len + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(iso8583Message, "000001", _LEN_INVNUM);
		CHECK(ret >= 0, lblKO);
	}
	break;
	}
	

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
	}
	for (i = 0; i < _LEN_INVNUM; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Invoice Number[", i, "]: ", invNum[i], ", ");
	}
#endif
	return 0;

lblKO:
	return -1;
}
static int reqPriData46(Iso8583Message* req, int amt, const char* szSaleID, char* szF46 ,  Transaction* pti) {
	
	int ret;
	unsigned char len[_LEN_LLLVAR + 1];
	char tmp[128 + 1] = { 0 };

	if (m_trn == isoVerify  || m_trn == isoReversal) {
		memset(tmp, 0, sizeof(tmp));
		strcpy(tmp, szF46);
	} else if (m_trn == isoSale || m_trn == isoOilSale || m_trn == isoGasSale) {
		int i;
		int uAll = 0;
		int amts[9];

		memset(tmp, 0, sizeof(tmp));

		if (strlen(szF46) > 0) {//Tashim //v2.2.30-PF990622
			strcpy(tmp, szF46);
		}
		else {
			_nMerchantAmt = (int)(((double)terminalConfig.sharings[_discountIndex - 1].uMerDiscount / 10000) * _nOriginalAmount);
			//DEBUG_RS232("After calculating ...\n");
			//DEBUG_INTEGER_RS232("uMerDiscount: ", terminalConfig.sharings[_discountIndex - 1].uMerDiscount);
			//DEBUG_INTEGER_RS232("_nOriginalAmount: ", _nOriginalAmount);

			while (terminalConfig.sharings[_discountIndex - 1].uMerDisPart[uAll] > 0 && uAll < 9)
				uAll++;

			memset(amts, 0, 9 * sizeof(int));
			if (uAll > 0) {
				amts[uAll - 1] = _nMerchantAmt;
				//DEBUG_RS232("Before For Loop ...");
				for (i = 0; i < uAll - 1; i++) {
					amts[i] = (int)(((double)terminalConfig.sharings[_discountIndex - 1].uMerDisPart[i] / 10000) * _nMerchantAmt);
					amts[uAll - 1] -= amts[i];
					//DEBUG_INTEGER_RS232("for i: ", i);
					//DEBUG_INTEGER_RS232("amts: ", amts);
				}
				//DEBUG_RS232("After For Loop ...");
			}
			else {
				_nMerchantAmt = 0;
			}

			if (terminalConfig.sharings[_discountIndex - 1].ubWSaleID) {
				sprintf(tmp, "%s|id1=%s|%d|%d|", terminalConfig.sharings[_discountIndex - 1].organizationCode, szSaleID, uAll + 1, amt - _nMerchantAmt);
			}
			else {
				sprintf(tmp, "%s|id1=0|%d|%d|", terminalConfig.sharings[_discountIndex - 1].organizationCode, uAll + 1, amt - _nMerchantAmt);
				//DEBUG_INTEGER_RS232("amt: ", amt);
				//DEBUG_INTEGER_RS232("_nMerchantAmt: ", _nMerchantAmt);
				//DEBUG_INTEGER_RS232("tmp: ", tmp);
			}
			for (i = 0; i < uAll; i++) {
				char szTemp[13];
				sprintf(szTemp, "%d", amts[i]);
				strcat(tmp, szTemp);
				if (i < uAll - 1)
					strcat(tmp, "|");
			}

			strcpy(szF46, tmp);
		}
	}
	/*else if (m_trn == isoParmissSale) 
	{
		char tmp[128]={0};
		int ret;
		byte len[_LEN_LLLVAR + 1];

		sprintf(tmp, "%s|%s|%s", pti->FactorNo, pti->CustomerId ,pti->UserId);
		strcpy(szF46, tmp);

		ret = num2bcd(len, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(req, len + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(req, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);
	}*/

	ret = num2bcd(len, strlen(tmp), _LEN_LLLVAR);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, len + 1, _LEN_LLLVAR - 1);
	CHECK(ret >= 0, lblKO);

	ret = iso8583Message_append(req, (byte*)tmp, strlen(tmp));
	CHECK(ret >= 0, lblKO);




#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request len[", i, "]: ", len[i], ", ");
	}

	for (i = 0; i < 128; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field46[", i, "]: ", tmp[i], ", ");
	}
#endif



	return 0;

lblKO:
	return -1;
}
static int reqPriData48_1(Iso8583Message* req,  Transaction* pti) {
	int ret;
	byte lenAd[_LEN_LLLVAR + 1];
	byte dAd[256];
	Iso8583Message bAd;
	char tmp[_LEN_CHARGE + 1];
	char categoryID[_LEN_CHARGE + 1];
	char stm[_LEN_CHARGE + 1];
	VERIFY(req);

	iso8583Message_initialize(&bAd, dAd, 256);
	//=========================================================================================================
	if (pti->cIsoMsgType == isoQRGenerate) {
		char _tmp[17];

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "2|");
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, Tran_QR_Info->QR_MobileNumber1);
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "|");
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, Tran_QR_Info->QR_MobileNumber2);
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "|");
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, Tran_QR_Info->QR_InvoiceNumber);
		ret = fmtPad(_tmp, -16, '0');
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoQRLastInquiry) {
		char _tmp[17];

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "1|");
		ret = iso8583Message_append(&bAd, (byte *)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, Tran_QR_Info->QR_InvoiceNumber);
		ret = fmtPad(_tmp, -16, '0');
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoQR10LastInquiry) {
		char _tmp[3];
		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "2|");
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoFuelStationInquiryTheLast10Transactions) {
		char _tmp[16+1];
		int nozzleNumberValue = atoi(fuelStation->nozzleNumber);
		
		memset(_tmp, 0, sizeof(_tmp));

		ret = iso8583Message_append(&bAd, (byte *)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
		
		memset(_tmp, 0, sizeof(_tmp));
		sprintf(_tmp, "%d", nozzleNumberValue);
		
		ret = iso8583Message_append(&bAd, (byte *)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoDirectCharge) {
		memset(tmp, 0, _LEN_CHARGE + 1);
		strcpy(tmp, pti->saleId);

		DEBUG(pti->saleId);

		ret = iso8583Message_append(&bAd, (byte *)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoOilInq ||
		pti->cIsoMsgType == isoOilSale ||
		pti->cIsoMsgType == isoGasSale ||
		pti->cIsoMsgType == isoOilBalance ||
		pti->cIsoMsgType == isoOilEstelam) {
		char _tmp[128] = { 0 };
		static char KH50_Buff[128] = { 0 };
		char szTemp[50] = { 0 };
		char szOilRrn[13] = { 0 };

		if (pti->cIsoMsgType == isoGasSale) {
			strcpy(szOilRrn, Tran_Gas_Info->szOilRrn);
		}
		else {
			strcpy(szOilRrn, Tran_Oil_Info->szOilRrn);
		}
		ret = fmtPad(szOilRrn, -12, '0');

		if (pti->cIsoMsgType == isoOilInq || pti->cIsoMsgType == isoOilSale) {
			sprintf(szTemp, "%d|%s|%s", Tran_Oil_Info->oilType, Tran_Oil_Info->nOil, szOilRrn);
		}
		else if (pti->cIsoMsgType == isoGasSale)		{
			if (Tran_Gas_Info->nGasSaleType == 1){//silandri
				sprintf(szTemp, "C|%d|%s|%d|%s|%d|%d|%s", Tran_Gas_Info->nGasSlandrKG, Tran_Gas_Info->nGasSlandrAmount, Tran_Gas_Info->nGasSlandrId, Tran_Gas_Info->nOil,
					Tran_Gas_Info->oilType, Tran_Gas_Info->nGas_Movaze_Id, szOilRrn);
			}
			else if (Tran_Gas_Info->nGasSaleType == 2){//balki
				sprintf(szTemp, "B|%s|%d|%d|%s", Tran_Gas_Info->nOil, Tran_Gas_Info->nGas_Movaze_Id, Tran_Gas_Info->oilType, szOilRrn);
			}
		}
		else if (pti->cIsoMsgType == isoOilBalance) {
			sprintf(szTemp, "%d|0|%s", Tran_Oil_Info->oilType, szOilRrn);
		}
		else if (pti->cIsoMsgType == isoOilEstelam) {
			sprintf(szTemp, "%d|%s", Tran_Oil_Info->oilType, szOilRrn);
		}

		memset(KH50_Buff, 0, sizeof(KH50_Buff));
		sprintf(KH50_Buff, "KH50%02d%s", strlen(szTemp), szTemp);
		strcpy(_tmp, KH50_Buff);

		DEBUG("OilReqF48");
		DEBUG(_tmp);

		ret = iso8583Message_append(&bAd, (unsigned char *)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoIsacoInquiry) {
		char temporary[2 + 1];
		memset(temporary, 0, sizeof(temporary));
		strcpy(temporary, "01");
		ret = iso8583Message_append(&bAd, (byte *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);

	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoIsacoFinancial) {
		char temporary[50 + 1];
		memset(temporary, 0, sizeof(temporary));
		{
			char* output[50 + 1];
			memset(&output[0], 0, 50 + 1);
			utility_parseStringByCharacter(pti->field48, "|", output);
			strcpy(temporary, output[0]);
			strcat(temporary, "|");//strcat(temporary, "/");
			strcat(temporary, output[1]);
		}


		ret = iso8583Message_append(&bAd, (byte *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);

	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoIsacoVerify) {
		char temporary[50 + 1];
		memset(temporary, 0, sizeof(temporary));

		strcpy(temporary + 0, pti->isaco.factorNumber);
		strcpy(temporary + strlen(pti->isaco.factorNumber), "|");
		strcpy(temporary + strlen(pti->isaco.factorNumber) + strlen("|"), pti->isaco.serviceCode);
		temporary[strlen(pti->isaco.factorNumber) + strlen("|") + strlen(pti->isaco.serviceCode)] = '\0';

		ret = iso8583Message_append(&bAd, (byte *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoFuelFinancial) {
		char temporary[256 + 1];
		memset(temporary, 0, sizeof(temporary));
		//---------------------------------------
		strcpy(temporary, pti->field48);
		//---------------------------------------
		strcat(temporary, "|");
		//---------------------------------------
		strcat(temporary, "21");
		//---------------------------------------
		strcat(temporary, "|");
		//---------------------------------------
		strcat(temporary, pti->terminalId);
		//---------------------------------------
		{
			char dateTimeString[2 + 2 + 2 + 2 + 2 + 1];
			memset(&dateTimeString[0], 0, sizeof(dateTimeString));
			sprintf(dateTimeString, "%02d%02d%02d%02d%02d", (int)pti->gregorianDateTime.month, (int)pti->gregorianDateTime.day, (int)pti->gregorianDateTime.hour, (int)pti->gregorianDateTime.minutes, (int)pti->gregorianDateTime.seconds);
			strcat(temporary, dateTimeString);
		}
		//---------------------------------------
		strcat(temporary, "|");
		//---------------------------------------
		strcat(temporary, "0");
		//---------------------------------------
		strcat(temporary, "|");
		//---------------------------------------
		strcat(temporary, "pos");
		//---------------------------------------
		ret = iso8583Message_append(&bAd, (unsigned char *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);

		memset(pti->field48, NULL, sizeof(pti->field48));
		strcpy(pti->field48, temporary);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoFuelVerify) {
		char temporary[256 + 1];
		memset(temporary, 0, sizeof(temporary));
		//---------------------------------------
		strcpy(temporary, pti->field48);
		//---------------------------------------
		ret = iso8583Message_append(&bAd, (unsigned char *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType == isoTermeCardInquiry || pti->cIsoMsgType == isoTermeCardFinancial) {
		char temporary[256 + 1];
		memset(temporary, 0, sizeof(temporary));
		//---------------------------------------
		sprintf(temporary,
			"%s%d%d%d%d%d%d",
			pti->terminalId,
			pti->solarDateTime.year,
			pti->solarDateTime.month,
			pti->solarDateTime.day, 
			pti->solarDateTime.hour,
			pti->solarDateTime.minutes,
			pti->solarDateTime.seconds);
		//---------------------------------------
		ret = iso8583Message_append(&bAd, (unsigned char *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	//=========================================================================================================
	if (pti->cIsoMsgType != isoQRGenerate &&
		pti->cIsoMsgType != isoQRLastInquiry &&
		pti->cIsoMsgType != isoQR10LastInquiry &&
		pti->cIsoMsgType != isoFuelStationInquiryTheLast10Transactions &&
		pti->cIsoMsgType != isoDirectCharge &&
		pti->cIsoMsgType != isoOilInq &&
		pti->cIsoMsgType != isoOilSale &&
		pti->cIsoMsgType != isoGasSale &&
		pti->cIsoMsgType != isoOilBalance &&
		pti->cIsoMsgType != isoOilEstelam &&
		pti->cIsoMsgType != isoIsacoInquiry &&
		pti->cIsoMsgType != isoIsacoFinancial &&
		pti->cIsoMsgType != isoIsacoVerify &&
		pti->cIsoMsgType != isoFuelFinancial &&
		pti->cIsoMsgType != isoFuelVerify &&
		pti->cIsoMsgType != isoTermeCardInquiry &&
		pti->cIsoMsgType != isoTermeCardFinancial
		) {
		strcpy(stm, "                AT");

		ret = iso8583Message_append(&bAd, (byte*)stm, strlen(stm));
		CHECK(ret >= 0, lblKO);

		memset(tmp, 0, _LEN_CHARGE + 1);
		memset(categoryID, 0, _LEN_CHARGE + 1);

		// BUGGY:
		if (pti->OperatorType == OPERATOR_MCI) {
			strcpy(tmp, "919");
			if (strcmp(pti->amount, "000000010000") == 0) {
				strcpy(categoryID, "5");
			}
			else if (strcmp(pti->amount, "000000020000") == 0) {
				strcpy(categoryID, "4");
			}
			else if (strcmp(pti->amount, "000000050000") == 0) {
				strcpy(categoryID, "2");
			}
			else if (strcmp(pti->amount, "000000100000") == 0) {
				strcpy(categoryID, "1");
			}
			else if (strcmp(pti->amount, "000000200000") == 0) {
				strcpy(categoryID, "3");
			}
			else if (strcmp(pti->amount, "000000500000") == 0) {
				strcpy(categoryID, "6");
			}
			else if (strcmp(pti->amount, "000001000000") == 0) {
				strcpy(categoryID, "7");
			}
		}
		else if (pti->OperatorType == OPERATOR_MTN) {
			strcpy(tmp, "935");
			if (strcmp(pti->amount, "000000010000") == 0) {
				strcpy(categoryID, "4");
			}
			else if (strcmp(pti->amount, "000000020000") == 0) {
				strcpy(categoryID, "3");
			}
			else if (strcmp(pti->amount, "000000050000") == 0) {
				strcpy(categoryID, "1");
			}
			else if (strcmp(pti->amount, "000000100000") == 0) {
				strcpy(categoryID, "2");
			}
			else if (strcmp(pti->amount, "000000200000") == 0) {
				strcpy(categoryID, "7");
			}
			else if (strcmp(pti->amount, "000000500000") == 0) {
				strcpy(categoryID, "6");
			}
			else if (strcmp(pti->amount, "000001000000") == 0) {
				strcpy(categoryID, "9");
			}
		}
		else {
			strcpy(tmp, "920");
			if (strcmp(pti->amount, "000000010000") == 0) {
				strcpy(categoryID, "1");
			}
			else if (strcmp(pti->amount, "000000020000") == 0) {
				strcpy(categoryID, "2");
			}
			else if (strcmp(pti->amount, "000000050000") == 0) {
				strcpy(categoryID, "5");
			}
			else if (strcmp(pti->amount, "000000100000") == 0) {
				strcpy(categoryID, "6");
			}
			else if (strcmp(pti->amount, "000000200000") == 0) {
				strcpy(categoryID, "7");
			}
			else if (strcmp(pti->amount, "000000500000") == 0) {
				strcpy(categoryID, "8");
			}
		}

		ret = fmtPad(tmp, -13, '0');
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(&bAd, (byte*)tmp, 13);
		CHECK(ret >= 0, lblKO);

		ret = fmtPad(categoryID, -13, '0');
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(&bAd, (byte *)categoryID, 13);
		CHECK(ret >= 0, lblKO);

		strcpy(stm, " 01");
		ret = iso8583Message_append(&bAd, (byte *)stm, strlen(stm));
		CHECK(ret >= 0, lblKO);
	}
	//=====================================================================================================================


	//=====================================================================================================================
	ret = num2bcd(lenAd, iso8583Message_getCurrentPosition(&bAd), _LEN_LLLVAR);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, lenAd + 1, _LEN_LLLVAR - 1);
	CHECK(ret >= 0, lblKO);

	ret = iso8583Message_append(req, dAd, iso8583Message_getCurrentPosition(&bAd));
	CHECK(ret >= 0, lblKO);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", lenAd[i], ", ");
	}
	for (i = 0; i < sizeof(dAd); i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field48[", i, "]: ", dAd[i], ", ");
	}
	communicationPort_usb_string_send("Request Field48: ", bAd.data, ", ");
#endif
	return 0;
	//=====================================================================================================================
lblKO:
	return -1;
}
static int setDefaultField48(char* outputString, Transaction* thisTransaction) {
	if (outputString == NULL)
		return -1;
	if (thisTransaction == NULL)
		return -2;
	char dateTimeInFormatMMDDHHMMSS[_LEN_DATETIME + 1] = { 0 };
	sprintf(dateTimeInFormatMMDDHHMMSS,
		"%02d%02d%02d%02d%02d",
		(int)thisTransaction->gregorianDateTime.month,
		(int)thisTransaction->gregorianDateTime.day,
		(int)thisTransaction->gregorianDateTime.hour,
		(int)thisTransaction->gregorianDateTime.minutes,
		(int)thisTransaction->gregorianDateTime.seconds);



	char serial[32 + 1] = { 0 };
	getTrmSerNo(serial);





		sprintf(outputString, "%s%s|%s|%s|1",
			thisTransaction->terminalId,
			dateTimeInFormatMMDDHHMMSS,
			serial,
			Transaction_isFuel(thisTransaction) ? VERSION_FUEL : VERSION_GENERAL);


	return 0;

}
static int reqPriData48(Iso8583Message* req, Transaction* pti) {
	int ret;
	byte lenAd[_LEN_LLLVAR + 1];
	byte dAd[256];
	Iso8583Message bAd;
	char tmp[_LEN_CHARGE + 1];
	char categoryID[_LEN_CHARGE + 1];
	char stm[_LEN_CHARGE + 1];
	VERIFY(req);

	iso8583Message_initialize(&bAd, dAd, 256);
	//=========================================================================================================
	switch (pti->cIsoMsgType) {
	case isoQRGenerate:
	{
		char _tmp[17];

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "2|");
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, Tran_QR_Info->QR_MobileNumber1);
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "|");
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, Tran_QR_Info->QR_MobileNumber2);
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "|");
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, Tran_QR_Info->QR_InvoiceNumber);
		ret = fmtPad(_tmp, -16, '0');
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoQRLastInquiry:
	{
		char _tmp[17];

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "1|");
		ret = iso8583Message_append(&bAd, (byte *)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, Tran_QR_Info->QR_InvoiceNumber);
		ret = fmtPad(_tmp, -16, '0');
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoQR10LastInquiry:
	{
		char _tmp[3];
		memset(_tmp, 0, sizeof(_tmp));
		strcpy(_tmp, "2|");
		ret = iso8583Message_append(&bAd, (byte*)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoFuelStationInquiryTheLast10Transactions:
	{
		char _tmp[16 + 1];
		int nozzleNumberValue = atoi(fuelStation->nozzleNumber);

		memset(_tmp, 0, sizeof(_tmp));

		ret = iso8583Message_append(&bAd, (byte *)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);

		memset(_tmp, 0, sizeof(_tmp));
		sprintf(_tmp, "%d", nozzleNumberValue);

		ret = iso8583Message_append(&bAd, (byte *)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoDirectCharge:
	{
		memset(tmp, 0, _LEN_CHARGE + 1);
		strcpy(tmp, pti->saleId);
		ret = iso8583Message_append(&bAd, (unsigned char *)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoOilInq :
	case isoOilSale:
	case isoGasAmount:
	case isoGasSale:
	case isoOilBalance:
	case isoOilEstelam:
	{
		char _tmp[128] = { 0 };
		static char KH50_Buff[128] = { 0 };
		char szTemp[50] = { 0 };
		char szOilRrn[13] = { 0 };

		if (pti->cIsoMsgType == isoGasSale) {
			strcpy(szOilRrn, Tran_Gas_Info->szOilRrn);
		}
		//Added by Moslehi
		else if (pti->cIsoMsgType == isoGasAmount) {
			strcpy(szOilRrn, Tran_Gas_Info->szOilRrn);
		}
		//Added by Moslehi
		else {
			strcpy(szOilRrn, Tran_Oil_Info->szOilRrn);
		}
		ret = fmtPad(szOilRrn, -12, '0');

		if (pti->cIsoMsgType == isoOilInq || pti->cIsoMsgType == isoOilSale) {
			sprintf(szTemp, "%d|%s|%s", Tran_Oil_Info->oilType, Tran_Oil_Info->nOil, szOilRrn);
		}
		else if (pti->cIsoMsgType == isoGasSale) {
			if (Tran_Gas_Info->nGasSaleType == 1) {//silandri
				sprintf(szTemp, "C|%d|%s|%d|%s|%d|%d|%s", Tran_Gas_Info->nGasSlandrKG, Tran_Gas_Info->nGasSlandrAmount, Tran_Gas_Info->nGasSlandrId, Tran_Gas_Info->nOil,
					Tran_Gas_Info->oilType, Tran_Gas_Info->nGas_Movaze_Id, szOilRrn);
			}
			else if (Tran_Gas_Info->nGasSaleType == 2) {//balki
				sprintf(szTemp, "B|%s|%d|%d|%s", Tran_Gas_Info->nOil, Tran_Gas_Info->nGas_Movaze_Id, Tran_Gas_Info->oilType, szOilRrn);
			}
		}
		//Added by Moslehi
		else if (pti->cIsoMsgType == isoGasAmount) {
			if (Tran_Gas_Info->nGasSaleType == 1) {//silandri
				sprintf(szTemp, "C|%d|%s|%d|%s|%d|%d|%s", Tran_Gas_Info->nGasSlandrKG, Tran_Gas_Info->nGasSlandrAmount, Tran_Gas_Info->nGasSlandrId, Tran_Gas_Info->nOil,
					Tran_Gas_Info->oilType, Tran_Gas_Info->nGas_Movaze_Id, szOilRrn);
			}
			else if (Tran_Gas_Info->nGasSaleType == 2) {//balki
				sprintf(szTemp, "B|%s|%d|%d|%s", Tran_Gas_Info->nOil, Tran_Gas_Info->nGas_Movaze_Id, Tran_Gas_Info->oilType, szOilRrn);
			}
		}
		//Added by Moslehi
		else if (pti->cIsoMsgType == isoOilBalance) {
			sprintf(szTemp, "%d|0|%s", Tran_Oil_Info->oilType, szOilRrn);
		}
		else if (pti->cIsoMsgType == isoOilEstelam) {
			sprintf(szTemp, "%d|%s", Tran_Oil_Info->oilType, szOilRrn);
		}

		memset(KH50_Buff, 0, sizeof(KH50_Buff));
		sprintf(KH50_Buff, "KH50%02d%s", strlen(szTemp), szTemp);
		strcpy(_tmp, KH50_Buff);

		DEBUG("OilReqF48");
		DEBUG(_tmp);

		ret = iso8583Message_append(&bAd, (unsigned char *)_tmp, strlen(_tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoIsacoInquiry:
	{
		char temporary[2 + 1];
		memset(temporary, 0, sizeof(temporary));
		strcpy(temporary, "01");
		ret = iso8583Message_append(&bAd, (unsigned char *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoIsacoFinancial:
	{
		char temporary[50 + 1];
		memset(temporary, 0, sizeof(temporary));
		{
			char* output[50 + 1];
			memset(&output[0], 0, 50 + 1);
			utility_parseStringByCharacter(pti->field48, "|", output);
			strcpy(temporary, output[0]);
			strcat(temporary, "|");//strcat(temporary, "/");
			strcat(temporary, output[1]);
		}


		ret = iso8583Message_append(&bAd, (byte *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);

	}
	break;
	case isoIsacoVerify:
	{
		char temporary[50 + 1];
		memset(temporary, 0, sizeof(temporary));

		strcpy(temporary + 0, pti->isaco.factorNumber);
		strcpy(temporary + strlen(pti->isaco.factorNumber), "|");
		strcpy(temporary + strlen(pti->isaco.factorNumber) + strlen("|"), pti->isaco.serviceCode);
		temporary[strlen(pti->isaco.factorNumber) + strlen("|") + strlen(pti->isaco.serviceCode)] = '\0';

		ret = iso8583Message_append(&bAd, (byte *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoFuelFinancial:
	{
		char temporary[256 + 1];
		memset(temporary, 0, sizeof(temporary));
		//---------------------------------------
		strcpy(temporary, pti->field48);
		//---------------------------------------
		strcat(temporary, "|");
		//---------------------------------------
		strcat(temporary, "21");
		//---------------------------------------
		strcat(temporary, "|");
		//---------------------------------------
		strcat(temporary, pti->terminalId);
		//---------------------------------------
		{
			char dateTimeString[2 + 2 + 2 + 2 + 2 + 1];
			memset(&dateTimeString[0], 0, sizeof(dateTimeString));
			sprintf(dateTimeString, "%02d%02d%02d%02d%02d", (int)pti->gregorianDateTime.month, (int)pti->gregorianDateTime.day, (int)pti->gregorianDateTime.hour, (int)pti->gregorianDateTime.minutes, (int)pti->gregorianDateTime.seconds);
			strcat(temporary, dateTimeString);
		}
		//---------------------------------------
		strcat(temporary, "|");
		//---------------------------------------
		strcat(temporary, "0");
		//---------------------------------------
		strcat(temporary, "|");
		//---------------------------------------
		strcat(temporary, "pos");
		//---------------------------------------
		ret = iso8583Message_append(&bAd, (unsigned char *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);

		memset(pti->field48, NULL, sizeof(pti->field48));
		strcpy(pti->field48, temporary);
	}
	break;
	case isoFuelVerify:
	case isoKishLoverFirstMarketVerify:
	case isoKishLoverSecondMarketFinancial:
	case isoKishLoverSecondMarketVerify:
	case isoKishLoverSecondMarketReversal:
	{
		char temporary[256 + 1];
		memset(temporary, 0, sizeof(temporary));
		//---------------------------------------
		strcpy(temporary, pti->field48);
		//---------------------------------------
		ret = iso8583Message_append(&bAd, (unsigned char *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoTermeCardInquiry:
	case isoTermeCardFinancial:
	{
		char temporary[256 + 1];
		memset(temporary, 0, sizeof(temporary));
		//---------------------------------------
		sprintf(temporary,
			"%s%d%d%d%d%d%d",
			pti->terminalId,
			pti->solarDateTime.year,
			pti->solarDateTime.month,
			pti->solarDateTime.day,
			pti->solarDateTime.hour,
			pti->solarDateTime.minutes,
			pti->solarDateTime.seconds);
		//---------------------------------------
		ret = iso8583Message_append(&bAd, (unsigned char *)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverFirstMarketReversal:
	case isoKishLoverSecondMarketInquiery:
	{
		char temporary[256 + 1];
		memset(temporary, 0, sizeof(temporary));
		//---------------------------------------
		setDefaultField48(temporary, pti);
		//---------------------------------------
		ret = iso8583Message_append(&bAd, (unsigned char*)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoKishLoverFirstMarketInquiry:
	{
		char temporary[256 + 1];
		memset(temporary, 0, sizeof(temporary));
		//---------------------------------------
		char mobileNumberAndNationalCode[11 + 1 + 10 + 50] = { 0 };
		strcpy(mobileNumberAndNationalCode, pti->field48);
		//---------------------------------------
		setDefaultField48(temporary, pti);
		//---------------------------------------
		strcat(temporary, "|");
		strcat(temporary, mobileNumberAndNationalCode);
		//---------------------------------------
		ret = iso8583Message_append(&bAd, (unsigned char*)temporary, strlen(temporary));
		CHECK(ret >= 0, lblKO);
	}
	break;
	default:
	{
		strcpy(stm, "                AT");
		ret = iso8583Message_append(&bAd, (unsigned char*)stm, strlen(stm));
		CHECK(ret >= 0, lblKO);

		memset(tmp, 0, _LEN_CHARGE + 1);
		memset(categoryID, 0, _LEN_CHARGE + 1);

		// BUGGY:
		if (pti->OperatorType == OPERATOR_MCI) {
			strcpy(tmp, "919");
			if (strcmp(pti->amount, "000000010000") == 0) {
				strcpy(categoryID, "5");
			}
			else if (strcmp(pti->amount, "000000020000") == 0) {
				strcpy(categoryID, "4");
			}
			else if (strcmp(pti->amount, "000000050000") == 0) {
				strcpy(categoryID, "2");
			}
			else if (strcmp(pti->amount, "000000100000") == 0) {
				strcpy(categoryID, "1");
			}
			else if (strcmp(pti->amount, "000000200000") == 0) {
				strcpy(categoryID, "3");
			}
			else if (strcmp(pti->amount, "000000500000") == 0) {
				strcpy(categoryID, "6");
			}
			else if (strcmp(pti->amount, "000001000000") == 0) {
				strcpy(categoryID, "7");
			}
		}
		else if (pti->OperatorType == OPERATOR_MTN) {
			strcpy(tmp, "935");
			if (strcmp(pti->amount, "000000010000") == 0) {
				strcpy(categoryID, "4");
			}
			else if (strcmp(pti->amount, "000000020000") == 0) {
				strcpy(categoryID, "3");
			}
			else if (strcmp(pti->amount, "000000050000") == 0) {
				strcpy(categoryID, "1");
			}
			else if (strcmp(pti->amount, "000000100000") == 0) {
				strcpy(categoryID, "2");
			}
			else if (strcmp(pti->amount, "000000200000") == 0) {
				strcpy(categoryID, "7");
			}
			else if (strcmp(pti->amount, "000000500000") == 0) {
				strcpy(categoryID, "6");
			}
			else if (strcmp(pti->amount, "000001000000") == 0) {
				strcpy(categoryID, "9");
			}
		}
		else {
			strcpy(tmp, "920");
			if (strcmp(pti->amount, "000000010000") == 0) {
				strcpy(categoryID, "1");
			}
			else if (strcmp(pti->amount, "000000020000") == 0) {
				strcpy(categoryID, "2");
			}
			else if (strcmp(pti->amount, "000000050000") == 0) {
				strcpy(categoryID, "5");
			}
			else if (strcmp(pti->amount, "000000100000") == 0) {
				strcpy(categoryID, "6");
			}
			else if (strcmp(pti->amount, "000000200000") == 0) {
				strcpy(categoryID, "7");
			}
			else if (strcmp(pti->amount, "000000500000") == 0) {
				strcpy(categoryID, "8");
			}
		}

		ret = fmtPad(tmp, -13, '0');
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(&bAd, (byte*)tmp, 13);
		CHECK(ret >= 0, lblKO);

		ret = fmtPad(categoryID, -13, '0');
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(&bAd, (byte *)categoryID, 13);
		CHECK(ret >= 0, lblKO);

		strcpy(stm, " 01");
		ret = iso8583Message_append(&bAd, (byte *)stm, strlen(stm));
		CHECK(ret >= 0, lblKO);
	}
		break;
	}
	//=========================================================================================================
	ret = num2bcd(lenAd, iso8583Message_getCurrentPosition(&bAd), _LEN_LLLVAR);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, lenAd + 1, _LEN_LLLVAR - 1);
	CHECK(ret >= 0, lblKO);

	ret = iso8583Message_append(req, dAd, iso8583Message_getCurrentPosition(&bAd));
	CHECK(ret >= 0, lblKO);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", lenAd[i], ", ");
	}
	for (i = 0; i < sizeof(dAd); i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field48[", i, "]: ", dAd[i], ", ");
	}
	communicationPort_usb_string_send("Request Field48: ", bAd.data, ", ");
#endif
	return 0;
	//=====================================================================================================================
lblKO:
	return -1;
}
static int reqPriData54(Iso8583Message * req) {
	int ret;
	unsigned char len[_LEN_LLLVAR + 1];
	char tmp[12 + 1] = { 0 };

	VERIFY(req);

	strcpy(tmp, "FFFFFFFFFFFF");

	ret = num2bcd(len, strlen(tmp), _LEN_LLLVAR);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, len + 1, _LEN_LLLVAR - 1);
	CHECK(ret >= 0, lblKO);

	ret = iso8583Message_append(req, (unsigned char *)tmp, strlen(tmp));
	CHECK(ret >= 0, lblKO);


#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
	}
	for (i = 0; i < 12; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field54[", i, "]: ", tmp[i], ", ");
	}
#endif 


	return 0;
lblKO:
	return -1;
}
static int reqPriData55(Iso8583Message* req, Transaction* transaction) {

	int ret;
	unsigned char len[_LEN_LLLVAR + 1];
	char temporaryArray[1024] = { 0 };
	int temporaryArrayLength = 0;

	VERIFY(req);




	string_convertHexStringToUnsignedCharArray(temporaryArray, &temporaryArrayLength, transaction->field55);
	ret = num2bcd(len, temporaryArrayLength, _LEN_LLLVAR);
	CHECK(ret > 0, lblKO);
	ret = iso8583Message_append(req, len + 1, _LEN_LLLVAR - 1);
	CHECK(ret >= 0, lblKO);
	ret = iso8583Message_append(req, (unsigned char*)temporaryArray, temporaryArrayLength);
	CHECK(ret >= 0, lblKO);

//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
//	communicationPort_usb_string_send("field55: len: ", len, "");
//	communicationPort_usb_int_sendAsDecimal("field55: decimal strlen(transaction->field55): ", strlen(transaction->field55), "");
//	communicationPort_usb_int_sendAsDecimal("field55: decimal temporaryArrayLength: ", temporaryArrayLength, "");
//	communicationPort_usb_string_send("field55: decimal len: ", len, "");
//#endif





#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
	}
	for (i = 0; i < temporaryArrayLength; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field55[", i, "]: ", temporaryArray[i], ", ");
	}
#endif
	return 0;
lblKO:
	return -1;
}
static int reqPriData56(Iso8583Message* req, Transaction* transaction) {
	int ret;
	//char field56Temp[_LEN_FIELD56 + 1] = { 0 };
	//memset(field56Temp, 0, sizeof(field56Temp));
	//memset(field56Temp, ' ', sizeof(field56Temp) - 1);
	//debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__,__func__, __LINE__, NULL, "field56Temp: %s", field56Temp);
	//debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__,__func__, __LINE__, NULL, "field56Temp length: %d", strlen(field56Temp));

	//char field56[_LEN_FIELD56] = { 0 };
	//memset(field56, 0, sizeof(field56));
	//bin2hex((unsigned char*)field56, field56Temp, _LEN_FIELD56);
	//debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__,__func__, __LINE__, NULL, "filed56: %s", field56);
	//debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__,__func__, __LINE__, NULL, "filed56 length: %d", strlen(field56));
	//ret = iso8583Message_append(req, (unsigned char*)field56, strlen(field56));

	ret = iso8583Message_append(req, (unsigned char*)"                             ", strlen("                             "));
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);

	CHECK(ret >= 0, lblKO);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	communicationPort_usb_string_send("Rquest filed56: ", filed56, ", ");
#endif
	return 0;
lblKO:
	return -1;
}
static int reqPriData60(Iso8583Message* req, Transaction* pti) {

	VERIFY(req);

	if (m_trn == isoManagement) {
		char tmp[64];
		char sn[32];
		int ret;
		unsigned char len[_LEN_LLLVAR + 1];

		memset(sn, 0, 32);
		ReadSN((unsigned char*)sn);

		switch (deviceModel) {
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S80_MONO_GPRS:
			strcpy(tmp, "S80");
			break;
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S90_COLOR:
			strcpy(tmp, "S90");
			break;
		case DEVICE_MODEL_D210_COLOR:
			strcpy(tmp, "D210");
			break;
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
			strcpy(tmp, "S910");
			break;
		case DEVICE_MODEL_S58_MONO:
		case DEVICE_MODEL_S58_COLOR:
			strcpy(tmp, "S58");
			break;
		default:
			strcpy(tmp, "S800");
			break;
		}
		strcat(tmp, "\\");
		strcat(tmp, VERSION_GENERAL);
		strcat(tmp, "\\");
		strcat(tmp, sn);
		
#ifndef _CFG_TST
		if (terminalConfig_getMainTerminalId()) {
			char szBuff[50];
			strcpy(szBuff, terminalConfig_getMainTerminalId());
			if (pti->processCode == 999999 && (strlen(terminalConfig_getPosId()) != 0)) {
				strcat(szBuff, "|");
				strcat(szBuff, terminalConfig_getPosId());
			
			}
			strcat(szBuff, "\\");
			strcat(szBuff, terminalConfig_getMainMerchantId());

			strcat(tmp, "\\");
			strcat(tmp, szBuff);
		}
		else {
			strcat(tmp, "\\");
			strcat(tmp, "11111111\\111111111111111");
		}
#else
		strcat(tmp, "\\");
		strcat(tmp, "00000000\\000000000000");
#endif
		ret = num2bcd(len, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(req, len + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(req, (unsigned char*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
		int i;
		for (i = 0; i < _LEN_LLLVAR; i++) {
			communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
		}
		for (i = 0; i < 63; i++) {
			communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field60[", i, "]: ", tmp[i], ", ");
		}
#endif 



	}
	else if (m_trn == isoParmissSale) {
		char tmp[128] = { 0 };
		int ret;
		byte len[_LEN_LLLVAR + 1];

		sprintf(tmp, "%s|%s|%s", pti->FactorNo, pti->CustomerId, pti->UserId);
		//strcpy(szF46, tmp);

		ret = num2bcd(len, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(req, len + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(req, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);




#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
		int i;
		for (i = 0; i < _LEN_LLLVAR; i++) {
			communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
		}
		for (i = 0; i < 127; i++) {
			communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field60[", i, "]: ", tmp[i], ", ");
		}
#endif 



	}
	return 0;

lblKO:
	return -1;
}
static int reqPriData61(Iso8583Message* req, const Transaction* pti) {
	char field61[64] = { 0 };
	unsigned char len[_LEN_LLVAR + 1];
	int ret = 0;

	memset(field61, 0, ARRAY_LENGTH(field61));
	memset(len, 0, ARRAY_LENGTH(len));

	switch (pti->cIsoMsgType) {
	case isoDirectCharge:
	{
		char szSerial[32];
		char szMob[32];
		memset(szSerial, 0, sizeof(szSerial));
		memset(szMob, 0, sizeof(szMob));

		memset(szSerial, 0, 32);
		getTrmSerNo(szSerial);
		memset(szMob, 0, 32);
		memcpy(szMob, pti->saleId, 11);

		sprintf(field61, "POS|PAX|%s|%s|%s", szSerial, szMob, terminalConfig_getMainTerminalId());


#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
		communicationPort_usb_string_send("pti->saleId: ", pti->saleId, "");
		communicationPort_usb_string_send("terminalConfig_getMainTerminalId(): ", terminalConfig_getMainTerminalId(), "");
		communicationPort_usb_string_send("pti->terminalId: ", pti->terminalId, "");
		communicationPort_usb_string_send("szMob: ", szMob, "");
		communicationPort_usb_string_send("field61: ", field61, "");
#endif		
	}
	break;
	//=============================================================================================================================

	case isoEmvFinancial:
	case isoEmvVerify:
	{
		char field61[8] = { 0 };
		ret = num2bcd(len, 8, _LEN_LLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(req, len, _LEN_LLVAR);
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(req, (unsigned char*)field61, ARRAY_LENGTH(field61));	
		CHECK(ret >= 0, lblKO);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
		int i;
		for (i = 0; i < _LEN_LLVAR; i++) {
			communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
		}
#endif
		return 0;

	}
	break;
	//=============================================================================================================================
	default:
	{
		char serial[64];
		memset(serial, 0, ARRAY_LENGTH(serial));
		getTrmSerNo(serial);
		sprintf(field61, "mpos|D200|%s|%s|0|0|0", serial, pti->field46);
	}
	break;
	}

	ret = num2bcd(len, strlen(field61), _LEN_LLVAR);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, len, _LEN_LLVAR);
	CHECK(ret >= 0, lblKO);

	ret = iso8583Message_append(req, (unsigned char*)field61, strlen(field61));
	CHECK(ret >= 0, lblKO);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", len[i], ", ");
	}
#endif 



	return 0;
lblKO:
	return -1;
}
static int reqPriData62(Iso8583Message* req, const Transaction* transaction) {
	int ret;

	VERIFY(req);

	ret = reqInvoiceNumber(req, transaction);
	CHECK(ret >= 0, lblKO);
	return 0;
lblKO:
	return -1;
}
static int reqPriData63(Iso8583Message* req,  Transaction* pti) {
	int ret;
	unsigned char lenAd[_LEN_LLLVAR + 1];
	unsigned char dAd[512];
	Iso8583Message bAd;
	char tmp[512];
	VERIFY(req);

	memset(tmp, 0, sizeof(tmp));
	iso8583Message_initialize(&bAd, dAd, sizeof(tmp));

	//if (m_trn != isoOilInq && m_trn != isoOilBalance && m_trn != isoOilSale && m_trn != isoGasSale && m_trn != isoGasMenu) {
	//	iso8583Message_append(&bAd, "99", strlen("99"));
	//}
	switch (m_trn) {
	case isoOilInq:
	case isoOilBalance:
	case isoOilSale:
	case isoGasMenu:
	case isoGasAmount:
	case isoGasSale:
		break;
		//---------------------
	default:
		iso8583Message_append(&bAd, "99", strlen("99"));
		break;
	}
	//--------------------------------------------------------------------------------

	switch (m_trn) {
	case isoFuelFinancial:
	case isoFuelVerify:
	{
		strcpy(tmp, "KH060020");
		getTrmSerNo(tmp + strlen(tmp));


		//This is for that calculator transaction is not PCPOS version and must be watched
		//like usual transaction like sale
		switch (terminalConfig.externalDevice) {
		case _MI2_ECR_EXT_DEVICE_TYPE_PAND:
		case _MI2_ECR_EXT_DEVICE_TYPE_SAMAN:
		case _MI2_ECR_EXT_DEVICE_TYPE_KICCC:
		case _MI2_ECR_EXT_DEVICE_TYPE_RAHAN:
			strcat(tmp, terminalConfig.pcPosStatus ? VERSION_PCP_POS : VERSION_GENERAL);
			break;
		case _MI2_ECR_EXT_DEVICE_TYPE_CALC:
			strcat(tmp, VERSION_GENERAL);
			break;
		}








		if (m_trn == isoReversalCharge || m_trn == isoNormalCharge || m_trn == isoDirectCharge) {
			int ll = strlen(tmp);
			tmp[ll - 2] = 'P';
		}
		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		/*if (trn != isoNormalCharge && trn != isoSale)
		{
		strcpy(tmp,"KH09");
		ret = num2bcd(lenAd, strlen(tmp), lenLLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd+1, lenLLLVAR-1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);
		}*/

		strcpy(tmp, "KH10037");
		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		// Sale with ID
		if (m_trn == isoSalewID) {
			char SaleId[_LEN_SALEID + 1];
			char sTemp[_LEN_SALEID + 1];
			int SaleIDLen;

			memset(SaleId, 0, _LEN_SALEID + 1);

			strcpy(SaleId, pti->saleId);

			SaleIDLen = strlen(SaleId);

			memset(sTemp, 0, _LEN_SALEID + 1);
			memset(sTemp, '0', _LEN_SALEID);
			memcpy(sTemp + (_LEN_SALEID - SaleIDLen), SaleId, SaleIDLen);

			strcpy(tmp, "KH08");
			strcat(tmp, sTemp);
			ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
			CHECK(ret > 0, lblKO);
			ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
			CHECK(ret >= 0, lblKO);
			ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
			CHECK(ret >= 0, lblKO);
		}
		// end of Sale with ID
	}
	break;
	case isoVerify:
	case isoEmvVerify:
	case isoVerifyCharge:
	case isoIsacoVerify:
	case isoKishLoverFirstMarketVerify:
	case isoKishLoverSecondMarketVerify:
	{
		strcpy(tmp, "KH060000");
		getTrmSerNo(tmp + strlen(tmp));


		switch (terminalConfig.externalDevice) {
		case _MI2_ECR_EXT_DEVICE_TYPE_PAND:
		case _MI2_ECR_EXT_DEVICE_TYPE_SAMAN:
		case _MI2_ECR_EXT_DEVICE_TYPE_KICCC:
		case _MI2_ECR_EXT_DEVICE_TYPE_RAHAN:
			strcat(tmp, terminalConfig.pcPosStatus ? VERSION_PCP_POS : VERSION_GENERAL);
			break;
		case _MI2_ECR_EXT_DEVICE_TYPE_CALC:
			strcat(tmp, VERSION_GENERAL);
			break;
		}

		if (m_trn == isoVerifyCharge) {
			int ll = strlen(tmp);
			tmp[ll - 2] = 'P';
		}

		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		strcpy(tmp, "KH09");
		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		strcpy(tmp, "KH10");
		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoSale:
	case isoSubsidy:
	case isoEmvFinancial:
	case isoSalewID:
	case isoParmissSale:
	case isoNormalCharge:
	case isoReversalCharge:
	case isoReversal:
	case isoEmvReversal:
	case isoDirectCharge:
	case isoIsacoFinancial:
	case isoTermeCardFinancial:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
	{
		strcpy(tmp, "KH060000");
		getTrmSerNo(tmp + strlen(tmp));



		//This is for that calculator transaction is not PCPOS version and must be watched
		//like usual transaction like sale
		switch (terminalConfig.externalDevice) {
		case _MI2_ECR_EXT_DEVICE_TYPE_PAND:
		case _MI2_ECR_EXT_DEVICE_TYPE_SAMAN:
		case _MI2_ECR_EXT_DEVICE_TYPE_KICCC:
		case _MI2_ECR_EXT_DEVICE_TYPE_RAHAN:
			strcat(tmp, terminalConfig.pcPosStatus ? VERSION_PCP_POS : VERSION_GENERAL);
			break;
		case _MI2_ECR_EXT_DEVICE_TYPE_CALC:
			strcat(tmp, VERSION_GENERAL);
			break;
		}

		switch (m_trn) {
		case isoNormalCharge:
		case isoDirectCharge:
		case isoReversalCharge:
		{
			int ll = strlen(tmp);
			tmp[ll - 2] = 'P';
			break;
		}
		}

		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (unsigned char*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		/*if (trn != isoNormalCharge && trn != isoSale)
		{
			strcpy(tmp,"KH09");
			ret = num2bcd(lenAd, strlen(tmp), lenLLLVAR);
			CHECK(ret > 0, lblKO);
			ret = iso8583Message_append(&bAd, lenAd+1, lenLLLVAR-1);
			CHECK(ret >= 0, lblKO);
			ret = iso8583Message_append(&bAd, tmp, strlen(tmp));
			CHECK(ret >= 0, lblKO);
		}*/

		strcpy(tmp, "KH10037");
		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (unsigned char*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		// Sale with ID
		if (m_trn == isoSalewID) {
			char SaleId[_LEN_SALEID + 1];
			char sTemp[_LEN_SALEID + 1];
			int SaleIDLen;

			memset(SaleId, 0, _LEN_SALEID + 1);

			strcpy(SaleId, pti->saleId);

			SaleIDLen = strlen(SaleId);

			memset(sTemp, 0, _LEN_SALEID + 1);
			memset(sTemp, '0', _LEN_SALEID);
			memcpy(sTemp + (_LEN_SALEID - SaleIDLen), SaleId, SaleIDLen);

			strcpy(tmp, "KH08");
			strcat(tmp, sTemp);
			ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
			CHECK(ret > 0, lblKO);
			ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
			CHECK(ret >= 0, lblKO);
			ret = iso8583Message_append(&bAd, (unsigned char*)tmp, strlen(tmp));
			CHECK(ret >= 0, lblKO);
		}
		// end of Sale with ID

		//========================================================================================================================

		switch (m_trn) {
		case isoSubsidy:
			if ((project_subsidy_getStatus() == PROJECT_IS_ACTIVE) && (project_subsidy_getSeparatedMenuStatus() == true)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
				communicationPort_usb_string_send("Entrance to Requested 63", "", "");
#endif

				strcpy(tmp, "KH274000273");
				ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
				CHECK(ret > 0, lblKO);
				ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
				CHECK(ret >= 0, lblKO);
				ret = iso8583Message_append(&bAd, (unsigned char*)tmp, strlen(tmp));
				CHECK(ret >= 0, lblKO);
			}
			break;
		}

		//========================================================================================================================
	}
	break;
	case isoBillPaymentInq:
	{
		char bill_Id[_LEN_BILLID + 1 + 1];
		char payment_Id[_LEN_PMTID + 1 + 1];
		byte lenAdBilId[_LEN_LLLVAR + 1];
		byte lenAdPayId[_LEN_LLLVAR + 1];

		memset(bill_Id, 0, _LEN_BILLID + 1 + 1);
		memset(payment_Id, 0, _LEN_PMTID + 1 + 1);
		memset(lenAdBilId, 0, _LEN_LLVAR + 1);
		memset(lenAdPayId, 0, _LEN_LLVAR + 1);

		strcpy(bill_Id, pti->billId);

		strcpy(payment_Id, pti->payId);

		ret = num2dec((char*)lenAdBilId, strlen(bill_Id), _LEN_LLVAR);
		CHECK(ret > 0, lblKO);

		ret = num2dec((char*)lenAdPayId, strlen(payment_Id), _LEN_LLVAR);
		CHECK(ret > 0, lblKO);

		strcpy(tmp, "KH01");
		strcat(tmp, "0000000000000004IC01");
		strcat(tmp, (char*)lenAdBilId);
		strcat(tmp, bill_Id);
		strcat(tmp, (char*)lenAdPayId);
		strcat(tmp, payment_Id);

		//printBuffer(tmp, strlen(tmp),"bill");

		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		strcpy(tmp, "KH060000");
		getTrmSerNo(tmp + strlen(tmp));


		switch (terminalConfig.externalDevice) {
		case _MI2_ECR_EXT_DEVICE_TYPE_PAND:
		case _MI2_ECR_EXT_DEVICE_TYPE_SAMAN:
		case _MI2_ECR_EXT_DEVICE_TYPE_KICCC:
		case _MI2_ECR_EXT_DEVICE_TYPE_RAHAN:
			strcat(tmp, terminalConfig.pcPosStatus ? VERSION_PCP_POS : VERSION_GENERAL);
			break;
		case _MI2_ECR_EXT_DEVICE_TYPE_CALC:
			strcat(tmp, VERSION_GENERAL);
			break;
		}




		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		strcpy(tmp, "KH10037");
		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoBillPayment:
	{
		card len = 0;

		memcpy(tmp, _F63, 512);

		bcd2num((byte*)tmp/* + 2*/, &len, _LEN_LLVAR);
		if (strncmp(tmp + 4, "99", 2) == 0) {
			ret = iso8583Message_append(&bAd, (byte*)tmp + 6, len - 4);//pass 99 table id
			CHECK(ret >= 0, lblKO);
		}
		else {
			ret = iso8583Message_append(&bAd, (byte*)tmp, len + 2);//pass 99 table id
			CHECK(ret >= 0, lblKO);
		}

		//			ret = iso8583Message_append(&bAd, (byte*)tmp + 6, len - 2);//pass 99 table id
		//			CHECK(ret >= 0, lblKO);

		strcpy(tmp, "KH060000");
		getTrmSerNo(tmp + strlen(tmp));


		switch (terminalConfig.externalDevice) {
		case _MI2_ECR_EXT_DEVICE_TYPE_PAND:
		case _MI2_ECR_EXT_DEVICE_TYPE_SAMAN:
		case _MI2_ECR_EXT_DEVICE_TYPE_KICCC:
		case _MI2_ECR_EXT_DEVICE_TYPE_RAHAN:
			strcat(tmp, terminalConfig.pcPosStatus ? VERSION_PCP_POS : VERSION_GENERAL);
			break;
		case _MI2_ECR_EXT_DEVICE_TYPE_CALC:
			strcat(tmp, VERSION_GENERAL);
			break;
		}








		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		strcpy(tmp, "KH10037");
		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, lenAd + 1, _LEN_LLLVAR - 1);
		CHECK(ret >= 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);
	}
	break;
	case isoGasMenu:
	{
		char szTemp[5] = { 0 };
		byte len[_LEN_LLVAR + 1];

		strncpy(tmp, "u", 1);

		ret = num2bcd(len, strlen(tmp), _LEN_LLVAR);
		CHECK(ret > 0, lblKO);

		ret = iso8583Message_append(req, len, _LEN_LLVAR);
		CHECK(ret >= 0, lblKO);

		ret = iso8583Message_append(req, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

		return 0;
	}
	break;
	case isoOilInq:
	case isoOilBalance:
	case isoOilSale:
	case isoGasSale:
	{
		static char KH50_Buff[250] = { 0 };
		char szTemp[50] = { 0 };

		DEBUG("nOil");
		DEBUGDWORD(Tran_Oil_Info->nOil);
		//if (strlen(Tran_Oil_Info->nOil) == 0) //Balance
		if (m_trn == isoOilBalance)
			sprintf(szTemp, "%d|0|%s", Tran_Oil_Info->oilType, Tran_Oil_Info->szOilRrn);
		else if (m_trn == isoGasSale)
			sprintf(szTemp, "%d|%s|%s", Tran_Gas_Info->oilType, Tran_Gas_Info->nOil, Tran_Gas_Info->szOilRrn);
		else
			sprintf(szTemp, "%d|%s|%s", Tran_Oil_Info->oilType, Tran_Oil_Info->nOil, Tran_Oil_Info->szOilRrn);
		memset(KH50_Buff, 0, sizeof(KH50_Buff));
		sprintf(KH50_Buff, "KH50%02d%s", strlen(szTemp), szTemp);
		strcpy(tmp, KH50_Buff);

		DEBUG("OilF63");
		DEBUG(tmp);

		ret = num2bcd(lenAd, strlen(tmp), _LEN_LLLVAR);
		CHECK(ret > 0, lblKO);
		ret = iso8583Message_append(&bAd, (byte*)tmp, strlen(tmp));
		CHECK(ret >= 0, lblKO);

	}
	break;
	case isoIsacoInquiry:
		break;
	}

	ret = num2bcd(lenAd, iso8583Message_getCurrentPosition(&bAd), _LEN_LLLVAR);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_insertData(&bAd, 0, lenAd + 1, _LEN_LLLVAR - 1);
	CHECK(ret >= 0, lblKO);

	ret = num2bcd(lenAd, iso8583Message_getCurrentPosition(&bAd), _LEN_LLLVAR);
	CHECK(ret > 0, lblKO);

	ret = iso8583Message_append(req, lenAd + 1, _LEN_LLLVAR - 1);
	CHECK(ret >= 0, lblKO);

	ret = iso8583Message_append(req, dAd, iso8583Message_getCurrentPosition(&bAd));
	CHECK(ret >= 0, lblKO);


#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Length[", i, "]: ", lenAd[i], ", ");
	}
	for (i = 0; i < sizeof(dAd); i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Request Field63[", i, "]: ", dAd[i], ", ");
	}
#endif
	return 0;

lblKO:
	return -1;
}
//=========================================================================================================================
int Asc2Hex(char* Dest, char* Src, int SrcLen) {
	int i = 0;
	int	temp = 0;
	char szTemp[10] = { 0 };

	for (i = 0; i < SrcLen / 2; i++) {
		memset(szTemp, 0, sizeof(szTemp));
		memcpy(szTemp, Src + i * 2, 2);
		/*sscanf(Src + i * 2,"%02X", &temp);*/
		sscanf(szTemp, "%02X", &temp);
		Dest[i] = temp;
	}
	return true;
}
int Hex2Asc(char* Dest, char* Src, int SrcLen) {
	int i = 0;
	for (i = 0; i < SrcLen; i++) {
		sprintf(Dest + i * 2, "%02X", (unsigned char)Src[i]);
	}
	Dest[i * 2] = 0;
	return true;
}
void calcualteMacData(unsigned char *_ResultMac, unsigned char *_Data, int _DataLen, unsigned char *_Key) {
	int i = 0;
	int j = 0;
	char _DataBlock[8] = { 0 };
	char _Result[8] = { 0 };


	char _LeftMacKey[8] = { 0 };
	char _RightMacKey[8] = { 0 };

	int _Remain = _DataLen % 8;
	int _LoopCount = _DataLen / 8;


	memcpy(_LeftMacKey, _Key + 0, 8);
	memcpy(_RightMacKey, _Key + 8, 8);


	if (_Remain == 0) {
		_LoopCount--;
		_Remain = 8;
	}

	memcpy(_Result, _Data, 8);

	{
		char result[16 + 1] = { 0 };
		char leftKey[16 + 1] = { 0 };
		Hex2Asc(result, _Result, sizeof(_Result));
		Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
		des_Encrypte(result, leftKey);
		memset(_Result, 0, sizeof(_Result));
		Asc2Hex(_Result, result, strlen(result));
	}

	for (i = 1; i < _LoopCount; i++) {
		memset(_DataBlock, 0, sizeof(_DataBlock));
		memcpy(_DataBlock, _Data + i * 8, 8);

		for (j = 0; j < 8; j++) {
			_DataBlock[j] ^= _Result[j];
		}

		memset(_Result, 0, sizeof(_Result));
		memcpy(_Result, _DataBlock, 8);

		{
			char result[16 + 1] = { 0 };
			char leftKey[16 + 1] = { 0 };
			Hex2Asc(result, _Result, sizeof(_Result));
			Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
			des_Encrypte(result, leftKey);
			memset(_Result, 0, sizeof(_Result));
			Asc2Hex(_Result, result, strlen(result));
		}
	}

	memset(_DataBlock, 0, sizeof(_DataBlock));
	memcpy(_DataBlock, _Data + _DataLen - _Remain, _Remain);

	for (j = 0; j < 8; j++) {
		_DataBlock[j] ^= _Result[j];
	}

	memset(_Result, 0, sizeof(_Result));
	memcpy(_Result, _DataBlock, 8);



	{
		char result[16 + 1] = { 0 };
		char leftKey[16 + 1] = { 0 };
		Hex2Asc(result, _Result, sizeof(_Result));
		Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
		des_Encrypte(result, leftKey);
		//memset(_Result, 0, sizeof(_Result));
		Asc2Hex(_Result, result, strlen(result));
	}
	{
		char result[16 + 1] = { 0 };
		char rightKey[16 + 1] = { 0 };
		Hex2Asc(result, _Result, sizeof(_Result));
		Hex2Asc(rightKey, _RightMacKey, sizeof(_RightMacKey));
		des_Decrypte(result, rightKey);
		//memset(_Result, 0, sizeof(_Result));
		Asc2Hex(_Result, result, strlen(result));
	}
	{
		char result[16 + 1] = { 0 };
		char leftKey[16 + 1] = { 0 };
		Hex2Asc(result, _Result, sizeof(_Result));
		Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
		des_Encrypte(result, leftKey);
		//memset(_Result, 0, sizeof(_Result));
		Asc2Hex(_Result, result, strlen(result));
	}

	

	memset(_ResultMac, 0, sizeof(_ResultMac));
	memcpy(_ResultMac, _Result, 8);
}
//=========================================================================================================================
static int reqMac(Iso8583Message* iso8583Message) {
	unsigned char macKey[16] = {
		0xDB, 0x4D, 0xA9, 0xAC, 0x3D, 0xBD, 0xA9, 0x48,
		0x08, 0xD8, 0x69, 0xC8, 0x03, 0xDB, 0x59, 0xC2
	};
	//char macKey1[] = "DB4DA9AC3DBDA94808D869C803DB59C2";

	//=====================================================================================================================
	char macData[8] = { 0 };
	calcualteMacData(macData, iso8583Message->data + 5, iso8583Message->currentPosition - 5, macKey);
	//=====================================================================================================================
	int ret;
	ret = iso8583Message_append(iso8583Message, macData, _LEN_MAC);
	CHECK(ret >= 0, lblKO);

	iso8583_debug(iso8583Message);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int j;
	for (j = 0; j < sizeof(macData); j++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("macData[", j, "]: ", macData[j], ",");
	}	
#endif 
	return 0;
lblKO:
	return -1;
}
int findRightDFT(const Transaction* pti) {
	int i;

	for (i = isoBeg; i < isoEnd; i++) {
		int iMTI = atoi(dftPmf[i]._isoReqMsgId);
		int iPrc = atoi(dftPmf[i]._isoPrcCde);

		if (iMTI == pti->messageTypeId && iMTI == 220) {
			return dftPmf[i]._isoTraTyp;
		}
		if (iMTI == pti->messageTypeId && iPrc == pti->processCode) {
			return dftPmf[i]._isoTraTyp;
		}
	}
	return -1;
}
//#define _Debug_PRT_
void prtS(const char* s) {
	DEBUG(s);
}
int iso8583Message_packMessage(Iso8583Message* iso8583Message, Transaction* transaction) {//
	return monitor_ecd_packMessage(iso8583Message, transaction);
#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
	communicationPort_usb_string_send("Entrance to: ", "iso8583Message_packMessage()", ", ");
#endif

	int ret;
	unsigned char bmp[_LEN_MSG_BMP];
	unsigned char idx;
	char trnName[_LEN_TRN_NAME + 1];

	VERIFY(iso8583Message);

	// BUGGY
	{
		if (isoEnd <= transaction->cIsoMsgType || transaction->cIsoMsgType <= isoBeg) {
			return -1;
		}

		transaction->messageTypeId = atoi(dftPmf[transaction->cIsoMsgType - 1]._isoReqMsgId);
		if (transaction->cIsoMsgType != isoManagement && terminalConfig.reserved[10] == 0x00) {
			transaction->processCode = atoi(dftPmf[transaction->cIsoMsgType - 1]._isoPrcCde);
		}
		m_trn = transaction->cIsoMsgType;
	}
	//  m_trn = findRightDFT(transaction);
	//  CHECK(m_trn > 0, lblKO);

	// BUGGY
	strcpy(trnName, dftPmf[m_trn - 1]._isoTrnNme);
	//-----------------------------------------------------------------------------------------------------------------------------
#ifdef _Debug_PRT_
	prtS("-->TPDU");
#endif
	//tpdu header
	ret = reqTpdu(iso8583Message);
	CHECK(ret >= 0, lblKO);
	//-----------------------------------------------------------------------------------------------------------------------------
#ifdef _Debug_PRT_
	prtS("-->MTI");
#endif
	//message type id
	ret = reqMsgTypId(iso8583Message);
	CHECK(ret >= 0, lblKO);
	//-----------------------------------------------------------------------------------------------------------------------------
#ifdef _Debug_PRT_
	prtS("-->BMP");
#endif
	//bitmap
	ret = reqBmp(iso8583Message, bmp, transaction);
	CHECK(ret >= 0, lblKO);
	//-----------------------------------------------------------------------------------------------------------------------------
#ifdef _Debug_PRT_
	prtS("-->PRCCOD");
#endif
	//insert fileds
	idx = 1;
	while (++idx <= 64) {
		//  for(idx = 2; idx <= _LEN_MSG_BMP*8; idx++) {
		if (bitTest(bmp, idx)) {

			switch (idx) {

			case 2://<! Primary Acct Num.
#ifdef _Debug_PRT_
				prtS("-->2");
#endif
				ret = reqPan(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 3://<! Processing Code
#ifdef _Debug_PRT_
				prtS("-->3");
#endif
				ret = reqPrcCde(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 4://<! Amount, Trans.
#ifdef _Debug_PRT_
				prtS("-->4");
#endif
				if (
					(m_trn == isoSale ||
					m_trn == isoOilSale ||
					m_trn == isoGasSale ||
					m_trn == isoParmissSale ||
					m_trn == isoVerify ||
					m_trn == isoReversal) && terminalConfig.reserved[17] == 0x01) {
					char amt[12 + 1];
					common_AddAmounts(transaction->amount, transaction->balance, amt);
					ret = reqAmount(iso8583Message, amt);
					CHECK(ret >= 0, lblKO);
				}
				else if (m_trn == isoKishLoverSecondMarketVerify) {
					ret = reqAmount(iso8583Message, transaction->balance);
					CHECK(ret >= 0, lblKO);
				}
				else {
					ret = reqAmount(iso8583Message, transaction->amount);
					CHECK(ret >= 0, lblKO);
				}
				break;

			case 7:
#ifdef _Debug_PRT_
				prtS("-->7");
#endif
				reqCurrentDateTime(iso8583Message, transaction);
				break;

			case 11://<! Systems Trace No
#ifdef _Debug_PRT_
				prtS("-->11");
#endif
				ret = reqSequenceNumber(iso8583Message, transaction->traceNumber);
				CHECK(ret >= 0, lblKO);
				break;

			case 12://<! Time, Local Trans.
#ifdef _Debug_PRT_
				prtS("-->12");
#endif
				ret = reqCurrentTime(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 13://<! Date, Local Trans.
#ifdef _Debug_PRT_
				prtS("-->13");
#endif
				ret = reqCurrentDate(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 14://<! Date, Expiration
#ifdef _Debug_PRT_
				prtS("-->14");
#endif
				ret = reqExpiryDate(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 22://<! POS Entry Mode
#ifdef _Debug_PRT_
				prtS("-->22");
#endif
				ret = reqEntryMode(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;
			case 24://<! NII
#ifdef _Debug_PRT_
				prtS("-->24");
#endif
				ret = reqNii(iso8583Message);
				CHECK(ret >= 0, lblKO);
				break;

			case 25://<! POS Condition Code
#ifdef _Debug_PRT_
				prtS("-->25");
#endif
				ret = reqConditionCode(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 35://<! Track 2 Data
#ifdef _Debug_PRT_
				prtS("-->35");
#endif
				//ret = reqTrack2(iso8583Message, transaction->track2);
				ret = reqTrack2(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 37://<! Retrieval Ref. No.
				//#ifdef _Debug_PRT_
				//prtS("-->37");
				//#endif

				//if (transaction->cIsoMsgType == isoQRGenerate || transaction->cIsoMsgType == isoQRLastInquiry || transaction->cIsoMsgType == isoQR10LastInquiry) {
				//	byte _tmp[12 + 1];
				//	strcpy((char *)_tmp, "123456789012\0") ;
				//	ret = iso8583Message_append(iso8583Message, (byte *)_tmp, strlen((char *)_tmp));
				//	CHECK(ret >= 0, lblKO);
				//}
				//else if (transaction->cIsoMsgType == isoOilInq || transaction->cIsoMsgType == isoOilSale || transaction->cIsoMsgType == isoOilBalance) {
				//
				//	byte _tmp[12 + 1];
				//	strcpy((char*)_tmp, Tran_Oil_Info->szOilRrn);
				//	ret = fmtPad((char*)_tmp, -12, '0');
				//	CHECK(ret >= 0, lblKO);
				//	ret = iso8583Message_append(iso8583Message, (byte*)_tmp, strlen((char*)_tmp));
				//	CHECK(ret >= 0, lblKO);
				//}
				//else if (transaction->cIsoMsgType == isoGasMenu || transaction->cIsoMsgType == isoGasSale) {
				//	byte _tmp[12 + 1];
				//	strcpy((char *)_tmp, Tran_Gas_Info->szOilRrn);
				//	ret = fmtPad((char *)_tmp, -12, '0');
				//	CHECK(ret >= 0, lblKO);
				//	ret = iso8583Message_append(iso8583Message, (byte *)_tmp, strlen((char *)_tmp));
				//	CHECK(ret >= 0, lblKO);
				//}
				//else {
				//	ret = reqRetRefNum(iso8583Message, transaction->referenceNumber);
				//	CHECK(ret >= 0, lblKO);
				//}




				switch (transaction->cIsoMsgType) {
				case isoQRGenerate:
				case isoQRLastInquiry:
				case isoQR10LastInquiry:
				case isoFuelStationInquiryTheLast10Transactions:
				{
					byte _tmp[12 + 1];
					strcpy((char *)_tmp, "123456789012\0");
					ret = iso8583Message_append(iso8583Message, (byte *)_tmp, strlen((char *)_tmp));
					CHECK(ret >= 0, lblKO);
				}
				break;
				//				//-----------------------
				//				case isoOilInq:
				//				case isoOilSale:
				//				case isoOilBalance:
				//				{
				//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
				//					communicationPort_usb_string_send("field 37", ", 1", ", ");
				//#endif
				//
				//					byte _tmp[12 + 1];
				//					strcpy((char*)_tmp, Tran_Oil_Info->szOilRrn);
				//					ret = fmtPad((char*)_tmp, -12, '0');
				//					CHECK(ret >= 0, lblKO);
				//					ret = iso8583Message_append(iso8583Message, (byte*)_tmp, strlen((char*)_tmp));
				//					CHECK(ret >= 0, lblKO);
				//				}
				//				break;
				//				//-----------------------
				//				case isoGasMenu:
				//				case isoGasSale:
				//				{
				//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
				//					communicationPort_usb_string_send("field 37", ", 2", ", ");
				//#endif
				//					byte _tmp[12 + 1];
				//					strcpy((char*)_tmp, Tran_Gas_Info->szOilRrn);
				//					ret = fmtPad((char*)_tmp, -12, '0');
				//					CHECK(ret >= 0, lblKO);
				//					ret = iso8583Message_append(iso8583Message, (byte*)_tmp, strlen((char*)_tmp));
				//					CHECK(ret >= 0, lblKO);
				//				}
				//				break;
				//				//-----------------------
				default:
				{
					ret = reqRetRefNum(iso8583Message, transaction->referenceNumber);
					CHECK(ret >= 0, lblKO);
				}
				break;
				//-----------------------
				}

				break;

			case 38://<! Auth. Id. Response
#ifdef _Debug_PRT_
				prtS("-->38");
#endif
				ret = reqAutIdRes(iso8583Message, transaction->szAutIdRes);
				CHECK(ret >= 0, lblKO);
				break;

			case 39://<! Response Code
#ifdef _Debug_PRT_
				prtS("-->39");
#endif
				ret = reqResCde(iso8583Message);
				CHECK(ret >= 0, lblKO);
				break;

			case 41://<! Terminal Id
#ifdef _Debug_PRT_
				prtS("-->41");
#endif
				ret = reqTerminalID(iso8583Message, transaction->terminalId);
				CHECK(ret >= 0, lblKO);
				break;

			case 42://<! Card Acq. Id
#ifdef _Debug_PRT_
				prtS("-->42");
#endif
				ret = reqMerchantID(iso8583Message, transaction->merchantId);
				CHECK(ret >= 0, lblKO);
				break;

			case 44://<! Card Acq. Id
#ifdef _Debug_PRT_
				prtS("-->44");
#endif
				ret = reqField44(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;


			case 46:
#ifdef _Debug_PRT_
				prtS("-->46");
#endif
				ret = reqPriData46(iso8583Message, atoi(transaction->amount), transaction->saleId, transaction->field46, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 48:
#ifdef _Debug_PRT_
				prtS("-->48");
#endif
				ret = reqPriData48(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 52://<! PIN Data
#ifdef _Debug_PRT_
				prtS("-->52");
#endif
				ret = reqPinBlk(iso8583Message, transaction->encryptedPin1);
				CHECK(ret >= 0, lblKO);
				break;

			case 54:
#ifdef _Debug_PRT_
				prtS("-->54");
#endif

				ret = reqPriData54(iso8583Message);
				CHECK(ret >= 0, lblKO);
				break;

			case 55:
#ifdef _Debug_PRT_
				prtS("-->55");
#endif
				ret = reqPriData55(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;
			case 56:
#ifdef _Debug_PRT_
				prtS("-->56");
#endif
				ret = reqPriData56(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 60://<! Private Use
#ifdef _Debug_PRT_
				prtS("-->60");
#endif
				ret = reqPriData60(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 61://<! Private Use
#ifdef _Debug_PRT_
				prtS("-->61");
#endif
				ret = reqPriData61(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 62://<! Private Use
#ifdef _Debug_PRT_
				prtS("-->62");
#endif
				ret = reqPriData62(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 63://<! Private Use
#ifdef _Debug_PRT_
				prtS("-->63");
#endif
				ret = reqPriData63(iso8583Message, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 64://<! Message Auth. Code
#ifdef _Debug_PRT_
				prtS("-->64");
#endif
				ret = reqMac(iso8583Message);
				CHECK(ret >= 0, lblKO);
				break;

			default://<! No function assigned ,error
				goto lblKO;
			}
		}
	}
	//DEBUG("req");
#ifdef _DEBUG_ON_RS232
	{
		char buff[1024] = "Data:";
		char slen[2];
		char slencnv[10] = "Len:";
		slen[0] = ((char*)&req->pos)[1];
		slen[1] = ((char*)&req->pos)[0];
		bin2hex(slencnv + 4, (byte*)slen, 2);
		slencnv[8] = '\n';
		slencnv[9] = '\0';
		DEBUG_RS232(slencnv);
		bin2hex(buff + 5, req->ptr, req->pos);
		DEBUG_RS232(buff);
	}
#endif
#ifdef _DEBUG_PRINT_TRANS
	{
		char buff[2048];
		char slen[2], slencnv[8];
		slen[0] = ((char*)&req->pos)[1];
		slen[1] = ((char*)&req->pos)[0];
		bin2hex(slencnv, (byte*)slen, 2);
		PrnStr("%s\n", slencnv);
		bin2hex(buff, req->ptr, req->pos);
		PrnStr("%s\n", buff);
		printer_start();
		PrnInit();
	}
#endif

#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
	//{
	//	char buff[1024] = "Data:";
	//	char slen[2];
	//	char slencnv[10] = "Len:";
	//	slen[0] = ((char *)&iso8583Message->currentPosition)[1];
	//	slen[1] = ((char *)&iso8583Message->currentPosition)[0];
	//	bin2hex(slencnv + 4, (unsigned char *)slen, 2);
	//	slencnv[8] = '\n';
	//	slencnv[9] = '\0';
	//	communicationPort_usb_string_send("slencnv: ", slencnv, ",");
	//
	//	bin2hex(buff + 5, iso8583Message->data, iso8583Message->currentPosition);
	//	communicationPort_usb_string_send("buff: ", buff, ",");
	//}
	{
		char buff[1024] = "Data:";
		char slen[2];
		char slencnv[10] = "Len:";
		slen[0] = ((char *)&iso8583Message->currentPosition)[1];
		slen[1] = ((char *)&iso8583Message->currentPosition)[0];
		bin2hex(slencnv + 4, (unsigned char *)slen, 2);
		slencnv[8] = '\n';
		slencnv[9] = '\0';
		communicationPort_usb_string_send("slencnv: ", slencnv, ",");

		bin2hex(buff + strlen("Data:"), iso8583Message->data, iso8583Message->currentPosition);
		communicationPort_usb_string_send("buff: ", buff, ",");

		//=================================================================================================================
		//iso8583_debug(iso8583Message);
		//=================================================================================================================
		communicationPort_usb_string_send("sending message to network--------------->>>>>>>>>>>>>>>", "", "");
	}
#endif



	return 0;
lblKO:
	return -1;
}
//==================================================================================================
static int resTpdu(const byte *res) {
  byte tpduCalc[_LEN_TPDU + 1];

  VERIFY(res);
/*
 * tpdu is consisted of 3 section;
 * byte 0; is always 0x60
 * byte 1,2; destination nii
 * byte 3,4; source nii
 */

  tpduCalc[0] = 0x60;
  // BUGGY: tpdu is set to
  tpduCalc[1] = 0x12;
  tpduCalc[2] = 0x75;
  tpduCalc[3] = 0x33;
  tpduCalc[4] = 0x00;

  if(memcmp(tpduCalc, res, _LEN_TPDU) != 0)
  {
    goto lblKO;
  }

  return _LEN_TPDU;
lblKO:
  return -1;
}
static int resMsgTypId(const byte *res) {
	int ret;
	char msgType[2 * _LEN_MSG_TYPE + 1];

	VERIFY(res);

	memset(msgType, 0, 2 * _LEN_MSG_TYPE + 1);
	ret = bin2hex(msgType, res, _LEN_MSG_TYPE);
	CHECK(ret >= 0, lblKO);


#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	communicationPort_usb_string_send("Response msgTypeId: ", msgType, ",");
#endif 



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < 2 * _LEN_MSG_TYPE; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response MessageTypeId[", i, "]: ", msgType[i], ", ");
	}
#endif




	if (strcmp(msgType, dftPmf[m_trn - 1]._isoResMsgId) != 0) {
		goto lblKO;
	}
	return _LEN_MSG_TYPE;
lblKO:
	return -1;
}
static int resBmp(const byte *res, byte *bmp) {
	VERIFY(res);
	VERIFY(bmp);

	memset(bmp, 0, _LEN_MSG_BMP);
	memcpy(bmp, res, _LEN_MSG_BMP);




#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_MSG_BMP; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response BitMap[", i, "]: ", bmp[i], ", ");
	}
#endif



	return _LEN_MSG_BMP;
}
static int resPan(const byte *res, char* _track2Data, int _IsoMsgType) {

	int ret;
	char track2Pan[_LEN_PAN + 1] = { 0 };
	char res_Pan[_LEN_PAN + 1];

	if (_IsoMsgType == isoQRGenerate) {
		strcpy((char*)track2Pan, "5022291073773838");
	}
	else if (_IsoMsgType == isoEmvFinancial) {
		common_extractEmvCardNumber((char*)_track2Data, (char*)track2Pan);
	}
	else {
		common_ExtractCardNumber((char *)_track2Data, (char *)track2Pan);
	}

	ret = bin2hex(res_Pan, res, _LEN_PAN / 2);
	CHECK(ret >= 0, lblKO);

	if (memcmp(res_Pan + 2, track2Pan, _LEN_PAN / 2) != 0)
		goto lblKO;









#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_PAN; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response Pan[", i, "]: ", res_Pan[i], ", ");
	}
#endif 








	return _LEN_PAN / 2;
lblKO:
	return -1;
}
static int resPrcCde(const byte *res, int nPrcCde) {
	byte prcCde[_LEN_PRCCDE + 1];
	char temp[7];

	VERIFY(res);
	// BUGGY
	sprintf(temp, "%06d", nPrcCde);
	hex2bin(prcCde, temp, _LEN_PRCCDE);



//#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
	//int i;
	//for (i = 0; i < _LEN_PRCCDE; i++) {
	//	communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response ProcessCode[", i, "]: ", prcCde[i], ", ");
	//}
	//communicationPort_usb_string_send("processCode: ", temp, ", ");
//#endif 



	//if (m_trn != isoManagement && m_trn != isoVerifyCharge) {
	//	if (memcmp(prcCde, res, _LEN_PRCCDE) != 0) {
	//		
	//		goto lblKO;
	//	}
	//}
	if (m_trn != isoManagement && m_trn != isoVerifyCharge) {
		if (memcmp(prcCde, res, _LEN_PRCCDE) != 0) {

			//This is bug and must be correct
			if (m_trn == isoIsacoFinancial) {
				return _LEN_PRCCDE;
			}
			//This is bug and must be correct


			goto lblKO;
		}
	}







#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int j;
	for (j = 0; j< _LEN_PRCCDE; j++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response ProcessCode[", j, "]: ", prcCde[j], ", ");
	}
#endif 

	
	return _LEN_PRCCDE;
lblKO:
	return -1;
}
static int resAmount(const byte *res, char* pAmt) {
	int ret;
	char amt[_LEN_AMT + 1];

	VERIFY(res);

	memset(amt, 0, sizeof(amt));

	ret = bin2hex(amt, res, _LEN_AMT / 2);
	CHECK(ret >= 0, lblKO);

	// we need this amount
	strcpy(pAmt, amt);




#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	//int i;
	//for (i = 0; i < _LEN_AMT; i++) {
	//	communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response Amount[", i, "]: ", amt[i], ", ");
	//}
	communicationPort_usb_string_send("Response Amount: ", pAmt, ", ");
	//amountValue = atoi(pAmt);
	//communicationPort_usb_int_sendAsDecimal("Amount: ", amountValue, ", ");
#endif 









	return _LEN_AMT / 2;
lblKO:
	return -1;
}
static int resField7(const byte* res, char* pData)
{
	char data[_LEN_FIELD7 + 1];
	int ret;

	memset(data, 0, _LEN_FIELD7 + 1);

	ret = bin2hex(data, res, _LEN_FIELD7 / 2);
	CHECK(ret >= 0, lblKO);

	strcpy(pData, data);

	return _LEN_FIELD7 / 2;
lblKO: return -1;
}
static int resSequenceNumber(const byte *res, unsigned long traceNumber) {
	int ret;
	card stan;
	byte seqNum[_LEN_SEQ_NUM + 1];

	VERIFY(res);



	stan = traceNumber;
  
	ret = num2bcd(seqNum, stan, _LEN_SEQ_NUM);
	CHECK(ret >= 0, lblKO);


	thisRecievingTransactionUniqueData.traceNumber = 0;
	thisRecievingTransactionUniqueData.traceNumber = traceNumber;

	if (memcmp(seqNum, res, _LEN_SEQ_NUM) != 0) {
		goto lblKO;
	}





#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_SEQ_NUM; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response TraceNumber[", i, "]: ", seqNum[i], ", ");
	}
#endif 


	return _LEN_SEQ_NUM;
lblKO:
	return -1;
}
//This is main function before changing for reversal date and time
static int resCurrentTime1(const byte *res) {
	enum {size = 3};
	int ret;
	char time[size * 2 + 1], timeSec[3], timeMin[3], timeHou[3];
	DateTime dt;

	VERIFY(res);

	switch (m_trn) {
	case isoManagement:
	case isoReversal:
	case isoReversalCharge:
		return size;
	}

	terminal_getDateTime(&dt);

	ret = bin2hex(time, res, size);
	if (ret <= 0)
		return -1;

	strncpy(timeHou, time, 2);
	timeHou[2] = '\0';
	strncpy(timeMin, time + 2, 2);
	timeMin[2] = '\0';
	strncpy(timeSec, time + 4, 2);
	timeSec[2] = '\0';

	dt.hour = atoi(timeHou);
	dt.minutes = atoi(timeMin);
	dt.seconds = atoi(timeSec);

	terminal_setDateTime(&dt);

	return size;
}
static int resCurrentTime(const byte *res,  Transaction* pti) {
	enum { size = 3 };
	int ret;
	char time[size * 2 + 1];
	char timeSec[3];
	char timeMin[3];
	char timeHou[3];
	DateTime dt;

	VERIFY(res);

	switch (m_trn) {
	case isoManagement:
	case isoVerify:
	case isoReversal:
	case isoReversalCharge:
	
		return size;
	}

	//terminal_getDateTime(&dt);
	memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));

	ret = bin2hex(time, res, size);
	if (ret <= 0)
		return -1;

	strncpy(timeHou, time + 0, 2);
	timeHou[2] = '\0';
	strncpy(timeMin, time + 2, 2);
	timeMin[2] = '\0';
	strncpy(timeSec, time + 4, 2);
	timeSec[2] = '\0';

	dt.hour = atoi(timeHou);
	dt.minutes = atoi(timeMin);
	dt.seconds = atoi(timeSec);

	if (!(pti->cIsoMsgType == isoQRGenerate || pti->cIsoMsgType == isoQRLastInquiry || pti->cIsoMsgType == isoQR10LastInquiry || pti->cIsoMsgType == isoFuelStationInquiryTheLast10Transactions)


		) {
		terminal_setDateTime(&dt);
	}

	memcpy(&pti->gregorianDateTime, &dt, sizeof(dt));



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < 6; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response Time[", i, "]: ", time[i], ", ");
	}
#endif 





	return size;
}
//This is main function before changing for reversal date and time
static int resCurrentDate1(const byte *res,  Transaction* pti) { //v2.2.29-PF990618
  enum {size = 2};
  int ret;
  char date[size * 2 + 1], dateDay[3], dateMon[3];
  DateTime dt;

  VERIFY(res);

  switch (m_trn) {
	case isoManagement:
	case isoReversal:
	case isoReversalCharge:
		return size;
	}

  ret = bin2hex(date, res, size);
  CHECK(ret > 0, lblKO);

  //terminal_getDateTime(&dt);
  memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));

  strncpy(dateMon, date, 2);
  dateMon[2] = '\0';
  strncpy(dateDay, date + 2, 2);
  dateDay[2] = '\0';

  dt.month = atoi(dateMon);
  dt.day = atoi(dateDay);

  if (!(pti->cIsoMsgType == isoQRGenerate || pti->cIsoMsgType == isoQRLastInquiry || pti->cIsoMsgType == isoQR10LastInquiry || pti->cIsoMsgType== isoFuelStationInquiryTheLast10Transactions)) //v2.2.29-PF990618
  {
	  terminal_setDateTime(&dt);
  }
  memcpy(&pti->gregorianDateTime, &dt, sizeof(dt));
  dateTime_convertDateFromGregorianToPersian(&pti->solarDateTime,&pti->gregorianDateTime);


  return size;
lblKO:
  return -1;
}
static int resCurrentDate(const byte *res, Transaction* pti) {
	enum { size = 2 };
	int ret;
	char date[size * 2 + 1];
	char dateDay[3];
	char dateMon[3];
	DateTime dt;

	VERIFY(res);

	switch (m_trn) {
	case isoManagement:
	case isoVerify:
	case isoReversal:
	case isoReversalCharge:
		return size;
	}

	ret = bin2hex(date, res, size);
	CHECK(ret > 0, lblKO);

	//memcpy(datTim + 4, date, size * 2);
	// terminal_getDateTime(&dt);
	memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));

	strncpy(dateMon, date, 2);
	dateMon[2] = '\0';
	strncpy(dateDay, date + 2, 2);
	dateDay[2] = '\0';

	dt.month = atoi(dateMon);
	dt.day = atoi(dateDay);

	if (!(pti->cIsoMsgType == isoQRGenerate ||
		pti->cIsoMsgType == isoQRLastInquiry ||
		pti->cIsoMsgType == isoQR10LastInquiry ||
		pti->cIsoMsgType == isoFuelStationInquiryTheLast10Transactions)) {

		DEBUG("settime");
		terminal_setDateTime(&dt);
	}
	memcpy(&pti->gregorianDateTime, &dt, sizeof(dt));
	dateTime_convertDateFromGregorianToPersian(&pti->solarDateTime, &pti->gregorianDateTime);


#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < 4; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response Date[", i, "]: ", date[i], ", ");
	}
#endif 
	return size;
lblKO:
	return -1;
}
static int resEntryMode(const byte *res) {
  VERIFY(res);

  return _LEN_ENT_MODE;
}
static int resNii(const byte *res) {
	VERIFY(res);
	return _LEN_NII / 2;
}
static int resConditionCode(const byte *res) {
	VERIFY(res);

	if (res[0] != 0x00) {// pos condition code is always 0
		goto lblKO;
	}

	return 1;
lblKO:
	return -1;
}
static int resPriData35(const byte *res) {
	int ret = 0;
	card len;
	byte lenAd[_LEN_LLVAR + 1];

	VERIFY(res);

	memcpy(lenAd, res, _LEN_LLVAR);
	ret = bcd2num(lenAd, &len, 1);
	CHECK(ret >= 0, lblKO);




	return (int)(len + 1) / 2 + _LEN_LLVAR - 1;
lblKO:
	return -1;
}
static int resRetRefNum(const byte *res, char* sRefrenceNum) {
	char rrn[_LEN_RRN + 1];

	VERIFY(res);

	memset(rrn, 0, _LEN_RRN + 1);
	memcpy(rrn, res, _LEN_RRN);

	//BUGGY: if needed to save rrn do it now
	strcpy(sRefrenceNum, rrn);

	memset(thisRecievingTransactionUniqueData.referenceNumber, 0, sizeof(thisRecievingTransactionUniqueData.referenceNumber));
	memcpy(thisRecievingTransactionUniqueData.referenceNumber, sRefrenceNum, MAXIMUM_NUMBER_OF_REFERENCE_NUMBER);




#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_RRN; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response Rrn[", i, "]: ", rrn[i], ", ");
	}
#endif 




	return _LEN_RRN;
}
static int resAutIdRes(const byte *res, char* sAutIdRes) {
	char autIdRes[_LEN_AUTHID_RES + 1];

	VERIFY(res);

	memset(autIdRes, 0, _LEN_AUTHID_RES + 1);
	memcpy(autIdRes, res, _LEN_AUTHID_RES);

	//BUGGY: if needed to save AuthIDRes do it now
	strcpy(sAutIdRes, autIdRes);






#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_AUTHID_RES; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response AuthIdRes[", i, "]: ", autIdRes[i], ", ");
	}
#endif
	return _LEN_AUTHID_RES;
}
static int resResCde(const byte *res, int* pResCode) {
	int ret;
	char resCde[_LEN_RESCDE + 1];
	
	VERIFY(res);
	memset(resCde, 0, sizeof(resCde));
	memcpy(resCde, res, _LEN_RESCDE);

	//// BUGGY: if needed to save response code, do it now
	ret = atoi(resCde);
	

	*pResCode = ret;
	debug_sendToPort(DEBUG_LEVEL_ON_ISO8583_VALUE, __FILE__, __func__, __LINE__, NULL, "resCde: %s, ret: %d, *pResCode: %d", resCde, ret, *pResCode);



//#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
//	int i;
//	for (i = 0; i < _LEN_RESCDE; i++) {
//		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response ResponseCode[", i, "]: ", resCde[i], ", ");
//	}
//#endif 





	return _LEN_RESCDE;
}
static int resTerminalID(const byte *res, char * termId) {
	byte terminalID[_LEN_TERMINALID + 1];

	VERIFY(res);

	//BUGGY: check terminal ID here
	if (m_trn == isoNormalCharge ||
		m_trn == isoReversalCharge ||
		m_trn == isoVerifyCharge ||
		m_trn == isoDirectCharge) {
		strcpy((char*)terminalID, terminalConfig_getChargeTerminalId());
	}
	else if (m_trn == isoManagement) {
		strcpy((char*)terminalID, "10000001");
	}
	else if (m_trn == isoVerify || m_trn == isoReversal
		||
		m_trn == isoKishLoverFirstMarketVerify || m_trn == isoKishLoverFirstMarketReversal
		||
		m_trn == isoKishLoverSecondMarketVerify || m_trn == isoKishLoverSecondMarketReversal
		) {
		strcpy((char*)terminalID, termId);
	}
	else {
		if (_CharityIndex > 0 && _CharityParentIndex > 0) {
			strcpy((char*)terminalID, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szTerminalID);
		}
		else
			strcpy((char*)terminalID, termId); //990508MM
	}


	strcpy(thisRecievingTransactionUniqueData.terminalId, terminalID);

	fmtPad((char*)terminalID, _LEN_TERMINALID, '\x20');

	if (memcmp(terminalID, res, _LEN_TERMINALID) != 0) {
		goto lblKO;
	}








#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_TERMINALID; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response TerminalId[", i, "]: ", terminalID[i], ", ");
	}
#endif 








	return _LEN_TERMINALID;
lblKO:
	return -1;
}
static int resMerchantID(const byte *res, char * merchantId) {
	byte merchantID[_LEN_MERCHANTID + 1];

	VERIFY(res);

	//BUGGY: 
	switch (m_trn) {
	case isoNormalCharge:
	case isoReversalCharge:
	case isoVerifyCharge:
	case isoDirectCharge:
		strcpy((char*)merchantID, terminalConfig_getChargeMerchantId());
		break;

	case isoManagement:
		strcpy((char*)merchantID, "000000000000000");
		break;

	case isoVerify:
	case isoReversal:
	case isoKishLoverFirstMarketVerify:
	case isoKishLoverFirstMarketReversal:
	case isoKishLoverSecondMarketVerify:
	case isoKishLoverSecondMarketReversal:
		strcpy((char*)merchantID, merchantId);
		break;

	default:
		if (_CharityIndex > 0 && _CharityParentIndex > 0) {
			strcpy((char*)merchantID, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szMerchantID);
		}
		else {
			strcpy((char*)merchantID, merchantId);
		}
		break;
	}
	
	fmtPad((char *)merchantID, _LEN_MERCHANTID, '\x20');

	if (memcmp(merchantID, res, _LEN_MERCHANTID) != 0) {
		goto lblKO;
	}

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_MERCHANTID; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response MerchatnId[", i, "]: ", merchantID[i], ", ");
	}
#endif
	return _LEN_MERCHANTID;
lblKO:
	return -1;
}
static int resPriData48(const byte *res, char *_F48) {
	int ret = 0;
	card len;
	byte lenAd[_LEN_LLVAR + 1] = { 0 };

	memcpy(lenAd, res, _LEN_LLVAR);
	ret = bcd2num(lenAd, &len, _LEN_LLVAR);
	CHECK(ret >= 0, lblKO);

	memcpy(_F48, res + 2, len);

	DEBUG("ResF48");
	DEBUG(_F48);



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	//int i;
	//for (i = 0; i < 1024; i++) {
	//	communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response Field 48[", i, "]: ", _F48[i], ", ");
	//}
	communicationPort_usb_string_send("_F48: ", _F48, ", ");

#endif 

	
	return len + _LEN_LLVAR;
lblKO:
	return -1;
}
static int resPriData54(const byte *res) {
	int ret = 0;
	unsigned long len;
	unsigned char lenAd[_LEN_LLLVAR + 1];

	VERIFY(res);

	memcpy(lenAd, res, _LEN_LLLVAR);
	ret = bcd2num(lenAd, &len, _LEN_LLLVAR);
	CHECK(ret >= 0, lblKO);

	//printBuffer(res,len + lenLLLVAR -1,"54");
	return len + _LEN_LLLVAR - 1;
lblKO:
	return -1;
}
static int resPriData55(const byte* res) {
	int ret = 0;
	unsigned long len;
	unsigned char lenAd[_LEN_LLLVAR + 1];

	VERIFY(res);

	memcpy(lenAd, res, _LEN_LLLVAR);
	ret = bcd2num(lenAd, &len, _LEN_LLLVAR);
	CHECK(ret >= 0, lblKO);

	//printBuffer(res,len + lenLLLVAR -1,"54");
	return len + _LEN_LLLVAR - 1;
lblKO:
	return -1;
}
static int resPriData60(const byte *res, Transaction* pti) {
	int ret = 0, idx = 0;
	card len;
	card lenTemp;
	card lenSerial;
	card lenPin;
	byte lenAd[_LEN_LLLVAR + 1];
	byte lenASerial[_LEN_LLVAR + 1];
	byte lenAPin[_LEN_LLVAR + 1];
	byte tmp[_LEN_CHARGE + 1];
	byte tmpPin[_LEN_CHARGE + 1];
	byte key[_LEN_KEY + 1];

	memcpy(lenAd, res, _LEN_LLVAR);
	ret = bcd2num(lenAd, &len, _LEN_LLVAR);
	CHECK(ret >= 0, lblKO);

	idx += _LEN_LLVAR;
	idx++;// pass number of pin count

	memset(lenASerial, 0, _LEN_LLVAR + 1);
	memcpy(lenASerial, res + idx, 1);
	ret = bcd2num(lenASerial, &lenSerial, 1);
	CHECK(ret >= 0, lblKO);
	idx++;// pass  len serial

	memset(lenAPin, 0, _LEN_LLVAR + 1);
	memcpy(lenAPin, res + idx, 1);
	ret = bcd2num(lenAPin, &lenPin, 1);
	CHECK(ret >= 0, lblKO);
	idx++;// pass len pin

	memset(tmp, 0, _LEN_CHARGE + 1);
	lenTemp = lenSerial / 2;
	if (lenSerial % 2)
		lenTemp++;
	bin2hex((char*)tmp, res + idx, lenTemp);
	tmp[lenSerial] = 0;
	// BUGGY: if needed to save charge serial do it here
	strcpy(pti->serialCode, (char*)tmp);

	idx += lenTemp;

	lenTemp = lenPin / 2;
	if (lenPin % 2)
		lenTemp++;
	memset(tmp, 0, _LEN_CHARGE + 1);
	memset(tmpPin, 0, _LEN_CHARGE + 1);
	memcpy(tmp, res + idx, lenTemp);
	// BUGGY: voucher key is set to "\x11\x11\x11\x11\x11\x11\x11\x11"
	strcpy((char*)key, "\x11\x11\x11\x11\x11\x11\x11\x11");
	stdSED(tmpPin, tmp, key);

	memset(tmp, 0, _LEN_CHARGE + 1);
	bin2hex((char*)tmp, tmpPin, lenTemp);
	tmp[lenPin] = 0;

	// BUGGY: if charge PIN needed to be saved , do it now
	strcpy(pti->chargeCode, (char*)tmp);

	return len + _LEN_LLLVAR - 1;
lblKO:
	return -1;
}
static int resPriData60_GAS(const byte *res) {
	int ret = 0;
	card len;
	byte lenAd[_LEN_LLVAR + 1] = { 0 };

	memcpy(lenAd, res, _LEN_LLVAR);
	ret = bcd2num(lenAd, &len, _LEN_LLVAR);
	CHECK(ret >= 0, lblKO);

	parse_Gas_Movaze((char *)res + 2, strlen((char *)res + 2), &g_GasMovazeObj);

	return len + _LEN_LLVAR;
lblKO:
	return -1;
}
static int resPriData63_GAS(const byte *res) {
	int ret = 0;
	card len;
	byte lenAd[_LEN_LLVAR + 1] = { 0 };

	memcpy(lenAd, res, _LEN_LLVAR);
	ret = bcd2num(lenAd, &len, _LEN_LLVAR);
	CHECK(ret >= 0, lblKO);

	parse_Gas_Silandr((char *)res + 2, strlen((char *)res + 2), &g_GasSilandrObj);

	return len + _LEN_LLVAR;
lblKO:
	return -1;
}
static int resPriData61_QR(const byte* res, char* _F61) {
	int ret = 0;
	card len;
	byte lenAd[_LEN_LLVAR + 1] = { 0 };

	memcpy(lenAd, res, _LEN_LLVAR);
	ret = bcd2num(lenAd, &len, _LEN_LLVAR);
	CHECK(ret >= 0, lblKO);

	memcpy(_F61, res + 2, len);
	return len + _LEN_LLVAR;
lblKO:
	return -1;
}
static int resPriData61(const byte *res) {
	int ret = 0;
	char tmp[256] = { 0 };
	char hexResponse[1024] = {0};
	card len;
	byte lenAd[_LEN_LLLVAR + 1];
	char result[800];
	int resultLen;

	VERIFY(res);
	memcpy(lenAd, res, 2);
	ret = bcd2num(lenAd, &len, 2);
	CHECK(ret >= 0, lblKO);

	bin2hex(hexResponse, res + _LEN_LLLVAR - 1, len);
	string_convertHexStringToAsciiString(result, resultLen, hexResponse);


	if (m_trn == isoManagement) {
		memset(m_managementCenter.response, 0, sizeof(m_managementCenter.response));
		memcpy(m_managementCenter.response, result, len);
	}
	return len + _LEN_LLLVAR - 1;
lblKO:
	return -1;
}
static int resPriData62(const byte *res, Transaction* pti) {
	int ret = 0;
	card len;
	byte lenAd[_LEN_LLLVAR + 1];

	VERIFY(res);

	if (m_trn == isoOilInq) {
		char blnce[13] = { 0 };

		memcpy(lenAd, res, _LEN_LLVAR);
		ret = bcd2num(lenAd, &len, _LEN_LLVAR);
		CHECK(ret >= 0, lblKO);

		memset(pti->balance, 0, sizeof(pti->balance));
		memcpy(pti->balance, res + _LEN_LLVAR, len);

		DEBUG("F62Len");
		DEBUGDWORD(len);
		DEBUG("OilInqBalance");
		DEBUG(pti->balance);

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
		communicationPort_usb_longLong_sendAsDecimal("len: ", len, ", ");
		communicationPort_usb_string_send("pti->balance: ", pti->balance, ", ");
#endif


	}
	else {
		memcpy(lenAd, res, _LEN_LLLVAR);
		ret = bcd2num(lenAd, &len, _LEN_LLLVAR);
		CHECK(ret >= 0, lblKO);
	}


	//printBuffer(res,len + lenLLLVAR -1,"62");

#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_LLLVAR; i++) {
		communicationPort_usb_characterArray_sendElementAsHexaDecimal("Response Field48[", i, "]: ", lenAd[i], ", ");
	}
	communicationPort_usb_longLong_sendAsDecimal("Response Amount: ", len, ", ");
#endif
	return len + _LEN_LLLVAR - 1;
lblKO:
	return -1;
}
//This is true
static int resPriData63_1(const byte* res) {
	int ret = 0;
	unsigned long len;
	unsigned char lenAd[2 + 1];

	VERIFY(res);

	memset(_F63, 0, ARRAY_LENGTH(_F63));
	memcpy(lenAd, res, 2);
	ret = bcd2num(lenAd, &len, 2);
	CHECK(ret >= 0, lblKO);

	//DEBUGDWORD(len);
	//memcpy(_F63, res, len + 2);
	memcpy(_F63, res+2, len );
	//BUGGY: if needed to save field 63 do it here

	//mapPut(traF63, res, len + _LEN_LLLVAR - 1);
	//printBuffer(res,len + lenLLLVAR -1,"63");
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	communicationPort_usb_string_send("_F63: ", _F63, "");
	communicationPort_usb_string_send("res: ", res, "");
#endif
	return len + 2;
lblKO:
	return -1;
}
//This is for testing in Subsidy project
static int resPriData63(const byte* res, char* field63OfTransaction) {
	int ret = 0;
	unsigned long len;
	unsigned char lenAd[2 + 1];

	char temp[1024] = { 0 };

	VERIFY(res);

	memset(_F63, 0, ARRAY_LENGTH(_F63));
	memcpy(lenAd, res, 2);
	ret = bcd2num(lenAd, &len, 2);
	CHECK(ret >= 0, lblKO);


	communicationPort_usb_int_sendAsDecimal("res", res, "");
	communicationPort_usb_int_sendAsDecimal("len: ", ret, "");

	//====================This is unused, what is its usage========================
	memcpy(_F63, res, len + 2);
	communicationPort_usb_string_send("_F63", _F63, "");
	//memcpy(_F63, res + 2, len);
	//====================This is unused, what is its usage========================
	
	ret = bin2hex(temp, res + 2, len);
	communicationPort_usb_string_send("temp: ", _F63, "");
	CHECK(ret >= 0, lblKO);
	strcpy(field63OfTransaction, temp);
	//BUGGY: if needed to save field 63 do it here
	//mapPut(traF63, res, len + _LEN_LLLVAR - 1);
	//printBuffer(res,len + lenLLLVAR -1,"63");
#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	communicationPort_usb_string_send("temp: ", temp, "");
	//communicationPort_usb_string_send("field63OfTransaction: ", field63OfTransaction, "");
#endif


	return len + 2;
lblKO:
	return -1;
}
static int resMac(const byte *res, int len) {
	enum {
		maxLenght = 256
	};
	byte mac4dig[_LEN_MACBLK + 1];
	byte macCalc[_LEN_MACBLK + 1];
	byte macRecv[_LEN_MACBLK + 1];

	VERIFY(res);


	memcpy(macRecv, res + len, _LEN_MACBLK);

	memset(mac4dig, 0, _LEN_MACBLK + 1);
	memset(macCalc, 0, _LEN_MACBLK + 1);

	return _LEN_MACBLK;
}
//#define _Debug_PRT_RES_
int iso8583Message_unpackMessage(const unsigned char* res, int len, Transaction* transaction) {
	return monitor_ecd_unpackMessage(res, len, transaction);
#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
	communicationPort_usb_string_send("Entrance to: ", "iso8583Message_unpackMessage()", ", ");
#endif
	int ret;
	int pos = 0;
	byte idx;
	byte bmp[_LEN_MSG_BMP];
	VERIFY(res);
#ifdef _DEBUG_ON_RS232
	{
		char buff[2048] = "\nData:";
		char slen[2], slencnv[11] = "\nLen:";

		slen[0] = ((char*)&len)[1];
		slen[1] = ((char*)&len)[0];
		bin2hex(slencnv + 5, (byte*)slen, 2);
		slencnv[9] = '\n';
		slencnv[10] = '\0';
		DEBUG_RS232(slencnv);
		bin2hex(buff + 6, res, len);
		DEBUG_RS232(buff);
	}
#endif

#ifdef _DEBUG_PRINT_TRANS
	DEBUGDWORD(len);
	{
		char buff[2048];
		bin2hex(buff, res, len);
		ScrCls();
		PrnStr("%s\n", buff);
		printer_start();
		PrnInit();
	}
#endif


#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
	{
		communicationPort_usb_string_send("recieving message to network<<<<<<<<<<<<<<<---------------", "", "");

		char buff[2048] = "\nData:";
		char slen[2];
		char slencnv[11] = "\nLen:";

		slen[0] = ((char *)&len)[1];
		slen[1] = ((char *)&len)[0];
		bin2hex(slencnv + 5, (byte *)slen, 2);
		slencnv[9] = '\n';
		slencnv[10] = '\0';
		communicationPort_usb_string_send("slencnv: ", slencnv, ", ");
		bin2hex(buff + 6, res, len);
		communicationPort_usb_string_send("buff: ", buff, ", ");
	}
#endif


#ifdef _Debug_PRT_RES_
	prtS("<--TPDU");
#endif
	//tpdu header
	CHECK(len >= _LEN_TPDU, lblKO);
	//  ret = resTpdu(res);
	//  CHECK(ret >= 0, lblKO);
	ret = _LEN_TPDU;
	MOVE;
	//================================================================================================
#ifdef _Debug_PRT_RES_
	prtS("<--MTI");
#endif
	CHECK(len >= _LEN_MSG_TYPE, lblKO);
	ret = resMsgTypId(res);
	CHECK(ret >= 0, lblKO);
	MOVE;
	//================================================================================================
#ifdef _Debug_PRT_RES_
	prtS("<--BMP");
#endif
	//bitmap
	CHECK(len >= _LEN_MSG_BMP, lblKO);
	ret = resBmp(res, bmp);
	CHECK(ret >= 0, lblKO);
	MOVE;
	//================================================================================================
	//fetch fileds
	for (idx = 2; idx <= _LEN_MSG_BMP * 8; idx++) {
		if (bitTest(bmp, idx)) {
#ifdef _DEBUG_PRINT_TRANS
			{
				char buff[2048];
				bin2hex(buff, res, len);
				ScrCls();
				PrnStr("%d\n", idx);
				printer_start();
				PrnInit();
			}
#endif

			switch (idx) {

			case 2://<! pan
#ifdef _Debug_PRT_RES_
				prtS("<--2");
#endif
				CHECK(len >= _LEN_PAN, lblKO);
				ret = resPan(res, transaction->track2, transaction->cIsoMsgType);
				CHECK(ret >= 0, lblKO);
				break;

			case 3://<! Processing Code
#ifdef _Debug_PRT_RES_
				prtS("<--3");
#endif
				CHECK(len >= _LEN_PRCCDE, lblKO);
				ret = resPrcCde(res, transaction->processCode);
				CHECK(ret >= 0, lblKO);
				break;

			case 4://<! Amount, Trans.
#ifdef _Debug_PRT_RES_
				prtS("<--4");
#endif
				CHECK(len >= _LEN_AMT, lblKO);
				switch (m_trn) {
				case isoBalanceInquiry:
				case isoOilBalance:
					//case isoOilEstelam:
				case isoTermeCardInquiry:
				case isoKishLoverSecondMarketFinancial:
					ret = resAmount(res, transaction->balance);
					break;

				case isoBillPaymentInq:
				case isoIsacoInquiry:
				case isoIsacoFinancial:
				case isoIsacoVerify:
				case isoOilInq:
				case isoGasMenu:
				case isoGasAmount:
				case isoKishLoverSecondMarketInquiery:
					ret = resAmount(res, transaction->amount);
					break;
				case isoNormalCharge:
				case isoDirectCharge:
					strcpy(transaction->balance, transaction->amount), ret = resAmount(res, transaction->amount);
					break;
				default:
					ret = _LEN_AMT / 2;
					break;
				}
				CHECK(ret >= 0, lblKO);

				break;

			case 7://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--7");
				//tmrPause(3);
#endif
				
				ret = resField7(res, transaction->field07);
				CHECK(ret >= 0, lblKO);
				break;

			case 11://<! Systems Trace No
#ifdef _Debug_PRT_RES_
				prtS("<--11");
#endif
				CHECK(len >= _LEN_SEQ_NUM, lblKO);
				ret = resSequenceNumber(res, transaction->traceNumber);
				CHECK(ret >= 0, lblKO);
				break;

			case 12://<! Time, Local Trans.
#ifdef _Debug_PRT_RES_
				prtS("<--12");
#endif
				CHECK(len >= 3, lblKO);
				ret = resCurrentTime(res, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 13://<! Date, Local Trans.
#ifdef _Debug_PRT_RES_
				prtS("<--13");
#endif
				CHECK(len >= 2, lblKO);
				ret = resCurrentDate(res, transaction);
				CHECK(ret >= 0, lblKO);
				break;

			case 22://<! POS Entry Mode
#ifdef _Debug_PRT_RES_
				prtS("<--22");
#endif
				CHECK(len >= _LEN_ENT_MODE, lblKO);
				ret = resEntryMode(res);
				CHECK(ret >= 0, lblKO);
				break;

			case 24://<! NII
#ifdef _Debug_PRT_RES_
				prtS("<--24");
#endif
				CHECK(len >= _LEN_NII / 2, lblKO);
				ret = resNii(res);
				CHECK(ret >= 0, lblKO);
				break;

			case 25://<! POS Condition Code
#ifdef _Debug_PRT_RES_
				prtS("<--25");
#endif
				CHECK(len >= 1, lblKO);
				ret = resConditionCode(res);
				CHECK(ret >= 0, lblKO);
				break;

			case 35://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--35");
#endif
				ret = resPriData35(res);
				// DEBUGDWORD(ret);
				CHECK(ret >= 0, lblKO);
				break;

			case 37://<! Retrieval Ref. No.
#ifdef _Debug_PRT_RES_
				prtS("<--37");
				//tmrPause(3);
#endif
				CHECK(len >= _LEN_RRN, lblKO);
				ret = resRetRefNum(res, transaction->referenceNumber);
				CHECK(ret >= 0, lblKO);
				break;

			case 38://<! Auth. Id. Response
#ifdef _Debug_PRT_RES_
				prtS("<--38");
				//tmrPause(3);
#endif
				CHECK(len >= _LEN_AUTHID_RES, lblKO);
				ret = resAutIdRes(res, transaction->szAutIdRes);
				CHECK(ret >= 0, lblKO);
				break;

			case 39://<! Response Code
#ifdef _Debug_PRT_RES_
				prtS("<--39");
				//tmrPause(3);
#endif
				CHECK(len >= _LEN_RESCDE, lblKO);
				ret = resResCde(res, &transaction->actionCode);
				CHECK(ret >= 0, lblKO);
				break;

			case 41://<! Terminal Id
#ifdef _Debug_PRT_RES_
				prtS("<--41");
				//tmrPause(3);
#endif
				CHECK(len >= _LEN_TERMINALID, lblKO);
				ret = resTerminalID(res, transaction->terminalId);
				//DEBUG((char *)res);
				CHECK(ret >= 0, lblKO);

				break;

			case 42://<! Card Acq. Id
#ifdef _Debug_PRT_RES_
				prtS("<--42");
				//tmrPause(3);
#endif
				CHECK(len >= _LEN_MERCHANTID, lblKO);
				ret = resMerchantID(res, transaction->merchantId);
				//DEBUG((char *)res);
				CHECK(ret >= 0, lblKO);

				break;

				/*BUGGY*/
			case 46:
#ifdef _Debug_PRT_RES_
				prtS("<--46");
				//tmrPause(3);
#endif
				//CHECK(len >= _LEN_MERCHANTID, lblKO);
				//ret = resMerchantID(res, transaction->szMerchantID);
				//DEBUG((char *)res);
				//CHECK(ret >= 0, lblKO);


				break;

				/*BUGGY*/
			case 48:
#ifdef _Debug_PRT_RES_
				prtS("<--48");
#endif

				switch (transaction->cIsoMsgType) {
				case isoQRGenerate:
				case isoQRLastInquiry:
				case isoQR10LastInquiry:
					ret = resPriData48(res, Tran_QR_Info->_F48);
					break;
				case isoFuelStationInquiryTheLast10Transactions:
					ret = resPriData48(res, fuelStation->field48);
					break;
				//case isoOilSale:
				case isoOilInq:
				case isoOilEstelam:
				case isoOilBalance:
					ret = resPriData48(res, Tran_Oil_Info->_F48);
					break;

				case isoIsacoInquiry:
				case isoIsacoFinancial:
				case isoFuelFinancial:
				case isoFuelVerify:
				case isoTermeCardFinancial:
				case isoKishLoverFirstMarketFinancial:
				case isoKishLoverSecondMarketInquiery:
				case isoKishLoverSecondMarketFinancial:
					ret = resPriData48(res, transaction->field48);
#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS
					communicationPort_usb_string_send("field 48 response: ", transaction->field48, "");
#endif
					break;

				case isoIsacoVerify:
					ret = resPriData48(res, transaction->field48);
					if ((strcmp(transaction->field48, "|") == 0)) {
						;
					}
					else if (
						(((strcmp(transaction->isaco.factorNumber, "")) == 0)
						||
						((strcmp(transaction->isaco.serviceCode, "")) == 0))
						) {
						char temporary[50 + 1];
						memset(temporary, 0, sizeof(temporary));
						{
							char input[50 + 1];
							char* output[50 + 1];
							memset(&input[0], 0, 50 + 1);
							memset(&output[0], 0, 50 + 1);
							strcpy(input, transaction->field48);
							utility_parseStringByCharacter(input, "|", output);

							memset(transaction->isaco.factorNumber, 0, sizeof(transaction->isaco.factorNumber));
							memset(transaction->isaco.serviceCode, 0, sizeof(transaction->isaco.serviceCode));

							strcpy(transaction->isaco.factorNumber, output[0]);
							strcat(transaction->isaco.serviceCode, output[1]);
						}
					}				
					break;
				default:
					ret = resPriData62(res, transaction);
					break;
				}



				//if (pti->cIsoMsgType == isoQRGenerate || pti->cIsoMsgType == isoQRLastInquiry || pti->cIsoMsgType == isoQR10LastInquiry) {
				//	ret = resPriData48(res, Tran_QR_Info->_F48);
				//}
				//else if (pti->cIsoMsgType == isoFuelStationInquiryTheLast10Transactions) {
				//	ret = resPriData48(res, fuelStation->field48);
				//}
				//else if (/*pti->cIsoMsgType == isoOilSale || */pti->cIsoMsgType == isoOilInq || pti->cIsoMsgType == isoOilEstelam || pti->cIsoMsgType == isoOilBalance) {
				//	ret = resPriData48(res, Tran_Oil_Info->_F48);
				//}
				//else if (pti->cIsoMsgType == isoIsacoInquiry || pti->cIsoMsgType == isoIsacoFinancial) {
				//	ret = resPriData48(res, pti->field48);
				//}
				//else if (pti->cIsoMsgType == isoIsacoVerify) {
				//	ret = resPriData48(res, pti->field48);
				//	if ((strcmp(pti->field48, "|") == 0)) {
				//	}
				//	else if ((((strcmp(pti->isaco.factorNumber, "")) == 0) || ((strcmp(pti->isaco.serviceCode, "")) == 0))						) {
				//		char temporary[50 + 1];
				//		memset(temporary, 0, sizeof(temporary));
				//		{
				//			char input[50 + 1];
				//			char* output[50 + 1];
				//			memset(&input[0], 0, 50 + 1);
				//			memset(&output[0], 0, 50 + 1);
				//			strcpy(input, pti->field48);
				//			utility_parseStringByCharacter(input, "|", output);
				//
				//			memset(pti->isaco.factorNumber, 0, sizeof(pti->isaco.factorNumber));
				//			memset(pti->isaco.serviceCode, 0, sizeof(pti->isaco.serviceCode));
				//
				//			strcpy(pti->isaco.factorNumber, output[0]);
				//			strcat(pti->isaco.serviceCode, output[1]);
				//		}
				//
				//	}
				//	else {
				//		;
				//	}
				//}
				//else if (pti->cIsoMsgType == isoFuelFinancial || pti->cIsoMsgType == isoFuelVerify) {
				//	ret = resPriData48(res, pti->field48);
				//}
				//else if (pti->cIsoMsgType == isoTermeCardFinancial) {
				//	ret = resPriData48(res, pti->field48);
				//}
				//else {
				//	ret = resPriData62(res, pti);
				//}

				CHECK(ret >= 0, lblKO);
				break;

			case 52://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--52");
				//tmrPause(3);
#endif
				ret = 8;
				CHECK(ret >= 0, lblKO);
				break;

			case 54://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--54");
				//tmrPause(3);
#endif
				ret = resPriData54(res);
				CHECK(ret >= 0, lblKO);
				break;

			case 55://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--55");
				//tmrPause(3);
#endif
				ret = resPriData55(res);
				CHECK(ret >= 0, lblKO);
				break;

			case 60://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--60");
#endif
				if (m_trn == isoGasMenu) {
					ret = resPriData60_GAS(res);
				}
				else {
					ret = resPriData60(res, transaction);
				}
				CHECK(ret >= 0, lblKO);
				break;


			case 61://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--61");
#endif
				if (transaction->cIsoMsgType == isoQRGenerate) {
					ret = resPriData61_QR(res, Tran_QR_Info->_F61);
				}
				else {
					ret = resPriData61(res);
				}
				CHECK(ret >= 0, lblKO);
				break;

			case 62://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--62");
#endif
				if (m_trn != isoOilBalance &&
					/*&& m_trn != isoOilInq &&*/
					m_trn != isoOilEstelam &&
					m_trn != isoGasMenu) {
					ret = resPriData62(res, transaction);
					CHECK(ret >= 0, lblKO);
				}

				break;


			case 63://<! Private Use
#ifdef _Debug_PRT_RES_
				prtS("<--63");
#endif
				if (m_trn != isoOilBalance && m_trn != isoOilInq && m_trn != isoOilEstelam) {
					if (m_trn == isoGasMenu) {
						ret = resPriData63_GAS(res);
					}
					else {
						//ret = resPriData63(res)
						if (transaction->cIsoMsgType != isoSale) {
							ret = resPriData63(res, transaction->field63);
						}
						
						

					}
					CHECK(ret >= 0, lblKO);
				}
				break;


			case 64://<! Message Auth. Code
#ifdef _Debug_PRT_RES_
				prtS("<--64");
#endif
				CHECK(len >= _LEN_MACBLK, lblKO);
				ret = resMac(res - pos + _LEN_TPDU, pos - _LEN_TPDU);
				CHECK(ret >= 0, lblKO);
				break;

			default://<! No function assigned ,error
				goto lblKO;
			}
			MOVE;
		}
	}
	return 0;
lblKO:
	return -1;
}
bool isThisRecievingTransactionForThisSendingTransaction() {
	return monitor_ecd_isMatchingResponse();
	return (
		(thisSendingTransactionUniqueData.traceNumber == thisRecievingTransactionUniqueData.traceNumber)
		//&&
		//(strcmp(thisSendingTransactionUniqueData.referenceNumber, thisRecievingTransactionUniqueData.referenceNumber) == 0)
		&&
		(strcmp(thisSendingTransactionUniqueData.terminalId, thisRecievingTransactionUniqueData.terminalId) == 0)
		);
}



