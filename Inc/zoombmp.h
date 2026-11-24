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
*函数名称： BMPZoom(const char *pszSrcBmp, float fxZoomRatio, float fyZoomRatio, const char* pszDstBmp)
*函数参数： 
			Param[in]: const char * pszSrcBmp   源bmp图像的路径和名称
					   float fxZoomRatio      水平方向缩放比例
					   float fyZoomRatio      竖直方向缩放比例
			Param[out]:const char * pszDstBmp   存放目的bmp图像的路径和名称
			
*函数返回值:0为成功 <0 失败
*函数描述： 传入图片变化比例系数参数FXZOOMRATIO和FYZOOMRATIO 实现图片放大缩小
*
*****************************************************************************************************************************************/
int BMPZoom(const char *pszSrcBmp, float fxZoomRatio, float fyZoomRatio, const char* pszDstBmp);

/*****************************************************************************************************************************************
*函数名称： BMPZoomInt(const char *pszSrcBmp, int iXZoomRatio, int iYZoomRatio, const char* pszDstBmp)
*函数参数： 
			Param[in]: const char * pszSrcBmp   源bmp图像的路径和名称
					   int iXZoomRatio      	水平方向缩放比例*1000
					   int iYZoomRatio      	竖直方向缩放比例*1000
			Param[out]:const char * pszDstBmp   存放目的bmp图像的路径和名称
			
*函数返回值:0为成功 <0 失败
*函数描述： 传入图片变化比例系数参数FXZOOMRATIO和FYZOOMRATIO 实现图片放大缩小
* Monitor系统对float支持不太好，把缩放比例放大1000倍改为整型作为参数，主要是针对Monitor系统
*****************************************************************************************************************************************/
int BMPZoomInt(const char *pszSrcBmp, int iXZoomRatio, int iYZoomRatio, const char* pszDstBmp);



/******************************************************************************************************************
*函数名称： BMPIntercept(const char *pszSrcBmp, long lxReserved, long lyReserved, const char* pszDstBmp)
*函数参数： 
			Param[in]: const char* pszSrcBmp  源bmp图像的路径和名称
					   long lxReserved        截取bmp后水平方向预留空白大小,最大1024
					   long lyReserved		  截取bmp后竖直方向预留空白大小,最大1024
			Param[out]:const char* pszDstBmp  存放目的bmp图像的路径和名称
*函数返回值:0为成功 <0 失败
*函数描述： 传入图片,实现图片的截取，保留有图像部分与预留空白部分
*
*****************************************************************************************************************/
int BMPIntercept(const char *pszSrcBmp, unsigned long lxReserved, unsigned long lyReserved, const char* pszDstBmp);


/**************************************************************************************************
原型: int BMPMerge(char *pszBackgroundBmp, char *pszForegroundBmp, char *pszDstBmp, int iXOffset, int iYOffset)
功能: 两个BMP文件合并在一起，背景色BMP文件在底层，前景色BMP文件在上层
入参: pszBackgroundBmp--作为背景色的BMP文件名
      pszForegroundBmp--作为前景色的BMP文件名
	  pszDstBmp--输出的目标文件名
	  iXOffset--前景色BMP相对背景色BMP文件的X方向偏移量
	  iYOffset--前景色BMP相对背景色BMP文件的Y方向偏移量
出参: 无
返回: 0--成功
      <0--失败
备注: 
**************************************************************************************************/
int BMPMerge(char *pszBackgroundBmp, char *pszForegroundBmp, char *pszDstBmp, int iXOffset, int iYOffset);


/**************************************************************************************************
原型: int BMPGetInfo(char *pszBmpFile, int *piWidth, int *piHeight, int *piBitCount)
功能: 获取BMP文件的一些信息，如长，宽等
入参: pszBmpFile--BMP文件名
出参: piWidth--宽度
      piHeight--高度
      piBitCount--像素位数
返回: 0--成功
      <0--失败
备注: 
**************************************************************************************************/
int BMPGetInfo(char *pszBmpFile, int *piWidth, int *piHeight, int *piBitCount);




/**************************************************************************************************
原型: int BMPBinProcess(char *pszSrcBmp, char *pszDstBmp)
功能: 将彩色BMP转换为黑白BMP，进行二值化处理
入参: pszSrcBmp--彩色BMP
      pszDstBmp--黑白BMP
出参: 无
返回: 0--成功
      <0--失败
备注: 
**************************************************************************************************/
int BMPBinProcess(char *pszSrcBmp, char *pszDstBmp);


/************************************************************** functions declaration ****************************************************/
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif	/* _ZOOMBMP_H */

