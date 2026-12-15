#ifndef _KAHROBA_H
#define _KAHROBA_H
//=============================================================================

#include "hal/card/hal_iso7816.h"
#include "hal/card/hal_iso14443.h"
#include "pal/monitor/pal_serial.h"
#include "app/tlv/ber_tlv.h"
#include "app/emv/emv.h"

//=============================================================================

//=============================================================================
typedef struct {
	//from terminal
	Tlv _0x5F2A;
	Tlv _0x0095;
	Tlv _0x009A;
	Tlv _0x009C;
	Tlv _0x9F02;
	Tlv _0x9F03;
	Tlv _0x9F1A;
	Tlv _0x9F21;
	Tlv _0x9F34;
	Tlv _0x9F35;
	Tlv _0x9F37;


	//from card
	Tlv	_0x5F34;
	Tlv	_0x0082;
	Tlv	_0x0084;
	Tlv	_0x9F08;
	Tlv	_0x9F10;
	Tlv	_0x9F26;
	Tlv	_0x9F27;
	Tlv	_0x9F36;
} emv_field55_t;
emv_field55_t field55;
//=============================================================================
int kahroba_transmit(transaction_t* transaction);
int kahroba_get_data(Tlv outputTlvs[], int output_tlvs_length, transaction_t* transaction);

//=============================================================================
#endif // _EMV_H

