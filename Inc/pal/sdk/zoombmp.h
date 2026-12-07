/****************************************************************************
 Name        : zoombmp.h
 Author      : daichong
 Copyright   : PAX Computer Technology(Shenzhen) CO., LTD
 Description : 
 Version     : 
 History	 :
 Memo        :
****************************************************************************/

#ifndef _ZOOMBMP_H
#define _ZOOMBMP_H



/******************************* macros declaration ************************/

#ifndef uchar
	#define uchar unsigned char
#endif

#ifndef ushort
	#define ushort  unsigned short
#endif

#ifndef uint
	#define uint  unsigned int
#endif

#ifndef ulong
	#define ulong unsigned long
#endif

enum BMP_ZOOM_RET					//Bmp module(-100~-199)
{
	BMP_RET_OK              = 0,				//Success
	BMP_ERR_BASE            = -100,
	BMP_ERR_PARAM_IS_NULL	= BMP_ERR_BASE-1,	//Parameter is null
    BMP_ERR_INVALID_PARAM   = BMP_ERR_BASE-2,   //Parameter error
    BMP_ERR_WRITE_FAIL      = BMP_ERR_BASE-3,   //Fail to write file
    BMP_ERR_READ_FAIL       = BMP_ERR_BASE-4,   //Faile to read file
	BMP_ERR_MALLOC_FAIL 	= BMP_ERR_BASE-5,	//Malloc fail
    BMP_ERR_NOT_EXIST       = BMP_ERR_BASE-6,   //File not exist
    BMP_ERR_OTHER           = BMP_ERR_BASE-7    //Other error
};




#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/************************************************************** functions declaration ****************************************************/
/*****************************************************************************************************************************************
*؛¯ت‎أû³ئ£؛ BMPZoom(const char *pszSrcBmp, float fxZoomRatio, float fyZoomRatio, const char* pszDstBmp)
*؛¯ت‎²خت‎£؛ 
			Param[in]: const char * pszSrcBmp   ش´bmpح¼دٌµؤآ·¾¶؛حأû³ئ
					   float fxZoomRatio      ث®ئ½·½دٍثُ·إ±بہ‎
					   float fyZoomRatio      تْض±·½دٍثُ·إ±بہ‎
			Param[out]:const char * pszDstBmp   ´و·إؤ؟µؤbmpح¼دٌµؤآ·¾¶؛حأû³ئ
			
*؛¯ت‎·µ»طضµ:0خھ³ة¹¦ <0 ت§°ـ
*؛¯ت‎أèتِ£؛ ´«بëح¼ئ¬±ن»¯±بہ‎دµت‎²خت‎FXZOOMRATIO؛حFYZOOMRATIO تµدضح¼ئ¬·إ´َثُذ،
*
*****************************************************************************************************************************************/
int BMPZoom(const char *pszSrcBmp, float fxZoomRatio, float fyZoomRatio, const char* pszDstBmp);

/*****************************************************************************************************************************************
*؛¯ت‎أû³ئ£؛ BMPZoomInt(const char *pszSrcBmp, int iXZoomRatio, int iYZoomRatio, const char* pszDstBmp)
*؛¯ت‎²خت‎£؛ 
			Param[in]: const char * pszSrcBmp   ش´bmpح¼دٌµؤآ·¾¶؛حأû³ئ
					   int iXZoomRatio      	ث®ئ½·½دٍثُ·إ±بہ‎*1000
					   int iYZoomRatio      	تْض±·½دٍثُ·إ±بہ‎*1000
			Param[out]:const char * pszDstBmp   ´و·إؤ؟µؤbmpح¼دٌµؤآ·¾¶؛حأû³ئ
			
*؛¯ت‎·µ»طضµ:0خھ³ة¹¦ <0 ت§°ـ
*؛¯ت‎أèتِ£؛ ´«بëح¼ئ¬±ن»¯±بہ‎دµت‎²خت‎FXZOOMRATIO؛حFYZOOMRATIO تµدضح¼ئ¬·إ´َثُذ،
* Monitorدµح³¶شfloatض§³ض²»ج«؛أ£¬°رثُ·إ±بہ‎·إ´َ1000±¶¸ؤخھصûذح×÷خھ²خت‎£¬ض÷زھتاصë¶شMonitorدµح³
*****************************************************************************************************************************************/
int BMPZoomInt(const char *pszSrcBmp, int iXZoomRatio, int iYZoomRatio, const char* pszDstBmp);



/******************************************************************************************************************
*؛¯ت‎أû³ئ£؛ BMPIntercept(const char *pszSrcBmp, long lxReserved, long lyReserved, const char* pszDstBmp)
*؛¯ت‎²خت‎£؛ 
			Param[in]: const char* pszSrcBmp  ش´bmpح¼دٌµؤآ·¾¶؛حأû³ئ
					   long lxReserved        ½طب،bmp؛َث®ئ½·½دٍش¤ءô؟ص°×´َذ،,×î´َ1024
					   long lyReserved		  ½طب،bmp؛َتْض±·½دٍش¤ءô؟ص°×´َذ،,×î´َ1024
			Param[out]:const char* pszDstBmp  ´و·إؤ؟µؤbmpح¼دٌµؤآ·¾¶؛حأû³ئ
*؛¯ت‎·µ»طضµ:0خھ³ة¹¦ <0 ت§°ـ
*؛¯ت‎أèتِ£؛ ´«بëح¼ئ¬,تµدضح¼ئ¬µؤ½طب،£¬±£ءôسذح¼دٌ²؟·ضسëش¤ءô؟ص°×²؟·ض
*
*****************************************************************************************************************/
int BMPIntercept(const char *pszSrcBmp, unsigned long lxReserved, unsigned long lyReserved, const char* pszDstBmp);


/**************************************************************************************************
ش­ذح: int BMPMerge(char *pszBackgroundBmp, char *pszForegroundBmp, char *pszDstBmp, int iXOffset, int iYOffset)
¹¦ؤـ: ء½¸ِBMPخؤ¼‏؛د²¢شعز»ئً£¬±³¾°ة«BMPخؤ¼‏شعµ×²م£¬ا°¾°ة«BMPخؤ¼‏شعةد²م
بë²خ: pszBackgroundBmp--×÷خھ±³¾°ة«µؤBMPخؤ¼‏أû
      pszForegroundBmp--×÷خھا°¾°ة«µؤBMPخؤ¼‏أû
	  pszDstBmp--تن³ِµؤؤ؟±êخؤ¼‏أû
	  iXOffset--ا°¾°ة«BMPدà¶ش±³¾°ة«BMPخؤ¼‏µؤX·½دٍئ«زئء؟
	  iYOffset--ا°¾°ة«BMPدà¶ش±³¾°ة«BMPخؤ¼‏µؤY·½دٍئ«زئء؟
³ِ²خ: خق
·µ»ط: 0--³ة¹¦
      <0--ت§°ـ
±¸×¢: 
**************************************************************************************************/
int BMPMerge(char *pszBackgroundBmp, char *pszForegroundBmp, char *pszDstBmp, int iXOffset, int iYOffset);


/**************************************************************************************************
ش­ذح: int BMPGetInfo(char *pszBmpFile, int *piWidth, int *piHeight, int *piBitCount)
¹¦ؤـ: »ٌب،BMPخؤ¼‏µؤز»ذ©ذإد¢£¬بç³¤£¬؟يµب
بë²خ: pszBmpFile--BMPخؤ¼‏أû
³ِ²خ: piWidth--؟ي¶ب
      piHeight--¸ك¶ب
      piBitCount--دٌثطخ»ت‎
·µ»ط: 0--³ة¹¦
      <0--ت§°ـ
±¸×¢: 
**************************************************************************************************/
int BMPGetInfo(char *pszBmpFile, int *piWidth, int *piHeight, int *piBitCount);




/**************************************************************************************************
ش­ذح: int BMPBinProcess(char *pszSrcBmp, char *pszDstBmp)
¹¦ؤـ: ½«²تة«BMP×ھ»»خھ؛ع°×BMP£¬½ّذذ¶‏ضµ»¯´¦ہي
بë²خ: pszSrcBmp--²تة«BMP
      pszDstBmp--؛ع°×BMP
³ِ²خ: خق
·µ»ط: 0--³ة¹¦
      <0--ت§°ـ
±¸×¢: 
**************************************************************************************************/
int BMPBinProcess(char *pszSrcBmp, char *pszDstBmp);


/************************************************************** functions declaration ****************************************************/
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif	/* _ZOOMBMP_H */

