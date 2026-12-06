/****************************************************************************
Name        : bmptologo.h
Author      : APP_SW
Copyright   : PAX Computer Technology(Shenzhen) CO., LTD
Description : 
Version     : 
History		:
Memo        :
****************************************************************************/

#ifndef _BMPTOLOGO_H
#define _BMPTOLOGO_H

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

enum BMP_LOGO_RET							
{
    BMPLOGO_ERR_BASE            =   (-700),             
    BMPLOGO_ERR_INVALID_PARAM   =   BMPLOGO_ERR_BASE - 1,          //خقذ§²خت‎
    BMPLOGO_ERR_OPEN_FILE       =   BMPLOGO_ERR_BASE - 2,          //´ٍ؟ھخؤ¼‏³ِ´ي
    BMPLOGO_ERR_READ_FILE       =   BMPLOGO_ERR_BASE - 3,          //¶ءب،خؤ¼‏³ِ´ي
    BMPLOGO_ERR_FILE_FORMAT     =   BMPLOGO_ERR_BASE - 4,          //خؤ¼‏¸ٌت½²»¶ش
    BMPLOGO_ERR_FILE_TOOLONG    =   BMPLOGO_ERR_BASE - 5,          //خؤ¼‏ج«´َ
};	
	
/***************************************************************************************************
ش­ذح: int BmpToLogo(char *pszBmpFileName, unsigned char *psLogoData, int iFlag)
¹¦ؤـ: ½«BMPخؤ¼‏×ھ»»خھدشت¾؛ح´ٍس،سأµؤµمصَت‎¾ف
بë²خ: pszBmpFileName--BMPخؤ¼‏أû
      iFlag--×ھ»»µؤµمصَ±êض¾ 0--ببأô´ٍس،سأµؤµمصَ  1--صëت½´ٍس،سأµؤµمصَ 2--ر¹ثُصëت½´ٍس،»ٍدشت¾سأµؤµمصَ£¬؟ي¶ب؛ح¸ك¶بخھش­ہ´ز»°ë£¬ض÷زھتاصë¶شصë¶شµç×سا©أû
³ِ²خ: psLogoData--تن³ِµؤµمصَت‎¾ف
·µ»ط: 0--³ة¹¦
      ئنثü-ت§°ـ    
±¸×¢:
***************************************************************************************************/	
int BmpToLogo(char *pszBmpFileName, unsigned char *psLogoData, int iFlag);	


/***************************************************************************************************
ش­ذح: int GetBmpSize(char *pszBmpFilename,int *piWidth,int *piHeight)
¹¦ؤـ: »ٌب،BMPخؤ¼‏µؤ³ك´ç£¨؟ي¶ب؛ح¸ك¶ب£¬زشدٌثطخھµ¥خ»£©
بë²خ: pszBmpFilename--BMPخؤ¼‏أû
³ِ²خ: piWidth--BMPح¼ئ¬µؤ؟ي¶ب
      piHeight--BMPح¼ئ¬µؤ¸ك¶ب
·µ»ط: 0--³ة¹¦
      ئنثü-ت§°ـ      
±¸×¢: ض§³ضµ¥ة«BMPخؤ¼‏
***************************************************************************************************/
int GetBmpSize(char *pszBmpFilename, int *piWidth, int *piHeight);	
	
#ifdef __cplusplus
}
#endif // __cplusplus 

#endif	//_BMPTOLOGO_H
