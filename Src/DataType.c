#include "../Inc/DataType.h"
#include "hps/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(datatype_buf_pool, 1024u, 16u)
#include"../Inc/Debug.h"
#include"../Inc/common.h"
//====================================================================================================================

//====================================================================================================================
int charArray_convertToHexString(char* outputHexString, char inputArray[], int inputArrayLength) {
	int i;
	for (i = 0; i < inputArrayLength; i++) {
		sprintf(outputHexString + (i * 2), "%02hhX", inputArray[i]);
	}
	outputHexString[i * 2] = '\0';
	return i * 2;
}
int unsignedCharArray_convertToHexString(unsigned char* outputHexString, unsigned char inputArray[], int inputArrayLength) {
	int i;
	for (i = 0; i < inputArrayLength; i++) {

		sprintf(outputHexString + (i * 2), "%02hhX", inputArray[i]);

	}
	outputHexString[i * 2] = '\0';
	return (i * 2);
}
int unsignedCharArray_convertToCharacterString(unsigned char* outputCharString, unsigned char inputArray[], int inputArrayLength) {
	int i;
	for (i = 0; i < inputArrayLength; i++) {
		if (inputArray[i] == 0) {
			sprintf(outputCharString + (i), "%c", '0');
		}
		else {
			sprintf(outputCharString + (i), "%c", (unsigned char)inputArray[i]);
		}
	}
	outputCharString[i] = '\0';
	return i;
}
int charArray_convertToCharacterString(char* outputCharString, char inputArray[], int inputArrayLength) {
	int i;
	for (i = 0; i < inputArrayLength; i++) {
		if (inputArray[i] == 0) {
			sprintf(outputCharString + (i), "%c", '0');
		}
		else {
			sprintf(outputCharString + (i), "%c", (char)inputArray[i]);
		}
	}
	outputCharString[i] = '\0';
	return i;
}
//====================================================================================================================
char char_convertToHexString(char* outputHexString, char inputCharacter) {
	if (-128/*0x80*/ > inputCharacter || inputCharacter > +127/*0x7F*/) {
		return -1;
	}
	sprintf(outputHexString, "%02hhX", inputCharacter);
	outputHexString[1 * 2] = '\0';
	return 0;
}
char unsignedChar_convertToHexString(unsigned char* outputHexString, unsigned char inputCharacter) {
	if (0 > inputCharacter || inputCharacter > 255/*0xFF*/) {
		return -1;
	}
	sprintf(outputHexString, "%02hhX", inputCharacter);
	outputHexString[1 * 2] = '\0';
	return 0;
}
char char_convertToDecimalString(char* outputDecimalString, char inputCharacter) {
	if (-128/*0x80*/ > inputCharacter || inputCharacter > +127/*0x7F*/) {
		return -1;
	}
	sprintf(outputDecimalString, "%hhi", inputCharacter);//sprintf(outputDecimalString, "%03hhi", inputCharacter);
	return 0;
}
char unsignedChar_convertToDecimalString(unsigned char* outputDecimalString, unsigned char inputCharacter) {
	if (0 > inputCharacter || inputCharacter > 255/*0xFF*/) {
		return -1;
	}
	sprintf(outputDecimalString, "%hhu", inputCharacter);//	sprintf(outputDecimalString, "%03hhu", inputCharacter);
	return 0;
}
char char_convertToOctalString(char* outputOctalString, char inputCharacter) {
	if (-128/*0x80*/ > inputCharacter || inputCharacter > +127/*0x7F*/) {
		return -1;
	}
	sprintf(outputOctalString, "%hho", inputCharacter);//sprintf(outputOctalString, "%03hho", inputCharacter);
	return 0;
}
char unsignedChar_convertToOctalString(unsigned char* outputOctalString, unsigned char inputCharacter) {


	if (0 > inputCharacter || inputCharacter > 255/*0xFF*/) {
		return -1;
	}
	sprintf(outputOctalString, "%hho", inputCharacter);//sprintf(outputOctalString, "%03hho", inputCharacter);
	return 0;
}
char char_convertToCharacterString(char* outputCharacterString, char inputCharacter) {


	if (-128/*0x80*/ > inputCharacter || inputCharacter > +127/*0x7F*/) {
		return -1;
	}
	sprintf(outputCharacterString, "%C", inputCharacter);
	outputCharacterString[1] = '\0';
	return 0;
}
char unsignedChar_convertToCharacterString(unsigned char* outputCharacterString, unsigned char inputCharacter) {
	if (0 > inputCharacter || inputCharacter > 255/*0xFF*/) {
		return -1;
	}
	sprintf(outputCharacterString, "%C", inputCharacter);
	outputCharacterString[1] = '\0';
	return 0;
}
//====================================================================================================================
char short_convertToHexString(char* outputHexString, short inputShort) {
	if (-32768/*0x8000*/ > inputShort || inputShort > +32767/*0x7FFF*/) {
		return -1;
	}
	switch (sizeof(inputShort)) {
		case 2:
			sprintf(outputHexString, "%04hX", inputShort);
			break;
		case 4:
			sprintf(outputHexString, "%08hX", inputShort);
			break;
	}
	return 0;
}
char unsignedShort_convertToHexString(unsigned char* outputHexString, unsigned short inputShort) {
	if (0 > inputShort || inputShort > 65535/*0xFFFF*/) {
		return -1;
	}
	switch (sizeof(inputShort)) {
		case 2:
			sprintf(outputHexString, "%04hX", inputShort);
			break;
		case 4:
			sprintf(outputHexString, "%08hX", inputShort);
			break;
	}
	return 0;
}
char short_convertToDecimalString(char* outputDecimalString, short inputShort) {
	if (-32768/*0x8000*/ > inputShort || inputShort > inputShort > +32767/*0x7FFF*/) {
		return -1;
	}
	//%hi or %hd are equals
	switch (sizeof(inputShort)) {
	case 2:
		sprintf(outputDecimalString, "%hi", inputShort);//sprintf(outputDecimalString, "%05hi", inputShort);
		break;
	
	case 4:
		sprintf(outputDecimalString, "%hi", inputShort);//sprintf(outputDecimalString, "%010hi", inputShort);
		break;
	}
	return 0;
}
char unsignedShort_convertToDecimalString(unsigned char* outputDecimalString, unsigned short inputShort) {


	if (0 > inputShort || inputShort > 65535/*0xFFFF*/) {
		return -1;
	}
	switch (sizeof(inputShort)) {
		case 2:
			sprintf(outputDecimalString, "%hu", inputShort);//sprintf(outputDecimalString, "%05hu", inputShort);
		break;
		
		case 4:
			sprintf(outputDecimalString, "%hu", inputShort);//sprintf(outputDecimalString, "%010hu", inputShort);
		break;
	}
	return 0;
}
char short_convertToOctalString(char* outputOctalString, short inputShort) {


	if (-32768/*0x8000*/ > inputShort || inputShort > inputShort > +32767/*0x7FFF*/) {
		return -1;
	}
	//%hi or %hd are equals
	switch (sizeof(inputShort)) {
		case 2:
			sprintf(outputOctalString, "%ho", inputShort);//sprintf(outputOctalString, "%06ho", inputShort);
		break;
		
		case 4:
			sprintf(outputOctalString, "%ho", inputShort);//sprintf(outputOctalString, "%012ho", inputShort);
		break;
	}
	return 0;
}
char unsignedShort_convertToOctalString(unsigned char* outputOctalString, unsigned short inputShort) {
	if (0 > inputShort || inputShort > 65535/*0xFFFF*/) {
		return -1;
	}
	switch (sizeof(inputShort)) {
		case 2:
			sprintf(outputOctalString, "%ho", inputShort);//sprintf(outputOctalString, "%06ho", inputShort);
		break;
		
		case 4:
			sprintf(outputOctalString, "%ho", inputShort);//sprintf(outputOctalString, "%012ho", inputShort);
		break;
	}
	return 0;
}
//============================================================================================
char int_convertToHexString(char* outputHexString, int inputInteger) {
	if (-2147483648/*0x80000000*/ > inputInteger || inputInteger > +2147483647/*0x7FFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputInteger)) {
		case 2:
			sprintf(outputHexString, "%04X", inputInteger);

		break;
		case 4:
			sprintf(outputHexString, "%08X", inputInteger);


		break;
	}
	return 0;
}
char unsignedInt_convertToHexString(unsigned char* outputHexString, unsigned int inputInteger) {
	if (0 > inputInteger || inputInteger > 4294967295/*0xFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputInteger)) {
		case 2:
			sprintf(outputHexString, "%04X", inputInteger);
			break;
		case 4:
			sprintf(outputHexString, "%08X", inputInteger);
			break;
	}
	return 0;
}
char int_convertToDecimalString(char* outputDecimalString, int inputInteger) {
	if (-2147483648/*0x80000000*/ > inputInteger || inputInteger > +2147483647/*0x7FFFFFFF*/) {
		return -1;
	}
	//%i or %d are equals
	switch (sizeof(inputInteger)) {
		case 2:
			sprintf(outputDecimalString, "%d", inputInteger);//sprintf(outputDecimalString, "%05d", inputInteger);
		break;
		
		case 4:
			sprintf(outputDecimalString, "%d", inputInteger);//sprintf(outputDecimalString, "%010d", inputInteger);
		break;
	}
	return 0;
}
char unsignedInt_convertToDecimalString(unsigned char* outputDecimalString, unsigned int inputInteger) {
	if (0 > inputInteger || inputInteger > 4294967295/*0xFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputInteger)) {
		case 2:
			sprintf(outputDecimalString, "%u", inputInteger);//sprintf(outputDecimalString, "%05u", inputInteger);
		break;
		
		case 4:
			sprintf(outputDecimalString, "%u", inputInteger);//sprintf(outputDecimalString, "%010u", inputInteger);
		break;
	}
	return 0;
}
char int_convertToOctalString(char* outputOctalString, int inputInteger) {
	if (-2147483648/*0x80000000*/ > inputInteger || inputInteger > +2147483647/*0x7FFFFFFF*/) {
		return -1;
	}
	//%i or %d are equals
	switch (sizeof(inputInteger)) {
		case 2:
			sprintf(outputOctalString, "%o", inputInteger);//sprintf(outputOctalString, "%05o", inputInteger);
		break;
		
		case 4:
			sprintf(outputOctalString, "%o", inputInteger);//sprintf(outputOctalString, "%010o", inputInteger);
		break;
	}
	return 0;
}
char unsignedInt_convertToOctalString(unsigned char* outputOctalString, unsigned int inputInteger) {
	if (0 > inputInteger || inputInteger > 4294967295/*0xFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputInteger)) {
		case 2:
			sprintf(outputOctalString, "%o", inputInteger);//sprintf(outputOctalString, "%05o", inputInteger);
		break;
		
		case 4:
			sprintf(outputOctalString, "%o", inputInteger);//sprintf(outputOctalString, "%010o", inputInteger);
		break;
	}
	return 0;
}
//=====================================================================================================
char long_convertToHexString(char* outputHexString, long inputLong) {
	if (-2147483648/*0x80000000*/ > inputLong || inputLong > +2147483647/*0x7FFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputLong)) {
		case 4:
			sprintf(outputHexString, "%08X", inputLong);
		break;
		case 8:
			sprintf(outputHexString, "%016X", inputLong);
		break;
	}
	return 0;
}
char unsignedLong_convertToHexString(unsigned char* outputHexString, unsigned long inputLong) {
		if (0 > inputLong || inputLong > 4294967295/*0xFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputLong)) {
	case 4:
		sprintf(outputHexString, "%08X", inputLong);
		break;
	case 8:
		sprintf(outputHexString, "%016X", inputLong);
		break;
	}
	return 0;
}
char long_convertToDecimalString(char* outputDecimalString, long inputLong) {
	if (-2147483648/*0x80000000*/ > inputLong || inputLong > +2147483647/*0x7FFFFFFF*/) {
		return -1;
	}
	//%li or %ld are equals
	switch (sizeof(inputLong)) {
		case 4:
			sprintf(outputDecimalString, "%ld", inputLong);//sprintf(outputDecimalString, "%10ld", inputLong);
		break;
		
		case 8:
			sprintf(outputDecimalString, "%ld", inputLong);//sprintf(outputDecimalString, "%20ld", inputLong);
		break;
	}
	return 0;
}
char unsignedLong_convertToDecimalString(unsigned char* outputDecimalString, unsigned long inputLong) {
	if (0 > inputLong || inputLong > 4294967295/*0xFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputLong)) {
		case 4:
			sprintf(outputDecimalString, "%lu", inputLong);//sprintf(outputDecimalString, "%10lu", inputLong);
		break;
		
		case 8:
			sprintf(outputDecimalString, "%lu", inputLong);//sprintf(outputDecimalString, "%20lu", inputLong);
		break;
	}
	return 0;
}
char long_convertToOctalString(char* outputOctalString, int inputLong) {
	if (-2147483648/*0x80000000*/ > inputLong || inputLong > +2147483647/*0x7FFFFFFF*/) {
		return -1;
	}
	//%i or %d are equals
	switch (sizeof(inputLong)) {
	case 4:
		sprintf(outputOctalString, "%lo", inputLong);//sprintf(outputOctalString, "%011o", inputLong);
		break;

	case 8:
		sprintf(outputOctalString, "%lo", inputLong);//sprintf(outputOctalString, "%022o", inputLong);
		break;
	}
	return 0;
}
char unsignedLong_convertToOctalString(unsigned char* outputOctalString, unsigned int inputUnsignedLong) {
	if (0 > inputUnsignedLong || inputUnsignedLong > 4294967295/*0xFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputUnsignedLong)) {
		case 4:
			sprintf(outputOctalString, "%lo", inputUnsignedLong);//sprintf(outputOctalString, "%011o", inputUnsignedLong);
		break;
		
		case 8:
			sprintf(outputOctalString, "%lo", inputUnsignedLong);//sprintf(outputOctalString, "%022o", inputUnsignedLong);
		break;
	}
	return 0;
}
//=====================================================================================================
char longLong_convertToHexString(char* outputHexString, long long inputLongLong) {
	if (-9223372036854775808/*0x8000000000000000*/ > inputLongLong || inputLongLong > +9223372036854775807/*0x7FFFFFFFFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputLongLong)) {
	case 8:
		sprintf(outputHexString, "%016llX", inputLongLong);
		break;
	case 10:
		sprintf(outputHexString, "%020llX", inputLongLong);
		break;
	}
	return 0;
}
char unsignedLongLong_convertToHexString(unsigned char* outputHexString, unsigned long long inputLongLong) {
		if (0 > inputLongLong || inputLongLong > 0xFFFFFFFFFFFFFFFF) {
		return -1;
	}
	switch (sizeof(inputLongLong)) {
		case 8:
			sprintf(outputHexString, "%X", inputLongLong);//sprintf(outputHexString, "%016llX", inputLongLong);
		break;
		case 10:
			sprintf(outputHexString, "%X", inputLongLong);//sprintf(outputHexString, "%020llX", inputLongLong);
		break;
	}
	return 0;
}
char longLong_convertToDecimalString(char* outputDecimalString, long long inputLongLong) {
	if (-9223372036854775808/*0x8000000000000000*/ > inputLongLong || inputLongLong > +9223372036854775807/*0x7FFFFFFFFFFFFFFF*/) {
		return -1;
	}
	//%lli or %lld are equals
	switch (sizeof(inputLongLong)) {
		case 8:
			sprintf(outputDecimalString, "%lld", inputLongLong);//sprintf(outputDecimalString, "%20lld", inputLongLong);
		break;
		
		case 10:
			sprintf(outputDecimalString, "%lld", inputLongLong);//sprintf(outputDecimalString, "%24lld", inputLongLong);
		break;
	}
	return 0;
}
char unsignedLongLong_convertToDecimalString(unsigned char* outputDecimalString, unsigned long long inputLongLong) {
	if (0 > inputLongLong || inputLongLong > 0xFFFFFFFFFFFFFFFF) {
		return -1;
	}
	switch (sizeof(inputLongLong)) {
		case 8:
			sprintf(outputDecimalString, "%llu", inputLongLong); //sprintf(outputDecimalString, "%20llu", inputLongLong);
		break;
		
		case 10:
			sprintf(outputDecimalString, "%llu", inputLongLong); //sprintf(outputDecimalString, "%24llu", inputLongLong);
		break;
	}
	return 0;
}
char longLong_convertToOctalString(char* outputOctalString, long long inputLongLong) {
	if (-9223372036854775808/*0x8000000000000000*/ > inputLongLong || inputLongLong > +9223372036854775807/*0x7FFFFFFFFFFFFFFF*/) {
		return -1;
	}
	//%i or %d are equals
	switch (sizeof(inputLongLong)) {
		case 8:
			sprintf(outputOctalString, "%llo", inputLongLong);//sprintf(outputOctalString, "%022llo", inputLongLong);
		break;
		
		case 10:
			sprintf(outputOctalString, "%llo", inputLongLong);//sprintf(outputOctalString, "%026llo", inputLongLong);
		break;
	}
	return 0;
}
char unsignedLongLong_convertToOctalString(unsigned char* outputOctalString, unsigned long long inputUnsignedLongLong) {
	if (0 > inputUnsignedLongLong || inputUnsignedLongLong > 0xFFFFFFFFFFFFFFFF) {
		return -1;
	}
	switch (sizeof(inputUnsignedLongLong)) {
		case 8:
			sprintf(outputOctalString, "%llo", inputUnsignedLongLong);//sprintf(outputOctalString, "%022llo", inputUnsignedLongLong);
		break;
		
		case 10:
			sprintf(outputOctalString, "%llo", inputUnsignedLongLong);//sprintf(outputOctalString, "%026llo", inputUnsignedLongLong);
		break;
	}
	return 0;
}
//=====================================================================================================
char float_convertToScientificString(char* outputHexString, float inputFloat) {
	if (1.1754943508e-38 > inputFloat || inputFloat > 3.4028234664e+38) {
		return -1;
	}
	switch (sizeof(inputFloat)) {
		case 4:
		//sprintf(outputHexString, "%14.7e", inputFloat);
		sprintf(outputHexString, "%e", inputFloat);
		break;
	}
	return 0;
}
char float_convertToDecimalString(char* outputDecimalString, float inputFloat) {
	if (1.1754943508e-38 > inputFloat || inputFloat > 3.4028234664e+38) {
		return -1;
	}
	switch (sizeof(inputFloat)) {
		case 4:
		//sprintf(outputDecimalString, "%14.7f", inputFloat);
		sprintf(outputDecimalString, "%f", inputFloat);
		break;
	}
	return 0;
}
char float_convertToHexString(char* outputDecimalString, float inputFloat) {
	if (1.1754943508e-38 > inputFloat || inputFloat > 3.4028234664e+38) {
		return -1;
	}
	switch (sizeof(inputFloat)) {
		case 4:
		//sprintf(outputDecimalString, "%14.7A", inputFloat);
		sprintf(outputDecimalString, "%A", inputFloat);//"%a" is lowwer case
		break;
	}
	return 0;
}
//=====================================================================================================
char double_convertToScientificString(char* outputScientificString, double inputDouble) {
	if (2.2250738585072014e-308 > inputDouble || inputDouble > 1.7976931348623158e+308) {
		return -1;
	}
	switch (sizeof(inputDouble)) {
		case 8:
		sprintf(outputScientificString, "%le", inputDouble);
		break;
	}
	return 0;
}
char double_convertToDecimalString(char* outputDecimalString, double inputDouble) {
	if (2.2250738585072014e-308 > inputDouble || inputDouble > 1.7976931348623158e+308) {
		return -1;
	}
	switch (sizeof(inputDouble)) {
		case 8:
		sprintf(outputDecimalString, "%lf", inputDouble);
		break;
	}
	return 0;
}
char double_convertToHexString(char* outputHexString, double inputDouble) {
	if (2.2250738585072014e-308 > inputDouble || inputDouble > 1.7976931348623158e+308) {
		return -1;
	}
	switch (sizeof(inputDouble)) {
		case 8:
		sprintf(outputHexString, "%lA", inputDouble);//"%la" is lowwer case
		break;
	}
	return 0;
}
//=====================================================================================================
char longDouble_convertToScientificString(char* outputHexString, long double inputLongDouble) {
	if (2.22507E-308 > inputLongDouble || inputLongDouble > 1.79769E+308) {
		return -1;
	}
	switch (sizeof(inputLongDouble)) {
		case 10:
		//sprintf(outputHexString, "%14.7Le", inputLongDouble);
		sprintf(outputHexString, "%Le", inputLongDouble);
		break;
		
		case 12:
		//sprintf(outputHexString, "%14.7Le", inputLongDouble);
		sprintf(outputHexString, "%Le", inputLongDouble);
		break;
		
		case 16:
		//sprintf(outputHexString, "%14.7Le", inputLongDouble);
		sprintf(outputHexString, "%Le", inputLongDouble);
		break;
	}
	return 0;
}
char longDouble_convertToDecimalString(char* outputDecimalString, long double inputLongDouble) {
	if (2.22507E-308 > inputLongDouble || inputLongDouble > 1.79769E+308) {
		return -1;
	}
	switch (sizeof(inputLongDouble)) {
		case 10:
		//sprintf(outputDecimalString, "%14.7Lf", inputLongDouble);
		sprintf(outputDecimalString, "%Lf", inputLongDouble);
		break;
		
		case 12:
		//sprintf(outputDecimalString, "%14.7Lf", inputLongDouble);
		sprintf(outputDecimalString, "%Lf", inputLongDouble);
		break;
		
		case 16:
		//sprintf(outputDecimalString, "%14.7Lf", inputLongDouble);
		sprintf(outputDecimalString, "%Lf", inputLongDouble);
		break;
	}
	return 0;
}
char longDouble_convertToHexString(char* outputDecimalString, long double inputLongDouble) {
	if (2.22507E-308 > inputLongDouble || inputLongDouble > 1.79769E+308) {
		return -1;
	}
	switch (sizeof(inputLongDouble)) {
		case 10:
		//sprintf(outputDecimalString, "%14.7LA", inputLongDouble);//"%La" is lowwer case
		sprintf(outputDecimalString, "%LA", inputLongDouble);//"%La" is lowwer case
		break;
		
		case 12:
		//sprintf(outputDecimalString, "%14.7LA", inputLongDouble);//"%La" is lowwer case
		sprintf(outputDecimalString, "%LA", inputLongDouble);//"%La" is lowwer case
		break;
		
		case 16:
		//sprintf(outputDecimalString, "%14.7LA", inputLongDouble);//"%La" is lowwer case
		sprintf(outputDecimalString, "%LA", inputLongDouble);//"%La" is lowwer case
		break;
	}
	return 0;
}
//====================================================================================================================
void unsignedChar_setBitNumberTo1(unsigned char *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned char) * 8)) {
		*thisVariable |= 1UL << bitNumber;
	}
}
void unsignedChar_setBitNumberTo0(unsigned char *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned char) * 8)) {
		*thisVariable &= ~(1UL << bitNumber);
	}
}
void unsignedChar_inverseBit(unsigned char *thisVariable, int bitNumber) {
	if (0 <= bitNumber || bitNumber <= sizeof(unsigned char) * 8) {
		*thisVariable ^= 1UL << bitNumber;
	}
}
int unsignedChar_getBitNumber(unsigned char *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned char) * 8)) {
		int bitStatus = (*thisVariable >> bitNumber) & 1UL;
		return bitStatus;
	}
	return -1;
}
//===========================================================================================
void unsignedShort_setBitNumberTo1(unsigned short *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned short) * 8)) {
		*thisVariable |= 1UL << bitNumber;
	}
}
void unsignedShort_setBitNumberTo0(unsigned short *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned short) * 8)) {
		*thisVariable &= ~(1UL << bitNumber);
	}
}
void unsignedShort_inverseBit(unsigned short *thisVariable, int bitNumber) {
	if (0 <= bitNumber || bitNumber <= sizeof(unsigned short) * 8) {
		*thisVariable ^= 1UL << bitNumber;
	}
}
int unsignedShort_getBitNumber(unsigned short *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned short) * 8)) {
		int bitStatus = (*thisVariable >> bitNumber) & 1UL;
		return bitStatus;
	}
	return -1;
}
//==========================================================================================
void unsignedInt_setBitNumberTo1(unsigned int *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned int) * 8)) {
		*thisVariable |= 1UL << bitNumber;
	}
}
void unsignedInt_setBitNumberTo0(unsigned int *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned int) * 8)) {
		*thisVariable &= ~(1UL << bitNumber);
	}
}
void unsignedInt_inverseBit(unsigned int *thisVariable, int bitNumber) {
	if (0 <= bitNumber || bitNumber <= sizeof(unsigned int) * 8) {
		*thisVariable ^= 1UL << bitNumber;
	}
}
int unsignedInt_getBitNumber(unsigned int *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned int) * 8)) {
		int bitStatus = (*thisVariable >> bitNumber) & 1UL;
		return bitStatus;
	}
	return -1;
}
//====================================================================================================================
void unsignedLong_setBitNumberTo1(unsigned long *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned long) * 8)) {
		switch (sizeof(unsigned long)) {
			case 4:
			*thisVariable |= 1UL << bitNumber;
			break;

			case 8:
			*thisVariable |= 1ULL << bitNumber;
			break;
		}
	}
}
void unsignedLong_setBitNumberTo0(unsigned long *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned long) * 8)) {
		switch (sizeof(unsigned long)) {
			case 4:
			*thisVariable &= ~(1UL << bitNumber);
			break;

			case 8:
			*thisVariable &= ~(1ULL << bitNumber);
			break;
		}
	}
}
void unsignedLong_inverseBit(unsigned long *thisVariable, int bitNumber) {
	if (0 <= bitNumber || bitNumber <= sizeof(unsigned long) * 8) {
		switch (sizeof(unsigned long)) {
			case 4:
			*thisVariable ^= 1UL << bitNumber;
			break;

			case 8:
			*thisVariable ^= 1ULL << bitNumber;
			break;
		}		
	}
}
int unsignedLong_getBitNumber(unsigned long *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned long) * 8)) {
		int bitStatus;
		switch (sizeof(unsigned long)) {
			case 4:
			bitStatus = (*thisVariable >> bitNumber) & 1UL;
			break;

			case 8:
			bitStatus = (*thisVariable >> bitNumber) & 1ULL;
			break;
		}
		return bitStatus;
	}
	return -1;
}
//=====================================================================================================================
void unsignedLongLong_setBitNumberTo1(unsigned long long *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned long long) * 8)) {
		*thisVariable |= 1ULL << bitNumber;
	}
}
void unsignedLongLong_setBitNumberTo0(unsigned long long *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned long long) * 8)) {
		*thisVariable &= ~(1ULL << bitNumber);
	}
}
void unsignedLongLong_inverseBit(unsigned long long *thisVariable, int bitNumber) {
	if (0 <= bitNumber || bitNumber <= sizeof(unsigned long long) * 8) {
		*thisVariable ^= 1ULL << bitNumber;
	}
}
int unsignedLongLong_getBitNumber(unsigned long long *thisVariable, int bitNumber) {
	if (0 < bitNumber || bitNumber < (sizeof(unsigned long long) * 8)) {
		int bitStatus = (*thisVariable >> bitNumber) & 1ULL;
		return bitStatus;
	}
	return -1;
}
//====================================================================================================================
int unsignedChar_getNumberOfByteOfValue(unsigned char input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int char_getNumberOfByteOfValue(char input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int unsignedShort_getNumberOfByteOfValue(unsigned short input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int short_getNumberOfByteOfValue(short input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int unsignedInt_getNumberOfByteOfValue(unsigned int input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int int_getNumberOfByteOfValue(int input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int unsignedLong_getNumberOfByteOfValue(unsigned long input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int long_getNumberOfByteOfValue(long input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int unsignedLongLong_getNumberOfByteOfValue(unsigned long long input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int longLong_getNumberOfByteOfValue(long long input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
//====================================================================================================================

//void unsignedCharArray_writeAsHexadecimal(FILE *fileStream, unsigned char inputCharArray[], int inputCharArrayLength) {
//	for (int i = 0; i < inputCharArrayLength; ++i) {
//		fprintf(fileStream, "0x%02hhX ", inputCharArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void charArray_writeAsHexadecimal(FILE *fileStream, char inputCharArray[], int inputCharArrayLength) {
//	for (int i = 0; i < inputCharArrayLength; ++i) {
//		fprintf(fileStream, "0x%02hhX ", inputCharArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void unsignedShortArray_writeAsHexadecimal(FILE* fileStream, unsigned short inputShortArray[], int inputShortArrayLength) {
//	for (int i = 0; i < inputShortArrayLength; ++i) {
//		fprintf(fileStream, "0x%04hX ", inputShortArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void shortArray_writeAsHexadecimal(FILE *fileStream, short inputShortArray[], int inputShortArrayLength) {
//	for (int i = 0; i < inputShortArrayLength; ++i) {
//		fprintf(fileStream, "0x%04hX ", inputShortArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void unsignedIntArray_writeAsHexadecimal(FILE* fileStream, unsigned int inputIntArray[], int inputIntArrayLength) {
//	for (int i = 0; i < inputIntArrayLength; ++i) {
//		fprintf(fileStream, "0x%08X ", inputIntArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void intArray_writeAsHexadecimal(FILE *fileStream, int inputIntArray[], int inputIntArrayLength) {
//	for (int i = 0; i < inputIntArrayLength; ++i) {
//		fprintf(fileStream, "0x%08X ", inputIntArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void unsignedLongLongArray_writeAsHexadecimal(FILE* fileStream, unsigned long long inputLongLongArray[], int inputLongLongArrayLength) {
//	for (int i = 0; i < inputLongLongArrayLength; ++i) {
//		fprintf(fileStream, "0x%016llX ", inputLongLongArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void longLongArray_writeAsHexadecimal(FILE *fileStream, long long inputLongLongArray[], int inputLongLongArrayLength) {
//	for (int i = 0; i < inputLongLongArrayLength; ++i) {
//		fprintf(fileStream, "0x%016llX ", inputLongLongArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void floatArray_writeAsHexadecimal(FILE *fileStream, float inputFloatArray[], int inputFloatArrayLength) {
//	for (int i = 0; i < inputFloatArrayLength; ++i) {
//		fprintf(fileStream, "%f ", inputFloatArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void doubleArray_writeAsHexadecimal(FILE *fileStream, double inputDoubleArray[], int inputDoubleArrayLength) {
//	for (int i = 0; i < inputDoubleArrayLength; ++i) {
//		fprintf(fileStream, "%lf ", inputDoubleArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}
//void longDoubleArray_writeAsHexadecimal(FILE *fileStream, long double inputLongDoubleArray[], int inputLongDoubleArrayLength) {
//	for (int i = 0; i < inputLongDoubleArrayLength; ++i) {
//		fprintf(fileStream, "%Lf ", inputLongDoubleArray[i]);
//	}
//	fprintf(fileStream, "\n");
//}

//=====================================================================================================================
long long charArray_findFirstIndexOfElement(char inputArray[], long long inputArrayLength, char element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long charArray_findLastIndexOfElement(char inputArray[], long long inputArrayLength, char element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long unsignedCharArray_findFirstIndexOfElement(unsigned char inputArray[], long long inputArrayLength, unsigned char element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long unsignedCharArray_findLastIndexOfElement(unsigned char inputArray[], long long inputArrayLength, unsigned char element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long shortArray_findFirstIndexOfElement(short inputArray[], long long inputArrayLength, short element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long shortArray_findLastIndexOfElement(short inputArray[], long long inputArrayLength, short element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long unsignedShortArray_findFirstIndexOfElement(unsigned short inputArray[], long long inputArrayLength, unsigned short element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long unsignedShortArray_findLastIndexOfElement(unsigned short inputArray[], long long inputArrayLength, unsigned short element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long intArray_findFirstIndexOfElement(int inputArray[], long long inputArrayLength, int element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long intArray_findLastIndexOfElement(int inputArray[], long long inputArrayLength, int element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long unsignedIntArray_findFirstIndexOfElement(unsigned int inputArray[], long long inputArrayLength, unsigned int element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long unsignedIntArray_findLastIndexOfElement(unsigned int inputArray[], long long inputArrayLength, unsigned int element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long longLongArray_findFirstIndexOfElement(long long inputArray[], long long inputArrayLength, long long element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long longLongArray_findLastIndexOfElement(long long inputArray[], long long inputArrayLength, long long element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long unsignedLongLongArray_findFirstIndexOfElement(unsigned long long inputArray[], long long inputArrayLength, unsigned long long element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long unsignedLongLongArray_findLastIndexOfElement(unsigned long long inputArray[], long long inputArrayLength, unsigned long long element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long floatArray_findFirstIndexOfElement(float inputArray[], long long inputArrayLength, float element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long floatArray_findLastIndexOfElement(float inputArray[], long long inputArrayLength, float element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long doubleArray_findFirstIndexOfElement(double inputArray[], long long inputArrayLength, double element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long doubleArray_findLastIndexOfElement(double inputArray[], long long inputArrayLength, double element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
long long longDoubleArray_findFirstIndexOfElement(long double inputArray[], long long inputArrayLength, long double element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement++;
    }
    return -1;
}
long long longDoubleArray_findLastIndexOfElement(long double inputArray[], long long inputArrayLength, long double element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;            
        }
        indexOfElement--;
    }
    return -1;
}
//============================================================================================
long long charArray_insertElementAtIndexOf(char inputArray[], long long inputArrayLength, long long index, char element) {
	if (index >= 0 && index < inputArrayLength) {
		//for (int i = inputArrayLength - 1; i >= index; i--) {
		//	inputArray[i] = inputArray[i - 1];
		//}
		//inputArray[index] = element;
		memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		inputArray[index] = element;
		return 0;
	}
	else {
		return -1;
	}
}
long long unsignedCharArray_insertElementAtIndexOf(unsigned char inputArray[], long long inputArrayLength, long long index, unsigned char element) {
	if (index >= 0 && index < inputArrayLength) {
		//for (int i = inputArrayLength - 1; i >= index; i--) {
		//	inputArray[i] = inputArray[i - 1];
		//}
		//inputArray[index] = element;
		memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		inputArray[index] = element;
		return 0;
	}
	else {
		return -1;
	}
}
long long shortArray_insertElementAtIndexOf(short inputArray[], long long inputArrayLength, long long index, short element) {
    if (index >= 0 && index < inputArrayLength) {
		//for (int i = inputArrayLength - 1; i >= index; i--) {
		//	inputArray[i] = inputArray[i - 1];
		//}
		//inputArray[index] = element;
		memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
long long unsignedShortArray_insertElementAtIndexOf(unsigned short inputArray[], long long inputArrayLength, long long index, unsigned short element) {
    if (index >= 0 && index < inputArrayLength) {
		//for (int i = inputArrayLength - 1; i >= index; i--) {
		//	inputArray[i] = inputArray[i - 1];
		//}
		//inputArray[index] = element;
		memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
long long intArray_insertElementAtIndexOf(int inputArray[], long long inputArrayLength, long long index, int element) {
    if (index >= 0 && index < inputArrayLength) {
		//for (int i = inputArrayLength - 1; i >= index; i--) {
		//	inputArray[i] = inputArray[i - 1];
		//}
		//inputArray[index] = element;
		memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
long long unsignedIntArray_insertElementAtIndexOf(unsigned int inputArray[], long long inputArrayLength, long long index, unsigned int element) {
    if (index >= 0 && index < inputArrayLength) {
		//for (int i = inputArrayLength - 1; i >= index; i--) {
		//	inputArray[i] = inputArray[i - 1];
		//}
		//inputArray[index] = element;
		memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
long long longLongArray_insertElementAtIndexOf(long long inputArray[], long long inputArrayLength, long long index, long long element) {
    if (index >= 0 && index < inputArrayLength) {
		//for (int i = inputArrayLength - 1; i >= index; i--) {
		//	inputArray[i] = inputArray[i - 1];
		//}
		//inputArray[index] = element;
		memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
long long unsignedLongLongArray_insertElementAtIndexOf(unsigned long long inputArray[], long long inputArrayLength, long long index, unsigned long long element) {
    if (index >= 0 && index < inputArrayLength) {
		memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
long long floatArray_insertElementAtIndexOf(float inputArray[], long long inputArrayLength, long long index, float element) {
	int i;
    if (index >= 0 && index < inputArrayLength) {
		for (i = inputArrayLength - 1; i >= index; i--) {
			inputArray[i] = inputArray[i - 1];
		}
		inputArray[index] = element;
		//memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		//inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
long long doubleArray_insertElementAtIndexOf(double inputArray[], long long inputArrayLength, long long index, double element) {
	int i;
	if (index >= 0 && index < inputArrayLength) {
		for ( i = inputArrayLength - 1; i >= index; i--) {
			inputArray[i] = inputArray[i - 1];
		}
		inputArray[index] = element;
		//memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		//inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
long long longDoubleArray_insertElementAtIndexOf(long double inputArray[], long long inputArrayLength, long long index, long double element) {
	int i;
	if (index >= 0 && index < inputArrayLength) {
		for ( i = inputArrayLength - 1; i >= index; i--) {
			inputArray[i] = inputArray[i - 1];
		}
		inputArray[index] = element;
		//memmove(inputArray + index + 1, inputArray + index, inputArrayLength - 1 - index);
		//inputArray[index] = element;
        return 0;
    } else {
        return -1;
    }    
}
//==========================================================================================
long long charArray_deleteIndex(char inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long unsignedCharArray_deleteIndex(unsigned char inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long shortArray_deleteIndex(short inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long unsignedShortArray_deleteIndex(unsigned short inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long intArray_deleteIndex(int inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long unsignedIntArray_deleteIndex(unsigned int inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long longLongArray_deleteIndex(long long inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long unsignedLongLongArray_deleteIndex(unsigned long long inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long floatArray_deleteIndex(float inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long doubleArray_deleteIndex(double inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
long long longDoubleArray_deleteIndex(long double inputArray[], long long inputArrayLength, long long index) {
	long long i;
	if (index >= 0 && index < inputArrayLength) {
		//Copy next element value to current element
		for (i = index; i < inputArrayLength - 1; ++i) {
			inputArray[i] = inputArray[i + 1];
		}
		memset(&inputArray[i], 0, sizeof(inputArray[i]));
		return 0;
	} else {
		return -1;
	}
}
//====================================================================================================================
int unsignedCharArray_convertByteArrayToBitArray(unsigned char outputBitArray[], int outputBitArrayLength, unsigned char inputByteArray[], int inputByteArrayLength) {
	if (outputBitArray == NULL) {
		return -1;
	}
	if (outputBitArrayLength == 0) {
		return -2;
	}
	if (inputByteArray == NULL) {
		return -3;
	}
	if (inputByteArrayLength == 0) {
		return -4;
	}
	if (outputBitArrayLength < (inputByteArrayLength * 8)) {
		return -5;
	}
	else {
		int i;
		int	j;
		unsigned char temporary[1000][8] = { 0 };
		//----------------------------------------------------------------------------------------------------------------------------------------
		for (j = 0; j < inputByteArrayLength; j++) {
			for (i = 0; i < 8; i++) {
				if ((inputByteArray[j] & (1 << i)) != 0) {
					temporary[j][7 - i] = (unsigned char)1;
				}
				else {
					temporary[j][7 - i] = (unsigned char)0;
				}
			}
		}
		//----------------------------------------------------------------------------------------------------------------------------------------		
		for (j = 0; j < inputByteArrayLength; j++) {
			for (i = 0; i < 8; i++) {
				outputBitArray[8 * j + i] = temporary[j][i];
			}
		}
		//----------------------------------------------------------------------------------------------------------------------------------------
		return (8 * j);
		//----------------------------------------------------------------------------------------------------------------------------------------
	}
}
int unsignedCharArray_convertBitArrayToByteArray(unsigned char outputByteArray[], int outputByteArrayLength, unsigned char inputBitArray[], int inputBitArrayLength) {
	if (outputByteArray == NULL) {
		return -1;
	}
	if (outputByteArrayLength == 0) {
		return -2;
	}
	if (inputBitArray == NULL) {
		return -3;
	}
	if (inputBitArrayLength == 0) {
		return -4;
	}
	if (outputByteArrayLength < (inputBitArrayLength / 8)) {
		return -5;
	}
	else {

		int i;
		unsigned char num;
		unsigned char temporary[8];
		for (i = 0; i < (inputBitArrayLength / 8); i++) {
			memcpy(temporary, &inputBitArray[8 * i], 8);
			num = unsignedChar_convertBitArrayToUnsignedChar(temporary, 8);
			outputByteArray[i] = (num);
		}

		return inputBitArrayLength / 8;
	}
}
//====================================================================================================================
void unsignedCharArray_convertToUnsignedShortArray(unsigned char thisArray[], int thisArrayLength, unsigned short outputArray[], int outputArrayLength) {
	int i;
	for (i = 0; i < outputArrayLength; i++) {
		outputArray[i] = unsignedCharArray_getUnsignedShortFromIndex(thisArray, thisArrayLength, i * sizeof(outputArray[0]));
	}
}
void unsignedCharArray_convertToUnsignedIntArray(unsigned char thisArray[], int thisArrayLength, unsigned int outputArray[], int outputArrayLength) {
	int i;
	for ( i = 0; i < outputArrayLength; i++) {
		outputArray[i] = unsignedCharArray_getUnsignedIntFromIndex(thisArray, thisArrayLength, i * sizeof(outputArray[0]));
	}
}
void unsignedCharArray_convertToUnsignedLongLongArray(unsigned char thisArray[], int thisArrayLength, unsigned long long outputArray[], int outputArrayLength) {
	int i;
	for ( i = 0; i < outputArrayLength; i++) {
		outputArray[i] = unsignedCharArray_getUnsignedLongLongFromIndex(thisArray, thisArrayLength, i * sizeof(outputArray[0]));
	}
}
//====================================================================================================================
unsigned short unsignedCharArray_getUnsignedShortFromIndex(unsigned char thisArray[], int thisArrayLength, int index) {
	if (thisArray == NULL) {
		return NULL;
	}
	if (thisArrayLength == 0) {
		return NULL;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(unsigned short)) {
		return (unsigned short)(
			(((unsigned short)(*(thisArray + index + 1))) << 0)
			+
			(((unsigned short)(*(thisArray + index + 0))) << 8)
			);
	}
	return NULL;
}
unsigned int unsignedCharArray_getUnsignedIntFromIndex(unsigned char thisArray[], int thisArrayLength, int index) {
	if (thisArray == NULL) {
		return NULL;
	}
	if (thisArrayLength == 0) {
		return NULL;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(unsigned int)) {
		return (unsigned int)(
			(((unsigned int)(*(thisArray + index + 3))) << 0)
			+
			(((unsigned int)(*(thisArray + index + 2))) << 8)
			+
			(((unsigned int)(*(thisArray + index + 1))) << 16)
			+
			(((unsigned int)(*(thisArray + index + 0))) << 24)
			);
	}
	return NULL;
}
unsigned long long unsignedCharArray_getUnsignedLongLongFromIndex(unsigned char thisArray[], int thisArrayLength, int index) {
	if (thisArray == NULL) {
		return NULL;
	}
	if (thisArrayLength == 0) {
		return NULL;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(unsigned long long)) {
		return (unsigned long long)
			(
				(((unsigned long long)(*(thisArray + index + 7))) << 0)
				+
				(((unsigned long long)(*(thisArray + index + 6))) << 8)
				+
				(((unsigned long long)(*(thisArray + index + 5))) << 16)
				+
				(((unsigned long long)(*(thisArray + index + 4))) << 24)
				+
				(((unsigned long long)(*(thisArray + index + 3))) << 32)
				+
				(((unsigned long long)(*(thisArray + index + 2))) << 40)
				+
				(((unsigned long long)(*(thisArray + index + 1))) << 48)
				+
				(((unsigned long long)(*(thisArray + index + 0))) << 56)
				);
	}
	return NULL;
}
void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 8;
		(*(thisArray + index + 1)) = input >> 0;
	}
	return;
}
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 24;
		(*(thisArray + index + 1)) = input >> 16;
		(*(thisArray + index + 2)) = input >> 8;
		(*(thisArray + index + 3)) = input >> 0;
	}
	return;
}
void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned long long input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 56;
		(*(thisArray + index + 1)) = input >> 48;
		(*(thisArray + index + 2)) = input >> 40;
		(*(thisArray + index + 3)) = input >> 32;
		(*(thisArray + index + 4)) = input >> 24;
		(*(thisArray + index + 5)) = input >> 16;
		(*(thisArray + index + 6)) = input >> 8;
		(*(thisArray + index + 7)) = input >> 0;

	}
	return;
}
short charArray_getShortFromIndex(char thisArray[], int thisArrayLength, int index) {
	if (thisArray == NULL) {
		return NULL;
	}
	if (thisArrayLength == 0) {
		return NULL;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(short)) {
		return (short)(
			(((short)(*(thisArray + index + 1))) << 0)
			+
			(((short)(*(thisArray + index + 0))) << 8)
			);
	}
	return NULL;
}
int charArray_getIntFromIndex(char thisArray[], int thisArrayLength, int index) {
	if (thisArray == NULL) {
		return NULL;
	}
	if (thisArrayLength == 0) {
		return NULL;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(int)) {
		return (int)(
			(((int)(*(thisArray + index + 3))) << 0)
			+
			(((int)(*(thisArray + index + 2))) << 8)
			+
			(((int)(*(thisArray + index + 1))) << 16)
			+
			(((int)(*(thisArray + index + 0))) << 24)
			);
	}
	return NULL;
}
long long charArray_getLongLongFromIndex(char thisArray[], int thisArrayLength, int index) {
	if (thisArray == NULL) {
		return NULL;
	}
	if (thisArrayLength == 0) {
		return NULL;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(long long)) {
		return (long long)
			(
				(((long long)(*(thisArray + index + 7))) << 0)
				+
				(((long long)(*(thisArray + index + 6))) << 8)
				+
				(((long long)(*(thisArray + index + 5))) << 16)
				+
				(((long long)(*(thisArray + index + 4))) << 24)
				+
				(((long long)(*(thisArray + index + 3))) << 32)
				+
				(((long long)(*(thisArray + index + 2))) << 40)
				+
				(((long long)(*(thisArray + index + 1))) << 48)
				+
				(((long long)(*(thisArray + index + 0))) << 56)
				);
	}
	return NULL;
}
void charArray_setShortAtIndex(char thisArray[], int thisArrayLength, int index, short input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 8;
		(*(thisArray + index + 1)) = input >> 0;
	}
	return;
}
void charArray_setIntAtIndex(char thisArray[], int thisArrayLength, int index, int input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 24;
		(*(thisArray + index + 1)) = input >> 16;
		(*(thisArray + index + 2)) = input >> 8;
		(*(thisArray + index + 3)) = input >> 0;
	}
	return;
}
void charArray_setLongLongAtIndex(char thisArray[], int thisArrayLength, int index, long long input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 56;
		(*(thisArray + index + 1)) = input >> 48;
		(*(thisArray + index + 2)) = input >> 40;
		(*(thisArray + index + 3)) = input >> 32;
		(*(thisArray + index + 4)) = input >> 24;
		(*(thisArray + index + 5)) = input >> 16;
		(*(thisArray + index + 6)) = input >> 8;
		(*(thisArray + index + 7)) = input >> 0;

	}
	return;
}
//====================================================================================================================
long long charArray_getElementIndexBySearchBinary(char inputSortedArray[], long long inputSortedArrayLength, char element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long unsignedCharArray_getElementIndexBySearchBinary(unsigned char inputSortedArray[], long long inputSortedArrayLength, unsigned char element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long shortArray_getElementIndexBySearchBinary(short inputSortedArray[], long long inputSortedArrayLength, short element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long unsignedShortArray_getElementIndexBySearchBinary(unsigned short inputSortedArray[], long long inputSortedArrayLength, unsigned short element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long intArray_getElementIndexBySearchBinary(int inputSortedArray[], long long inputSortedArrayLength, int element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long unsignedIntArray_getElementIndexBySearchBinary(unsigned int inputSortedArray[], long long inputSortedArrayLength, unsigned int element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long longLongArray_getElementIndexBySearchBinary(long long inputSortedArray[], long long inputSortedArrayLength, long long element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long unsignedLongLongArray_getElementIndexBySearchBinary(unsigned long long inputSortedArray[], long long inputSortedArrayLength, unsigned long long element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long floatArray_getElementIndexBySearchBinary(float inputSortedArray[], long long inputSortedArrayLength, float element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long doubleArray_getElementIndexBySearchBinary(double inputSortedArray[], long long inputSortedArrayLength, double element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long longDoubleArray_getElementIndexBySearchBinary(long double inputSortedArray[], long long inputSortedArrayLength, long double element) {
	long long lowerBound = 0;
	long long upperBound = inputSortedArrayLength -1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
    	//printf("Comparison %d\n" , (comparisons +1) );
    	//printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
    	//printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
    	comparisons++;

    	// compute the mid point
    	// midPoint = (lowerBound + upperBound) / 2;
    	midPoint = lowerBound + (upperBound - lowerBound) / 2;

    	// element found
    	if (inputSortedArray[midPoint] == element) {
    		index = midPoint;
    		break;
    	} else {
    		// if element is larger
    		if (inputSortedArray[midPoint] < element) {
    			// element is in upper half
    			lowerBound = midPoint + 1;
    		} else {// element is smaller 
    			// element is in lower half
    			upperBound = midPoint -1;
    		}
    	}
    }
    //printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
//========================================================================================
void charArray_sortByBubble(char inputArray[], long long inputArrayLength) {
	char temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void unsignedCharArray_sortByBubble(unsigned char inputArray[], long long inputArrayLength) {
	unsigned char temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void shortArray_sortByBubble(short inputArray[], long long inputArrayLength) {
	short temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void unsignedShortArray_sortByBubble(unsigned short inputArray[], long long inputArrayLength) {
	unsigned short temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void intArray_sortByBubble(int inputArray[], long long inputArrayLength) {
	int temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void unsignedIntArray_sortByBubble(unsigned int inputArray[], long long inputArrayLength) {
	unsigned int temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void longLongArray_sortByBubble(long long inputArray[], long long inputArrayLength) {
	long long temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void unsignedLongLongArray_sortByBubble(unsigned long long inputArray[], long long inputArrayLength) {
	unsigned long long temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void floatArray_sortByBubble(float inputArray[], long long inputArrayLength) {
	float temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void doubleArray_sortByBubble(double inputArray[], long long inputArrayLength) {
	double temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
void longDoubleArray_sortByBubble(long double inputArray[], long long inputArrayLength) {
	long double temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for(i = 0; i < inputArrayLength - 1; i++) {
    	swapped = 0;

    	// loop through elements falling ahead
    	for (j = 0; j < inputArrayLength - 1 - i; j++) {
    		//printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);


    		// check if next number is lesser than current no
    		//   swap the elements.
    		//  (Bubble up the highest number)

    		if (inputArray[j] > inputArray[j + 1]) {
    			temp = inputArray[j];
    			inputArray[j] = inputArray[j + 1];
    			inputArray[j + 1] = temp;

    			swapped = 1;
    			//printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
    		} else {
    			//printf(" => not swapped\n");
    		}
    	}

    	// if no number was swapped that means
    	//   array is sorted now, break the loop.
    	if (!swapped) {
    		break;
    	}
    	//printf("Iteration %d#: ",(i+1));    	
    }
}
//========================================================================================
int unsignedCharArray_writeUnsignedShortValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned short inputValue, int index) {
	if (index < 0 || index >(thisArrayLength) - sizeof(inputValue)) {
		return -1;
	}
	if (thisArray == NULL) {
		return -1;
	}
	*(thisArray + index + 0) = (unsigned char)(inputValue >> 8);
	*(thisArray + index + 1) = (unsigned char)(inputValue & 0x00ff);
	return 0;
}
int unsignedCharArray_writeUnsignedIntValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned int inputValue, int index) {
	if (index < 0 || index > thisArrayLength - sizeof(inputValue)) {
		return -1;
	}
	if (thisArray == NULL) {
		return -1;
	}
	*(thisArray + index + 0) = (unsigned char)(inputValue >> 24);
	*(thisArray + index + 1) = (unsigned char)(inputValue >> 16);
	*(thisArray + index + 2) = (unsigned char)(inputValue >> 8);
	*(thisArray + index + 3) = (unsigned char)(inputValue & 0x000000ff);
	return 0;
}
int unsignedCharArray_writeUnsignedLongLongValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned long long inputValue, int index) {
	if (index < 0 || index > thisArrayLength - sizeof(inputValue)) {
		return -1;
	}
	if (thisArray == NULL) {
		return -1;
	}
	*(thisArray + index + 0) = (unsigned char)(inputValue >> 56);
	*(thisArray + index + 1) = (unsigned char)(inputValue >> 48);
	*(thisArray + index + 2) = (unsigned char)(inputValue >> 40);
	*(thisArray + index + 3) = (unsigned char)(inputValue >> 32);
	*(thisArray + index + 4) = (unsigned char)(inputValue >> 24);
	*(thisArray + index + 5) = (unsigned char)(inputValue >> 16);
	*(thisArray + index + 6) = (unsigned char)(inputValue >> 8);
	*(thisArray + index + 7) = (unsigned char)(inputValue & 0x00000000000000ff);
	return 0;
}
//====================================================================================================================
unsigned char* unsignedCharArray_new(int length) {
	unsigned char* unsignedCharArray = (unsigned char*)datatype_buf_pool_malloc(length * sizeof(unsigned char));
	if (unsignedCharArray == NULL) {
		return NULL;
	}
	memset(unsignedCharArray, NULL, length * sizeof(unsigned char));
	return unsignedCharArray;
}
unsigned short* unsignedShortArray_new(int length) {
	unsigned short* unsignedShortArray = (unsigned short*)datatype_buf_pool_malloc(length * sizeof(unsigned short));
	if (unsignedShortArray == NULL) {
		return NULL;
	}
	memset(unsignedShortArray, NULL, length * sizeof(unsigned short));
	return unsignedShortArray;
}
unsigned int* unsignedIntArray_new(int length) {
	unsigned int* unsignedIntArray = (unsigned int*)datatype_buf_pool_malloc(length * sizeof(unsigned int));
	if (unsignedIntArray == NULL) {
		return NULL;
	}
	memset(unsignedIntArray, NULL, length * sizeof(unsigned int));
	return unsignedIntArray;
}
unsigned long long* unsignedLongLongArray_new(int length) {
	unsigned long long* unsignedLongLongArray = (unsigned long long*)datatype_buf_pool_malloc(length * sizeof(unsigned long long));
	if (unsignedLongLongArray == NULL) {
		return NULL;
	}
	memset(unsignedLongLongArray, NULL, length * sizeof(unsigned long long));
	return unsignedLongLongArray;
}


void unsignedCharArray_delete(unsigned char* thisArray) {
	
	datatype_buf_pool_free_ptr(thisArray);
}
void unsignedShortArray_delete(unsigned short* thisArray) {
	datatype_buf_pool_free_ptr(thisArray);
}
void unsignedIntArray_delete(unsigned int* thisArray) {
	datatype_buf_pool_free_ptr(thisArray);
}
void unsignedLongLongArray_delete(unsigned long long* thisArray) {
	datatype_buf_pool_free_ptr(thisArray);
}
//==================================================================================================
unsigned int char_getNumberOfDigitsOfValue(char input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}
unsigned int unsignedChar_getNumberOfDigitsOfValue(unsigned char input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}

unsigned int short_getNumberOfDigitsOfValue(short input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}

unsigned int int_getNumberOfDigitsOfValue(int input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}
unsigned int unsignedInt_getNumberOfDigitsOfValue(unsigned int input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}

unsigned int long_getNumberOfDigitsOfValue(long input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}
unsigned int unsignedLong_getNumberOfDigitsOfValue(unsigned long input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}

unsigned int longLong_getNumberOfDigitsOfValue(long long input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}
unsigned int unsignedLongLong_getNumberOfDigitsOfValue(unsigned long long input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}
//==================================================================================================
unsigned long long unsignedLongLong_changeEndianness(unsigned long long input) {
	unsigned long long result = 0;// 0ULL;
	result |= (unsigned long long)((input & 0x00000000000000FF) << 56);//56ull
	result |= (unsigned long long)((input & 0x000000000000FF00) << 40);//40ull
	result |= (unsigned long long)((input & 0x0000000000FF0000) << 24);//24ull
	result |= (unsigned long long)((input & 0x00000000FF000000) << 8);//8ull
	result |= (unsigned long long)((input & 0x000000FF00000000) >> 8);//8ull
	result |= (unsigned long long)((input & 0x0000FF0000000000) >> 24);//24ull
	result |= (unsigned long long)((input & 0x00FF000000000000) >> 40);//40ull
	result |= (unsigned long long)((input & 0xFF00000000000000) >> 56);//56ull
	return result;
}
unsigned int unsignedInt_changeEndianness(unsigned int input) {
	unsigned int result = 0;// 0UL;
	result |= (unsigned int)((input & 0x000000ff) << 24);//24u
	result |= (unsigned int)((input & 0x0000ff00) << 8);//8u
	result |= (unsigned int)((input & 0x00ff0000) >> 8);//8u
	result |= (unsigned int)((input & 0xff000000) >> 24);//24u
	return result;
}
unsigned short unsignedshort_changeEndianness(unsigned short input) {
	unsigned int result = 0;
	result |= (unsigned short)((input & 0x00ff) << 8);//8u
	result |= (unsigned short)((input & 0xff00) >> 8);//8u
	return result;
}
//==================================================================================================
char* string_substringFromIndexToLength(char* outputString, const char* inputString, int startIndex, int length) {
	int currentIndex = 0;
	while (currentIndex < length) {
		*(outputString + currentIndex) = *(inputString + startIndex + currentIndex);
		currentIndex++;
	}
	outputString[currentIndex] = '\0';
	return outputString;
}
char* string_subStringFromIndex(char* outputString, const char* inputString, int startIndex) {
	return string_substringFromIndexToLength(outputString, inputString, startIndex, strlen(inputString) - startIndex);
}
//=================================================================================================================================
int string_convertAsciiStringToHexString(char* outputHexString, int outputHexStringTotalLength, char* inputAsciiString) {
	if (inputAsciiString != NULL && outputHexString != NULL) {
		//=============================================================================================================================
		int inputAsciiStringLength = string_length(inputAsciiString);
		if (outputHexStringTotalLength < (inputAsciiStringLength * 2) + 1) {
			memset(outputHexString, 0, outputHexStringTotalLength);
			return 0;
		}
		//=============================================================================================================================
		char* arrayOfInputAsciiString = (char*)datatype_buf_pool_malloc((inputAsciiStringLength + 1) * sizeof(char));
		int arrayOfInputAsciiStringLength = 0;
		if (arrayOfInputAsciiString == NULL) {
			memset(outputHexString, 0, outputHexStringTotalLength);
			return -1;
		}
		//=============================================================================================================================
		string_convertAsciiStringToUnsignedCharArray(arrayOfInputAsciiString, &arrayOfInputAsciiStringLength, inputAsciiString);
		//=============================================================================================================================
		int outputHexStringLength = unsignedCharArray_convertToHexString(outputHexString, arrayOfInputAsciiString, arrayOfInputAsciiStringLength);
		//=============================================================================================================================
		datatype_buf_pool_free_ptr(arrayOfInputAsciiString);
		//=============================================================================================================================
		return outputHexStringLength;
	}
	else {
		return 0;
	}
}
int string_convertHexStringToAsciiString(char* outputAsciiString, int outputAsciiStringTotalLength, char* inputHexString) {
	if (inputHexString != NULL && outputAsciiString != NULL) {
		//=============================================================================================================================
		int inputHexStringLength = string_length(inputHexString);
		if (outputAsciiStringTotalLength < (inputHexStringLength / 2) + 1) {
			memset(outputAsciiString, 0, outputAsciiStringTotalLength);
			return 0;
		}
		//=============================================================================================================================
		unsigned char* outputArray = (unsigned char*)datatype_buf_pool_malloc((inputHexStringLength / 2) * sizeof(unsigned char));
		int outputArrayLength = 0;
		if (outputArray == NULL) {
			memset(outputAsciiString, 0, outputAsciiStringTotalLength);
			return -1;
		}
		//=============================================================================================================================
		string_convertHexStringToUnsignedCharArray(outputArray, &outputArrayLength, inputHexString);

		//=============================================================================================================================
		int outputAsciiStringLength = unsignedCharArray_convertToCharacterString(outputAsciiString, outputArray, outputArrayLength);
		//=============================================================================================================================
		datatype_buf_pool_free_ptr(outputArray);
		//=============================================================================================================================
		return outputAsciiStringLength;
	}
	else {
		return 0;
	}
}
//=================================================================================================================================
char* string_convertHexStringToBinaryString(char* outputBinaryString, char* inputHexString) {
	long int hexStringCounter = 0;
	int i = 0;
	while (inputHexString[hexStringCounter] != NULL) {
		switch (inputHexString[hexStringCounter]) {
		case '0':strcpy(outputBinaryString + i, "0000"); break;
		case '1':strcpy(outputBinaryString + i, "0001"); break;
		case '2':strcpy(outputBinaryString + i, "0010"); break;
		case '3':strcpy(outputBinaryString + i, "0011"); break;
		case '4':strcpy(outputBinaryString + i, "0100"); break;
		case '5':strcpy(outputBinaryString + i, "0101"); break;
		case '6':strcpy(outputBinaryString + i, "0110"); break;
		case '7':strcpy(outputBinaryString + i, "0111"); break;
		case '8':strcpy(outputBinaryString + i, "1000"); break;
		case '9':strcpy(outputBinaryString + i, "1001"); break;
		case 'a':case 'A':strcpy(outputBinaryString + i, "1010"); break;
		case 'b':case 'B':strcpy(outputBinaryString + i, "1011"); break;
		case 'c':case 'C':strcpy(outputBinaryString + i, "1100"); break;
		case 'd':case 'D':strcpy(outputBinaryString + i, "1101"); break;
		case 'e':case 'E':strcpy(outputBinaryString + i, "1110"); break;
		case 'f':case 'F':strcpy(outputBinaryString + i, "1111"); break;
		default:outputBinaryString[i] = '\0';return outputBinaryString;
		}
		hexStringCounter++;
		i += 4;
	}
	return outputBinaryString;
}
int string_convertHexStringToCharArray(char outputArray[], int* outputArrayLength, char* inputHexString) {//hexstring to array
	char s[500] = "";
	int lengthOfOutputArray = 0;
	int i = 0;
	char temporary[2 + 1] = { 0 };
	//==============================================================================================
	switch (strlen(inputHexString) % 2) {
	case 0:
		lengthOfOutputArray = (strlen(inputHexString) / 2);
		for (i = 0; i < lengthOfOutputArray; i++) {
			memset(temporary, 0, sizeof(temporary));
			memcpy(temporary, inputHexString + (i * 2), 2);
			sscanf(temporary, "%02hhX", &outputArray[i]);
		}
		break;
	case 1:
		lengthOfOutputArray = (strlen(inputHexString) / 2) + 1;

		for (i = 0; i < lengthOfOutputArray; i++) {
			memset(temporary, 0, sizeof(temporary));
			memcpy(temporary, inputHexString + (i * 2) + 1, 2);
			sscanf(temporary, "%02hhX", &outputArray[i + 1]);
		}
		{
			strcpy(&temporary[0], "0");
			strncpy(&temporary[1], &inputHexString[0], 1);
			sscanf(temporary, "%02hhX", &outputArray[0]);
		}
		break;
	}
	//==============================================================================================
	*outputArrayLength = lengthOfOutputArray;
	return lengthOfOutputArray;
}
int string_convertHexStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, unsigned char* inputHexString) {
	char s[500] = "";
	int lengthOfOutputArray = 0;
	int i = 0;
	char temporary[2 + 1] = { 0 };
	//==============================================================================================
	switch (strlen(inputHexString) % 2) {
	case 0:


		lengthOfOutputArray = (strlen(inputHexString) / 2);
		for (i = 0; i < lengthOfOutputArray; i++) {
			memset(temporary, 0, sizeof(temporary));
			memcpy(temporary, inputHexString + (i * 2), 2);
			sscanf(temporary, "%02hhX", &outputArray[i]);
		}
		break;
	case 1:

		lengthOfOutputArray = (strlen(inputHexString) / 2) + 1;

		for (i = 0; i < lengthOfOutputArray; i++) {
			memset(temporary, 0, sizeof(temporary));
			memcpy(temporary, inputHexString + (i * 2) + 1, 2);
			sscanf(temporary, "%02hhX", &outputArray[i + 1]);
		}
		{
			strcpy(&temporary[0], "0");
			strncpy(&temporary[1], &inputHexString[0], 1);
			sscanf(temporary, "%02hhX", &outputArray[0]);
		}
		break;
	}
	//==============================================================================================
	*outputArrayLength = lengthOfOutputArray;
	return lengthOfOutputArray;
}
void string_convertAsciiStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, char* inputAsciiString) {
	int loop = 0;
	int i = 0;
	while (inputAsciiString[loop] != '\0') {
		outputArray[i++] = inputAsciiString[loop++];
	}
	*outputArrayLength = i;
}
char* string_new(int length) {
	char* string = (char*)datatype_buf_pool_malloc((length + 1) * sizeof(char));
	if (string == NULL) {
		return NULL;
	}
	memset(string, NULL, sizeof(char) * (length + 1));
	return string;
}
void string_delete(char* thisString) {
	datatype_buf_pool_free_ptr(thisString);
}
//=================================================================================================================================
int string_length(unsigned char* thisString) {
	int lengthOfthisString = 0;
	if (thisString == NULL) {
		return 0;
	}
	//while (*thisString!= '\0'/*0*/) {
	//	thisString++;
	//	lengthOfthisString++;
	//}
	while (*(thisString++)) {
		lengthOfthisString++;
	}
	return lengthOfthisString;
}
int string_getEmptySpace(unsigned char* thisString, int thisStringTotalLength) {
	return ((thisStringTotalLength - 1) - string_length(thisString));
}
//=================================================================================================================================
unsigned char* string_copy(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString) {
	if (thisString == NULL) {
		return NULL;
	}
	if (thisStringTotalLength == 0 || thisStringTotalLength < 0) {
		return NULL;
	}
	//=============================================================================================================================
	int inputStringLength = string_length(inputString);
	//=============================================================================================================================
	int lengthMustBeCopied = 0;
	if (inputStringLength > thisStringTotalLength - 1) {
		lengthMustBeCopied = thisStringTotalLength - 1;
	}
	else {
		lengthMustBeCopied = inputStringLength;
	}
	int i = 0;
	for (i = 0; i < lengthMustBeCopied; i++) {
		*(thisString + i) = *(inputString + i);
	}
	thisString[i] = '\0';
	//=============================================================================================================================
	int thisStringRemainSpace = (thisStringTotalLength - inputStringLength);
	memset(&thisString[i], 0, thisStringRemainSpace);
	//=============================================================================================================================
	return thisString;
}
unsigned char* string_copyFromIndexToLength(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString, int indexFrom, int length) {
	if (thisString == NULL) {
		//fprintf(stdout, "1\n");
		return NULL;
	}
	//=============================================================================================================================
	if (thisStringTotalLength <= 0) {
		//fprintf(stdout, "2\n");
		return NULL;
	}
	//=============================================================================================================================
	if (indexFrom < 0 || length <= 0) {
		//fprintf(stdout, "3\n");
		return NULL;
	}
	//=============================================================================================================================
	int inputStringLength = string_length(inputString);
	//=============================================================================================================================
	if (indexFrom > inputStringLength) {
		//fprintf(stdout, "4\n");
		return NULL;
	}
	//=============================================================================================================================
	if (length > thisStringTotalLength - 1) {
		//fprintf(stdout, "5\n");
		return NULL;
	}
	//=============================================================================================================================
	memset(thisString, NULL, thisStringTotalLength);
	//=============================================================================================================================
	int lengthMustBeCopied = 0;

	if (length > inputStringLength) {
		if (indexFrom == 0) {
			lengthMustBeCopied = inputStringLength - indexFrom;
			//fprintf(stdout, "6\n");
		}
		else if (indexFrom > 0) {
			lengthMustBeCopied = inputStringLength - indexFrom;
			//fprintf(stdout, "7\n");
		}
	}
	else if (length == inputStringLength) {
		if (indexFrom == 0) {
			lengthMustBeCopied = inputStringLength;
			//fprintf(stdout, "8\n");
		}
		else if (indexFrom > 0) {
			lengthMustBeCopied = length - indexFrom;
			//fprintf(stdout, "9\n");
		}
	}
	else {
		if (indexFrom == 0) {
			lengthMustBeCopied = length;
			//fprintf(stdout, "10\n");
		}
		else if (indexFrom > 0) {
			lengthMustBeCopied = length;
			//fprintf(stdout, "11\n");
		}
	}
	//fprintf(stdout, "indexFrom: %d, lengthMustBeCopied: %d\n", indexFrom, lengthMustBeCopied);

	//=============================================================================================================================
	int i = 0;
	//for (i = 0; i < lengthMustBeCopied; i++) {
	//	*(thisString + i) = *(inputString + indexFrom + i);
	//}
	while ((*(inputString + indexFrom + i) != '\0') && (i < lengthMustBeCopied)) {
		*(thisString + i) = *(inputString + indexFrom + i);
		i++;
	}
	*(thisString + i) = '\0';
	//=============================================================================================================================
	int thisStringRemainSpace = (thisStringTotalLength - inputStringLength);
	//memset(&thisString[i], 0, thisStringRemainSpace);
	//=============================================================================================================================
	return thisString;
}
//=================================================================================================================================



























//=================================================================================================================================
char* string_subStringFromFirstCharacter(const char* inputString, const char subCharacter)
{
	if (inputString == NULL)
		return NULL;
	char* pointerToRemainOfString = NULL;
	while ((*(inputString) != '\0'))
	{
		if ((*(inputString) == (char)subCharacter))
		{
			pointerToRemainOfString = (char*)inputString;
			break;
		}
		inputString++;
	}
	return pointerToRemainOfString;
}
char* string_subStringFromLastCharacter(const char* inputString, const char subCharacter)
{
	if (inputString == NULL)
		return NULL;
	char* pointerToRemainOfString = NULL;
	while ((*(inputString) != '\0'))
	{
		if ((*(inputString) == (char)subCharacter))
		{
			pointerToRemainOfString = (char*)inputString;
		}
		inputString++;
	}
	return pointerToRemainOfString;
}
//=================================================================================================================================
unsigned long long string_splittedCountsByString(char* const inputString, const char* const deliminatorString)
{
	unsigned long long count = 0;

	if (inputString == NULL)
	{
		// fprintf(stdout, "1\n");
		return 0;
	}
	if (strcmp(inputString, "") == 0)
	{
		// fprintf(stdout, "2\n");
		return 0;
	}
	if ((deliminatorString == NULL) || strcmp(deliminatorString, "") == 0)
	{
		// fprintf(stdout,"3\n");
		return 0;
	}
	// if (strncmp(deliminatorString, "\0", strlen("\0")) == 0)
	// {
	// 	fprintf(stdout,"4\n");
	// 	return 0;
	// }
	if (string_length(inputString) < string_length(deliminatorString))
	{
		// fprintf(stdout, "5\n");
		return 0;
	}
	char* pointerToString = inputString;
	char* pointerToRemainOfString = NULL;
	// fprintf(stdout, "6\n");
	while ((pointerToRemainOfString = string_subStringFromFirstString(pointerToString, deliminatorString)) != NULL)
	{
		// fprintf(stdout, "7\n");
		pointerToString = pointerToRemainOfString + string_length(deliminatorString);
		count++;
	}

	if (strcmp(pointerToString, "") == 0 || pointerToString == NULL)
	{
		// fprintf(stdout, "8\n");
		return count;
	}
	if (pointerToString != NULL)
	{
		// fprintf(stdout, "9\n");
		count++;
	}
	// fprintf(stdout, "10\n");
	return count;
}
char* string_splittedIndexByString(char* outputString, unsigned long long outputStringTotalLength, const char* inputString, unsigned long long index, const char* sepratorString)
{
	if (outputString == NULL)
		return NULL;
	if (outputStringTotalLength <= 0)
		return NULL;
	if (inputString == NULL)
		return NULL;
	char* pointerToInputString = NULL;
	char* pointerToRemainOfInputString = NULL;
	unsigned long long i = 0;

	pointerToInputString = (char*)inputString;
	for (i = 0; i < index; i++)
	{
		if ((pointerToRemainOfInputString = string_subStringFromFirstString(pointerToInputString, sepratorString)) == NULL)
		{
			return NULL;
		}
		pointerToInputString = pointerToRemainOfInputString + string_length(sepratorString);
	}
	if ((pointerToRemainOfInputString = string_subStringFromFirstString(pointerToInputString, sepratorString)) == NULL)
	{
		return string_copy(outputString, outputStringTotalLength, pointerToInputString);
	}
	else
	{
		unsigned long long len = (unsigned long long)(pointerToRemainOfInputString - pointerToInputString);
		return string_copyFromIndexToLength(outputString, outputStringTotalLength, pointerToInputString, 0, len);
	}
}
//=================================================================================================================================
char* string_subStringFromFirstString(const char* inputString, const char* subString)
{
	char* pointerToFirstCharacterOfString;
	pointerToFirstCharacterOfString = ((char*)inputString);
	while (*pointerToFirstCharacterOfString)
	{
		if (strncmp(pointerToFirstCharacterOfString, subString, string_length(subString)) == 0)
			return pointerToFirstCharacterOfString;
		pointerToFirstCharacterOfString++;
	}
	return NULL;
}
char* string_subStringFromLastString(const char* inputString, const char* subString)
{
	char* pointerToLastCharacterOfString;
	pointerToLastCharacterOfString = ((char*)inputString) + (string_length(inputString) - 1);
	while (*pointerToLastCharacterOfString)
	{
		if (strncmp(pointerToLastCharacterOfString, subString, string_length(subString)) == 0)
			return pointerToLastCharacterOfString;
		pointerToLastCharacterOfString--;
	}
	return NULL;
}
//=================================================================================================================================
unsigned long long string_getSplittedStringsCountByString(char* inputString, char* deliminatorString)
{
	if (inputString == NULL)
		return 0;
	if (/*deliminatorString == NULL ||*/ (strcmp(deliminatorString, "") == 0) || (strcmp(deliminatorString, "\0") == 0))
		return 1;
	unsigned long long tokens = 0;
	char* pointerToString = inputString;
	char* pointerToRemainOfString = NULL;

	while ((pointerToRemainOfString = strstr/*string_subStringFromFirstString*/(pointerToString, deliminatorString)) != NULL)
	{
		pointerToString = pointerToRemainOfString + string_length(deliminatorString);
		tokens++;
	}
	if (pointerToString != NULL) {
		tokens++;
	}
	return tokens;
}
char* string_getSplittedStringByString(char* outputString, unsigned long long outputStringTotalLength, const char* inputString, unsigned long long index, const char* sepratorString)
{
	if (outputString == NULL)
		return NULL;
	if (outputStringTotalLength <= 0)
		return NULL;
	if (inputString == NULL)
		return NULL;
	char* pointerToInputString = NULL;
	char* pointerToRemainOfInputString = NULL;
	int i = 0;
	pointerToInputString = (char*)inputString;
	for (i = 0; i < index; i++)
	{
		if ((pointerToRemainOfInputString = string_subStringFromFirstString(pointerToInputString, sepratorString)) == NULL)
		{
			return NULL;
		}
		pointerToInputString = pointerToRemainOfInputString + 1;
	}

	if ((pointerToRemainOfInputString = string_subStringFromFirstString(pointerToInputString, sepratorString)) == NULL)
	{
		return string_copy(outputString, outputStringTotalLength, pointerToInputString);
	}
	else
	{
		int len = (int)(pointerToRemainOfInputString - pointerToInputString);
		return string_copyFromIndexToLength(outputString, outputStringTotalLength, pointerToInputString, 0, len);
	}
}
//=================================================================================================================================================


























//=================================================================================================================================================
char* string_concatenate(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString) {
	//=============================================================================================================================
	if (thisString == NULL || (thisStringTotalLength == 0)) {
		return NULL;//there is null string and no string
	}
	//=============================================================================================================================
	int inputStringLength = string_length(inputString);
	if ((inputString == NULL) || (inputStringLength == 0)) {
		return thisString;//there is no string for concatenating
	}
	//=============================================================================================================================
	int thisStringEmptySpace = string_getEmptySpace(thisString, thisStringTotalLength);
	if (thisStringEmptySpace == 0) {
		return thisString;//there is no space for concatenating
	}
	//=============================================================================================================================
	int lengthCanBeConcatenated = 0;
	if (string_length(inputString) >= thisStringEmptySpace) {
		lengthCanBeConcatenated = thisStringEmptySpace;
	}
	else {
		lengthCanBeConcatenated = inputStringLength;
	}
	//=============================================================================================================================
	int currentIndexOfThisString = string_length(thisString);
	int currentIndexOfInputString = 0;
	while (currentIndexOfInputString < lengthCanBeConcatenated) {
		thisString[currentIndexOfThisString] = inputString[currentIndexOfInputString];
		currentIndexOfThisString++;
		currentIndexOfInputString++;
	}
	//=============================================================================================================================
	thisString[currentIndexOfThisString] = '\0';
	//=============================================================================================================================
	int thisStringRemainSpace = thisStringTotalLength - currentIndexOfThisString;//thisStringTotalLength - string_length(thisString)
	memset(&thisString[currentIndexOfThisString], 0, thisStringRemainSpace);
	//=============================================================================================================================
	return thisString;
	//=============================================================================================================================
}
//=================================================================================================================================
void string_reverseFromIndexToIndex(char* thisString, int indexFrom, int indexTo) {

	/*
	Exapmle1: string length is even
	thisString = "ABCDEFGH"
	A	B	C	D	E	F	G	H
	0	1	2	3	4	5	6	7


	0 < 7 -> HBCDEFGA
	1 < 6 -> HGCDEFBA
	2 < 5 -> HGFDECBA
	3 < 4 -> HGFEDCBA
	4 < 3	! end of condition
	*/
	/*
	Exapmle1: string length is odd
	thisString = "ABCDEFGHI"
	A	B	C	D	E	F	G	H	I
	0	1	2	3	4	5	6	7	8



	forwardingIndex < backwardingIndex
	0 < 8 -> IBCDEFGHA
	1 < 7 -> IHCDEFGBA
	2 < 6 -> IHGDEFCBA
	3 < 5 -> IHGFEDCBA
	4 < 4 ! end of condition
	*/

	if (thisString == NULL) {
		return NULL;
	}
	//============================================================================================================================
	if (indexFrom < 0 || indexTo < 0) {
		return;
	}
	else {
		//=========================================================================================================================
		if (indexFrom > indexTo) {
			return;
		}
		else if (indexFrom == indexTo) {
			return;
		}
		else {
			int lengthOfThisString = string_length(thisString);
			if (indexTo >= lengthOfThisString) {
				indexTo = lengthOfThisString - 1;
			}

			int forwardingIndex = indexFrom;
			int backwardingIndex = indexTo;
			while (forwardingIndex < backwardingIndex) {
				char_swap(thisString + forwardingIndex, thisString + backwardingIndex);
				forwardingIndex++;
				backwardingIndex--;
			}
		}
	}
}
void string_reverse(char* thisString) {

	////Exapmle1: string length is even
	////thisString = "ABCDEFGH"
	////A	B	C	D	E	F	G	H
	////0	1	2	3	4	5	6	7
	////
	////
	////0 < 7 -> HBCDEFGA
	////1 < 6 -> HGCDEFBA
	////2 < 5 -> HGFDECBA
	////3 < 4 -> HGFEDCBA
	////4 < 3	! end of condition
	////=============================================================================================================================
	////Exapmle1: string length is odd
	////thisString = "ABCDEFGHI"
	//// 
	////A	B	C	D	E	F	G	H	I
	////0	1	2	3	4	5	6	7	8
	//// 
	////forwardingIndex < backwardingIndex
	////0 < 8 -> IBCDEFGHA
	////1 < 7 -> IHCDEFGBA
	////2 < 6 -> IHGDEFCBA
	////3 < 5 -> IHGFEDCBA
	////4 < 4 ! end of condition
	////
	////
	//if (thisString == NULL) {
	//return NULL;
	//}
	//int forwardingIndex = 0;
	//int backwardingIndex = string_length(thisString) - 1;
	//while (forwardingIndex < backwardingIndex) {
	//	char_swap(thisString + forwardingIndex, thisString + backwardingIndex);
	//	forwardingIndex++;
	//	backwardingIndex--;
	//}
	string_reverseFromIndexToIndex(thisString, 0, (string_length(thisString) - 1));
}
//=================================================================================================================================
int string_findIndexOfFirstSubString(char* thisString, char* subString) {
	if (thisString == NULL) {
		return -1;
	}
	if (subString == NULL) {
		return -1;
	}
	char* extractedString = strstr(thisString, subString);
	if (extractedString == NULL) {
		return -1;
	}
	return (int)(extractedString - thisString);
}
int string_findIndexOfFirstSubCharacter(char* thisString, char subCharacter) {
	if (thisString == NULL) {
		return -1;
	}
	if (subCharacter == NULL) {
		return -1;
	}
	char* extractedString = strchr(thisString, subCharacter);
	if (extractedString == NULL) {
		return -1;
	}
	return (int)(extractedString - thisString);
}
//=================================================================================================================================
//=========================================================================================================================================
bool string_isEmpty(const char* const thisString) {
	if (thisString == NULL) {  //(thisString == NULL) checks if the pointer is a null pointer (for ensuring it’s a valid pointer to continue).
		return true;           // string is null, in other word string is not valid pointer and it should not continue because program has unknown behavior, potentially crash
	}
	if (*thisString == '\0') {  //(*thisString == '\0') checks if the first character is the null-terminator (an empty string would start with a '\0').
		return true;            // The string has content
	}
	// If you’re checking for a non-empty string, it’s important to check for NULL first because dereferencing a NULL pointer (which would happen in the *p check) would lead to undefined behavior, potentially crashing your program.
	return false;  // The string is not empty or not NULL
}
//=========================================================================================================================================
bool string_hasContent(const char* const thisString) {
	return (!string_isEmpty(thisString));
}
//=========================================================================================================================================
bool char_isDecimal(char thisCharacter) {
	switch (thisCharacter) {
	case '0':case '1':case '2':
	case '3':case '4':case '5':
	case '6':case '7':case '8':
	case '9':
		return true;
	default:
		break;
	}
	return false;
}


bool string_isDecimal(const char* const thisString) {
	char* p = (char*)thisString;
	if (!thisString || strlen(thisString) == 0) {
		return false;
	}
	while (*p) {
		switch (char_isDecimal(*p)) {
		case true:
			break;
		case false:
			return false;
		}
		p++;
	}
	return true;
}
//=================================================================================================================================
int string_compare(const char* thisString, const char* inputString) {
	if (thisString == NULL && inputString == NULL) {
		return 0;//0 means equals two null string
	}
	//=============================================================================================================================
	if (thisString == NULL) {
		return -(*inputString);
	}
	if (inputString == NULL) {
		return (*thisString);
	}
	//=============================================================================================================================
	if (thisString == inputString) {
		return ((*thisString) - (*inputString));
	}
	//=============================================================================================================================
	while (
		((*thisString != '\0') && (*inputString != '\0'))
		&&
		(*thisString == *inputString)
		) {
		thisString++;
		inputString++;
	}
	return ((*thisString) - (*inputString));
}
int string_compareIgnoreCase(const char* thisString, const char* inputString) {
	if (thisString == NULL && inputString == NULL) {
		return 0;//0 means equals two null string
	}
	//=============================================================================================================================
	if (thisString == NULL) {
		return -(*inputString);
	}
	if (inputString == NULL) {
		return (*thisString);
	}
	//=============================================================================================================================
	if (thisString == inputString) {
		return ((*thisString) - (*inputString));
	}
	//=============================================================================================================================
	int i;
	for (i = 0; ((thisString[i] != '\0') && (inputString[i] != '\0')); ++i) {
		//If characters are same or inverting the 6th bit makes them same
		if (thisString[i] == inputString[i] || (thisString[i] ^ 32) == inputString[i]) {
			continue;
		}
		else {
			break;
		}
	}

	//Compare the last (or first mismatching in case of not same) characters
	if (thisString[i] == inputString[i]) {
		return 0;//0 means two string is eqauls
	}

	// Set the 6th bit in both, then compare, 0x20 means (0b 0010 0000)
	if ((thisString[i] | 0x20) < (inputString[i] | 0x20)) {
		return (thisString[i] - inputString[i]);
	}
	return (thisString[i] - inputString[i]);
}
//=================================================================================================================================
int string_splitStringByString(const char* thisString, char* outputStringArray[], int outputStringArrayLength, char* inputDelimiatorString) {
	if (thisString == NULL) {
		return -1;
	}
	if (outputStringArray == NULL) {
		return -2;
	}
	if (outputStringArrayLength <= 0) {
		return -3;
	}
	if (inputDelimiatorString == NULL) {
		return -4;
	}
	//=============================================================================================================================
	char temporaryString[16000] = { 0 };
	//temporaryString is used for not splitting thisString, also temporaryString is defined in stack because heap memory can not
	//allocatted.
	//Don't use from heap, because outputStringArray[numberOfTokens] = token; can not initialized
	string_copy(temporaryString, ARRAY_LENGTH(temporaryString), thisString);
	//=============================================================================================================================
	char* token = strtok(temporaryString, inputDelimiatorString);
	//char* token = strtok(thisString, inputDelimiatorString);
	int numberOfTokens = 0;
	// loop through the string to extract all other tokens
	while (token != NULL) {
		if (numberOfTokens < outputStringArrayLength) {
			//fprintf(stdout, "%s\n", token);//printing each token
			outputStringArray[numberOfTokens] = token;
			//fprintf(stdout, "%s\n", outputStringArray[numberOfTokens]);
			token = strtok(NULL, inputDelimiatorString);
			numberOfTokens++;
		}
		else {
			break;
		}
	}
	//=============================================================================================================================
	return numberOfTokens;
}
//=================================================================================================================================
unsigned long long string_convertStringAsDecimalBaseToUnsignedLongLong( char* thisString) {
	char* pointerToString;
	return strtoull(thisString, &pointerToString, 10);
}
//=================================================================================================================================
static unsigned char bcd2BYTE(unsigned char aBcd) {
	return (unsigned char)((aBcd >> 4) * 10 + (aBcd & 0x0F));
}
void unsignedLongToBcd(unsigned char* aDest, unsigned long aVal) {
	int i;
	memset(aDest, 0, 10);
	for (i = 9; (i >= 0) && aVal; i--) {
		aDest[i] = (unsigned char)(aVal % 10);
		aVal /= 10;
		aDest[i] += (unsigned char)((aVal % 10) * 16);
		aVal /= 10;
	}
}
unsigned long bcdToUnsignedLong(unsigned char* aDest, unsigned int aLen) {
	int i;
	unsigned int tmp = 0;

	for (i = 0; i < aLen; i++) {
		tmp = tmp * 100 + bcd2BYTE(*aDest++);
	}
	return tmp;
}
void insertUnsignedShortIntoArray(unsigned char* thisArray, unsigned short inputValue) {
	*(thisArray + 0) = (unsigned char)(inputValue >> 8);
	*(thisArray + 1) = (unsigned char)(inputValue & 0xff);
}
//====================================================================================================================
void charArray_reset(char thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void shortArray_reset(short thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void intArray_reset(int thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void longLongArray_reset(long long thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void unsignedCharArray_reset(unsigned char thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void unsignedShortArray_reset(unsigned short thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void unsignedIntArray_reset(unsigned int thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void unsignedLongLongArray_reset(unsigned long long thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void floatArray_reset(float thisArray[], int thisArrayLength) {
	memset(thisArray,(int) 0.0, thisArrayLength * sizeof(thisArray[0]));
}
void doubleArray_reset(double thisArray[], int thisArrayLength) {
	memset(thisArray, (int)0.0, thisArrayLength * sizeof(thisArray[0]));
}
void longDoubleArray_reset(long double thisArray[], int thisArrayLength) {
	memset(thisArray,(int) 0, thisArrayLength * sizeof(thisArray[0]));
}
//====================================================================================================================
int int_generateRandomNumber(unsigned int inputFloor, unsigned int inputCeil) {
	DateTime gregorianDateTime;
	DateTime solarDateTime;
	terminal_getDateTime(&gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&solarDateTime, &gregorianDateTime);
	srand((unsigned int)dateTime_generateRandomNumberFromThisTime(&solarDateTime));
	//============================================================================================================================================
	if (inputFloor == inputCeil) {
		if (inputFloor < 0) {
			inputFloor = 0;
		}
		else if (0 < inputFloor && inputFloor < 0xFFFFFFFF) {
			;
		}
		else if (inputFloor > 0xFFFFFFFF) {
			inputFloor = 0xFFFFFFFF;
		}
		if (inputCeil < 0) {
			inputCeil = 0;
		}
		else if (0 < inputCeil && inputCeil < 0xFFFFFFFF) {
			;
		}
		else if (inputCeil > 0xFFFFFFFF) {
			inputCeil = 0xFFFFFFFF;
		}
	}
	//============================================================================================================================================
	return ((rand() % (inputCeil - inputFloor)) + inputFloor);
}


//====================================================================================================================

//====================================================================================================================

//====================================================================================================================
