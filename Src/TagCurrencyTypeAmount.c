#include "../Inc/TagCurrencyTypeAmount.h"
//=================================================================================================================================
#include "../Inc/DataType.h"
#include"../Inc/Common.h"
//=================================================================================================================================
void tagCurrencyTypeAmount_getTag(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* outputTagString) {
	if (thisTagCurrencyTypeAmount == NULL) {
		return;
	}
	if (outputTagString == NULL) {
		return;
	}
	strcpy((char*)outputTagString, (char*)thisTagCurrencyTypeAmount->tag);
}
void tagCurrencyTypeAmount_getCurrency(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* outputCurrencyString) {
	if (thisTagCurrencyTypeAmount == NULL) {
		return;
	}
	if (outputCurrencyString == NULL) {
		return;
	}
	strcpy((char*)outputCurrencyString, (char*)thisTagCurrencyTypeAmount->currency);
}
void tagCurrencyTypeAmount_getType(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* outputTypeString) {
	if (thisTagCurrencyTypeAmount == NULL) {
		return;
	}
	if (outputTypeString == NULL) {
		return;
	}
	strcpy((char*)outputTypeString, (char*)thisTagCurrencyTypeAmount->type);
}
void tagCurrencyTypeAmount_getAmount(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* outputAmountString) {
	if (thisTagCurrencyTypeAmount == NULL) {
		return;
	}
	if (outputAmountString == NULL) {
		return;
	}
	strcpy((char*)outputAmountString, (char*)thisTagCurrencyTypeAmount->amount);
}
//=================================================================================================================================
void tagCurrencyTypeAmount_setTag(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* inputTagString) {
	if (thisTagCurrencyTypeAmount == NULL) {
		return;
	}
	if (inputTagString == NULL) {
		return;
	}
	strcpy((char*)thisTagCurrencyTypeAmount->tag, inputTagString);
}
void tagCurrencyTypeAmount_setCurrency(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* inputCurrencyString) {
	if (thisTagCurrencyTypeAmount == NULL) {
		return;
	}
	if (inputCurrencyString == NULL) {
		return;
	}
	strcpy((char*)thisTagCurrencyTypeAmount->currency,inputCurrencyString);
}
void tagCurrencyTypeAmount_setType(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* inputTypeString) {
	if (thisTagCurrencyTypeAmount == NULL) {
		return;
	}
	if (inputTypeString == NULL) {
		return;
	}
	strcpy((char*)thisTagCurrencyTypeAmount->type,inputTypeString);
}
void tagCurrencyTypeAmount_setAmount(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* inputAmountString) {
	if (thisTagCurrencyTypeAmount == NULL) {
		return;
	}
	if (inputAmountString == NULL) {
		return;
	}
	
	strcpy((char*)thisTagCurrencyTypeAmount->amount, inputAmountString);
}
//=================================================================================================================================
int tagCurrencyTypeAmount_parseHexStringToTagCurrencyTypeAmountArray(TagCurrencyTypeAmount outputTagCurrencyTypeAmount [], int*  outputTagCurrencyTypeAmountLength, char* inputHexStringOfFiled63, char* inputDelimiatorString/*="KH26"*/) {

	//int outputArrayLength = 0;
	//if (outputTagCurrencyTypeAmount == NULL) {
	//	*outputTagCurrencyTypeAmountLength = 0;
	//	return -1;
	//}
	//if (inputString == NULL) {
	//	*outputTagCurrencyTypeAmountLength = 0;
	//	return -2;
	//}
	//if (inputDelimiatorString == NULL) {
	//	*outputTagCurrencyTypeAmountLength = 0;
	//	return -3;
	//}
	////=========================================================================================================================
	//int indexFrom = string_findIndexOfFirstSubString(inputString, inputDelimiatorString);
	////fprintf(stdout, "indexFrom: %d\n", indexFrom);
	//if (indexFrom >= 0) {
	//	char* separatorString = " ";
	//	char* output[100] = { 0 };
	//	int tokenCounts = string_splitStringByString(inputString + indexFrom + string_length(inputDelimiatorString), output, 100, separatorString);
	//
	//	//for (int i = 0; i < tokenCounts; i++) {
	//	//	fprintf(stdout, "output[%d]: %s\n", i, output[i]);
	//	//}
	//
	//	//=========================================================================================================================
	//	outputArrayLength = tokenCounts / 4;
	//	for (int i = 0; i < outputArrayLength; i++) {
	//		string_copy(outputTagCurrencyTypeAmount[i].tag, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].tag), output[(i * 4) + 0]);
	//		string_copy(outputTagCurrencyTypeAmount[i].currency, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].currency), output[(i * 4) + 1]);
	//		string_copy(outputTagCurrencyTypeAmount[i].type, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].type), output[(i * 4) + 2]);
	//		string_copy(outputTagCurrencyTypeAmount[i].amount, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].amount), output[(i * 4) + 3]);
	//	}
	//	//=========================================================================================================================
	//
	//	//for (int i = 0; i < outputTagCurrencyTypeAmountLength; i++) {
	//	//	fprintf(stdout, "tag: %s\n", outputTagCurrencyTypeAmount[i].tag);
	//	//	fprintf(stdout, "currency: %s\n", outputTagCurrencyTypeAmount[i].currency);
	//	//	fprintf(stdout, "type: %s\n", outputTagCurrencyTypeAmount[i].type);
	//	//	fprintf(stdout, "amount: %s\n", outputTagCurrencyTypeAmount[i].amount);
	//	//}
	//
	//	*outputTagCurrencyTypeAmountLength = outputArrayLength;
	//	return 0;
	//}
	//*outputTagCurrencyTypeAmountLength = 0;
	//return -4;

	int outputArrayLength = 0;
	if (outputTagCurrencyTypeAmount == NULL) {
		*outputTagCurrencyTypeAmountLength = 0;
		return -1;
	}
	if (inputHexStringOfFiled63 == NULL) {
		*outputTagCurrencyTypeAmountLength = 0;
		return -2;
	}

	char string[2024] = { 0 };
	string_convertHexStringToAsciiString(string, ARRAY_LENGTH(string), inputHexStringOfFiled63);

	//fprintf(stdout, "string: %s\n", string);
	//=========================================================================================================================
	
	//=========================================================================================================================
	int indexFrom = string_findIndexOfFirstSubString(string, inputDelimiatorString);
	//fprintf(stdout, "indexFrom: %d\n", indexFrom);
	if (indexFrom >= 0) {
		//char* separatorString = " ";
		char* output[100] = { 0 };

		

		//int tokenCounts = string_splitStringByString(string + indexFrom + string_length(inputDelimiatorString), output, 100, separatorString);
		//fprintf(stdout, "tokenCounts: %d\n", tokenCounts);
		//for (int i = 0; i < tokenCounts; i++) {
		//	fprintf(stdout, "output[%d]: %s\n", i, output[i]);
		//}
		//fprintf(stdout, "======================\n");
		//outputTagCurrencyTypeAmountLength = tokenCounts / 4;
		//for (int i = 0; i < outputTagCurrencyTypeAmountLength; i++) {
		//	string_copy(outputTagCurrencyTypeAmount[i].tag, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].tag), output[(i * 4) + 0]);
		//	string_copy(outputTagCurrencyTypeAmount[i].currency, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].currency), output[(i * 4) + 1]);
		//	string_copy(outputTagCurrencyTypeAmount[i].type, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].type), output[(i * 4) + 2]);
		//	string_copy(outputTagCurrencyTypeAmount[i].amount, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].amount), output[(i * 4) + 3]);
		//}

		outputArrayLength = string_length((unsigned char*)output[0]) / (string_length((unsigned char*)"0001") + string_length((unsigned char*)"364") + string_length((unsigned char*)"C") + string_length((unsigned char*)"000002000000"));
		//fprintf(stdout, "outputTagCurrencyTypeAmountLength: %d\n", outputTagCurrencyTypeAmountLength);
		int i;
		for (i = 0; i < outputArrayLength; i++) {
		    string_copyFromIndexToLength(outputTagCurrencyTypeAmount[i].tag, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].tag), (unsigned char*)output[0], (i * 20), 4);
			string_copyFromIndexToLength(outputTagCurrencyTypeAmount[i].currency, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].currency), (unsigned char*)output[0], (i * 20) + 4, 3);
			string_copyFromIndexToLength(outputTagCurrencyTypeAmount[i].type, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].type), (unsigned char*)output[0], (i * 20) + 4 + 3, 1);
			string_copyFromIndexToLength(outputTagCurrencyTypeAmount[i].amount, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].amount),(unsigned char*) output[0], (i * 20) + 4 + 3 + 1, 12);
		}
		//fprintf(stdout, "======================\n");
		//for (int i = 0; i < outputTagCurrencyTypeAmountLength; i++) {
		//	fprintf(stdout, "tag: %s, currency: %s, type: %s, amount: %s\n",
		//		outputTagCurrencyTypeAmount[i].tag,
		//		outputTagCurrencyTypeAmount[i].currency,
		//		outputTagCurrencyTypeAmount[i].type,
		//		outputTagCurrencyTypeAmount[i].amount);
		//}
		*outputTagCurrencyTypeAmountLength = outputArrayLength;
		return 0;
	}
	*outputTagCurrencyTypeAmountLength = 0;
	return -4;
}
//=================================================================================================================================



