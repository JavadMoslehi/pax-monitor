#ifndef _DESFIREEV1CARD_H
#define _DESFIREEV1CARD_H
//====================================================================================================
#include "PrimitiveTypes.h"
#include "../Inc/Iso14443.h"
//====================================================================================================
unsigned char desfireEv1Uid[7];
//====================================================================================================
#define COMMAND_APDU_CLASS_FOR_DESFIRE	0x90
//====================================================================================================
#define COMMAND_APDU_INSTRUCTION_AUTHENTICATE				0x0A
#define COMMAND_APDU_INSTRUCTION_CREDIT						0x0C
#define COMMAND_APDU_INSTRUCTION_AUTHENTICATE_ISO			0x1A
#define COMMAND_APDU_INSTRUCTION_LIMITED_CREDIT				0x1C
#define COMMAND_APDU_INSTRUCTION_WRITE_RECORD				0x3B
#define COMMAND_APDU_INSTRUCTION_WRITE_DATA					0x3D
#define COMMAND_APDU_INSTRUCTION_GET_KEY_SETTINGS			0x45
#define COMMAND_APDU_INSTRUCTION_GET_CARD_UID				0x51
#define COMMAND_APDU_INSTRUCTION_CHANGE_KEY_SETTINGS		0x54
#define COMMAND_APDU_INSTRUCTION_SELECT_APPLICATION			0x5A
#define COMMAND_APDU_INSTRUCTION_SET_CONFIGURATION			0x5C
#define COMMAND_APDU_INSTRUCTION_CHANGE_FILE_SETTINGS		0x5F
#define COMMAND_APDU_INSTRUCTION_GET_VERSION				0x60
#define COMMAND_APDU_INSTRUCTION_GET_ISO_FILE_IDS			0x61
#define COMMAND_APDU_INSTRUCTION_GET_KEY_VERSION			0x64
#define COMMAND_APDU_INSTRUCTION_GET_APPLICATION_IDS		0x6A
#define COMMAND_APDU_INSTRUCTION_GET_VALUE					0x6C
#define COMMAND_APDU_INSTRUCTION_GET_DF_NAMES				0x6D
#define COMMAND_APDU_INSTRUCTION_GET_FREE_MEMORY			0x6E
#define COMMAND_APDU_INSTRUCTION_GET_FILE_IDS				0x6F
#define COMMAND_APDU_INSTRUCTION_ABORT_TRANSACTION			0xA7
#define COMMAND_APDU_INSTRUCTION_AUTHENTICATE_AES			0xAA
#define COMMAND_APDU_INSTRUCTION_READ_RECORDS				0xBB
#define COMMAND_APDU_INSTRUCTION_READ_DATA					0xBD
#define COMMAND_APDU_INSTRUCTION_CREATE_CYCLIC_RECORD_FILE	0xC0
#define COMMAND_APDU_INSTRUCTION_CREATE_LINEAR_RECORD_FILE	0xC1
#define COMMAND_APDU_INSTRUCTION_CHANGE_KEY					0xC4
#define COMMAND_APDU_INSTRUCTION_COMMIT_TRANSACTION			0xC7
#define COMMAND_APDU_INSTRUCTION_CREATE_APPLICATION			0xCA
#define COMMAND_APDU_INSTRUCTION_CREATE_BACKUP_DATA_FILE	0xCB
#define COMMAND_APDU_INSTRUCTION_CREATE_VALUE_FILE			0xCC
#define COMMAND_APDU_INSTRUCTION_CREATE_STD_DATA_FILE		0xCD
#define COMMAND_APDU_INSTRUCTION_DELETE_APPLICATION			0xDA
#define COMMAND_APDU_INSTRUCTION_DEBIT						0xDC
#define COMMAND_APDU_INSTRUCTION_DELETE_FILE				0xDF
#define COMMAND_APDU_INSTRUCTION_CLEAR_RECORD_FILE			0xEB
#define COMMAND_APDU_INSTRUCTION_GET_FILE_SETTINGS			0xF5
#define COMMAND_APDU_INSTRUCTION_FORMAT_PICC				0xFC
//====================================================================================================
#define COMMAND_APDU_PARAMETER1								0x00
#define COMMAND_APDU_PARAMETER2								0x00
//====================================================================================================
#define COMMAND_APDU_LE										0x0100
//====================================================================================================
#define FILE_ID_APPLICATION_ENVIRONMENT_DATA				0x00
#define FILE_ID_PRODUCT_RETAILER_DATA						0x05
#define FILE_ID_PRODUCT_SERVICE_PROVIDER					0x06
#define FILE_ID_APPLICATION_EVENT_LOG						0x07
//============================================================================================================
CommandApdu* desfireEv1Card_getCommandApduGetVersion(CommandApdu* commandApdu);
CommandApdu* desfireEv1Card_getCommandApduAdditionalFrame(CommandApdu* commandApdu);
CommandApdu* desfireEv1Card_getCommandApduGetApplicationIds(CommandApdu* commandApdu);
CommandApdu* desfireEv1Card_getCommandApduSelectApplicationId(CommandApdu* commandApdu, unsigned char applicationId[], unsigned short lengthOfApplicationId);
CommandApdu* desfireEv1Card_getCommandApduGetKeySetting(CommandApdu* commandApdu);
CommandApdu* desfireEv1Card_getCommandApduGetFileSetting(CommandApdu* commandApdu, unsigned char fileNumber);
CommandApdu* desfireEv1Card_getCommandApduCommitTransaction(CommandApdu* commandApdu);
CommandApdu* desfireEv1Card_getCommandApduAbortTransaction(CommandApdu* commandApdu);
CommandApdu* desfireEv1Card_getCommandApduReadFileStandardOrBackup(CommandApdu* commandApdu, unsigned char fileNumber, unsigned char offsetStarting, unsigned char lengthOfReading);
//============================================================================================================
unsigned char desfireEv1Card_isThisCardDesfireType();
int desfireEv1Card_getApplicationsIdWhichExistInCard(unsigned char *outputArray, unsigned short *outputArrayLength);
unsigned char desfireEv1Card_selectApplicationId(unsigned char *inputArray, unsigned short inputArrayLength);
unsigned char desfireEv1Card_getApplicationSelectedKeySetting(unsigned char *outputArray, unsigned short *outputArrayLength);
unsigned char desfireEv1Card_getVersion(unsigned char *outputVersion, unsigned short *outputVersionLength);
unsigned char desfireEv1Card_getCardUid(unsigned char *outputCardUid, unsigned short *outputCardUidLength);
unsigned char desfireEv1Card_readStandardOrBackupFile(unsigned char *outputArray, unsigned short *outputArrayLength, unsigned char inputFileNumber);
//============================================================================================================
#endif








