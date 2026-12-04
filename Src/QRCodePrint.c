#include <posapi.h>
#include <posapi_all.h>
#include "PrimitiveTypes.h"
#include "../Inc/BarcodePrint.h"
#include "../Inc/ZoomBmp.h"
#include "../Inc/FileManagement.h"
#include "../Inc/QRCodePrint.h"
#include "hps/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(qr_str_pool, 512u, 4u)

//unsigned char *pBmpBuf = 0;
//-----------------------------------------------------------------------------------------------------------
unsigned char getChar(unsigned char Char, unsigned char ucBitCount)
{
	int iCnt;
	unsigned char ucTmp = Char;
	for (iCnt = 0; iCnt < ucBitCount; iCnt++)
	{
		ucTmp |= (0x01<<(iCnt));
	}
	return ucTmp;
}
//-----------------------------------------------------------------------------------------------------------
int CharToInt(unsigned char *psData)
{
	return psData[0]+ (psData[1]<<8)+ (psData[2]<<16)+(psData[3]<<24);
}
//-----------------------------------------------------------------------------------------------------------
void conv_bmp(unsigned char *dest, unsigned char *src, int len, int jplen, unsigned char off)
{
    int i, tlen;
    //the last pix need reversed
    if (off != 0)
        tlen = len - jplen-1;
    else
        tlen = len - jplen;
    for(i=0; i<tlen; i++)
    {
        dest[i] = src[i] ^ 0xff;
    }

    if(off!= 0)
    {
    	src[tlen] = src[tlen] & (0xff<<(8-off));
        dest[tlen] = src[tlen] ^ (0xff<<(8-off));
    }
}
//-----------------------------------------------------------------------------------------------------------
char GetCharBit(unsigned char ucChar, char cBitNo)
{
	return (ucChar&(0x01<<(7-cBitNo)) )>>(7-cBitNo);
}
//-----------------------------------------------------------------------------------------------------------
int GetBMPInfo(char *pszBmpFile, int *piWidth, int *piHeight, int *piBitCount)
{
	int iFd;
	int iRet;
	unsigned char sHeadBuf[100] = {0};
	
	if (pszBmpFile == NULL) {
		return BMP_ERR_PARAM_IS_NULL;		
	}

	iFd = open(pszBmpFile, O_RDWR);
	if (iFd < 0) {
		return BMP_ERR_INVALID_PARAM;
	}
	iRet = read(iFd, sHeadBuf, 62);
	if (iRet != 62) {
		close(iFd);
		return BMP_ERR_READ_FAIL;
	}
	close(iFd);
	if (piWidth != NULL) {
		*piWidth =  CharToInt(sHeadBuf+18);
	}
	
	if (piHeight != NULL) {
		*piHeight =  CharToInt(sHeadBuf+22);
	}
	
	if (piBitCount != NULL) {
		*piBitCount = sHeadBuf[28]+(sHeadBuf[29]<<8);
	}
	return 0;		
}
//-----------------------------------------------------------------------------------------------------------
int BmpToPrnBuff(char *filename, int mode,  int *iWidth, int *iHeight)
{
	int iFid;
	uint i = 0 , j = 0;
	int iFileLen = 0;
	int iBmpPixWidth = 0;
	int iBmpWidth = 0;
	int iBmpFillLen = 0;
	int iBmpPixBitCount;
	int iBmpByteSize;
	unsigned int LineByte;
	unsigned char ucOff;
	unsigned char bmp[36864];

	struct PAX_PRN
	{
		unsigned char  count[2];
		unsigned char  content[384];
	} Pax_prn;

	struct PAX_LOGO
	{
	    unsigned int  line;
		struct PAX_PRN  prn_txt[600];
	} Pax_logo;
	memset(bmp,0,sizeof(bmp));

	if (fexist(filename) < 0)
    {
		return -1;
    }

	iFid = open(filename,O_RDWR);  
	if(iFid < 0)
	{
		return -2;
	}

	LineByte = filesize(filename);
	if( LineByte > sizeof(bmp) || LineByte < 0 )
	{
		close(iFid);
		return -3;
	}

	seek(iFid,0,SEEK_SET);
	if ( tell(iFid)< 0 )
	{
		close(iFid);
		return -4;
	}

    memset(bmp,0,sizeof(bmp));
	read(iFid,bmp,LineByte);

	if( !(bmp[0x00]=='B' && bmp[0x01]=='M') )
    {    
		close(iFid);
		return  -5;
	}

   
    iFileLen = (int)bmp[0x02];
    iFileLen += (int)bmp[0x03] << 8;
    iFileLen += (int)bmp[0x04] << 16;
    iFileLen += (int)bmp[0x05] << 24;

   
    iBmpPixWidth = (int)bmp[0x12];
    iBmpPixWidth += (int)bmp[0x13] << 8;
    iBmpPixWidth += (int)bmp[0x14] << 16;
    iBmpPixWidth += (int)bmp[0x15] << 24;

	if ( iBmpPixWidth > 384 )
    {
		close(iFid);
		return  -6;
	}
	*iWidth = iBmpPixWidth;
	iBmpPixBitCount = ((int)bmp[0x1d]) * 256 + ((int)bmp[0x1c]); // 

	if( 1 != iBmpPixBitCount )
    {
		close(iFid);
		return -7;
	}

    
    iBmpByteSize = (int)bmp[0x22];
    iBmpByteSize += (int)bmp[0x23] << 8;
    iBmpByteSize += (int)bmp[0x24] << 16;
    iBmpByteSize += (int)bmp[0x25] << 24;

	if(iBmpByteSize > sizeof(bmp) )
    {
		close(iFid);
		return -8;
	}

	ucOff = iBmpPixWidth%8;
	if(ucOff != 0)
	{
		iBmpPixWidth +=8;
	}

	if( ( (iBmpPixWidth/8) %4 ) != 0 )
	{
		iBmpFillLen = 4-(iBmpPixWidth/8)%4;
	}
	else
	{
		iBmpFillLen = 0;
	}
	iBmpWidth = iBmpPixWidth/8+iBmpFillLen;

    Pax_logo.line = 0;
	Pax_logo.line = bmp[0x16];
    Pax_logo.line += bmp[0x17] << 8;
    Pax_logo.line += bmp[0x18] << 16;
    Pax_logo.line += bmp[0x19] << 24;

    if ( Pax_logo.line > 600 )   
    {
		return -9;
    }

	for(i=0; i<Pax_logo.line; i++)
	{
		memset(Pax_logo.prn_txt[i].content, 0, 72);
		Pax_logo.prn_txt[i].count[0] = 0;
		Pax_logo.prn_txt[i].count[1] = 72;
		//if(mode)
			//memcpy(Pax_logo.prn_txt[i].content, &bmp[iFileLen-(i+1)*iBmpWidth], 
//iBmpWidth);
		//else
			conv_bmp(Pax_logo.prn_txt[i].content, &bmp[iFileLen-(i+1)*iBmpWidth], 
iBmpWidth, iBmpFillLen, ucOff);
	}

	if(0 == mode)
	{
		PrnLeftIndent(0);
	}
	else if(1 == mode)
	{
		if(*iWidth > 384)
			PrnLeftIndent(0);
		else
			PrnLeftIndent((384-*iWidth)/2);
	}
	else if(2 == mode)
	{
		if(*iWidth > 384)
			PrnLeftIndent(0);
		else
			PrnLeftIndent(384-*iWidth);
	}
	else
	{
		PrnLeftIndent(0);
	}

	for(i=0; i<Pax_logo.line/255; i++)
	{
		memset(bmp, 0, 36864);
		bmp[0] = 255;
		
		for(j= 0; j<255; j++)
	    {
	        memcpy(&bmp[j*74+1], Pax_logo.prn_txt[i*255 + j].count, 2);
	        memcpy(&bmp[j*74+2+1], Pax_logo.prn_txt[i*255 + j].content, 72);
	    }
		PrnLogo(bmp);
	}
	
	if(Pax_logo.line%255)
	{
		memset(bmp, 0, 36864);
		bmp[0] = Pax_logo.line%255;
		for(j= 0; j<Pax_logo.line%255; j++)
	    {
	        memcpy(&bmp[j*74+1], Pax_logo.prn_txt[i*255 + j].count, 2);
	        memcpy(&bmp[j*74+2+1], Pax_logo.prn_txt[i*255 + j].content, 72);
	    }
		PrnLogo(bmp);
	}

    close(iFid);
	*iHeight = Pax_logo.line;
    return 0;
}
//-----------------------------------------------------------------------------------------------------------
int _QR_Print(char *_StrToPrint)
{
	int ibmpWidth;
	int ibmpHeight;
	int ibmpBitCount;
	unsigned char uaTermInfo[35] = {0};
	
	int iWidth;
	int iHeight;
	int iRet;
	EST_ENCODED_INFO stEstEncodeInfo;
	char* pQrWithLogoPrnt="pQrWithLogoPrnt.bmp";

	char * pQrBmp="barbmp.bmp";
	
	stEstEncodeInfo.Type = QRCODE;	
	stEstEncodeInfo.String = (char *)qr_str_pool_malloc(strlen(_StrToPrint) + 1u) ; //"000201010212308";
	memset(stEstEncodeInfo.String, 0, strlen(_StrToPrint) + 1) ;
	strcpy(stEstEncodeInfo.String, _StrToPrint) ;
	stEstEncodeInfo.Len = strlen(stEstEncodeInfo.String);
	stEstEncodeInfo.SizeLevel = 12; 
	stEstEncodeInfo.Height = 10;  
	stEstEncodeInfo.CorrectionLevel = 1;
	stEstEncodeInfo.Column = 1;

	iRet = BaseBarCode_GetBmpFile(&stEstEncodeInfo, pQrBmp);
	(void)qr_str_pool_free_ptr(stEstEncodeInfo.String);
	if(iRet != 0)
	  return(0) ;

	iRet = GetBMPInfo(pQrBmp, &ibmpWidth, &ibmpHeight, &ibmpBitCount);
	if(iRet != 0)
	  return(0) ;

	iRet = BMPZoom(pQrBmp,(384/ibmpWidth),(384/ibmpHeight),pQrWithLogoPrnt);
	if (iRet !=0)
	  return(0) ;

	PrnInit();	
	iRet = BmpToPrnBuff(pQrWithLogoPrnt, 1, &iWidth, &iHeight);//:0¾Ó×ó´òÓ¡   1
	if (iRet !=0)
	  return(0) ;

	PrnStart();

	remove(pQrWithLogoPrnt);

	return 1 ;
}
//-----------------------------------------------------------------------------------------------------------
