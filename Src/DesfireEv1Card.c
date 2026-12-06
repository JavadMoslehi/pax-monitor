#include "../Inc/DesfireEv1Card.h"
//============================================================================================================
CommandApdu* desfireEv1Card_getCommandApduGetVersion(CommandApdu* commandApdu) {
	iso14443_createCommandApduCase2(commandApdu, 0x90, 0x60, 0x00, 0x00, 0x0100);
	return commandApdu;
}
CommandApdu* desfireEv1Card_getCommandApduAdditionalFrame(CommandApdu* commandApdu) {
	iso14443_createCommandApduCase2(commandApdu, 0x90, 0xAF, 0x00, 0x00, 0x0100);
	return commandApdu;
}
CommandApdu* desfireEv1Card_getCommandApduGetApplicationIds(CommandApdu* commandApdu) {
	iso14443_createCommandApduCase2(commandApdu, 0x90, 0x6A, 0x00, 0x00, 0x0100);
	return commandApdu;
}
CommandApdu* desfireEv1Card_getCommandApduSelectApplicationId(CommandApdu* commandApdu, unsigned char applicationId[], unsigned short lengthOfApplicationId) {
	iso14443_createCommandApduCase4(commandApdu, 0x90, 0x5A, 0x00, 0x00, lengthOfApplicationId, applicationId, 0x0100);
	return commandApdu;
}
CommandApdu* desfireEv1Card_getCommandApduGetKeySetting(CommandApdu* commandApdu) {
	iso14443_createCommandApduCase2(commandApdu, 0x90, 0x45, 0x00, 0x00, 0x0100);
	return commandApdu;
}
CommandApdu* desfireEv1Card_getCommandApduGetFileSetting(CommandApdu* commandApdu, unsigned char fileNumber) {
	unsigned char data[] = { fileNumber };
	iso14443_createCommandApduCase4(commandApdu, 0x90, 0xF5, 0x00, 0x00, sizeof(data), data, 0x0100);
	return commandApdu;
}
CommandApdu* desfireEv1Card_getCommandApduCommitTransaction(CommandApdu* commandApdu) {
	iso14443_createCommandApduCase2(commandApdu, 0x90, 0xC7, 0x00, 0x00, 0x0100);
	return commandApdu;
}
CommandApdu* desfireEv1Card_getCommandApduAbortTransaction(CommandApdu* commandApdu) {
	iso14443_createCommandApduCase2(commandApdu, 0x90, 0xA7, 0x00, 0x00, 0x0100);
	return commandApdu;
}
CommandApdu* desfireEv1Card_getCommandApduReadFileStandardOrBackup(CommandApdu* commandApdu, unsigned char fileNumber, unsigned char offsetStarting, unsigned char lengthOfReading) {
	unsigned char data[1 + 3 + 3] = { fileNumber, offsetStarting, 0x00, 0x00, lengthOfReading, 0x00, 0x00 };
	iso14443_createCommandApduCase4(commandApdu, 0x90, 0xBD, 0x00, 0x00, sizeof(data), data, 0x0100);
	return commandApdu;
}

//============================================================================================================
unsigned char desfireEv1Card_isThisCardDesfireType() {
	ResponseOfPicc responseOfPicc;
	short int temporary = 0;

	CommandApdu commandApdu;
	ResponseApdu responseApdu;

	unsigned char sw1;
	unsigned char sw2;
	unsigned short lengthOfOutput;
	unsigned char output[512] = { 0 };

	unsigned char cardApplicationId[3] = { 0x01, 0x02, 0x03 };

	desfireEv1Card_getCommandApduSelectApplicationId(&commandApdu, &cardApplicationId[0], sizeof(cardApplicationId));
	responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);
	
	if (responseOfPicc == 0) {
		iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);
		iso14443_debugApdu(&commandApdu, &responseApdu);
		if (sw1 == 0x91 && sw2 == 0x00) {
			return true;
		}
		else {
			return false;
		}
	}
	else {
		return false;
	}
}
int desfireEv1Card_getApplicationsIdWhichExistInCard(unsigned char *outputArray, unsigned short *outputArrayLength) {
	ResponseOfPicc responseOfPicc;
	short int temporary = 0;

	CommandApdu commandApdu;
	ResponseApdu responseApdu;

	unsigned char sw1;
	unsigned char sw2;
	unsigned short lengthOfOutput;
	unsigned char output[512] = { 0 };

	desfireEv1Card_getCommandApduGetApplicationIds(&commandApdu);
	responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);
	if (responseOfPicc == 0) {

		
		iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);
		temporary = 0;
		//memcpy(&outputArray[0] + temporary, &output[0], lengthOfOutput);
		memcpy(outputArray + temporary, &output[0], lengthOfOutput);
		temporary += lengthOfOutput;
		*outputArrayLength += lengthOfOutput;

		if (sw1 == 0x91 && sw2 == 0x00) {
			iso14443_debugApdu(&commandApdu, &responseApdu);
			return 0;
		}
		else if (sw1 == 0x91 && sw2 == 0xAF) {
			iso14443_debugApdu(&commandApdu, &responseApdu);
			while (sw1 == 0x91 && sw2 == 0xAF) {
				desfireEv1Card_getCommandApduAdditionalFrame(&commandApdu);
				responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);
				if (responseOfPicc == 0) {
					iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);
					iso14443_debugApdu(&commandApdu, &responseApdu);
					//memcpy(&outputArray[0] + temporary, &output[0], lengthOfOutput);
					memcpy(outputArray + temporary, &output[0], lengthOfOutput);
					temporary += lengthOfOutput;
					*outputArrayLength += lengthOfOutput;
				}
				else {
					return responseOfPicc;
				}
			}
		}
		else {
			//print error and exit from command
		}
	}
	else {
		return responseOfPicc;
	}
	return 0;
}
unsigned char desfireEv1Card_selectApplicationId(unsigned char *inputArray, unsigned short inputArrayLength) {
	ResponseOfPicc responseOfPicc;
	short int temporary = 0;

	CommandApdu commandApdu;
	ResponseApdu responseApdu;

	unsigned char sw1;
	unsigned char sw2;
	unsigned short lengthOfOutput;
	unsigned char output[512] = { 0 };

	desfireEv1Card_getCommandApduSelectApplicationId(&commandApdu, inputArray, inputArrayLength);
	responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);
	if (responseOfPicc == 0) {
		iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);
		iso14443_debugApdu(&commandApdu, &responseApdu);
		if (sw1 == 0x91 && sw2 == 0x00) {
			return true;
		}
	}
	return false;
}
unsigned char desfireEv1Card_getApplicationSelectedKeySetting(unsigned char *outputArray,unsigned short *outputArrayLength) {
	ResponseOfPicc responseOfPicc;
	short int temporary = 0;

	CommandApdu commandApdu;
	ResponseApdu responseApdu;

	unsigned char sw1;
	unsigned char sw2;
	unsigned short lengthOfOutput;
	unsigned char output[512] = { 0 };
	
	desfireEv1Card_getCommandApduGetKeySetting(&commandApdu);
	responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);

	if (responseOfPicc == 0) {
		iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);
		iso14443_debugApdu(&commandApdu, &responseApdu);
		if (sw1 == 0x91 && sw2 == 0x00) {
			memcpy(&outputArray[0], &output[0], lengthOfOutput);
			*outputArrayLength = lengthOfOutput;
			return true;
		}
	}
	return false;
}
unsigned char desfireEv1Card_getVersion(unsigned char *outputVersion, unsigned short *outputVersionLength) {

	ResponseOfPicc responseOfPicc;
	short int temporary = 0;

	CommandApdu commandApdu;
	ResponseApdu responseApdu;

	unsigned char sw1;
	unsigned char sw2;
	unsigned short lengthOfOutput;
	unsigned char output[512] = { 0 };


	desfireEv1Card_getCommandApduGetVersion(&commandApdu);
	responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);
	if (responseOfPicc == 0) {
		iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);

		temporary = 0;
		memcpy(outputVersion + temporary, &output[0], lengthOfOutput);
		temporary += lengthOfOutput;
		*outputVersionLength += lengthOfOutput;

		if (sw1 == 0x91 && sw2 == 0x00) {
			iso14443_debugApdu(&commandApdu, &responseApdu);
			return true;
		}
		else if (sw1 == 0x91 && sw2 == 0xAF) {
			iso14443_debugApdu(&commandApdu, &responseApdu);
			while (sw1 == 0x91 && sw2 == 0xAF) {
				desfireEv1Card_getCommandApduAdditionalFrame(&commandApdu);
				responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);
				if (responseOfPicc == 0) {
					iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);
					
					memcpy(outputVersion + temporary, &output[0], lengthOfOutput);
					temporary += lengthOfOutput;
					*outputVersionLength += lengthOfOutput;
				}
				else {
					return false;
				}
			}


			if (sw1 == 0x91 && sw2 == 0x00) {
				return true;
			}
		}
		else {
			//print error and exit from command
			return false;
		}
	}
	else {
		return false;
	}
	return false;
}
unsigned char desfireEv1Card_getCardUid(unsigned char *outputCardUid, unsigned short *outputCardUidLength) {
	unsigned char version[512] = { 0 };
	unsigned short versionLength = 0;
	unsigned char result = desfireEv1Card_getVersion(&version[0], &versionLength);
	if (result == true) {
		memcpy(&outputCardUid[0], &version[14], 7);
		*outputCardUidLength = 7;
		return true;
	}
	return false;
}
unsigned char desfireEv1Card_readStandardOrBackupFile(unsigned char *outputArray, unsigned short *outputArrayLength, unsigned char inputFileNumber) {
	ResponseOfPicc responseOfPicc;
	short int temporary = 0;

	CommandApdu commandApdu;
	ResponseApdu responseApdu;

	unsigned char sw1;
	unsigned char sw2;
	unsigned short lengthOfOutput;
	unsigned char output[512] = { 0 };

	desfireEv1Card_getCommandApduReadFileStandardOrBackup(&commandApdu, inputFileNumber, 0x00, 0x00);
	responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);
	if (responseOfPicc == 0) {
		iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);

		temporary = 0;
		memcpy(outputArray + temporary, &output[0], lengthOfOutput);
		temporary += lengthOfOutput;
		*outputArrayLength += lengthOfOutput;

		if (sw1 == 0x91 && sw2 == 0x00) {
			iso14443_debugApdu(&commandApdu, &responseApdu);
			return true;
		}
		else if (sw1 == 0x91 && sw2 == 0xAF) {
			iso14443_debugApdu(&commandApdu, &responseApdu);
			while (sw1 == 0x91 && sw2 == 0xAF) {
				desfireEv1Card_getCommandApduAdditionalFrame(&commandApdu);
				responseOfPicc = iso14443_transmit(&commandApdu, &responseApdu);
				if (responseOfPicc == 0) {
					iso14443_parseResponseApdu(&responseApdu, &lengthOfOutput, &output[0], &sw1, &sw2);

					memcpy(outputArray + temporary, &output[0], lengthOfOutput);
					temporary += lengthOfOutput;
					*outputArrayLength += lengthOfOutput;

					iso14443_debugApdu(&commandApdu, &responseApdu);
				}
				else {
					return false;
				}
			}


			if (sw1 == 0x91 && sw2 == 0x00) {
				return true;
			}
		}
		else {
			//print error and exit from command
			return false;
		}
	}
	else {
		return false;
	}
	return false;
}
//============================================================================================================

