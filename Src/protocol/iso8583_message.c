#include "protocol/iso8583_message.h"
#include "pal/pal_system.h"
#include "hps/memory/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(iso_tpdu_pool, 16u, 4u)
#include "protocol/monitor_ecd_bridge.h"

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
	{isoBalanceInquiry,		"Balance Inquiry",						"310000",	"0100",	"0110",	"3,11,22,24,25,35,41,42,52",						"3,4,11,12,13,24,37,38,39,41"				}, //isoBalanceInquiry
	//=================================================================================================================================================================================================================================
	{isoSale,				"Purchase",													"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSale	
	//=================================================================================================================================================================================================================================
	{isoSalewID,			"Sale with ID",						"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSalewID	
	//=================================================================================================================================================================================================================================
	{isoBillPaymentInq,		"Bill Payment",							"190000",	"0100",	"0110",	"3,11,22,24,25,35,41,42,63",						"3,4,11,12,13,24,37,38,39,41,63"				}, //isoBillPaymentInq
	{isoBillPayment,		"Bill Payment",							"170000",	"0200",	"0210",	"3,4,11,12,13,22,24,25,35,37,41,42,52,54,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41,54"}, //isoBillPayment
	//=================================================================================================================================================================================================================================
	{isoNormalCharge,				"Charge",													"150000",	"0200",	"0210",	"3,4,11,12,13,22,24,25,35,41,42,48,52,62,63",		"3,4,11,12,13,24,37,38,39,41,42,60"				}, //isoNormalCharge	
	//=================================================================================================================================================================================================================================
	{isoVerify,				"Verify",										"000000",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoVerify
	//=================================================================================================================================================================================================================================
	{isoReversal,			"Reversal",															"000000",	"0400",	"0410",	"3,4,11,22,24,25,35,41,42,52,62,63",				"3,11,12,13,24,39,41"							}, //isoReversal	
	//=================================================================================================================================================================================================================================
	{isoReversalCharge,		"Charge",													"150000",	"0400",	"0410",	"3,4,11,12,13,22,24,25,35,41,42,48,52,62,63",		"3,4,11,12,13,24,37,38,39,41"					}, //isoReversalCharge
	//=================================================================================================================================================================================================================================
	{isoManagement,			"Management",											"999999",	"0300",	"0310",	"3,11,22,24,25,35,41,42,52,60",						"3,12,13,61"},
	//=================================================================================================================================================================================================================================
	{isoVerifyCharge,		"Verify",										"000000",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoVerify
	//=================================================================================================================================================================================================================================
	{isoDirectCharge,		"Direct Top-Up",	"930000",	"0200",	"0210",	"3,4,11,12,13,22,24,25,35,41,42,48,52,61,62,63",	"3,4,11,12,13,24,37,38,39,41,42,60"				}, //isoDirectCharge
	//=================================================================================================================================================================================================================================
	{isoSale,		"Parmiss Sale",			"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,60,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSale
	//=================================================================================================================================================================================================================================
	{isoSale,				"Fuel Purchase",								"330000",	"0100",	"0110",	"3,11,22,24,25,35,37,41,42,48,52,63",				"3,4,11,22,24,25,35,37,39,41,42,48,52,62,63"	}, //isoSale 
	{isoSale,			"Fuel Balance",						"340000",	"0100",	"0110",	"3,11,22,24,25,35,37,41,42,48,52,63",				"3,4,11,22,24,25,35,37,39,41,42,48,52,62,63"	}, //isoSale
	{isoSale,			"Purchase",													"170005",	"0200",	"0210",	"3,4,11,22,24,25,35,37,41,42,48,52,63",				"3,4,11,12,13,24,37,38,39,41,42"				}, //isoSale 
	{isoSale,			"Purchase Inquiry",						"190007",	"0100",	"0110",	"3,11,22,24,25,35,41,42,48,52",						"3,4,11,22,24,25,35,37,39,41,42,48,52"			}, //isoSale 
	{isoSale,			"Fuel Purchase",								"190004",	"0100",	"0110",	"3,11,22,24,25,35,37,41,42,52,63",					"3,4,11,22,24,25,35,37,39,41,42,52,63"			},
	{isoSale,			"Fuel Purchase",								"190038",	"0100",	"0110",	"3,11,22,24,25,35,37,41,42,48,52,63",				"3,4,11,22,24,25,35,37,39,41,42,52"			},
	{isoSale,			"Purchase",													"190004",	"0200",	"0210",	"3,4,11,22,24,25,35,37,41,42,48,52",				"3,4,11,12,13,24,37,38,39,41,42,46"				}, //isoSale 
	//=================================================================================================================================================================================================================================
	{isoSale,			"QR Purchase",							"999001",	"0100",	"0110",	"2,3,4,11,12,13,37,41,42,48",						"2,3,4,11,12,13,37,39,41,42,48,61"				}, //isoSale
	{isoSale,		"Last Inquiry",							"999002",	"0100",	"0110",	"2,3,4,11,12,13,37,41,42,48",						"2,3,4,11,12,13,37,39,41,42,48"					}, //isoSale
	{isoSale,	"Last 10 Inquiry",				"999003",	"0100",	"0110",	"2,3,4,11,12,13,37,41,42,48",						"2,3,4,11,12,13,37,39,41,42,48"					}, //isoSale
	//=================================================================================================================================================================================================================================
	//{(-999),		"Purchase",													"170002",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,48,52,62,63",				"3,4,11,12,13,22,24,25,38,39,41"				}, //(-999)
	//{(-999),		"Verify",										"170002",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //(-999)
	//=================================================================================================================================================================================================================================
	//=================================================================================================================================================================================================================================
	//=================================================================================================================================================================================================================================
	{ isoSale,	"Balance Inquiry",						"100023",	"0100",	"0110",	"3,11,12,13,22,24,25,35,41,42,48,52",					"3,4,11,12,13,24,37,38,39,41" }, //isoBalanceTermeh
	{ isoSale,"Purchase",													"100022",	"0200",	"0210",	"3,4,11,12,13,22,24,25,35,41,42,48,52,62,63",			"3,4,11,12,13,22,24,25,38,39,41" }, //isoSaleTermeh
	//=================================================================================================================================================================================================================================
	{isoSale,		"Purchase",												"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,55,56,61,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41,63"		}, //isoEmv
	{isoSale,			"Verify",									"000000",	"0220",	"0230",	"2,3,4,11,12,13,14,22,24,25,37,38,41,42,44,55,61,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"			}, //isoVerify
	{isoSale,		"Reversal",														"000000",	"0400",	"0410",	"2,3,4,11,14,22,24,25,41,42,55,56,62",						"3,4,11,12,13,24,37,38,39,41"				}, //isoReversal	
	//=================================================================================================================================================================================================================================
	{isoSale,				"Purchase",												"000000",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,52,62,63",				"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSale
	//=================================================================================================================================================================================================================================
	{isoSale,	"Purchase",										"190034",	"0200",	"0210",	"3,4,11,22,24,25,35,41,42,48,52,62,63",				"3,4,11,12,13,22,24,25,35,37,39,41,42,48,52,62,63"				}, //isoSaleOfKishLoverFirstMarket
	{isoSale,		"Verify",							"190034",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSale
	{isoSale,	"Reversal",												"190034",	"0400",	"0410",	"3,4,11,22,24,25,35,41,42,48,52,62,63",				"3,11,12,13,24,39,41"							}, //isoSale
	//=================================================================================================================================================================================================================================
	{isoSale,	"Inquiry",								"190034",	"0100",	"0110",	"3,7,11,12,13,35,41,42,48",							"3,7,11,12,13,35,37,39,41,42,48"						}, //isoSale
	//3,4,7,11,12,13,35,37,39,41,42,48
	//0011 0010 0011 1000 0000 0000 0000 0000 0010 1010 1100 0001 0000 0000 0000 0000
	{isoSale,	"Purchase",										"190034",	"0200",	"0210",	"3,4,7,11,12,13,22,24,25,35,41,42,48,52,62,63",				"3,4,7,11,12,13,22,24,25,37,38,39,41,48"				}, //isoSale
	{isoSale,	"Verify",							"190034",	"0220",	"0230",	"3,4,11,12,13,22,24,25,35,37,38,41,42,48,52,62,63",	"3,4,11,12,13,22,24,25,37,38,39,41"				}, //isoSale
	{isoSale,	"Reversal",												"190034",	"0400",	"0410",	"3,4,7,11,12,13,22,24,25,35,41,42,48,52,62,63",				"3,4,7,11,12,13,24,39,41"							}, //isoSale
	//=================================================================================================================================================================================================================================
	//request: 3 7 11 12 13 22 24 25 35 41 42 48 61 62(age darim) 63
	{isoSale,	"Inquiry",								"190035",	"0100",	"0110",	"3,7,11,12,13,35,41,42,48",							"3,7,11,12,13,35,37,39,41,42,48"						}, //isoSale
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
	pal_system_read_sn(serial);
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
		LOG_DBG(LOG_MOD_ISO, "iso8583Message->data[%d]: 0x%02X,", (int)(i), (unsigned int)(unsigned char)(iso8583Message->data[i]));
	}
	LOG_DBG(LOG_MOD_ISO, "iso8583Message->numberOfBytesInData: %d, ", (int)(iso8583Message->numberOfBytesInData));
	LOG_DBG(LOG_MOD_ISO, "iso8583Message->currentPosition: %d, ", (int)(iso8583Message->currentPosition));
#endif
}
static int reqTpdu(Iso8583Message* thisIso8583Message) {
	int ret;
	//unsigned char tpdu[_LEN_TPDU + 1];
	unsigned char* tpdu = (unsigned char*)iso_tpdu_pool_malloc(sizeof(char) * 6);

	VERIFY(thisIso8583Message);
	/*
	* tpdu is consisted of 3 section;
	* byte 0; is always 0x60
	* byte 1,2; destination nii
	* byte 3,4; source nii
	*/

	if (0) {}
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
		LOG_DBG(LOG_MOD_ISO, "Request Tpdu[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(tpdu[i]));
	}
#endif
	
	ret = iso8583Message_append(thisIso8583Message, tpdu, _LEN_TPDU);
	(void)iso_tpdu_pool_free_ptr(tpdu);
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
	LOG_DBG(LOG_MOD_ISO, "Request msgTypId: %s,", (const char*)(dftPmf[m_trn - 1]._isoReqMsgId));
#endif 

	ret = iso8583Message_append(iso8583Message, msgTypId, _LEN_MSG_TYPE);
	CHECK(ret >= 0, lblKO);





#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_MSG_TYPE; i++) {
		LOG_DBG(LOG_MOD_ISO, "Request MessageTypeId[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(msgTypId[i]));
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





	if ((m_trn == isoSale || m_trn == isoSale || m_trn == isoSale || m_trn == isoSale) && (_discountIndex > 0 || strlen(transaction->field46) > 0)) {//v2.2.30-PF990622
		bitOn(bmp, 46);
	}
	else if ((m_trn == isoVerify || m_trn == isoReversal) && transaction->field46[0] > 0) {
		bitOn(bmp, 46);
	}
	else if (m_trn == isoSale && transaction_kahroba_getPinRequirement(transaction) == false) {
		bitOff(bmp, 52);
	}



	//{
	//	if (transaction_isKahroba(transaction) && (transaction_kahroba_getPinRequirement(transaction) == false)) {
	//		unsignedChar_setBitValueTo0(&bmp[6], 3);//bit 52 should be set to 0 because pinRequirement is false
	//	}
	//}



#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE
	int i;
	for (i = 0; i < _LEN_MSG_BMP; i++) {
		LOG_DBG(LOG_MOD_ISO, "Request BitMap[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(bmp[i]));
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
	if (transaction->cIsoMsgType == isoSale) {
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
	LOG_DBG(LOG_MOD_ISO, "Request Pan: %s, ", (const char*)(szBuffer));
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
	else if (m_trn == isoSale) {
		char szBuffer[7] = { 0 };
			strcpy(szBuffer, "170004");
			pti->processCode = 170004;
		}
			strcpy(szBuffer, "170003");
			pti->processCode = 170003;
		}
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	//Added by Moslehi
	else if (m_trn == isoSale) {
		char szBuffer[7] = { 0 };
			strcpy(szBuffer, "190038");
			pti->processCode = 190038;
		}
			strcpy(szBuffer, "190038");
			pti->processCode = 190038;
		}
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	//Added by Moslehi
	else if (m_trn == isoSale &&
		(
		)
		) {//Gas
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "350000");
		pti->processCode = 350000;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (0) {}
	else if (0) {}
	else if (0) {}
	else if (m_trn == isoSale ) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "100023");
		pti->processCode = 100023;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoSale) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "100022");
		pti->processCode = 100022;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (
		m_trn == isoSale
		||
		m_trn == isoSale
		||
		m_trn == isoSale
		||
		m_trn == isoSale
		||
		m_trn == isoSale
		||
		m_trn == isoSale 
		||
		m_trn == isoSale
		) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "190034");
		pti->processCode = 190034;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}
	else if (m_trn == isoSale) {
		char szBuffer[6 + 1] = { 0 };
		strcpy(szBuffer, "190035");
		pti->processCode = 190035;
		ret = hex2bin(prcCde, szBuffer, _LEN_PRCCDE);
		CHECK(ret >= 0, lblKO);
	}

	


	else {//for isoSale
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
		LOG_DBG(LOG_MOD_ISO, "Request ProcessCode[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(prcCde[i]));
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
	LOG_DBG(LOG_MOD_ISO, "Rquest Amount: %s, ", (const char*)(amtTmp));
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
	case isoSale:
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
		LOG_DBG(LOG_MOD_ISO, "Request DateTime[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(date[i]));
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
		LOG_DBG(LOG_MOD_ISO, "Request TraceNumber[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(seqNum[i]));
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
		LOG_DBG(LOG_MOD_ISO, "Request Time[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(time[i]));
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
		LOG_DBG(LOG_MOD_ISO, "Request Date[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(date[i]));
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
		LOG_DBG(LOG_MOD_ISO, "Request Expire Date[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(expDat[i]));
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
		LOG_DBG(LOG_MOD_ISO, "Request Length[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(lenAd[i]));
	}
	for (i = 0; i < sizeof(dAd); i++) {
		LOG_DBG(LOG_MOD_ISO, "Request Field63[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(dAd[i]));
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
		LOG_DBG(LOG_MOD_ISO, "macData[%d]: 0x%02X,", (int)(j), (unsigned int)(unsigned char)(macData[j]));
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
	LOG_DBG(LOG_MOD_ISO, "Entrance to: iso8583Message_packMessage(), ");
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
					m_trn == isoSale ||
					m_trn == isoSale ||
					m_trn == isoSale ||
					m_trn == isoVerify ||
					m_trn == isoReversal) && terminalConfig.reserved[17] == 0x01) {
					char amt[12 + 1];
					common_AddAmounts(transaction->amount, transaction->balance, amt);
					ret = reqAmount(iso8583Message, amt);
					CHECK(ret >= 0, lblKO);
				}
				else if (m_trn == isoSale) {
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

				//if (transaction->cIsoMsgType == isoSale || transaction->cIsoMsgType == isoSale || transaction->cIsoMsgType == isoSale) {
				//	byte _tmp[12 + 1];
				//	strcpy((char *)_tmp, "123456789012\0") ;
				//	ret = iso8583Message_append(iso8583Message, (byte *)_tmp, strlen((char *)_tmp));
				//	CHECK(ret >= 0, lblKO);
				//}
				//else if (transaction->cIsoMsgType == isoSale || transaction->cIsoMsgType == isoSale || transaction->cIsoMsgType == isoSale) {
				//
				//	byte _tmp[12 + 1];
				//	ret = fmtPad((char*)_tmp, -12, '0');
				//	CHECK(ret >= 0, lblKO);
				//	ret = iso8583Message_append(iso8583Message, (byte*)_tmp, strlen((char*)_tmp));
				//	CHECK(ret >= 0, lblKO);
				//}
				//else if (transaction->cIsoMsgType == isoSale || transaction->cIsoMsgType == isoSale) {
				//	byte _tmp[12 + 1];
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



