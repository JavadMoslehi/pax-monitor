#include "hal/card/hal_response_apdu.h"
//============================================================================================================
#include "pal/pal_serial.h"
#include "hps/memory/hps_mempool.h"
HPS_MEMPOOL_DEFINE(rsp_apdu_pool, response_apdu, 8u)
//============================================================================================================
void response_apdu_reset(response_apdu* thisResponseApdu) {
	memset(thisResponseApdu, 0, sizeof(thisResponseApdu));
}
response_apdu* response_apdu_new() {
	response_apdu* responseApdu = (response_apdu*)rsp_apdu_pool_malloc(sizeof(response_apdu));
	if (responseApdu == NULL) {
		return NULL;
	}
	response_apdu_reset(responseApdu);
	return responseApdu;
}
void response_apdu_delete(response_apdu* thisResponseApdu) {
	(void)rsp_apdu_pool_free(thisResponseApdu);
}
unsigned char response_apdu_get_sw1(response_apdu* thisResponseApdu) {
	return thisResponseApdu->SWA;
}
unsigned char response_apdu_get_sw2(response_apdu* thisResponseApdu) {
	return thisResponseApdu->SWB;
}
unsigned short response_apdu_get_output_length(response_apdu* thisResponseApdu) {
	return thisResponseApdu->len_out;
}
void response_apdu_get_output(response_apdu* thisResponseApdu, unsigned char output_data[], unsigned short* outputDataLength) {
	*outputDataLength = thisResponseApdu->len_out;
	memcpy(output_data, thisResponseApdu->data_out, thisResponseApdu->len_out);
}
//====================================================================================================================
void response_apdu_parse(response_apdu* thisResponseApdu, unsigned short* outputDataLength, unsigned char* output_data, unsigned char* outputSw1, unsigned char* outputSw2) {
	*outputDataLength = response_apdu_get_output_length(thisResponseApdu);
	response_apdu_get_output(thisResponseApdu, output_data, outputDataLength);
	*outputSw1 = response_apdu_get_sw1(thisResponseApdu);
	*outputSw2 = response_apdu_get_sw2(thisResponseApdu);
}
bool response_apdu_is_ok(response_apdu* thisResponseApdu) {
	return (thisResponseApdu->SWA == 0x90 && thisResponseApdu->SWB == 0x00);
}
//void responseApdu_getDescriptionOfSw1Sw2(ResponseApdu* thisResponseApdu, char* outputString) {
//	char* p = NULL;
//	switch (thisResponseApdu->SWA) {
//		//=====================================================================================================
//	case 0x61:
//		p = "Command successfully executed";
//		strcpy(outputString, "Command successfully executed");
//		break;
//		//=====================================================================================================
//	case 0x62:
//		switch (thisResponseApdu->SWB) {
//			//-------------------------------------------------------------------------------------------------
//		case 0x00:
//			strcpy(outputString, "No information given (NV-Ram not changed)");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0x01:
//			strcpy(outputString, "NV-Ram not changed 1.");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0x81:
//			strcpy(outputString, "Part of returned data may be corrupted");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0x82:
//			strcpy(outputString, "End of file/record reached before reading Le bytes");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0x83:
//			strcpy(outputString, "Selected file invalidated");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0x84:
//			strcpy(outputString, "Selected file is not valid. FCI not formated according to ISO");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0x85:
//			strcpy(outputString, "No input data available from a sensor on the card. No Purse Engine enslaved for R3bc");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xA2:
//			strcpy(outputString, "Wrong R-MAC");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xA4:
//			strcpy(outputString, "Card locked (during reset())");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xC0:case 0xC1:case 0xC2:case 0xC3:case 0xC4:case 0xC5:case 0xC6:case 0xC7:
//		case 0xC8:case 0xC9:case 0xCA:case 0xCB:case 0xCC:case 0xCD:case 0xCE:case 0xCF:
//			strcpy(outputString, "Counter with value x (command dependent)");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xF1:
//			strcpy(outputString, "Wrong C-MAC");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xF3:
//			strcpy(outputString, "Internal reset");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xF5:
//			strcpy(outputString, "Default agent locked");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xF7:
//			strcpy(outputString, "Cardholder locked");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xF8:
//			strcpy(outputString, "Basement is current agent");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		case 0xF9:
//			strcpy(outputString, "CALC Key Set not unblocked");
//			break;
//			//-------------------------------------------------------------------------------------------------
//		}
//		break;
//		//=====================================================================================================
//	case 0x63:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "No information given (NV-Ram changed)");
//			break;
//		case 0x81:
//			strcpy(outputString, "File filled up by the last write. Loading/updating is not allowed.");
//			break;
//		case 0x82:
//			strcpy(outputString, "Card key not supported.");
//			break;
//		case 0x83:
//			strcpy(outputString, "Reader key not supported.");
//			break;
//		case 0x84:
//			strcpy(outputString, "Plaintext transmission not supported.");
//			break;
//		case 0x85:
//			strcpy(outputString, "Secured transmission not supported.");
//			break;
//		case 0x86:
//			strcpy(outputString, "Volatile memory is not available.");
//			break;
//		case 0x87:
//			strcpy(outputString, "Non-volatile memory is not available.");
//			break;
//		case 0x88:
//			strcpy(outputString, "Key number not valid.");
//			break;
//		case 0x89:
//			strcpy(outputString, "Key length is not correct.");
//			break;
//		case 0xC0:
//			strcpy(outputString, "Verify fail, no try left.");
//			break;
//		case 0xC1:
//			strcpy(outputString, "Verify fail, 1 try left.");
//			break;
//		case 0xC2:
//			strcpy(outputString, "Verify fail, 2 tries left.");
//			break;
//		case 0xC3:
//			strcpy(outputString, "Verify fail, 3 tries left.");
//			break;
//		case 0xC4:case 0xC5:case 0xC6:case 0xC7:
//		case 0xC8:case 0xC9:case 0xCA:case 0xCB:
//		case 0xCC:case 0xCD:case 0xCE:case 0xCF:
//			strcpy(outputString, "The counter has reached the value �x� (0 = x = 15) (command dependent).");
//			break;
//		case 0xF1:
//			strcpy(outputString, "More data expected.");
//			break;
//		case 0xF2:
//			strcpy(outputString, "More data expected and proactive command pending.");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x64:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "No information given (NV-Ram not changed)");
//			break;
//		case 0x01:
//			strcpy(outputString, "Command timeout. Immediate response required by the card.");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x65:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "No information given");
//			break;
//		case 0x01:
//			strcpy(outputString, "Write error. Memory failure. There have been problems in writing or reading the EEPROM. Other hardware problems may also bring this error.");
//			break;
//		case 0x81:
//			strcpy(outputString, "Memory failure");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x66:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "Error while receiving (timeout)");
//			break;
//		case 0x01:
//			strcpy(outputString, "Error while receiving (character parity error)");
//			break;
//		case 0x02:
//			strcpy(outputString, "Wrong checksum");
//			break;
//		case 0x03:
//			strcpy(outputString, "The current DF file without FCI");
//			break;
//		case 0x04:
//			strcpy(outputString, "No SF or KF under the current DF");
//			break;
//		case 0x69:
//			strcpy(outputString, "Incorrect Encryption/Decryption Padding");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x67:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "Wrong length");
//			break;
//		default:
//			strcpy(outputString, "length incorrect (procedure)(ISO 7816-3)");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x68:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "No information given (The request function is not supported by the card)");
//			break;
//		case 0x81:
//			strcpy(outputString, "Logical channel not supported");
//			break;
//		case 0x82:
//			strcpy(outputString, "Secure messaging not supported");
//			break;
//		case 0x83:
//			strcpy(outputString, "Last command of the chain expected");
//			break;
//		case 0x84:
//			strcpy(outputString, "Command chaining not supported");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x69:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "No information given (Command not allowed)");
//			break;
//		case 0x01:
//			strcpy(outputString, "Command not accepted (inactive state)");
//			break;
//		case 0x81:
//			strcpy(outputString, "Command incompatible with file structure");
//			break;
//		case 0x82:
//			strcpy(outputString, "Security condition not satisfied.");
//			break;
//		case 0x83:
//			strcpy(outputString, "Authentication method blocked");
//			break;
//		case 0x84:
//			strcpy(outputString, "Referenced data reversibly blocked (invalidated)");
//			break;
//		case 0x85:
//			strcpy(outputString, "Conditions of use not satisfied.");
//			break;
//		case 0x86:
//			strcpy(outputString, "Command not allowed (no current EF)");
//			break;
//		case 0x87:
//			strcpy(outputString, "Expected secure messaging (SM) object missing");
//			break;
//		case 0x88:
//			strcpy(outputString, "Incorrect secure messaging (SM) data object");
//			break;
//		case 0x96:
//			strcpy(outputString, "Data must be updated again");
//			break;
//		case 0xE1:
//			strcpy(outputString, "POL1 of the currently Enabled Profile prevents this action.");
//			break;
//		case 0xF0:
//			strcpy(outputString, "Permission Denied");
//			break;
//		case 0xF1:
//			strcpy(outputString, "Permission Denied � Missing Privilege");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x6A:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "No information given (Bytes P1 and/or P2 are incorrect)");
//			break;
//		case 0x80:
//			strcpy(outputString, "The parameters in the data field are incorrect.");
//			break;
//		case 0x81:
//			strcpy(outputString, "Function not supported");
//			break;
//		case 0x82:
//			strcpy(outputString, "File not found");
//			break;
//		case 0x83:
//			strcpy(outputString, "Record not found");
//			break;
//		case 0x84:
//			strcpy(outputString, "There is insufficient memory space in record or file");
//			break;
//		case 0x85:
//			strcpy(outputString, "Lc inconsistent with TLV structure");
//			break;
//		case 0x86:
//			strcpy(outputString, "Incorrect P1 or P2 parameter.");
//			break;
//		case 0x87:
//			strcpy(outputString, "Lc inconsistent with P1-P2");
//			break;
//		case 0x88:
//			strcpy(outputString, "Referenced data not found");
//			break;
//		case 0x89:
//			strcpy(outputString, "File already exists");
//			break;
//		case 0x8A:
//			strcpy(outputString, "DF name already exists.");
//			break;
//		case 0xF0:
//			strcpy(outputString, "Wrong parameter value");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x6B:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "Wrong parameter(s) P1-P2");
//			break;
//		default:
//			strcpy(outputString, "Reference incorrect (procedure byte), (ISO 7816-3)");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x6C:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "Incorrect P3 length.");
//			break;
//		default:
//			strcpy(outputString, "Bad length value in Le; �xx� is the correct exact Le");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x6D:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "Instruction code not supported or invalid");
//			break;
//		default:
//			strcpy(outputString, "Instruction code not programmed or invalid (procedure byte), (ISO 7816-3)");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x6E:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "Class not supported");
//			break;
//		default:
//			strcpy(outputString, "Instruction class not supported (procedure byte), (ISO 7816-3)");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x6F:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "Command aborted � more exact diagnosis not possible (e.g., operating system error).");
//			break;
//		case 0xFF:
//			strcpy(outputString, "Card dead (overuse, �)");
//			break;
//		default:
//			strcpy(outputString, "No precise diagnosis (procedure byte), (ISO 7816-3)");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x90:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "Command successfully executed (OK).");
//			break;
//		case 0x04:
//			strcpy(outputString, "PIN not succesfully verified, 3 or more PIN tries left");
//			break;
//		case 0x08:
//			strcpy(outputString, "Key/file not found");
//			break;
//		case 0x80:
//			strcpy(outputString, "Unblock Try Counter has reached zero");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x91:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "OK");
//			break;
//		case 0x01:
//			strcpy(outputString, "States.activity, States.lock Status or States.lockable has wrong value");
//			break;
//		case 0x02:
//			strcpy(outputString, "Transaction number reached its limit");
//			break;
//		case 0x0C:
//			strcpy(outputString, "No changes");
//			break;
//		case 0x0E:
//			strcpy(outputString, "Insufficient NV-Memory to complete command");
//			break;
//		case 0x1C:
//			strcpy(outputString, "Command code not supported");
//			break;
//		case 0x1E:
//			strcpy(outputString, "CRC or MAC does not match data");
//			break;
//		case 0x40:
//			strcpy(outputString, "Invalid key number specified");
//			break;
//		case 0x7E:
//			strcpy(outputString, "Length of command string invalid");
//			break;
//		case 0x9D:
//			strcpy(outputString, "Not allow the requested command");
//			break;
//		case 0x9E:
//			strcpy(outputString, "Value of the parameter invalid");
//			break;
//		case 0xA0:
//			strcpy(outputString, "Requested AID not present on PICC");
//			break;
//		case 0xA1:
//			strcpy(outputString, "Unrecoverable error within application");
//			break;
//		case 0xAE:
//			strcpy(outputString, "Authentication status does not allow the requested command");
//			break;
//		case 0xAF:
//			strcpy(outputString, "Additional data frame is expected to be sent");
//			break;
//		case 0xBE:
//			strcpy(outputString, "Out of boundary");
//			break;
//		case 0xC1:
//			strcpy(outputString, "Unrecoverable error within PICC");
//			break;
//		case 0xCA:
//			strcpy(outputString, "Previous Command was not fully completed");
//			break;
//		case 0xCD:
//			strcpy(outputString, "PICC was disabled by an unrecoverable error");
//			break;
//		case 0xCE:
//			strcpy(outputString, "Number of Applications limited to 28");
//			break;
//		case 0xDE:
//			strcpy(outputString, "File or application already exists");
//			break;
//		case 0xEE:
//			strcpy(outputString, "Could not complete NV-write operation due to loss of power");
//			break;
//		case 0xF0:
//			strcpy(outputString, "Specified file number does not exist");
//			break;
//		case 0xF1:
//			strcpy(outputString, "Unrecoverable error within file");
//			break;
//		default:
//			strcpy(outputString, "");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x92:
//		switch (thisResponseApdu->SWB) {
//		case 0x01:
//		case 0x02:
//		case 0x03:
//		case 0x04:
//		case 0x05:
//		case 0x06:
//		case 0x07:
//		case 0x08:
//		case 0x09:
//		case 0x0A:
//		case 0x0B:
//		case 0x0C:
//		case 0x0D:
//		case 0x0E:
//		case 0x0F:
//			strcpy(outputString, "I	Writing to EEPROM successful after �x� attempts.");
//			break;
//		case 0x10:
//			strcpy(outputString, "E	Insufficient memory. No more storage available.");
//			break;
//		case 0x40:
//			strcpy(outputString, "E	Writing to EEPROM not successful.");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x93:
//		switch (thisResponseApdu->SWB) {
//		case 0x01:
//			strcpy(outputString, "Integrity error");
//			break;
//		case 0x02:
//			strcpy(outputString, "Candidate S2 invalid");
//			break;
//		case 0x03:
//			strcpy(outputString, "Application is permanently locked");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x94:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "No EF selected.");
//			break;
//		case 0x01:
//			strcpy(outputString, "Candidate currency code does not match purse currency");
//			break;
//		case 0x02:
//			strcpy(outputString, "Candidate amount too high/Address range exceeded.");
//			break;
//		case 0x03:
//			strcpy(outputString, "Candidate amount too low");
//			break;
//		case 0x04:
//			strcpy(outputString, "FID not found, record not found or comparison pattern not found.");
//			break;
//		case 0x05:
//			strcpy(outputString, "Problems in the data field");
//			break;
//		case 0x06:
//			strcpy(outputString, "Required MAC unavailable");
//			break;
//		case 0x07:
//			strcpy(outputString, "Bad currency : purse engine has no slot with R3bc currency");
//			break;
//		case 0x08:
//			strcpy(outputString, "R3bc currency not supported in purse engine/Selected file type does not match command.");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x95:
//		switch (thisResponseApdu->SWB) {
//		case 0x80:
//			strcpy(outputString, "Bad sequence");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x96:
//		switch (thisResponseApdu->SWB) {
//		case 0x81:
//			strcpy(outputString, "Slave not found");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x97:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "PIN blocked and Unblock Try Counter is 1 or 2");
//			break;
//		case 0x02:
//			strcpy(outputString, "Main keys are blocked");
//			break;
//		case 0x04:
//			strcpy(outputString, "PIN not succesfully verified, 3 or more PIN tries left");
//			break;
//		case 0x84:
//			strcpy(outputString, "Base key");
//			break;
//		case 0x85:
//			strcpy(outputString, "Limit exceeded � C-MAC key");
//			break;
//		case 0x86:
//			strcpy(outputString, "SM error � Limit exceeded � R-MAC key");
//			break;
//		case 0x87:
//			strcpy(outputString, "Limit exceeded � sequence counter");
//			break;
//		case 0x88:
//			strcpy(outputString, "Limit exceeded � R-MAC length");
//			break;
//		case 0x89:
//			strcpy(outputString, "Service not available");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x98:
//		switch (thisResponseApdu->SWB) {
//		case 0x02:
//			strcpy(outputString, "No PIN defined.");
//			break;
//		case 0x04:
//			strcpy(outputString, "Access conditions not satisfied, authentication failed.");
//			break;
//		case 0x35:
//			strcpy(outputString, "ASK RANDOM or GIVE RANDOM not executed.");
//			break;
//		case 0x40:
//			strcpy(outputString, "PIN verification not successful.");
//			break;
//		case 0x50:
//			strcpy(outputString, "INCREASE or DECREASE could not be executed because a limit has been reached.");
//			break;
//		case 0x62:
//			strcpy(outputString, "Authentication Error, application specific (incorrect MAC)");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x99:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "1 PIN try left");
//			break;
//		case 0x04:
//			strcpy(outputString, "PIN not succesfully verified, 1 PIN try left");
//			break;
//		case 0x85:
//			strcpy(outputString, "Wrong status � Cardholder lock");
//			break;
//		case 0x86:
//			strcpy(outputString, "Missing privilege");
//			break;
//		case 0x87:
//			strcpy(outputString, "PIN is not installed");
//			break;
//		case 0x88:
//			strcpy(outputString, "Wrong status � R-MAC state");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x9A:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "2 PIN try left");
//			break;
//		case 0x04:
//			strcpy(outputString, "PIN not succesfully verified, 2 PIN try left");
//			break;
//		case 0x71:
//			strcpy(outputString, "Wrong parameter value � Double agent AID");
//			break;
//		case 0x72:
//			strcpy(outputString, "Wrong parameter value � Double agent Type");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x9D:
//		switch (thisResponseApdu->SWB) {
//		case 0x05:
//			strcpy(outputString, "Incorrect certificate type");
//			break;
//		case 0x07:
//			strcpy(outputString, "Incorrect session data size");
//			break;
//		case 0x08:
//			strcpy(outputString, "Incorrect DIR file record size");
//			break;
//		case 0x09:
//			strcpy(outputString, "Incorrect FCI record size");
//			break;
//		case 0x0A:
//			strcpy(outputString, "Incorrect code size");
//			break;
//		case 0x10:
//			strcpy(outputString, "Insufficient memory to load application");
//			break;
//		case 0x11:
//			strcpy(outputString, "Invalid AID");
//			break;
//		case 0x12:
//			strcpy(outputString, "Duplicate AID");
//			break;
//		case 0x13:
//			strcpy(outputString, "Application previously loaded");
//			break;
//		case 0x14:
//			strcpy(outputString, "Application history list full");
//			break;
//		case 0x15:
//			strcpy(outputString, "Application not open");
//			break;
//		case 0x17:
//			strcpy(outputString, "Invalid offset");
//			break;
//		case 0x18:
//			strcpy(outputString, "Application already loaded");
//			break;
//		case 0x19:
//			strcpy(outputString, "Invalid certificate");
//			break;
//		case 0x1A:
//			strcpy(outputString, "Invalid signature");
//			break;
//		case 0x1B:
//			strcpy(outputString, "Invalid KTU");
//			break;
//		case 0x1D:
//			strcpy(outputString, "MSM controls not set");
//			break;
//		case 0x1E:
//			strcpy(outputString, "Application signature does not exist");
//			break;
//		case 0x1F:
//			strcpy(outputString, "KTU does not exist");
//			break;
//		case 0x20:
//			strcpy(outputString, "Application not loaded");
//			break;
//		case 0x21:
//			strcpy(outputString, "Invalid Open command data length");
//			break;
//		case 0x30:
//			strcpy(outputString, "Check data parameter is incorrect (invalid start address)");
//			break;
//		case 0x31:
//			strcpy(outputString, "Check data parameter is incorrect (invalid length)");
//			break;
//		case 0x32:
//			strcpy(outputString, "Check data parameter is incorrect (illegal memory check area)");
//			break;
//		case 0x40:
//			strcpy(outputString, "Invalid MSM Controls ciphertext");
//			break;
//		case 0x41:
//			strcpy(outputString, "MSM controls already set");
//			break;
//		case 0x42:
//			strcpy(outputString, "Set MSM Controls data length less than 2 bytes");
//			break;
//		case 0x43:
//			strcpy(outputString, "Invalid MSM Controls data length");
//			break;
//		case 0x44:
//			strcpy(outputString, "Excess MSM Controls ciphertext");
//			break;
//		case 0x45:
//			strcpy(outputString, "Verification of MSM Controls data failed");
//			break;
//		case 0x50:
//			strcpy(outputString, "Invalid MCD Issuer production ID");
//			break;
//		case 0x51:
//			strcpy(outputString, "Invalid MCD Issuer ID");
//			break;
//		case 0x52:
//			strcpy(outputString, "Invalid set MSM controls data date");
//			break;
//		case 0x53:
//			strcpy(outputString, "Invalid MCD number");
//			break;
//		case 0x54:
//			strcpy(outputString, "Reserved field error");
//			break;
//		case 0x55:
//			strcpy(outputString, "Reserved field error");
//			break;
//		case 0x56:
//			strcpy(outputString, "Reserved field error");
//			break;
//		case 0x57:
//			strcpy(outputString, "Reserved field error");
//			break;
//		case 0x60:
//			strcpy(outputString, "MAC verification failed");
//			break;
//		case 0x61:
//			strcpy(outputString, "Maximum number of unblocks reached");
//			break;
//		case 0x62:
//			strcpy(outputString, "Card was not blocked");
//			break;
//		case 0x63:
//			strcpy(outputString, "Crypto functions not available");
//			break;
//		case 0x64:
//			strcpy(outputString, "No application loaded");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x9E:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:
//			strcpy(outputString, "PIN not installed");
//			break;
//		case 0x04:
//			strcpy(outputString, "PIN not succesfully verified, PIN not installed");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x9F:
//		switch (thisResponseApdu->SWB) {
//		case 0x00:strcpy(outputString, "PIN blocked and Unblock Try Counter is 3");
//			break;
//		case 0x04:
//			strcpy(outputString, "PIN not succesfully verified, PIN blocked and Unblock Try Counter is 3");
//			break;
//		default:
//			strcpy(outputString, "Command successfully executed; �xx� bytes of data are available and can be requested using GET RESPONSE.");
//			break;
//		}
//		break;
//		//=====================================================================================================
//	case 0x9B:
//	case 0x9C:
//		strcpy(outputString, "Application related status, (ISO 7816-3)");
//		break;
//		//=====================================================================================================
//		//=====================================================================================================
//		//=====================================================================================================
//	default:
//		strcpy(outputString, "No description");
//		break;
//		//=====================================================================================================
//	}
//}
char* response_apdu_get_description_of_sw1_sw2(response_apdu* thisResponseApdu, char* output_string) {
	if (!output_string) {
		return NULL;
	}
	char* p = NULL;
	switch (thisResponseApdu->SWA) {
		//=====================================================================================================
	case 0x61: p = "Command successfully executed"; break;
		//=====================================================================================================
	case 0x62:
		switch (thisResponseApdu->SWB) {
			//-------------------------------------------------------------------------------------------------
		case 0x00:p = "No information given (NV-Ram not changed)";break;
			//-------------------------------------------------------------------------------------------------
		case 0x01:p = "NV-Ram not changed 1.";break;
			//-------------------------------------------------------------------------------------------------
		case 0x81:p = "Part of returned data may be corrupted";break;
			//-------------------------------------------------------------------------------------------------
		case 0x82:p = "End of file/record reached before reading Le bytes";break;
			//-------------------------------------------------------------------------------------------------
		case 0x83:p = "Selected file invalidated";break;
			//-------------------------------------------------------------------------------------------------
		case 0x84:p = "Selected file is not valid. FCI not formated according to ISO";break;
			//-------------------------------------------------------------------------------------------------
		case 0x85:p = "No input data available from a sensor on the card. No Purse Engine enslaved for R3bc";break;
			//-------------------------------------------------------------------------------------------------
		case 0xA2:p = "Wrong R-MAC";break;
			//-------------------------------------------------------------------------------------------------
		case 0xA4:p = "Card locked (during reset())";break;
			//-------------------------------------------------------------------------------------------------
		case 0xC0:case 0xC1:case 0xC2:case 0xC3:case 0xC4:case 0xC5:case 0xC6:case 0xC7:
		case 0xC8:case 0xC9:case 0xCA:case 0xCB:case 0xCC:case 0xCD:case 0xCE:case 0xCF:
			p = "Counter with value x (command dependent)";break;
			//-------------------------------------------------------------------------------------------------
		case 0xF1:p = "Wrong C-MAC";break;
			//-------------------------------------------------------------------------------------------------
		case 0xF3:p = "Internal reset";break;
			//-------------------------------------------------------------------------------------------------
		case 0xF5:p = "Default agent locked";break;
			//-------------------------------------------------------------------------------------------------
		case 0xF7:p = "Cardholder locked";break;
			//-------------------------------------------------------------------------------------------------
		case 0xF8:p = "Basement is current agent";
			break;
			//-------------------------------------------------------------------------------------------------
		case 0xF9:p = "CALC Key Set not unblocked";break;
			//-------------------------------------------------------------------------------------------------
		}
		break;
		//=====================================================================================================
	case 0x63:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "No information given (NV-Ram changed)";break;
		case 0x81:p = "File filled up by the last write. Loading/updating is not allowed.";break;
		case 0x82:p = "Card key not supported.";break;
		case 0x83:p = "Reader key not supported.";break;
		case 0x84:p = "Plaintext transmission not supported.";break;
		case 0x85:p = "Secured transmission not supported.";break;
		case 0x86:p = "Volatile memory is not available.";break;
		case 0x87:p = "Non-volatile memory is not available.";break;
		case 0x88:p = "Key number not valid.";break;
		case 0x89:p = "Key length is not correct.";break;
		case 0xC0:p = "Verify fail, no try left.";break;
		case 0xC1:p = "Verify fail, 1 try left.";break;
		case 0xC2:p = "Verify fail, 2 tries left.";break;
		case 0xC3:p = "Verify fail, 3 tries left.";break;
		case 0xC4:case 0xC5:case 0xC6:case 0xC7:
		case 0xC8:case 0xC9:case 0xCA:case 0xCB:
		case 0xCC:case 0xCD:case 0xCE:case 0xCF:
			p = "The counter has reached the value �x� (0 = x = 15) (command dependent).";break;
		case 0xF1:p = "More data expected.";break;
		case 0xF2:p = "More data expected and proactive command pending.";break;
		}
		break;
		//=====================================================================================================
	case 0x64:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "No information given (NV-Ram not changed)";break;
		case 0x01:p = "Command timeout. Immediate response required by the card.";break;
		}
		break;
		//=====================================================================================================
	case 0x65:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "No information given";break;
		case 0x01:p = "Write error. Memory failure. There have been problems in writing or reading the EEPROM. Other hardware problems may also bring this error.";break;
		case 0x81:p = "Memory failure";break;
		}
		break;
		//=====================================================================================================
	case 0x66:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "Error while receiving (timeout)";break;
		case 0x01:p = "Error while receiving (character parity error)";break;
		case 0x02:p = "Wrong checksum";break;
		case 0x03:p = "The current DF file without FCI";break;
		case 0x04:p = "No SF or KF under the current DF";break;
		case 0x69:p = "Incorrect Encryption/Decryption Padding";break;
		}
		break;
		//=====================================================================================================
	case 0x67:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "Wrong length";break;
		default:p = "length incorrect (procedure)(ISO 7816-3)";break;
		}
		break;
		//=====================================================================================================
	case 0x68:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "No information given (The request function is not supported by the card)";break;
		case 0x81:p = "Logical channel not supported";break;
		case 0x82:p = "Secure messaging not supported";break;
		case 0x83:p = "Last command of the chain expected";break;
		case 0x84:p = "Command chaining not supported";break;
		}
		break;
		//=====================================================================================================
	case 0x69:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "No information given (Command not allowed)";break;
		case 0x01:p = "Command not accepted (inactive state)";break;
		case 0x81:p = "Command incompatible with file structure";break;
		case 0x82:p = "Security condition not satisfied.";break;
		case 0x83:p = "Authentication method blocked";break;
		case 0x84:p = "Referenced data reversibly blocked (invalidated)";break;
		case 0x85:p = "Conditions of use not satisfied.";break;
		case 0x86:p = "Command not allowed (no current EF)";break;
		case 0x87:p = "Expected secure messaging (SM) object missing";break;
		case 0x88:p = "Incorrect secure messaging (SM) data object";break;
		case 0x96:p = "Data must be updated again"; break;
		case 0xE1:p = "POL1 of the currently Enabled Profile prevents this action."; break;
		case 0xF0:p = "Permission Denied"; break;
		case 0xF1:p = "Permission Denied � Missing Privilege"; break;
		}
		break;
		//=====================================================================================================
	case 0x6A:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "No information given (Bytes P1 and/or P2 are incorrect)"; break;
		case 0x80:p = "The parameters in the data field are incorrect."; break;
		case 0x81:p = "Function not supported"; break;
		case 0x82:p = "File not found"; break;
		case 0x83:p = "Record not found"; break;
		case 0x84:p = "There is insufficient memory space in record or file"; break;
		case 0x85:p = "Lc inconsistent with TLV structure"; break;
		case 0x86:p = "Incorrect P1 or P2 parameter."; break;
		case 0x87:p = "Lc inconsistent with P1-P2"; break;
		case 0x88:p = "Referenced data not found"; break;
		case 0x89:p = "File already exists"; break;
		case 0x8A:p = "DF name already exists."; break;
		case 0xF0:p = "Wrong parameter value"; break;
		}
		break;
		//=====================================================================================================
	case 0x6B:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "Wrong parameter(s) P1-P2"; break;
		default:p = "Reference incorrect (procedure byte), (ISO 7816-3)"; break;
		}
		break;
		//=====================================================================================================
	case 0x6C:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "Incorrect P3 length."; break;
		default:p = "Bad length value in Le; �xx� is the correct exact Le"; break;
		}
		break;
		//=====================================================================================================
	case 0x6D:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "Instruction code not supported or invalid"; break;
		default:p = "Instruction code not programmed or invalid (procedure byte), (ISO 7816-3)"; break;
		}
		break;
		//=====================================================================================================
	case 0x6E:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "Class not supported"; break;
		default:p = "Instruction class not supported (procedure byte), (ISO 7816-3)"; break;
		}
		break;
		//=====================================================================================================
	case 0x6F:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "Command aborted � more exact diagnosis not possible (e.g., operating system error)."; break;
			break;
		case 0xFF:p = "Card dead (overuse, �)"; break;
			break;
		default:p = "No precise diagnosis (procedure byte), (ISO 7816-3)"; break;
			break;
		}
		break;
		//=====================================================================================================
	case 0x90:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "Command successfully executed (OK)."; break;
		case 0x04:p = "PIN not succesfully verified, 3 or more PIN tries left"; break;
		case 0x08:p = "Key/file not found"; break;
		case 0x80:p = "Unblock Try Counter has reached zero"; break;
		}
		break;
		//=====================================================================================================
	case 0x91:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "OK"; break;
		case 0x01:p = "States.activity, States.lock Status or States.lockable has wrong value"; break;
		case 0x02:p = "Transaction number reached its limit"; break;
		case 0x0C:p = "No changes"; break;
		case 0x0E:p = "Insufficient NV-Memory to complete command"; break;
		case 0x1C:p = "Command code not supported"; break;
		case 0x1E:p = "CRC or MAC does not match data"; break;
		case 0x40:p = "Invalid key number specified"; break;
		case 0x7E:p = "Length of command string invalid"; break;
		case 0x9D:p = "Not allow the requested command"; break;
		case 0x9E:p = "Value of the parameter invalid"; break;
		case 0xA0:p = "Requested AID not present on PICC"; break;
		case 0xA1:p = "Unrecoverable error within application"; break;
		case 0xAE:p = "Authentication status does not allow the requested command"; break;
		case 0xAF:p = "Additional data frame is expected to be sent"; break;
		case 0xBE:p = "Out of boundary"; break;
		case 0xC1:p = "Unrecoverable error within PICC"; break;
		case 0xCA:p = "Previous Command was not fully completed"; break;
		case 0xCD:p = "PICC was disabled by an unrecoverable error"; break;
		case 0xCE:p = "Number of Applications limited to 28"; break;
		case 0xDE:p = "File or application already exists"; break;
		case 0xEE:p = "Could not complete NV-write operation due to loss of power"; break;
		case 0xF0:p = "Specified file number does not exist"; break;
		case 0xF1:p = "Unrecoverable error within file"; break;
		default:p = ""; break;
		}
		break;
		//=====================================================================================================
	case 0x92:
		switch (thisResponseApdu->SWB) {
		case 0x01:case 0x02:case 0x03:case 0x04:case 0x05:case 0x06:case 0x07:case 0x08:case 0x09:case 0x0A:case 0x0B:
		case 0x0C:case 0x0D:case 0x0E:case 0x0F:p = "I	Writing to EEPROM successful after �x� attempts."; break;
		case 0x10:p = "E	Insufficient memory. No more storage available."; break;
		case 0x40:p = "E	Writing to EEPROM not successful."; break;
		}
		break;
		//=====================================================================================================
	case 0x93:
		switch (thisResponseApdu->SWB) {
		case 0x01:p = "Integrity error"; break;
		case 0x02:p = "Candidate S2 invalid"; break;
		case 0x03:p = "Application is permanently locked"; break;
		}
		break;
		//=====================================================================================================
	case 0x94:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "No EF selected."; break;
		case 0x01:p = "Candidate currency code does not match purse currency"; break;
		case 0x02:p = "Candidate amount too high/Address range exceeded."; break;
		case 0x03:p = "Candidate amount too low"; break;
		case 0x04:p = "FID not found, record not found or comparison pattern not found."; break;
		case 0x05:p = "Problems in the data field"; break;
		case 0x06:p = "Required MAC unavailable"; break;
		case 0x07:p = "Bad currency : purse engine has no slot with R3bc currency"; break;
		case 0x08:p = "R3bc currency not supported in purse engine/Selected file type does not match command."; break;
		}
		break;
		//=====================================================================================================
	case 0x95:
		switch (thisResponseApdu->SWB) {
		case 0x80:p = "Bad sequence"; break;
		}
		break;
		//=====================================================================================================
	case 0x96:
		switch (thisResponseApdu->SWB) {
		case 0x81:p = "Slave not found"; break;
		}
		break;
		//=====================================================================================================
	case 0x97:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "PIN blocked and Unblock Try Counter is 1 or 2"; break;
		case 0x02:p = "Main keys are blocked"; break;
		case 0x04:p = "PIN not succesfully verified, 3 or more PIN tries left"; break;
		case 0x84:p = "Base key"; break;
		case 0x85:p = "Limit exceeded � C-MAC key"; break;
		case 0x86:p = "SM error � Limit exceeded � R-MAC key"; break;
		case 0x87:p = "Limit exceeded � sequence counter"; break;
		case 0x88:p = "Limit exceeded � R-MAC length"; break;
		case 0x89:p = "Service not available"; break;
		}
		break;
		//=====================================================================================================
	case 0x98:
		switch (thisResponseApdu->SWB) {
		case 0x02:p = "No PIN defined."; break;
		case 0x04:p = "Access conditions not satisfied, authentication failed."; break;
		case 0x35:p = "ASK RANDOM or GIVE RANDOM not executed."; break;
		case 0x40:p = "PIN verification not successful."; break;
		case 0x50:p = "INCREASE or DECREASE could not be executed because a limit has been reached."; break;
		case 0x62:p = "Authentication Error, application specific (incorrect MAC)"; break;
		}
		break;
		//=====================================================================================================
	case 0x99:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "1 PIN try left"; break;
		case 0x04:p = "PIN not succesfully verified, 1 PIN try left"; break;
		case 0x85:p = "Wrong status � Cardholder lock"; break;
		case 0x86:p = "Missing privilege"; break;
		case 0x87:p = "PIN is not installed"; break;
		case 0x88:p = "Wrong status � R-MAC state"; break;
		}
		break;
		//=====================================================================================================
	case 0x9A:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "2 PIN try left"; break;
		case 0x04:p = "PIN not succesfully verified, 2 PIN try left"; break;
		case 0x71:p = "Wrong parameter value � Double agent AID"; break;
		case 0x72:p = "Wrong parameter value � Double agent Type"; break;
		}
		break;
		//=====================================================================================================
	case 0x9D:
		switch (thisResponseApdu->SWB) {
		case 0x05:p = "Incorrect certificate type"; break;
		case 0x07:p = "Incorrect session data size"; break;
		case 0x08:p = "Incorrect DIR file record size"; break;
		case 0x09:p = "Incorrect FCI record size"; break;
		case 0x0A:p = "Incorrect code size"; break;
		case 0x10:p = "Insufficient memory to load application"; break;
		case 0x11:p = "Invalid AID"; break;
		case 0x12:p = "Duplicate AID"; break;
		case 0x13:p = "Application previously loaded"; break;
		case 0x14:p = "Application history list full"; break;
		case 0x15:p = "Application not open"; break;
		case 0x17:p = "Invalid offset"; break;
		case 0x18:p = "Application already loaded"; break;
		case 0x19:p = "Invalid certificate"; break;
		case 0x1A:p = "Invalid signature"; break;
		case 0x1B:p = "Invalid KTU"; break;
		case 0x1D:p = "MSM controls not set"; break;
		case 0x1E:p = "Application signature does not exist"; break;
		case 0x1F:p = "KTU does not exist"; break;
		case 0x20:p = "Application not loaded"; break;
		case 0x21:p = "Invalid Open command data length"; break;
		case 0x30:p = "Check data parameter is incorrect (invalid start address)"; break;
		case 0x31:p = "Check data parameter is incorrect (invalid length)"; break;
		case 0x32:p = "Check data parameter is incorrect (illegal memory check area)"; break;
		case 0x40:p = "Invalid MSM Controls ciphertext"; break;
		case 0x41:p = "MSM controls already set"; break;
		case 0x42:p = "Set MSM Controls data length less than 2 bytes"; break;
		case 0x43:p = "Invalid MSM Controls data length"; break;
		case 0x44:p = "Excess MSM Controls ciphertext"; break;
		case 0x45:p = "Verification of MSM Controls data failed"; break;
		case 0x50:p = "Invalid MCD Issuer production ID"; break;
		case 0x51:p = "Invalid MCD Issuer ID"; break;
		case 0x52:p = "Invalid set MSM controls data date"; break;
		case 0x53:p = "Invalid MCD number"; break;
		case 0x54:p = "Reserved field error"; break;
		case 0x55:p = "Reserved field error"; break;
		case 0x56:p = "Reserved field error"; break;
		case 0x57:p = "Reserved field error"; break;
		case 0x60:p = "MAC verification failed"; break;
		case 0x61:p = "Maximum number of unblocks reached"; break;
		case 0x62:p = "Card was not blocked"; break;
		case 0x63:p = "Crypto functions not available"; break;
		case 0x64:p = "No application loaded"; break;
		}
		break;
		//=====================================================================================================
	case 0x9E:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "PIN not installed"; break;
		case 0x04:p = "PIN not succesfully verified, PIN not installed"; break;
		}
		break;
		//=====================================================================================================
	case 0x9F:
		switch (thisResponseApdu->SWB) {
		case 0x00:p = "PIN blocked and Unblock Try Counter is 3"; break;
			break;
		case 0x04:p = "PIN not succesfully verified, PIN blocked and Unblock Try Counter is 3"; break;
			break;
		default:p = "Command successfully executed; �xx� bytes of data are available and can be requested using GET RESPONSE."; break;

		}
		break;
		//=====================================================================================================
	case 0x9B:
	case 0x9C:p = "Application related status, (ISO 7816-3)"; break;

		//=====================================================================================================
		//=====================================================================================================
		//=====================================================================================================
	default:p = "No description"; break;
		//=====================================================================================================
	}

	if (p) {
		strncpy(output_string, p, string_length(p));
	}
	return output_string;
}


//This is main function
void response_apdu_debug1(response_apdu* thisResponseApdu) {
#ifdef DEBUG_LEVEL_ON_SMART_CARD_APDU
	LOG_DBG(LOG_MOD_CARD, "Pos<-------------------Card, ");
	{
		if (thisResponseApdu->len_out != 0) {
			LOG_DBG(LOG_MOD_CARD, "lengthOfOutputData: %04X, ", (unsigned int)(unsigned short)(thisResponseApdu->len_out));
			int i;
			for (i = 0; i < thisResponseApdu->len_out; i++) {
				LOG_DBG(LOG_MOD_CARD, "dataOut[%d]: 0x%02X, ", (int)(i), (unsigned int)(unsigned char)(thisResponseApdu->data_out[i]));
			}

		}
		LOG_DBG(LOG_MOD_CARD, "sw1: %02X, ", (unsigned int)(unsigned char)(thisResponseApdu->SWA));
		LOG_DBG(LOG_MOD_CARD, "sw2: %02X, ", (unsigned int)(unsigned char)(thisResponseApdu->SWB));
	}
	LOG_DBG(LOG_MOD_CARD, "Pos<-------------------Card, ");
#endif
}
void response_apdu_debug(response_apdu* thisResponseApdu) {
#ifdef DEBUG_LEVEL_ON_SMART_CARD_APDU
	LOG_DBG(LOG_MOD_CARD, "Pos<-------------------Card, ");
	{
		if (thisResponseApdu->len_out != 0) {
			LOG_DBG(LOG_MOD_CARD, "{thisResponseApdu->lengthOfRecievingData: %04X}, ", (unsigned int)(unsigned short)(thisResponseApdu->len_out));
			LOG_HEX(LOG_MOD_CARD, "{thisResponseApdu->recievingData: ", thisResponseApdu->data_out, thisResponseApdu->len_out);
		}
		LOG_DBG(LOG_MOD_CARD, "{thisResponseApdu->status word 1: %02X}, ", (unsigned int)(unsigned char)(thisResponseApdu->SWA));
		LOG_DBG(LOG_MOD_CARD, "{thisResponseApdu->status word 2: %02X}, ", (unsigned int)(unsigned char)(thisResponseApdu->SWB));
	}
	LOG_DBG(LOG_MOD_CARD, "Pos<-------------------Card, ");
#endif
}



