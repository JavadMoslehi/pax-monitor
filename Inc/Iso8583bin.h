#ifndef __ISO8583_BIN_H__
#define __ISO8583_BIN_H__




#include "../Inc/Common.h"
#include "../Inc/CommonTypes.h"

char* pv_Fields[128];
short int pv_FieldsLength[128];
int iso8583_MTI;

unsigned char iso8583_AssembledData[1024];

#define FIX_BIN				(0)
#define FIX_BCD				(1)
#define FIX_ASC				(2)
#define LLVAR_BCD			(3)
#define LLLVAR_BCD			(4)
#define LLLVAR_ASC			(5)

void iso8583_ctor(void);
void iso8583_dtor(void);
void iso8583_SetFieldData(int, char*);
void iso8583_SetFieldDataLong(int, long int);
void iso8583_SetFieldDataBinary(int, char*);
void iso8583_SetFieldDataVarBinary(int, char*, int);
bool iso8583_GetFieldData(int, char*);
void iso8583_ClearField(int);
int iso8583_Assemble(void);
bool iso8583_DisAssemble(void);
int pv_AddBcd(int nIndex, char* szData, int PadSide);
int pv_PrepareBitmap(int);
int pv_AddField(int FieldIndex, char* FieldData, int nIndex);
int pv_ReadBcd(int nIndex, char* szData, int nLength, int nPadSide);
int pv_ReadBin(int nIndex, char* pData, int length);
void pv_ClearFields();
void pv_ClearAssembledData();
bool pv_FieldExist(char* primerybitmap, char* secondarybitmap, int nFieldNumber);
int pv_ReadField(int nIndex, int FieldIndex);


#endif

