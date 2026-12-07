#ifndef __BITMAP_H__
#define __BITMAP_H__

#include "app/primitive_types.h"

void bmp_DrawLogo(void);
void bmp_DrawBitmap(unsigned char* bitmap,int x,int y,int width,int height);
void bmp_DrawLoadingBitmap(int x, int y , unsigned short delayTime);
int bmp_DrawBgImage(int x, int y , const char* fileName) ;
int bmp_DrawIconImage(const char* fileName, int i_Line ) ;

#endif
