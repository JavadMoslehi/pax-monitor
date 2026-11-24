#ifndef __UTILITY_H__
#define __UTILITY_H__


//#include "../Inc/Common.h"
#include "../Inc/CommonTypes.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "../Inc/FontManagement.h"
#include "arabic_farsi_api.h"
#include "../Inc/Utility.h"
#include "../Inc/Logo.h"




#define DSP_NORNAL					0x0001
#define DSP_LEFT_ALIGN				0x0002
#define DSP_RIGHT_ALIGN				0x0004
#define DSP_CENTER_ALIGN			0x0008
#define DSP_REVERSE					0x0010
#define DSP_FULLLINE				0x0020

#define SHIFT_RIGHT						0x00	// align right
#define SHIFT_CENTER					0x01	// align center
#define SHIFT_LEFT						0x02	// align left

#define  EFT_REVERSE                    0x80	

#define  MB_ERROR					1//0b00000001
#define  MB_WAITING				    4//0b00000100
#define	 MB_SUCCESSFULL				8//0b00001000
#define  MB_REVERSAL_SUCCESSFULL	16//0b00010000
#define  MB_WARRNING				32//0b00100000
#define  MB_LOADING			        64//0b01000000
#define  MB_PCPOS			        128//0b10000000
#define  MB_DATA_ENTRY				256
#define  MB_SUCCESSFULL_NEW         512 

typedef enum {
	TOP,
	BOTTOM,
	UNKHOWN
}IconPosition;

extern unsigned char Question_Image[];
extern unsigned char Cancle_Image[];
extern unsigned char sConnect[];

int showMessageBox(int i_Title, int i_Message, unsigned char i_byMessageType, IconPosition icon_position, int nDlgType);
int	dmgDisplayTextAtLine(unsigned long i_dwLine, unsigned long i_dwColumn, char * i_lpszText, unsigned long i_wFlags);
void showMessaegeCaption(char *i_pbyTitle);
void strTrimSpace(char* io_lpszText);
int	dmgShowImage(unsigned char* i_pbyImageData , unsigned long i_dwImageWidth , unsigned long i_dwImageHeight, unsigned long i_dwXOffset , unsigned long i_dwYOffset);
void convertUtf8ToIranSystemEncoding(unsigned char* inputUtf8String, unsigned char* outputIranSystemString);
//====================================================================================================















































/*
void shlArray(uchar* arr, int len, int nShift);
void ByteArrayToBitArray(uchar* bytes, int len_byte, uchar* bit);
uchar BitArrayToByte(uchar* bit, int len);
int BitArrayToInt(uchar* bit, int len);
long BitArrayToLong(uchar* bit, int len);
void BitArrayToByteArray(uchar* bit, uchar* bytes, int len);
void Reverse(uchar* arr, int len);
void NumToHexByteArray(long num, uchar* arr, int len);
void NumToOctalByteArray(long num, uchar* arr, int len);
void NumToDecimalByteArray(long num, uchar* arr, int len);

void numToBitArray(long number, uchar* arr, uchar len);
int BitArrayToInt4Settlement(uchar* bit, int len);
long BitArrayToLong4Settlement(uchar* bit, int len);
uchar checkDigit(uchar number[], int len);
long DecimalByteArrayToNum(uchar* arr, int len);
*/
long DecimalByteArrayToNum(unsigned char * arr, int len);
//====================================================================================================



//Rename by Moslehi
unsigned char Pow(unsigned char x, unsigned char y);
int PowInt(int x, int y);
unsigned char convertBitArrayToUnsignedChar(unsigned char* inputBitArray, int lengthOfInputBitArray);
void shlArray(unsigned char* arr, int len, int nShift);
void convertUnsignedCharArrayToBitArray(unsigned char inputByteArray[], int lengthOfInputByteArray, unsigned char outputBitArray[], int lengthOfOutputBitArray);
void convertBitArrayToUnsignedCharArray(unsigned char inputBitArray[], int lengthOfInputBitArray, unsigned char* outputByteArray, int lengthOfOutputByteArray);
int convertBitArrayToInteger(unsigned char* bit, int len);
long convertBitArrayToLong(unsigned char* bit, int len);
//====================================================================================================
//3196


int utility_parseStringByCharacter(char* string, char* splitString, char* output[]);

#endif


