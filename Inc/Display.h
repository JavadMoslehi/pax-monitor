
#ifndef __DISPLAY_H__
#define __DISPLAY_H__


#include "../Inc/CommonTypes.h"











#define DSP_LINE1		0
#define DSP_LINE2		0x01
#define DSP_LINE3		0x02
#define DSP_LINE4		0x04
#define DSP_LINE5		0x08
#define DSP_LINE6		0x10
#define DSP_LINE7		0x20
#define DSP_LINE8		0x40
#define DSP_LINE2_7		0x21



void displayShowText(int nLine, int nRow, const char* szText);
void displayShowTextL(int nLine, int nRow, const char* szText);
void displayShowTextFromRight(int nLine, int nRow, const char* szText);
void displayShowTextHightlight(int nLine, int nRow, const char* szText);
void screen_showStringOnCenter(int nLine, const char* szText);
void displayShowTextCenterNew(int nLine, const char* szText);
void displayGetTextCenter(int nLine, const char* szText);
void displayShowTextTitle(const char* szText);


void dis_ClearScreen_New(void);
void displayBeepNotOk(void);


void displayShowMenu(Menu*);
void displayFormatMenu(char* result, int MenuNumber, char* szMenuTitle, bool bLastItem, bool bFirstItem);
void dis_ShowTextFromRight2(int nLine, int nRow, const char* szText) ;
void displayShowMenuTitle(const char*);
void displayGetTextCenterNew(int nLine, const char* szText);
void displayMessage(const char* inputMessage, int lineNumber, int howToAlign);
int displayImage(const char* fileName, int i_Line);
int display_gif_stop(int gifNumber);
int display_gif_start(int startingXCoordinate, int startingYCoordinate, char* imageFileName);


#endif


