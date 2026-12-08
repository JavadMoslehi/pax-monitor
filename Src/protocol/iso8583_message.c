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

transaction_unique_data thisSendingTransactionUniqueData;

transaction_unique_data thisRecievingTransactionUniqueData;

//==================================================================================================



#ifndef VERIFY

#define VERIFY(CND) (CND)

#endif



#ifndef CHECK

#define CHECK(CND,LBL) if (!(CND)) goto LBL;

#endif



typedef struct sPmfRecord {

    unsigned char _iso_tra_typ;

    char*	_isoTrnNme;

    char*	_isoPrcCde;

    char*	_isoReqMsgId;

    char*	_isoResMsgId;

    char*	_isoReqFid;

    char*	_isoResFid;

} t_pmf_record;



//New Iso

//Iso without RRN



static t_pmf_record dftPmf[] = {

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

void iso8583_message_reset(iso8583_message* thisIso8583Message) {

    VERIFY(thisIso8583Message);

    VERIFY(thisIso8583Message->data);

    VERIFY(thisIso8583Message->number_of_bytes_in_data);



    memset(thisIso8583Message->data, 0, thisIso8583Message->number_of_bytes_in_data);

	thisIso8583Message->current_position = 0;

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



void iso8583_message_initialize(iso8583_message* thisIso8583Message, unsigned char *input_array, unsigned short input_array_length) {

    VERIFY(thisIso8583Message);

    VERIFY(input_array);

    VERIFY(input_array_length);



	thisIso8583Message->data = input_array;

	thisIso8583Message->number_of_bytes_in_data = input_array_length;

	thisIso8583Message->current_position = 0;



	iso8583_message_reset(thisIso8583Message);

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

unsigned short iso8583_message_get_number_of_bytes_in_data(const iso8583_message* thisIso8583Message) {

    VERIFY(thisIso8583Message);

    VERIFY(thisIso8583Message->number_of_bytes_in_data);

    return thisIso8583Message->number_of_bytes_in_data;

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

const unsigned char* iso8583_message_get_data(const iso8583_message *thisIso8583Message) {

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

unsigned short iso8583_message_get_current_position(const iso8583_message *thisIso8583Message) {

    VERIFY(thisIso8583Message);

    return thisIso8583Message->current_position;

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

int buf_set(iso8583_message *thisIso8583Message, unsigned char val, unsigned short num) {

	VERIFY(thisIso8583Message);

	VERIFY(thisIso8583Message->data);

	VERIFY(thisIso8583Message->number_of_bytes_in_data);



	CHECK(thisIso8583Message->current_position + num <= thisIso8583Message->number_of_bytes_in_data, lblKO);

	memset(thisIso8583Message->data + thisIso8583Message->current_position, val, num);

	thisIso8583Message->current_position += num;

	return thisIso8583Message->current_position;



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

int iso8583_message_insert_data(iso8583_message* thisIso8583Message, unsigned short insertion_offset, const unsigned char* dataToBeInserted, int number_of_bytes_to_be_inserted) {

	unsigned short number;

	VERIFY(thisIso8583Message);

	VERIFY(thisIso8583Message->data);

	VERIFY(thisIso8583Message->number_of_bytes_in_data);

	VERIFY(insertion_offset <= thisIso8583Message->current_position);



	number = (unsigned short)number_of_bytes_to_be_inserted;//number of bytes from dat to operate

	if (number_of_bytes_to_be_inserted <= 0) {//calculate it if a special case

		VERIFY(number_of_bytes_to_be_inserted >= -1);

		number = (unsigned short)strlen((char*)dataToBeInserted);

	}



	CHECK(thisIso8583Message->current_position + number <= thisIso8583Message->number_of_bytes_in_data, lblKO);//is there enough space?

	if (!number_of_bytes_to_be_inserted) {//special case: add zero at the end

		VERIFY(insertion_offset == thisIso8583Message->current_position);//adding ending zero is valid only in case of append

		CHECK(thisIso8583Message->current_position + number < thisIso8583Message->number_of_bytes_in_data, lblKO);

	}



	if (insertion_offset != thisIso8583Message->current_position) {//if not at the end, the data will be inserted

		memmove(thisIso8583Message->data + insertion_offset + number, thisIso8583Message->data + insertion_offset, thisIso8583Message->current_position - insertion_offset);

	}



	memcpy(thisIso8583Message->data + insertion_offset, dataToBeInserted, number);//now perform the copy operation

	thisIso8583Message->current_position += number;//and move current position

	if (!number_of_bytes_to_be_inserted) {//for the special case append zero

		VERIFY(thisIso8583Message->current_position < thisIso8583Message->number_of_bytes_in_data);

		thisIso8583Message->data[thisIso8583Message->current_position] = 0;

	}

	return thisIso8583Message->current_position;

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

int buf_owr(iso8583_message *buf, word ofs, const unsigned char * dat, int len) {

    int ret;

    word oldPos;



    VERIFY(buf);



    oldPos = buf->current_position;

    buf->current_position = ofs;



    ret = iso8583_message_insert_data(buf, ofs, dat, len);

    CHECK(ret != -1, lblKO);



    if(oldPos > buf->current_position) {

        buf->current_position = oldPos;

    }



    return buf->current_position;



  lblKO:

    // bufIns failed : restore the original position

    buf->current_position = oldPos;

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

int buf_del(iso8583_message *buf, word ofs, int len) {

	VERIFY(buf);

	VERIFY(buf->data);

	VERIFY(buf->number_of_bytes_in_data);

	VERIFY(ofs <= buf->current_position);

	VERIFY(len >= 0);



	if (len == 0 || (ofs + len > buf->current_position)) {    //"erase" all after ofs

		buf->current_position = ofs;

		return buf->current_position;

	}



	memmove(buf->data + ofs, buf->data + ofs + len, buf->current_position - ofs - len);

	buf->current_position -= len;

	return buf->current_position;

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



int iso8583_message_append(iso8583_message* thisIso8583Message, const unsigned char *data, int length_of_data) {

	return iso8583_message_insert_data(thisIso8583Message, thisIso8583Message->current_position, data, length_of_data);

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

int buf_cat(iso8583_message * dst, iso8583_message * src) {

    return iso8583_message_insert_data(dst, dst->current_position, iso8583_message_get_data(src), iso8583_message_get_current_position(src));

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

int buf_cpy(iso8583_message * buf, const unsigned char  * dat, int len) {

	iso8583_message_reset(buf);

    return iso8583_message_append(buf, dat, len);

}



int buf_get(iso8583_message * buf, unsigned char * dat) {

    VERIFY(buf);

    VERIFY(dat);

    VERIFY(buf->data);

    memcpy(dat, buf->data, buf->current_position);

    return buf->current_position;

}



//get number of digits in the numeric value based on base

static unsigned char get_num_len(card num, unsigned char  base) {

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

		len = get_num_len(num, 10);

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

int fmt_pad(char *str, int len, char chr) {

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

		len = get_num_len(num, 16);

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

unsigned char bit_test(const unsigned char *buf, unsigned char idx) {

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

void bit_on(unsigned char * buf, unsigned char  idx) {

	VERIFY(buf);

	VERIFY(idx);

	idx--;

	while (idx >= 8) {

		buf++;

		idx -= 8;

	}

	*buf |= (0x01 << (7 - idx));

}

void bit_off(uint8_t* buf, unsigned char idx) {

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

void std_sed(unsigned char  * dst, unsigned char  * src, unsigned char  * key) {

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

int get_trm_ser_no(char* ser) {

	unsigned char serial[32];



	VERIFY(ser);



	memset(serial, 0, sizeof(serial));

	pal_system_read_sn(serial);

	strcpy(ser, (char*)serial);







	return 0;

}

static int get_tok(char * tok, const char * buf, char sep) { //parse a token from the buffer separated by sep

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

	fmt_pad(dec, -(len * 2), '0');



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

void iso8583_debug(iso8583_message *iso8583Message) {

#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS

	int i;

	for (i = 0; i < iso8583Message->current_position; i++) {

		LOG_DBG(LOG_MOD_ISO, "iso8583Message->data[%d]: 0x%02X,", (int)(i), (unsigned int)(unsigned char)(iso8583Message->data[i]));

	}

	LOG_DBG(LOG_MOD_ISO, "iso8583Message->numberOfBytesInData: %d, ", (int)(iso8583Message->number_of_bytes_in_data));

	LOG_DBG(LOG_MOD_ISO, "iso8583Message->currentPosition: %d, ", (int)(iso8583Message->current_position));

#endif

}

static int req_tpdu(iso8583_message* thisIso8583Message) {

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

		memcpy(tpdu, terminalConfig.transactionSetting.tpdu.bill_payment, sizeof(terminalConfig.transactionSetting.tpdu.bill_payment));

	}

	else {

		memcpy(tpdu, terminalConfig.transactionSetting.tpdu.sale_and_balance, sizeof(terminalConfig.transactionSetting.tpdu.sale_and_balance));

	}

	







#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE

	int i;

	for (i = 0; i < 5; i++) {

		LOG_DBG(LOG_MOD_ISO, "Request Tpdu[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(tpdu[i]));

	}

#endif

	

	ret = iso8583_message_append(thisIso8583Message, tpdu, _LEN_TPDU);

	(void)iso_tpdu_pool_free_ptr(tpdu);

	CHECK(ret >= 0, lblKO);

	return 0;

lblKO:

	return -1;

}

static int req_msg_typ_id(iso8583_message* iso8583Message) {

	int ret;

	unsigned char msg_typ_id[_LEN_MSG_TYPE + 1];



	VERIFY(iso8583Message);

	memset(msg_typ_id, 0, _LEN_MSG_TYPE + 1);

	// BUGGY

	ret = hex2bin(msg_typ_id, dftPmf[m_trn - 1]._isoReqMsgId, _LEN_MSG_TYPE);

	CHECK(ret >= 0, lblKO);







#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE

	LOG_DBG(LOG_MOD_ISO, "Request msgTypId: %s,", (const char*)(dftPmf[m_trn - 1]._isoReqMsgId));

#endif 



	ret = iso8583_message_append(iso8583Message, msg_typ_id, _LEN_MSG_TYPE);

	CHECK(ret >= 0, lblKO);











#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE

	int i;

	for (i = 0; i < _LEN_MSG_TYPE; i++) {

		LOG_DBG(LOG_MOD_ISO, "Request MessageTypeId[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(msg_typ_id[i]));

	}

#endif 



	

	return 0;



lblKO:

	return -1;

}

static int unsigned_char_get_valid_bit_number(unsigned char* input, int bit_number) {

	if (!input) {

		return -1;

	}

	return (bit_number % (sizeof(*input) * 8));

}

static int unsigned_char_set_bit_value_to0(unsigned char* input, int bit_number) {

	if (!input) {

		return -1;

	}

	if (bit_number < 0) {

		return -2;

	}

	*input &= ~(1ULL << unsigned_char_get_valid_bit_number(input, bit_number));

	return 0;

}

static int req_bmp(iso8583_message* req, unsigned char* bmp, Transaction* transaction) {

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

		ret = get_tok(tok, data, ',');

		CHECK(ret >= 0, lblKO);

		data += ret + 1;



		bit_on(bmp, idx = (unsigned char)atoi(tok));

	}











	if ((m_trn == isoSale || m_trn == isoSale || m_trn == isoSale || m_trn == isoSale) && (_discountIndex > 0 || strlen(transaction->field46) > 0)) {//v2.2.30-PF990622

		bit_on(bmp, 46);

	}

	else if ((m_trn == isoVerify || m_trn == isoReversal) && transaction->field46[0] > 0) {

		bit_on(bmp, 46);

	}

	else if (m_trn == isoSale && transaction_kahroba_get_pin_requirement(transaction) == false) {

		bit_off(bmp, 52);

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





	ret = iso8583_message_append(req, bmp, _LEN_MSG_BMP);

	CHECK(ret >= 0, lblKO);

	return 0;

lblKO:

	return -1;

}





//static int reqPan(Iso8583Message* req, const char* sTrk2, int _IsoMsgType) {

static int req_pan(iso8583_message* req, const Transaction* transaction) {

	unsigned char pan[16 + 1] = { 0 };

	VERIFY(req);

	if (transaction->c_iso_msg_type == isoSale) {

		strcpy((char*)pan, "5022291073773838");

	}

	else {

		transaction_get_card_number(transaction, pan);

	}

	unsigned char len;

	int ret = num2bcd(&len, strlen((char*)pan), 1);

	CHECK(ret > 0, lblKO);



	ret = iso8583_message_append(req, &len, 1);

	CHECK(ret >= 0, lblKO);



	char sz_buffer[16 + 1] = { 0 };

	ret = hex2bin(sz_buffer, pan, 8);

	CHECK(ret >= 0, lblKO);



	ret = iso8583_message_append(req, sz_buffer, 8);

	CHECK(ret >= 0, lblKO);





#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE

	LOG_DBG(LOG_MOD_ISO, "Request Pan: %s, ", (const char*)(sz_buffer));

#endif 

	return 0;

lblKO:

	return -1;

}

static int req_prc_cde(iso8583_message *req, Transaction *pti) {

	int ret;

	unsigned char prc_cde[_LEN_PRCCDE + 1];

	char sz_buffer[7] = { 0 };



	VERIFY(req);

	memset(prc_cde, 0, sizeof(prc_cde));



	if (m_trn == isoManagement) {

		char s_prc_cde[_LEN_PRCCDE * 2 + 1];

		sprintf(s_prc_cde, "%06d", pti->process_code);

		ret = hex2bin(prc_cde, s_prc_cde, _LEN_PRCCDE);

		CHECK(ret >= 0, lblKO);

	}

	else if (terminalConfig.reserved[10] && (m_trn == isoVerify || m_trn == isoReversal)) {

		char s_prc_cde[_LEN_PRCCDE * 2 + 1];

		sprintf(s_prc_cde, "%06d", pti->process_code);

		ret = hex2bin(prc_cde, s_prc_cde, _LEN_PRCCDE);

		CHECK(ret >= 0, lblKO);

	}

	else if ((terminalConfig.reserved[10] == 1) && m_trn == isoSalewID) {

		strcpy(sz_buffer, "500000");

		pti->process_code = 500000;

		ret = hex2bin(prc_cde, sz_buffer, _LEN_PRCCDE);

		CHECK(ret >= 0, lblKO);

	}

	else if (m_trn == isoSale) {

		strcpy(sz_buffer, "170003");

		pti->process_code = 170003;

		ret = hex2bin(prc_cde, sz_buffer, _LEN_PRCCDE);

		CHECK(ret >= 0, lblKO);

	}

	else if (m_trn == isoNormalCharge) {

		strcpy(sz_buffer, "190038");

		pti->process_code = 190038;

		ret = hex2bin(prc_cde, sz_buffer, _LEN_PRCCDE);

		CHECK(ret >= 0, lblKO);

	}

	else if (m_trn == isoDirectCharge) {

		strcpy(sz_buffer, "190034");

		pti->process_code = 190034;

		ret = hex2bin(prc_cde, sz_buffer, _LEN_PRCCDE);

		CHECK(ret >= 0, lblKO);

	}

	else if (m_trn == isoBillPaymentInq) {

		strcpy(sz_buffer, "190035");

		pti->process_code = 190035;

		ret = hex2bin(prc_cde, sz_buffer, _LEN_PRCCDE);

		CHECK(ret >= 0, lblKO);

	}

	else {

		if (terminalConfig.reserved[17] == 0x02 && m_trn == isoSale) {

			strcpy(sz_buffer, "500000");

			pti->process_code = 500000;

			ret = hex2bin(prc_cde, sz_buffer, _LEN_PRCCDE);

			CHECK(ret >= 0, lblKO);

		}

		else {

			ret = hex2bin(prc_cde, dftPmf[m_trn - 1]._isoPrcCde, _LEN_PRCCDE);

			CHECK(ret >= 0, lblKO);

			pti->process_code = atoi(dftPmf[m_trn - 1]._isoPrcCde);

		}

	}

	ret = iso8583_message_append(req, prc_cde, _LEN_PRCCDE);

	CHECK(ret >= 0, lblKO);

	return 0;

lblKO:

	return -1;

}

static int req_amount(iso8583_message* req, char* amtReq) {

    int ret;

	char amt[_LEN_AMT/2 + 1];

    char amt_tmp[_LEN_AMT + 1];



    VERIFY(req);



	memset(amt, 0, _LEN_AMT/2 + 1);

	memset(amt_tmp, 0, _LEN_AMT + 1);



	sprintf(amt_tmp, "%s", amtReq);

	hex2bin((unsigned char*)amt, amt_tmp, _LEN_AMT / 2);



	ret = iso8583_message_append(req, (unsigned char *)amt, _LEN_AMT/2);

    CHECK(ret >= 0, lblKO);







#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE

	LOG_DBG(LOG_MOD_ISO, "Rquest Amount: %s, ", (const char*)(amt_tmp));

#endif 



    return 0;



lblKO:

	return -1;

}

static int req_current_date_time(iso8583_message *req, const Transaction* pti) {

	VERIFY(req);

	enum { size = 2+3 };

	int ret;

	

	char dateTime[_LEN_FIELD7 + 1] = { 0 };

	unsigned char date[size + 1] = { 0 };

	switch (pti->c_iso_msg_type) {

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



	ret = iso8583_message_append(req, date, size);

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

static int req_sequence_number(iso8583_message *req, unsigned long trace_number) {

	int ret;

	card stan;

	unsigned char seq_num[_LEN_SEQ_NUM + 1];

	

	VERIFY(req);

	

	memset(seq_num, 0, _LEN_SEQ_NUM + 1);

	

	stan = trace_number;

	/*

	if (m_trn == isoReversal || m_trn == isoVerify) {

		// find original transaction seqnum

		stan = terminalConfig.currentTraceNumber;

	} else {

		//BUGGY

		stan = ++terminalConfig.currentTraceNumber;

	}

	*/

	thisSendingTransactionUniqueData.trace_number = 0;

	thisSendingTransactionUniqueData.trace_number = trace_number;





	ret = num2bcd(seq_num, stan, _LEN_SEQ_NUM);

	CHECK(ret > 0, lblKO);

	

	ret = iso8583_message_append(req, seq_num, _LEN_SEQ_NUM);

	CHECK(ret >= 0, lblKO);

	







#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE

	int i;

	for (i = 0; i < 3; i++) {

		LOG_DBG(LOG_MOD_ISO, "Request TraceNumber[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(seq_num[i]));

	}

#endif 





	return 0;

lblKO:

	return -1;

}

static int req_current_time(iso8583_message *req, const Transaction* pti) {

    enum {size = 3};

    int ret;

	char dat_tim[_LEN_DATETIME + 1] = { 0 };

	unsigned char  time[size + 1] = { 0 };

	DateTime dt;



    VERIFY(req);



	//BUGGY: Check Date Time value

	//terminal_getDateTime(&dt);

	memset(&dt, 0, sizeof(dt));

	memset(dat_tim, 0, sizeof(dat_tim));

	memset(time, 0, sizeof(time));



	memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));

	sprintf(dat_tim, "%02d%02d%02d%02d%02d", (int)dt.month, (int)dt.day, (int)dt.hour, (int)dt.minutes, (int)dt.seconds);



	ret = hex2bin(time, dat_tim + 4, size);

    CHECK(ret > 0, lblKO);

	

    ret = iso8583_message_append(req, time, size);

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

static int req_current_date(iso8583_message *req, const Transaction* pti) {

	enum {size = 2};

	int ret;

	char dat_tim[_LEN_DATETIME + 1] = {0};

	unsigned char  date[size + 1] = {0};

	DateTime dt;



    VERIFY(req);

	memset(dat_tim , 0 , sizeof(dat_tim));

	//BUGGY: Check Date Time value

	//terminal_getDateTime(&dt);

	memset(&dt , 0 , sizeof(dt));

	memcpy(&dt, &pti->gregorianDateTime, sizeof(dt));

	sprintf(dat_tim, "%02d%02d%02d%02d%02d", (int)dt.month, (int)dt.day, (int)dt.hour, (int)dt.minutes, (int)dt.seconds);



    ret = hex2bin(date, dat_tim, size);

    CHECK(ret > 0, lblKO);



    ret = iso8583_message_append(req, date, size);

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

static int req_expiry_date(iso8583_message* req, const Transaction* transaction) {

	int ret;

	char expire_date[(_LEN_EXP_DATE / 2) + 1] = { 0 };

	VERIFY(req);

	size_t position = 16;



	//TODO: IMPORTANT to be removed, just for test

//    char *ptr = "1107";

//    mapPut(traExpDat, ptr, lenExpDat);



	////END

	memset(expire_date, 0, sizeof(expire_date));

	// BUGGY: exp Date Defaulted to "1107"

//expireDate[0] = 0x00;

//expireDate[1] = 0x00;

	hex2bin(expire_date, transaction->track2 + position + 1, (_LEN_EXP_DATE / 2));

	ret = iso8583_message_append(req, (byte*)expire_date, (_LEN_EXP_DATE / 2));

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

static int req_entry_mode(iso8583_message* req, const Transaction* transaction) {

	int ret;	

	unsigned char pos_ent_mod[_LEN_ENT_MODE + 1];

	unsigned char lenAd[_LEN_LLLVAR + 1];

	iso8583_message bAd;

	unsigned char bAd_buf[256];

	unsigned char dAd[256];

	(void)transaction;

	VERIFY(req);

	memset(pos_ent_mod, 0, sizeof(pos_ent_mod));

	memset(lenAd, 0, sizeof(lenAd));

	memset(dAd, 0, sizeof(dAd));

	iso8583_message_initialize(&bAd, bAd_buf, sizeof(bAd_buf));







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

	pos_ent_mod[0] = 0x00;

	switch (transaction->c_iso_msg_type) {

				default:

					break;

				}



	ret = num2bcd(lenAd, iso8583_message_get_current_position(&bAd), _LEN_LLLVAR);

	CHECK(ret > 0, lblKO);



	ret = iso8583_message_insert_data(&bAd, 0, lenAd + 1, _LEN_LLLVAR - 1);

	CHECK(ret >= 0, lblKO);



	ret = num2bcd(lenAd, iso8583_message_get_current_position(&bAd), _LEN_LLLVAR);

	CHECK(ret > 0, lblKO);



	ret = iso8583_message_append(req, lenAd + 1, _LEN_LLLVAR - 1);

	CHECK(ret >= 0, lblKO);



	ret = iso8583_message_append(req, dAd, iso8583_message_get_current_position(&bAd));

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

int asc2_hex(char* Dest, char* Src, int SrcLen) {

	int i = 0;

	int	temp = 0;

	char sz_temp[10] = { 0 };



	for (i = 0; i < SrcLen / 2; i++) {

		memset(sz_temp, 0, sizeof(sz_temp));

		memcpy(sz_temp, Src + i * 2, 2);

		/*sscanf(Src + i * 2,"%02X", &temp);*/

		sscanf(sz_temp, "%02X", &temp);

		Dest[i] = temp;

	}

	return true;

}

int hex2_asc(char* Dest, char* Src, int SrcLen) {

	int i = 0;

	for (i = 0; i < SrcLen; i++) {

		sprintf(Dest + i * 2, "%02X", (unsigned char)Src[i]);

	}

	Dest[i * 2] = 0;

	return true;

}

void calculate_mac_data(unsigned char *_result_mac, unsigned char *_Data, int _data_len, unsigned char *_Key) {

	int i = 0;

	int j = 0;

	char _data_block[8] = { 0 };

	char _result[8] = { 0 };





	char _left_mac_key[8] = { 0 };

	char _right_mac_key[8] = { 0 };



	int _remain = _data_len % 8;

	int _loop_count = _data_len / 8;





	memcpy(_left_mac_key, _Key + 0, 8);

	memcpy(_right_mac_key, _Key + 8, 8);





	if (_remain == 0) {

		_loop_count--;

		_remain = 8;

	}



	memcpy(_result, _Data, 8);



	{

		char result[16 + 1] = { 0 };

		char left_key[16 + 1] = { 0 };

		hex2_asc(result, _result, sizeof(_result));

		hex2_asc(left_key, _left_mac_key, sizeof(_left_mac_key));

		des_encrypte(result, left_key);

		memset(_result, 0, sizeof(_result));

		asc2_hex(_result, result, strlen(result));

	}



	for (i = 1; i < _loop_count; i++) {

		memset(_data_block, 0, sizeof(_data_block));

		memcpy(_data_block, _Data + i * 8, 8);



		for (j = 0; j < 8; j++) {

			_data_block[j] ^= _result[j];

		}



		memset(_result, 0, sizeof(_result));

		memcpy(_result, _data_block, 8);



		{

			char result[16 + 1] = { 0 };

			char left_key[16 + 1] = { 0 };

			hex2_asc(result, _result, sizeof(_result));

			hex2_asc(left_key, _left_mac_key, sizeof(_left_mac_key));

			des_encrypte(result, left_key);

			memset(_result, 0, sizeof(_result));

			asc2_hex(_result, result, strlen(result));

		}

	}



	memset(_data_block, 0, sizeof(_data_block));

	memcpy(_data_block, _Data + _data_len - _remain, _remain);



	for (j = 0; j < 8; j++) {

		_data_block[j] ^= _result[j];

	}



	memset(_result, 0, sizeof(_result));

	memcpy(_result, _data_block, 8);







	{

		char result[16 + 1] = { 0 };

		char left_key[16 + 1] = { 0 };

		hex2_asc(result, _result, sizeof(_result));

		hex2_asc(left_key, _left_mac_key, sizeof(_left_mac_key));

		des_encrypte(result, left_key);

		//memset(_Result, 0, sizeof(_Result));

		asc2_hex(_result, result, strlen(result));

	}

	{

		char result[16 + 1] = { 0 };

		char right_key[16 + 1] = { 0 };

		hex2_asc(result, _result, sizeof(_result));

		hex2_asc(right_key, _right_mac_key, sizeof(_right_mac_key));

		des_decrypte(result, right_key);

		//memset(_Result, 0, sizeof(_Result));

		asc2_hex(_result, result, strlen(result));

	}

	{

		char result[16 + 1] = { 0 };

		char left_key[16 + 1] = { 0 };

		hex2_asc(result, _result, sizeof(_result));

		hex2_asc(left_key, _left_mac_key, sizeof(_left_mac_key));

		des_encrypte(result, left_key);

		//memset(_Result, 0, sizeof(_Result));

		asc2_hex(_result, result, strlen(result));

	}



	



	memset(_result_mac, 0, sizeof(_result_mac));

	memcpy(_result_mac, _result, 8);

}

//=========================================================================================================================

static int req_mac(iso8583_message* iso8583Message) {

	unsigned char mac_key[16] = {

		0xDB, 0x4D, 0xA9, 0xAC, 0x3D, 0xBD, 0xA9, 0x48,

		0x08, 0xD8, 0x69, 0xC8, 0x03, 0xDB, 0x59, 0xC2

	};

	//char macKey1[] = "DB4DA9AC3DBDA94808D869C803DB59C2";



	//=====================================================================================================================

	char mac_data[8] = { 0 };

	calculate_mac_data(mac_data, iso8583Message->data + 5, iso8583Message->current_position - 5, mac_key);

	//=====================================================================================================================

	int ret;

	ret = iso8583_message_append(iso8583Message, mac_data, _LEN_MAC);

	CHECK(ret >= 0, lblKO);



	iso8583_debug(iso8583Message);







#ifdef DEBUG_LEVEL_ON_FIELDS_OF_ISO_MESSAGE

	int j;

	for (j = 0; j < sizeof(mac_data); j++) {

		LOG_DBG(LOG_MOD_ISO, "macData[%d]: 0x%02X,", (int)(j), (unsigned int)(unsigned char)(mac_data[j]));

	}	

#endif 

	return 0;

lblKO:

	return -1;

}

int find_right_dft(const Transaction* pti) {

	int i;



	for (i = isoBeg; i < isoEnd; i++) {

		int i_mti = atoi(dftPmf[i]._isoReqMsgId);

		int i_prc = atoi(dftPmf[i]._isoPrcCde);



		if (i_mti == pti->message_type_id && i_mti == 220) {

			return dftPmf[i]._iso_tra_typ;

		}

		if (i_mti == pti->message_type_id && i_prc == pti->process_code) {

			return dftPmf[i]._iso_tra_typ;

		}

	}

	return -1;

}

//#define _Debug_PRT_

void prt_s(const char* s) {

	DEBUG(s);

}

int iso8583_message_unpack_message(const unsigned char* res, int len, Transaction* transaction) {
    return monitor_ecd_unpack_message(res, len, transaction);
}

int iso8583_message_pack_message(iso8583_message* iso8583Message, Transaction* transaction) {//

	return monitor_ecd_pack_message(iso8583Message, transaction);

#ifdef DEBUG_LEVEL_ON_ISO_8583_MESSAGE_OPERATIONS

	LOG_DBG(LOG_MOD_ISO, "Entrance to: iso8583Message_packMessage(), ");

#endif



	int ret;

	unsigned char bmp[_LEN_MSG_BMP];

	unsigned char idx;

	char trn_name[_LEN_TRN_NAME + 1];

	int len = 0;

	const unsigned char *res = NULL;

	int pos = 0;



	VERIFY(iso8583Message);



	// BUGGY

	{

		if (isoEnd <= transaction->c_iso_msg_type || transaction->c_iso_msg_type <= isoBeg) {

			return -1;

		}



		transaction->message_type_id = atoi(dftPmf[transaction->c_iso_msg_type - 1]._isoReqMsgId);

		if (transaction->c_iso_msg_type != isoManagement && terminalConfig.reserved[10] == 0x00) {

			transaction->process_code = atoi(dftPmf[transaction->c_iso_msg_type - 1]._isoPrcCde);

		}

		m_trn = transaction->c_iso_msg_type;

	}

	//  m_trn = findRightDFT(transaction);

	//  CHECK(m_trn > 0, lblKO);



	// BUGGY

	strcpy(trn_name, dftPmf[m_trn - 1]._isoTrnNme);

	//-----------------------------------------------------------------------------------------------------------------------------

#ifdef _Debug_PRT_

	prt_s("-->TPDU");

#endif

	//tpdu header

	ret = req_tpdu(iso8583Message);

	CHECK(ret >= 0, lblKO);

	//-----------------------------------------------------------------------------------------------------------------------------

#ifdef _Debug_PRT_

	prt_s("-->MTI");

#endif

	//message type id

	ret = req_msg_typ_id(iso8583Message);

	CHECK(ret >= 0, lblKO);

	//-----------------------------------------------------------------------------------------------------------------------------

#ifdef _Debug_PRT_

	prt_s("-->BMP");

#endif

	//bitmap

	ret = req_bmp(iso8583Message, bmp, transaction);

	CHECK(ret >= 0, lblKO);

	//-----------------------------------------------------------------------------------------------------------------------------

#ifdef _Debug_PRT_

	prt_s("-->PRCCOD");

#endif

	//insert fileds

	idx = 1;

	while (++idx <= 64) {

		//  for(idx = 2; idx <= _LEN_MSG_BMP*8; idx++) {

		if (bit_test(bmp, idx)) {



			switch (idx) {



			case 2://<! Primary Acct Num.

#ifdef _Debug_PRT_

				prt_s("-->2");

#endif

				ret = req_pan(iso8583Message, transaction);

				CHECK(ret >= 0, lblKO);

				break;



			case 3://<! Processing Code

#ifdef _Debug_PRT_

				prt_s("-->3");

#endif

				ret = req_prc_cde(iso8583Message, transaction);

				CHECK(ret >= 0, lblKO);

				break;



			case 4://<! Amount, Trans.

#ifdef _Debug_PRT_

				prt_s("-->4");

#endif

				if (

					(m_trn == isoSale ||

					m_trn == isoSale ||

					m_trn == isoSale ||

					m_trn == isoSale ||

					m_trn == isoVerify ||

					m_trn == isoReversal) && terminalConfig.reserved[17] == 0x01) {

					char amt[12 + 1];

					common_add_amounts(transaction->amount, transaction->balance, amt);

					ret = req_amount(iso8583Message, amt);

					CHECK(ret >= 0, lblKO);

				}

				else if (m_trn == isoSale) {

					ret = req_amount(iso8583Message, transaction->balance);

					CHECK(ret >= 0, lblKO);

				}

				else {

					ret = req_amount(iso8583Message, transaction->amount);

					CHECK(ret >= 0, lblKO);

				}

				break;



			case 7:

#ifdef _Debug_PRT_

				prt_s("-->7");

#endif

				req_current_date_time(iso8583Message, transaction);

				break;



			case 11://<! Systems Trace No

#ifdef _Debug_PRT_

				prt_s("-->11");

#endif

				ret = req_sequence_number(iso8583Message, transaction->trace_number);

				CHECK(ret >= 0, lblKO);

				break;



			case 12://<! Time, Local Trans.

#ifdef _Debug_PRT_

				prt_s("-->12");

#endif

				ret = req_current_time(iso8583Message, transaction);

				CHECK(ret >= 0, lblKO);

				break;



			case 13://<! Date, Local Trans.

#ifdef _Debug_PRT_

				prt_s("-->13");

#endif

				ret = req_current_date(iso8583Message, transaction);

				CHECK(ret >= 0, lblKO);

				break;



			case 14://<! Date, Expiration

#ifdef _Debug_PRT_

				prt_s("-->14");

#endif

				ret = req_expiry_date(iso8583Message, transaction);

				CHECK(ret >= 0, lblKO);

				break;



			case 22://<! POS Entry Mode

#ifdef _Debug_PRT_

				prt_s("-->22");

#endif

				ret = req_entry_mode(iso8583Message, transaction);

				CHECK(ret >= 0, lblKO);

				break;

			case 24://<! NII

#ifdef _Debug_PRT_

				prt_s("-->24");

#endif

				ret = reqNii(iso8583Message);

				CHECK(ret >= 0, lblKO);

				break;



			case 25://<! POS Condition Code

#ifdef _Debug_PRT_

				prt_s("-->25");

#endif

				ret = reqConditionCode(iso8583Message, transaction);

				CHECK(ret >= 0, lblKO);

				break;



			case 35://<! Track 2 Data

#ifdef _Debug_PRT_

				prt_s("-->35");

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









				switch (transaction->c_iso_msg_type) {

				





			case 64://<! Message Auth. Code

#ifdef _Debug_PRT_RES_

				prt_s("<--64");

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

}
bool is_this_recieving_transaction_for_this_sending_transaction() {

	return monitor_ecd_is_matching_response();

	return (

		(thisSendingTransactionUniqueData.trace_number == thisRecievingTransactionUniqueData.trace_number)

		//&&

		//(strcmp(thisSendingTransactionUniqueData.referenceNumber, thisRecievingTransactionUniqueData.referenceNumber) == 0)

		&&

		(strcmp(thisSendingTransactionUniqueData.terminalId, thisRecievingTransactionUniqueData.terminalId) == 0)

		);

}







