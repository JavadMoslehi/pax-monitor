#ifndef __BARCODE_PRINT_H__
#define __BARCODE_PRINT_H__

typedef struct {
	int width;
	int height;
	int bitsPerPixel;
	int size;
	unsigned char *data;
} BITMAP_T;


//BaseBarCode_GetBmpFile refer
#define MODULE_SIZE_BASE   1
#define MODULE_SIZE_TINY   2
#define MODULE_SIZE_SMALL  4
#define MODULE_SIZE_MEDIUM 8
#define MODULE_SIZE_BIG    12
#define MODULE_SIZE_LARGE  16

#define BARCODE_ERR_BASE    (-650)
#define BARCODE_RET_OK 0
#define BARCODE_ERR_INVALID_PARAM  	(BARCODE_ERR_BASE-1)	/*invalid param*/
#define BARCODE_ERR_STR_LEN			(BARCODE_ERR_BASE-2)	/* String is too long */
#define BARCODE_ERR_MEM_FAULT		(BARCODE_ERR_BASE-3)	/* Memory error */
#define BARCODE_ERR_ZOOM_BMP		(BARCODE_ERR_BASE-4)	/* Zoom Bmp error */
#define BARCODE_ERR_MERGE_BMP		(BARCODE_ERR_BASE-5)	/* Bmp merge error */

typedef enum {	
	QRCODE,     //2
	PDF417,     //2
	GRIDMATRIX, //2
	AZTEC,      //2
	CODE128,    //1
	CODE39,     //1
	EAN13,      //1
	EAN128,     //1
    ITFCODE,
	}ENCODED_TYPE;


typedef struct {
	ENCODED_TYPE Type;
	char *String;
	int Len;
	int SizeLevel;
    int Height;      //for 1
	int CorrectionLevel;
	int Column;
	int AztecSize;
} EST_ENCODED_INFO;

int PrnQRCode(const char* string, int length, int sizelevel, int correctionlevel);
int PrnPDF417(const char* string, int length, int sizelevel, int correctionlevel, int column);
int PrnGMCode(const char* string, int length, int sizelevel);
int PrnCode128(const char* string, int length, int height, int sizelevel);
int PrnCode39(const char* string, int length, int height, int sizelevel);
int PrnEAN13(const char* string, int height, int sizelevel);
int PrnEAN128(const char* string, int length, int height, int sizelevel);
int GetGMCode(const char* string, int length, int sizelevel, BITMAP_T * ptBitmap);
int GetQRCode(const char* string, int length, int sizelevel, int correctionlevel, BITMAP_T * ptBitmap);
int GetPDF417(const char* string, int length, int sizelevel, int correctionlevel, int column, BITMAP_T * ptBitmap);
int GetCode128(const char* string, int length, int height, int sizelevel, BITMAP_T * ptBitmap);
int GetCode39(const char* string, int length, int height, int sizelevel, BITMAP_T * ptBitmap);
int GetEAN13(const char* string, int height, int sizelevel, BITMAP_T * ptBitmap);
int GetEAN128(const char* string, int length, int height, int sizelevel, BITMAP_T * ptBitmap);
int DrawBarcode(int x, int y, BITMAP_T * ptBitmap);

int BaseBarCode_GetBmpFile(EST_ENCODED_INFO *BeEncodedInfo, char *pszFileName);
int BaseBarCode_GetLogoBmpFile(char* pszBarCodeBmp, char* pszLogoBmp, char* pszNewBarCode);

#endif /* __BARCODE_PRINT_TEST_H__ */


