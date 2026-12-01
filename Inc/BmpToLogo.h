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
    BMPLOGO_ERR_INVALID_PARAM   =   BMPLOGO_ERR_BASE - 1,          //无效参数
    BMPLOGO_ERR_OPEN_FILE       =   BMPLOGO_ERR_BASE - 2,          //打开文件出错
    BMPLOGO_ERR_READ_FILE       =   BMPLOGO_ERR_BASE - 3,          //读取文件出错
    BMPLOGO_ERR_FILE_FORMAT     =   BMPLOGO_ERR_BASE - 4,          //文件格式不对
    BMPLOGO_ERR_FILE_TOOLONG    =   BMPLOGO_ERR_BASE - 5,          //文件太大
};	
	
/***************************************************************************************************
原型: int BmpToLogo(char *pszBmpFileName, unsigned char *psLogoData, int iFlag)
功能: 将BMP文件转换为显示和打印用的点阵数据
入参: pszBmpFileName--BMP文件名
      iFlag--转换的点阵标志 0--热敏打印用的点阵  1--针式打印用的点阵 2--压缩针式打印或显示用的点阵，宽度和高度为原来一半，主要是针对针对电子签名
出参: psLogoData--输出的点阵数据
返回: 0--成功
      其它-失败    
备注:
***************************************************************************************************/	
int BmpToLogo(char *pszBmpFileName, unsigned char *psLogoData, int iFlag);	


/***************************************************************************************************
原型: int GetBmpSize(char *pszBmpFilename,int *piWidth,int *piHeight)
功能: 获取BMP文件的尺寸（宽度和高度，以像素为单位）
入参: pszBmpFilename--BMP文件名
出参: piWidth--BMP图片的宽度
      piHeight--BMP图片的高度
返回: 0--成功
      其它-失败      
备注: 支持单色BMP文件
***************************************************************************************************/
int GetBmpSize(char *pszBmpFilename, int *piWidth, int *piHeight);	
	
#ifdef __cplusplus
}
#endif // __cplusplus 

#endif	//_BMPTOLOGO_H
