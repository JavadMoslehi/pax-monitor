#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include "app/primitive_types.h"
#include "app/menu_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DSP_LINE1    0
#define DSP_LINE2    0x01
#define DSP_LINE3    0x02
#define DSP_LINE4    0x04
#define DSP_LINE5    0x08
#define DSP_LINE6    0x10
#define DSP_LINE7    0x20
#define DSP_LINE8    0x40
#define DSP_LINE2_7  0x21

typedef struct display_ops_s {
    void    (*clear)(void);
    void    (*clear_line)(int32_t line);
    void    (*set_backlight)(uint8_t mode);
    void    (*set_icon)(uint8_t icon, uint8_t mode);
    bool    (*is_color)(void);
    int32_t (*max_cols)(void);
    int32_t (*max_rows)(void);
    int32_t (*char_width)(void);
    int32_t (*row_height)(void);
    void    (*draw_text)(int32_t line, int32_t col, const char *text);
    void    (*draw_text_aligned)(const char *text, int32_t line, int32_t align);
    void    (*draw_text_center)(int32_t line, const char *text);
    void    (*draw_text_highlight)(int32_t line, int32_t col, const char *text);
    void    (*draw_title)(const char *title);
    void    (*show_menu)(Menu *menu);
    int32_t (*draw_image)(const char *file_name, int32_t line);
    int32_t (*start_gif)(int32_t x, int32_t y, char *file_name);
    int32_t (*stop_gif)(int32_t gif_id);
    void    (*beep_error)(void);
} display_ops_t;

const display_ops_t *display_ops_get(void);

void displayShowText(int nLine, int nRow, const char *szText);
void displayShowTextL(int nLine, int nRow, const char *szText);
void displayShowTextFromRight(int nLine, int nRow, const char *szText);
void displayShowTextHightlight(int nLine, int nRow, const char *szText);
void screen_showStringOnCenter(int nLine, const char *szText);
void displayShowTextCenterNew(int nLine, const char *szText);
void displayGetTextCenter(int nLine, const char *szText);
void displayGetTextCenterNew(int nLine, const char *szText);
void displayShowTextTitle(const char *szText);
void displayShowMenuTitle(const char *szMenuTitle);
void displayMessage(const char *inputMessage, int lineNumber, int howToAlign);
void displayConvertNumberToPersian(char *szText);

void dis_ClearScreen_New(void);
void displayBeepNotOk(void);

void displayShowMenu(Menu *menu);
void displayFormatMenu(char *result, int MenuNumber, char *szMenuTitle, bool bLastItem, bool bFirstItem);
void dis_ShowTextFromRight2(int nLine, int nRow, const char *szText);
int  displayImage(const char *fileName, int i_Line);
int  display_gif_start(int startingXCoordinate, int startingYCoordinate, char *imageFileName);
int  display_gif_stop(int gifNumber);

#ifdef __cplusplus
}
#endif

#endif /* __DISPLAY_H__ */
