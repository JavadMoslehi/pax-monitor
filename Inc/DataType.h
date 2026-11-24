#ifndef _DATA_TYPE_H
#define _DATA_TYPE_H
//====================================================================================================================
#include <stdio.h>
#include "../Inc/CommonTypes.h"
#include "../Inc/CommunicationPort.h"

//====================================================================================================================
#define ARRAY_LENGTH(inputArray)					sizeof(inputArray) / sizeof(inputArray[0])
//====================================================================================================================
#define string_boolalpha(boolValue) 		    ((uint8_t*)((((bool)boolValue) == true) ? "true" : "false"))
//====================================================================================================================
int charArray_convertToHexString(char* outputHexString, char inputArray[], int inputArrayLength);
int unsignedCharArray_convertToHexString(unsigned char* outputHexString, unsigned char inputArray[], int inputArrayLength);
int unsignedCharArray_convertToCharacterString(unsigned char* outputCharString, unsigned char inputArray[], int inputArrayLength);
int charArray_convertToCharacterString(char* outputCharString, char inputArray[], int inputArrayLength);
//====================================================================================================================
char char_convertToHexString(char* outputHexString, char inputCharacter);
char unsignedChar_convertToHexString(unsigned char* outputHexString, unsigned char inputCharacter);
char char_convertToDecimalString(char* outputDecimalString, char inputCharacter);
char unsignedChar_convertToDecimalString(unsigned char* outputDecimalString, unsigned char inputCharacter);
char char_convertToOctalString(char* outputOctalString, char inputCharacter);
char unsignedChar_convertToOctalString(unsigned char* outputOctalString, unsigned char inputCharacter);
char char_convertToCharacterString(char* outputCharacterString, char inputCharacter);
char unsignedChar_convertToCharacterString(unsigned char* outputCharacterString, unsigned char inputCharacter);
//====================================================================================================================
char short_convertToHexString(char* outputHexString, short inputShort);
char unsignedShort_convertToHexString(unsigned char* outputHexString, unsigned short inputShort);
char short_convertToDecimalString(char* outputDecimalString, short inputShort);
char unsignedShort_convertToDecimalString(unsigned char* outputDecimalString, unsigned short inputShort);
char short_convertToOctalString(char* outputOctalString, short inputShort);
char unsignedShort_convertToOctalString(unsigned char* outputOctalString, unsigned short inputShort);
//============================================================================================
char int_convertToHexString(char* outputHexString, int inputInteger);
char unsignedInt_convertToHexString(unsigned char* outputHexString, unsigned int inputInteger);
char int_convertToDecimalString(char* outputDecimalString, int inputInteger);
char unsignedInt_convertToDecimalString(unsigned char* outputDecimalString, unsigned int inputInteger);
char int_convertToOctalString(char* outputOctalString, int inputInteger);
char unsignedInt_convertToOctalString(unsigned char* outputOctalString, unsigned int inputInteger);
//=====================================================================================================
char long_convertToHexString(char* outputHexString, long inputLong);
char unsignedLong_convertToHexString(unsigned char* outputHexString, unsigned long inputLong);
char long_convertToDecimalString(char* outputDecimalString, long inputLong);
char unsignedLong_convertToDecimalString(unsigned char* outputDecimalString, unsigned long inputLong);
char long_convertToOctalString(char* outputOctalString, int inputLong);
char unsignedLong_convertToOctalString(unsigned char* outputOctalString, unsigned int inputUnsignedLong);
//=====================================================================================================
char longLong_convertToHexString(char* outputHexString, long long inputLongLong);
char unsignedLongLong_convertToHexString(unsigned char* outputHexString, unsigned long long inputLongLong);
char longLong_convertToDecimalString(char* outputDecimalString, long long inputLongLong);
char unsignedLongLong_convertToDecimalString(unsigned char* outputDecimalString, unsigned long long inputLongLong);
char longLong_convertToOctalString(char* outputOctalString, long long inputLongLong);
char unsignedLongLong_convertToOctalString(unsigned char* outputOctalString, unsigned long long inputUnsignedLongLong);
//=====================================================================================================
char float_convertToScientificString(char* outputHexString, float inputFloat);
char float_convertToDecimalString(char* outputDecimalString, float inputFloat);
char float_convertToHexString(char* outputDecimalString, float inputFloat);
//=====================================================================================================
char double_convertToScientificString(char* outputScientificString, double inputDouble);
char double_convertToDecimalString(char* outputDecimalString, double inputDouble);
char double_convertToHexString(char* outputHexString, double inputDouble);
//=====================================================================================================
char longDouble_convertToScientificString(char* outputHexString, long double inputLongDouble);
char longDouble_convertToDecimalString(char* outputDecimalString, long double inputLongDouble);
char longDouble_convertToHexString(char* outputDecimalString, long double inputLongDouble);
//====================================================================================================================
void unsignedChar_setBitNumberTo1(unsigned char* thisVariable, int bitNumber);
void unsignedChar_setBitNumberTo0(unsigned char* thisVariable, int bitNumber);
void unsignedChar_inverseBit(unsigned char* thisVariable, int bitNumber);
int unsignedChar_getBitNumber(unsigned char* thisVariable, int bitNumber);
//===========================================================================================
void unsignedShort_setBitNumberTo1(unsigned short* thisVariable, int bitNumber);
void unsignedShort_setBitNumberTo0(unsigned short* thisVariable, int bitNumber);
void unsignedShort_inverseBit(unsigned short* thisVariable, int bitNumber);
int unsignedShort_getBitNumber(unsigned short* thisVariable, int bitNumber);
//==========================================================================================
void unsignedInt_setBitNumberTo1(unsigned int* thisVariable, int bitNumber);
void unsignedInt_setBitNumberTo0(unsigned int* thisVariable, int bitNumber);
void unsignedInt_inverseBit(unsigned int* thisVariable, int bitNumber);
int unsignedInt_getBitNumber(unsigned int* thisVariable, int bitNumber);
//====================================================================================================================
void unsignedLong_setBitNumberTo1(unsigned long* thisVariable, int bitNumber);
void unsignedLong_setBitNumberTo0(unsigned long* thisVariable, int bitNumber);
void unsignedLong_inverseBit(unsigned long* thisVariable, int bitNumber);
int unsignedLong_getBitNumber(unsigned long* thisVariable, int bitNumber);
//=====================================================================================================================
void unsignedLongLong_setBitNumberTo1(unsigned long long* thisVariable, int bitNumber);
void unsignedLongLong_setBitNumberTo0(unsigned long long* thisVariable, int bitNumber);
void unsignedLongLong_inverseBit(unsigned long long* thisVariable, int bitNumber);
int unsignedLongLong_getBitNumber(unsigned long long* thisVariable, int bitNumber);
//====================================================================================================================
int unsignedChar_getNumberOfByteOfValue(unsigned char input);
int char_getNumberOfByteOfValue(char input);
int unsignedShort_getNumberOfByteOfValue(unsigned short input);
int short_getNumberOfByteOfValue(short input);
int unsignedInt_getNumberOfByteOfValue(unsigned int input);
int int_getNumberOfByteOfValue(int input);
int unsignedLong_getNumberOfByteOfValue(unsigned long input);
int long_getNumberOfByteOfValue(long input);
int unsignedLongLong_getNumberOfByteOfValue(unsigned long long input);
int longLong_getNumberOfByteOfValue(long long input);
//====================================================================================================================

//void unsignedCharArray_writeAsHexadecimal(FILE* fileStream, unsigned char inputCharArray[], int inputCharArrayLength);
//void charArray_writeAsHexadecimal(FILE* fileStream, char inputCharArray[], int inputCharArrayLength);
//void unsignedShortArray_writeAsHexadecimal(FILE* fileStream, unsigned short inputShortArray[], int inputShortArrayLength);
//void shortArray_writeAsHexadecimal(FILE* fileStream, short inputShortArray[], int inputShortArrayLength);
//void unsignedIntArray_writeAsHexadecimal(FILE* fileStream, unsigned int inputIntArray[], int inputIntArrayLength);
//void intArray_writeAsHexadecimal(FILE* fileStream, int inputIntArray[], int inputIntArrayLength);
//void unsignedLongLongArray_writeAsHexadecimal(FILE* fileStream, unsigned long long inputLongLongArray[], int inputLongLongArrayLength);
//void longLongArray_writeAsHexadecimal(FILE* fileStream, long long inputLongLongArray[], int inputLongLongArrayLength);
//void floatArray_writeAsHexadecimal(FILE* fileStream, float inputFloatArray[], int inputFloatArrayLength);
//void doubleArray_writeAsHexadecimal(FILE* fileStream, double inputDoubleArray[], int inputDoubleArrayLength);
//void longDoubleArray_writeAsHexadecimal(FILE* fileStream, long double inputLongDoubleArray[], int inputLongDoubleArrayLength);
//=====================================================================================================================
long long charArray_findFirstIndexOfElement(char inputArray[], long long inputArrayLength, char element);
long long charArray_findLastIndexOfElement(char inputArray[], long long inputArrayLength, char element);
long long unsignedCharArray_findFirstIndexOfElement(unsigned char inputArray[], long long inputArrayLength, unsigned char element);
long long unsignedCharArray_findLastIndexOfElement(unsigned char inputArray[], long long inputArrayLength, unsigned char element);
long long shortArray_findFirstIndexOfElement(short inputArray[], long long inputArrayLength, short element);
long long shortArray_findLastIndexOfElement(short inputArray[], long long inputArrayLength, short element);
long long unsignedShortArray_findFirstIndexOfElement(unsigned short inputArray[], long long inputArrayLength, unsigned short element);
long long unsignedShortArray_findLastIndexOfElement(unsigned short inputArray[], long long inputArrayLength, unsigned short element);
long long intArray_findFirstIndexOfElement(int inputArray[], long long inputArrayLength, int element);
long long intArray_findLastIndexOfElement(int inputArray[], long long inputArrayLength, int element);
long long unsignedIntArray_findFirstIndexOfElement(unsigned int inputArray[], long long inputArrayLength, unsigned int element);
long long unsignedIntArray_findLastIndexOfElement(unsigned int inputArray[], long long inputArrayLength, unsigned int element);
long long longLongArray_findFirstIndexOfElement(long long inputArray[], long long inputArrayLength, long long element);
long long longLongArray_findLastIndexOfElement(long long inputArray[], long long inputArrayLength, long long element);
long long unsignedLongLongArray_findFirstIndexOfElement(unsigned long long inputArray[], long long inputArrayLength, unsigned long long element);
long long unsignedLongLongArray_findLastIndexOfElement(unsigned long long inputArray[], long long inputArrayLength, unsigned long long element);
long long floatArray_findFirstIndexOfElement(float inputArray[], long long inputArrayLength, float element);
long long floatArray_findLastIndexOfElement(float inputArray[], long long inputArrayLength, float element);
long long doubleArray_findFirstIndexOfElement(double inputArray[], long long inputArrayLength, double element);
long long doubleArray_findLastIndexOfElement(double inputArray[], long long inputArrayLength, double element);
long long longDoubleArray_findFirstIndexOfElement(long double inputArray[], long long inputArrayLength, long double element);
long long longDoubleArray_findLastIndexOfElement(long double inputArray[], long long inputArrayLength, long double element);
//============================================================================================
long long charArray_insertElementAtIndexOf(char inputArray[], long long inputArrayLength, long long index, char element);
long long unsignedCharArray_insertElementAtIndexOf(unsigned char inputArray[], long long inputArrayLength, long long index, unsigned char element);
long long shortArray_insertElementAtIndexOf(short inputArray[], long long inputArrayLength, long long index, short element);
long long unsignedShortArray_insertElementAtIndexOf(unsigned short inputArray[], long long inputArrayLength, long long index, unsigned short element);
long long intArray_insertElementAtIndexOf(int inputArray[], long long inputArrayLength, long long index, int element);
long long unsignedIntArray_insertElementAtIndexOf(unsigned int inputArray[], long long inputArrayLength, long long index, unsigned int element);
long long longLongArray_insertElementAtIndexOf(long long inputArray[], long long inputArrayLength, long long index, long long element);
long long unsignedLongLongArray_insertElementAtIndexOf(unsigned long long inputArray[], long long inputArrayLength, long long index, unsigned long long element);
long long floatArray_insertElementAtIndexOf(float inputArray[], long long inputArrayLength, long long index, float element);
long long doubleArray_insertElementAtIndexOf(double inputArray[], long long inputArrayLength, long long index, double element);
long long longDoubleArray_insertElementAtIndexOf(long double inputArray[], long long inputArrayLength, long long index, long double element);
//==========================================================================================
long long charArray_deleteIndex(char inputArray[], long long inputArrayLength, long long index);
long long unsignedCharArray_deleteIndex(unsigned char inputArray[], long long inputArrayLength, long long index);
long long shortArray_deleteIndex(short inputArray[], long long inputArrayLength, long long index);
long long unsignedShortArray_deleteIndex(unsigned short inputArray[], long long inputArrayLength, long long index);
long long intArray_deleteIndex(int inputArray[], long long inputArrayLength, long long index);
long long unsignedIntArray_deleteIndex(unsigned int inputArray[], long long inputArrayLength, long long index);
long long longLongArray_deleteIndex(long long inputArray[], long long inputArrayLength, long long index);
long long unsignedLongLongArray_deleteIndex(unsigned long long inputArray[], long long inputArrayLength, long long index);
long long floatArray_deleteIndex(float inputArray[], long long inputArrayLength, long long index);
long long doubleArray_deleteIndex(double inputArray[], long long inputArrayLength, long long index);
long long longDoubleArray_deleteIndex(long double inputArray[], long long inputArrayLength, long long index);
//====================================================================================================================
int unsignedCharArray_convertByteArrayToBitArray(unsigned char outputBitArray[], int outputBitArrayLength, unsigned char inputByteArray[], int inputByteArrayLength);
int unsignedCharArray_convertBitArrayToByteArray(unsigned char outputByteArray[], int outputByteArrayLength, unsigned char inputBitArray[], int inputBitArrayLength);
//====================================================================================================================
void unsignedCharArray_convertToUnsignedShortArray(unsigned char thisArray[], int thisArrayLength, unsigned short outputArray[], int outputArrayLength);
void unsignedCharArray_convertToUnsignedIntArray(unsigned char thisArray[], int thisArrayLength, unsigned int outputArray[], int outputArrayLength);
void unsignedCharArray_convertToUnsignedLongLongArray(unsigned char thisArray[], int thisArrayLength, unsigned long long outputArray[], int outputArrayLength);
//====================================================================================================================
unsigned short unsignedCharArray_getUnsignedShortFromIndex(unsigned char thisArray[], int thisArrayLength, int index);
unsigned int unsignedCharArray_getUnsignedIntFromIndex(unsigned char thisArray[], int thisArrayLength, int index);
unsigned long long unsignedCharArray_getUnsignedLongLongFromIndex(unsigned char thisArray[], int thisArrayLength, int index);
void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input);
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input);
void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned long long input);
short charArray_getShortFromIndex(char thisArray[], int thisArrayLength, int index);
int charArray_getIntFromIndex(char thisArray[], int thisArrayLength, int index);
long long charArray_getLongLongFromIndex(char thisArray[], int thisArrayLength, int index);
void charArray_setShortAtIndex(char thisArray[], int thisArrayLength, int index, short input);
void charArray_setIntAtIndex(char thisArray[], int thisArrayLength, int index, int input);
void charArray_setLongLongAtIndex(char thisArray[], int thisArrayLength, int index, long long input);
//====================================================================================================================
long long charArray_getElementIndexBySearchBinary(char inputSortedArray[], long long inputSortedArrayLength, char element);
long long unsignedCharArray_getElementIndexBySearchBinary(unsigned char inputSortedArray[], long long inputSortedArrayLength, unsigned char element);
long long shortArray_getElementIndexBySearchBinary(short inputSortedArray[], long long inputSortedArrayLength, short element);
long long unsignedShortArray_getElementIndexBySearchBinary(unsigned short inputSortedArray[], long long inputSortedArrayLength, unsigned short element);
long long intArray_getElementIndexBySearchBinary(int inputSortedArray[], long long inputSortedArrayLength, int element);
long long unsignedIntArray_getElementIndexBySearchBinary(unsigned int inputSortedArray[], long long inputSortedArrayLength, unsigned int element);
long long longLongArray_getElementIndexBySearchBinary(long long inputSortedArray[], long long inputSortedArrayLength, long long element);
long long unsignedLongLongArray_getElementIndexBySearchBinary(unsigned long long inputSortedArray[], long long inputSortedArrayLength, unsigned long long element);
long long floatArray_getElementIndexBySearchBinary(float inputSortedArray[], long long inputSortedArrayLength, float element);
long long doubleArray_getElementIndexBySearchBinary(double inputSortedArray[], long long inputSortedArrayLength, double element);
long long longDoubleArray_getElementIndexBySearchBinary(long double inputSortedArray[], long long inputSortedArrayLength, long double element);
//========================================================================================
void charArray_sortByBubble(char inputArray[], long long inputArrayLength);
void unsignedCharArray_sortByBubble(unsigned char inputArray[], long long inputArrayLength);
void shortArray_sortByBubble(short inputArray[], long long inputArrayLength);
void unsignedShortArray_sortByBubble(unsigned short inputArray[], long long inputArrayLength);
void intArray_sortByBubble(int inputArray[], long long inputArrayLength);
void unsignedIntArray_sortByBubble(unsigned int inputArray[], long long inputArrayLength);
void longLongArray_sortByBubble(long long inputArray[], long long inputArrayLength);
void unsignedLongLongArray_sortByBubble(unsigned long long inputArray[], long long inputArrayLength);
void floatArray_sortByBubble(float inputArray[], long long inputArrayLength);
void doubleArray_sortByBubble(double inputArray[], long long inputArrayLength);
void longDoubleArray_sortByBubble(long double inputArray[], long long inputArrayLength);
//========================================================================================
int unsignedCharArray_writeUnsignedShortValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned short inputValue, int index);
int unsignedCharArray_writeUnsignedIntValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned int inputValue, int index);
int unsignedCharArray_writeUnsignedLongLongValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned long long inputValue, int index);
//==================================================================================================
unsigned char* unsignedCharArray_new(int length);
unsigned short* unsignedShortArray_new(int length);
unsigned int* unsignedIntArray_new(int length);
unsigned long long* unsignedLongLongArray_new(int length);
void unsignedCharArray_delete(unsigned char* thisArray);
void unsignedShortArray_delete(unsigned short* thisArray);
void unsignedIntArray_delete(unsigned int* thisArray);
void unsignedLongLongArray_delete(unsigned long long* thisArray);
//==================================================================================================
unsigned int char_getNumberOfDigitsOfValue(char input);
unsigned int unsignedChar_getNumberOfDigitsOfValue(unsigned char input);
unsigned int short_getNumberOfDigitsOfValue(short input);
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input);
unsigned int int_getNumberOfDigitsOfValue(int input);
unsigned int unsignedInt_getNumberOfDigitsOfValue(unsigned int input);
unsigned int long_getNumberOfDigitsOfValue(long input);
unsigned int unsignedLong_getNumberOfDigitsOfValue(unsigned long input);
unsigned int longLong_getNumberOfDigitsOfValue(long long input);
unsigned int unsignedLongLong_getNumberOfDigitsOfValue(unsigned long long input);
//=================================================================================================================================
unsigned long long unsignedLongLong_changeEndianness(unsigned long long input);
unsigned int unsignedInt_changeEndianness(unsigned int input);
unsigned short unsignedshort_changeEndianness(unsigned short input);
//=================================================================================================================================
char* string_substringFromIndexToLength(char* outputString, const char* inputString, int startIndex, int length);
char* string_subStringFromIndex(char* outputString, const char* inputString, int startIndex);
//=================================================================================================================================
int string_convertAsciiStringToHexString(char* outputHexString, int outputHexStringTotalLength, char* inputAsciiString);
int string_convertHexStringToAsciiString(char* outputAsciiString, int outputAsciiStringTotalLength, char* inputHexString);
//=================================================================================================================================
char* string_convertHexStringToBinaryString(char* outputBinaryString, char* inputHexString);
int string_convertHexStringToCharArray(char outputArray[], int* outputArrayLength, char* inputHexString);
int string_convertHexStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, unsigned char* inputHexString);
void string_convertAsciiStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, char* inputAsciiString);
//=================================================================================================================================
char* string_new(int length);
void string_delete(char* thisString);
//=================================================================================================================================
int string_length(unsigned char* thisString);
int string_getEmptySpace(unsigned char* thisString, int thisStringTotalLength);
//=================================================================================================================================
unsigned long long string_getSplittedStringsCountByString(char* inputString, char* deliminatorString);
char* string_getSplittedStringByString(char* outputString, unsigned long long outputStringTotalLength, const char* inputString, unsigned long long index, const char* sepratorString);
//================================================================================================================================================
unsigned char* string_copy(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString);
unsigned char* string_copyFromIndexToLength(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString, int indexFrom, int length);
//=================================================================================================================================
//=================================================================================================================================
char* string_subStringFromFirstCharacter(const char* inputString, const char subCharacter);
char* string_subStringFromLastCharacter(const char* inputString, const char subCharacter);
//=================================================================================================================================
unsigned long long string_splittedCountsByString(char* const inputString, const char* const deliminatorString);
char* string_splittedIndexByString(char* outputString, unsigned long long outputStringTotalLength, const char* inputString, unsigned long long index, const char* sepratorString);
//=================================================================================================================================
char* string_subStringFromFirstString(const char* inputString, const char* subString);
char* string_subStringFromLastString(const char* inputString, const char* subString);
//=================================================================================================================================
unsigned long long string_getSplittedStringsCountByString(char* inputString, char* deliminatorString);
char* string_getSplittedStringByString(char* outputString, unsigned long long outputStringTotalLength, const char* inputString, unsigned long long index, const char* sepratorString);
//=================================================================================================================================================
char* string_concatenate(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString);
//=================================================================================================================================
void string_reverseFromIndexToIndex(char* thisString, int indexFrom, int indexTo);
void string_reverse(char* thisString);
//=================================================================================================================================
int string_findIndexOfFirstSubString(char* thisString, char* subString);
int string_findIndexOfFirstSubCharacter(char* thisString, char subCharacter);
//=================================================================================================================================
//=========================================================================================================================================
bool string_isEmpty(const char* const thisString);
//=========================================================================================================================================
bool string_hasContent(const char* const thisString);
//=========================================================================================================================================
static bool char_isDecimal(char thisCharacter);
bool string_isDecimal(const char* const thisString);
//=========================================================================================================================================
int string_compare(const char* thisString, const char* inputString);
int string_compareIgnoreCase(const char* thisString, const char* inputString);
//=================================================================================================================================
int string_splitStringByString(const char* thisString, char* outputStringArray[], int outputStringArrayLength, char* inputDelimiatorString);
//=================================================================================================================================
unsigned long long string_convertStringAsDecimalBaseToUnsignedLongLong( char* thisString);
//=================================================================================================================================
//static unsigned char bcd2BYTE(unsigned char aBcd);
void unsignedLongToBcd(unsigned char* aDest, unsigned long aVal);
unsigned long bcdToUnsignedLong(unsigned char* aDest, unsigned int aLen);
void insertUnsignedShortIntoArray(unsigned char* thisArray, unsigned short inputValue);
//=================================================================================================================================
void charArray_reset(char thisArray[], int thisArrayLength);
void shortArray_reset(short thisArray[], int thisArrayLength);
void intArray_reset(int thisArray[], int thisArrayLength);
void longLongArray_reset(long long thisArray[], int thisArrayLength);
void unsignedCharArray_reset(unsigned char thisArray[], int thisArrayLength);
void unsignedShortArray_reset(unsigned short thisArray[], int thisArrayLength);
void unsignedIntArray_reset(unsigned int thisArray[], int thisArrayLength);
void unsignedLongLongArray_reset(unsigned long long thisArray[], int thisArrayLength);
void floatArray_reset(float thisArray[], int thisArrayLength);
void doubleArray_reset(double thisArray[], int thisArrayLength);
void longDoubleArray_reset(long double thisArray[], int thisArrayLength);
//=================================================================================================================================
int int_generateRandomNumber(unsigned int inputFloor, unsigned int inputCeil);
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
#endif


