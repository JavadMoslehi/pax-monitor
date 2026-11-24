#ifndef _TAG_CURRENCY_TYPE_AMOUNT_H
#define _TAG_CURRENCY_TYPE_AMOUNT_H
//=================================================================================================================================
#include "../Inc/CommonTypes.h"
//=================================================================================================================================
#define TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TAG_STRING		4
#define TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_CURRENCY_STRING	3
#define TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TYPE_STRING		1
#define TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_AMOUNT_STRING	12
//=================================================================================================================================
typedef struct {
	unsigned char tag[TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TAG_STRING + 1];
	unsigned char currency[TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_CURRENCY_STRING + 1];
	unsigned char type[TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TYPE_STRING + 1];
	unsigned char amount[TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_AMOUNT_STRING + 1];
} TagCurrencyTypeAmount;
//=================================================================================================================================
void tagCurrencyTypeAmount_getTag(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* outputTagString);
void tagCurrencyTypeAmount_getCurrency(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* outputCurrencyString);
void tagCurrencyTypeAmount_getType(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* outputTypeString);
void tagCurrencyTypeAmount_getAmount(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* outputAmountString);
//=================================================================================================================================
void tagCurrencyTypeAmount_setTag(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* inputTagString);
void tagCurrencyTypeAmount_setCurrency(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* inputCurrencyString);
void tagCurrencyTypeAmount_setType(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* inputTypeString);
void tagCurrencyTypeAmount_setAmount(TagCurrencyTypeAmount* thisTagCurrencyTypeAmount, char* inputAmountString);
//=================================================================================================================================
int tagCurrencyTypeAmount_parseHexStringToTagCurrencyTypeAmountArray(TagCurrencyTypeAmount outputTagCurrencyTypeAmount[], int* outputTagCurrencyTypeAmountLength, char* inputHexStringOfFiled63, char* inputDelimiatorString/*="KH26"*/);
//=================================================================================================================================
#endif // !_TAG_CURRENCY_TYPE_AMOUNT_H

