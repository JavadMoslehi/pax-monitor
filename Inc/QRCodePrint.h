#ifndef __QRCODEPRINT_H__
#define __QRCODEPRINT_H__

#include "BarcodePrint.h"
#include "zoombmp.h"
#include "Bmptologo.h"


//-----------------------------------------------------------------------------------------------------------
unsigned char getChar(unsigned char Char, unsigned char ucBitCount) ;
int CharToInt(unsigned char *psData) ;
char GetCharBit(unsigned char ucChar, char cBitNo) ;
void conv_bmp(unsigned char *dest, unsigned char *src, int len, int jplen, unsigned char off) ;
int GetBMPInfo(char *pszBmpFile, int *piWidth, int *piHeight, int *piBitCount) ;
int BmpToPrnBuff(char *filename, int mode,  int *iWidth, int *iHeight) ;
int _QR_Print(char* fileName) ;
//-----------------------------------------------------------------------------------------------------------
#endif
