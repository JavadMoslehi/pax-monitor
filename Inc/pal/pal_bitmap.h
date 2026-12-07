#ifndef __BITMAP_H__
#define __BITMAP_H__

#include "app/primitive_types.h"

void bmp_draw_logo(void);
void bmp_draw_bitmap(unsigned char* bitmap,int x,int y,int width,int height);
void bmp_draw_loading_bitmap(int x, int y , unsigned short delay_time);
int bmp_draw_bg_image(int x, int y , const char* fileName) ;
int bmp_draw_icon_image(const char* fileName, int i_line ) ;

#endif
