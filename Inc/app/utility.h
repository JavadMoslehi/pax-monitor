#ifndef __UTILITY_H__
#define __UTILITY_H__

#include "app/primitive_types.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "pal/pax/sdk/arabic_farsi_api.h"

#define DSP_NORNAL          0x0001
#define DSP_LEFT_ALIGN      0x0002
#define DSP_RIGHT_ALIGN     0x0004
#define DSP_CENTER_ALIGN    0x0008
#define DSP_REVERSE         0x0010
#define DSP_FULLLINE        0x0020

#define SHIFT_RIGHT         0x00
#define SHIFT_CENTER        0x01
#define SHIFT_LEFT          0x02

#define EFT_REVERSE         0x80

#define MB_ERROR                1
#define MB_WAITING              4
#define MB_SUCCESSFULL          8
#define MB_REVERSAL_SUCCESSFULL 16
#define MB_WARRNING             32
#define MB_LOADING              64
#define MB_PCPOS                128
#define MB_DATA_ENTRY           256
#define MB_SUCCESSFULL_NEW      512

typedef enum {
	TOP,
	BOTTOM,
	UNKHOWN
} IconPosition;

extern unsigned char Question_Image[];
extern unsigned char Cancle_Image[];
extern unsigned char sConnect[];

int showMessageBox(const char* szTitle, const char* szMessage, unsigned char i_byMessageType, IconPosition icon_position, int nDlgType);
void showMessaegeCaption(char *i_pbyTitle);
int dmgShowImage(unsigned char* i_pbyImageData, unsigned long i_dwImageWidth, unsigned long i_dwImageHeight, unsigned long i_dwXOffset, unsigned long i_dwYOffset);

#endif
