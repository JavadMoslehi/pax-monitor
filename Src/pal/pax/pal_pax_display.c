#include "pal/pax/sdk/Display.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/pax/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/pax/sdk/FileManagement.h"
#include "hps/hps_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/pax/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/pax/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "pal/pax/sdk/Font.h"
#include "pal/pax/sdk/arabic_farsi_api.h"
#include "app/utility.h"
#include "app/menu.h"
#include "hal/device/hal_lcd.h"
#include "hps/hps_bitmap.h"
#include <stdio.h>
#include <string.h>

static void display_copy_bounded(char *dst, size_t dst_cap, const char *src) {
    if (!dst || dst_cap == 0u) return;
    if (!src) {
        dst[0] = '\0';
        return;
    }
    strncpy(dst, src, dst_cap - 1u);
    dst[dst_cap - 1u] = '\0';
}

static void display_render_aligned(int line, int col, const char *text, int align, bool to_pax_ps) {
    char buf[256];
    display_copy_bounded(buf, sizeof(buf), text);
    if (to_pax_ps) {
        font_str_to_pax_ps(buf, screen_getMaximumColumn(), false);
    }
    if (align >= 0) {
        screen_arabicFont_setAlign((unsigned char)align);
    }
    screen_arabicFont_displayStringAtCoordinate(
        (unsigned char *)buf,
        (unsigned short)(col * screen_getCharacterWidth()),
        (unsigned short)(line * screen_getRowHeight())
    );
    if (align >= 0) {
        screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
    }
}

static void display_clear_and_center(int nLine, const char *szText, bool wideLine3) {
    if (nLine == 4 || (wideLine3 && nLine == 3)) {
        ScrClrLine((unsigned char)((nLine * 2) - 1), (unsigned char)((nLine * 2) + 2));
    } else if (nLine != 0) {
        ScrClrLine((unsigned char)(nLine * 2), (unsigned char)(nLine * 2));
    }
    display_render_aligned(nLine, 0, szText, AR_ALIGN_CENTER, false);
}

int display_gif_start(int startingXCoordinate, int startingYCoordinate, char *imageFileName) {
    if (!imageFileName || !screen_isColor()) return 0;
    return CLcdBgDrawGif(startingXCoordinate, startingYCoordinate, imageFileName);
}

int display_gif_stop(int gifNumber) {
    if (!screen_isColor()) return 0;
    return screen_color_gif_stop((unsigned int)gifNumber);
}

void displayBeepNotOk(void) {
    BeepF(0, 400);
    BeepF(4, 200);
    BeepF(0, 400);
}

void displayConvertNumberToPersian(char *szText) {
    size_t i;
    size_t len;
    if (!szText) return;
    len = strlen(szText);
    for (i = 0u; i < len; ++i) {
        if ('0' <= szText[i] && szText[i] <= '9') {
            szText[i] = (char)(szText[i] + 80);
        }
    }
}

void displayShowTextL(int nLine, int nRow, const char *szText) {
    display_render_aligned(nLine, nRow, szText, AR_ALIGN_LEFT, true);
}

void displayShowText(int nLine, int nRow, const char *szText) {
    display_render_aligned(nLine, nRow, szText, -1, false);
}

void displayShowTextHightlight(int nLine, int nRow, const char *szText) {
    screen_arabicFont_setReverseMode(1, 1);
    displayShowText(nLine, nRow, szText);
    screen_arabicFont_setReverseMode(0, 0);
}

void displayShowTextFromRight(int nLine, int nRow, const char *szText) {
    display_render_aligned(nLine, nRow, szText, AR_ALIGN_LEFT, false);
}

void displayShowTextCenterNew(int nLine, const char *szText) {
    display_render_aligned(nLine, 0, szText, AR_ALIGN_CENTER, false);
}

void screen_showStringOnCenter(int nLine, const char *szText) {
    display_render_aligned(nLine, 0, szText, AR_ALIGN_CENTER, false);
}

int displayImage(const char *fileName, int i_Line) {
    int nWidth = 0;
    int nHeight = 0;
    if (!fileName) return -1;
    ScrGetLcdSize(&nWidth, &nHeight);
    return bmp_DrawBgImage(nWidth - 20, i_Line * 20, fileName);
}

void displayMessage(const char *inputMessage, int lineNumber, int howToAlign) {
    display_render_aligned(lineNumber, 0, inputMessage, howToAlign, false);
}

void displayGetTextCenter(int nLine, const char *szText) {
    display_clear_and_center(nLine, szText, false);
}

void displayGetTextCenterNew(int nLine, const char *szText) {
    display_clear_and_center(nLine, szText, true);
}

void displayShowTextTitle(const char *szText) {
    screen_arabicFont_setReverseMode(1, 1);
    display_render_aligned(0, 0, szText, AR_ALIGN_CENTER, false);
    screen_arabicFont_setReverseMode(0, 1);
}

void displayShowMenu(Menu *menu) {
    int visibleCount;
    int maxVisible;
    int row;

    if (!menu) return;

    maxVisible = screen_getMaximumMenuItemsWhichCanBeShowed();
    if (maxVisible <= 0) return;
    {
        char titleBuf[64] = { 0 };
        displayShowMenuTitle(menu_getRenderedTitle(menu, titleBuf, sizeof(titleBuf)));
    }
    if (menu->selected_index > menu->top_index + (maxVisible - 1)) {
        menu->top_index = menu->selected_index - (maxVisible - 1);
    }
    if (menu->selected_index < menu->top_index) {
        menu->top_index = menu->selected_index;
    }
    if (menu->top_index < 1) {
        menu->top_index = 1;
    }

    visibleCount = ((menu->submenu.length - menu->top_index) > (maxVisible - 1))
        ? maxVisible
        : (menu->submenu.length - menu->top_index + 1);
    if (visibleCount < 0) visibleCount = 0;

    screen_arabicFont_setAlign(lang_is_rtl(lang_get()) ? AR_ALIGN_RIGHT : AR_ALIGN_LEFT);

    for (row = 0; row < visibleCount; ++row) {
        hps_cstr_define(szTempMenu, 256);
        hps_cstr_define(itemTitle, 64);

        int itemIdx = menu->top_index + row - 1;
        Menu *item = (itemIdx >= 0 && itemIdx < (int)menu->submenu.length) ? menu->submenu.data[itemIdx] : NULL;
        if (!item) continue;

        menu_getRenderedTitle(item, itemTitle, sizeof(itemTitle));
        displayFormatMenu(
            szTempMenu,
            menu->top_index + row,
            itemTitle,
            ((menu->top_index + visibleCount) <= (int)menu->submenu.length) && (row == (maxVisible - 1)),
            (menu->top_index > 1) && (row == 0)
        );

        if ((menu->top_index + row) == menu->selected_index) {
            displayShowTextHightlight(row + 1, 0, szTempMenu);
        } else {
            displayShowText(row + 1, 0, szTempMenu);
        }
    }

    for (row = visibleCount + 1; row <= maxVisible; ++row) {
        displayShowText(row, 0, "                    ");
    }
    screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}

void displayFormatMenu(char *result, int MenuNumber, char *szMenuTitle, bool bLastItem, bool bFirstItem) {
    if (!result) return;
    {
        hps_cstr_define(temp, 256);
        hps_cstr_define(menu_title, 64);
        display_copy_bounded(menu_title, sizeof(menu_title), szMenuTitle);
        if (lang_is_rtl(lang_get())) {
            snprintf(temp, sizeof(temp), " %d-%s", MenuNumber, menu_title);
        } else {
            snprintf(temp, sizeof(temp), " %d. %s", MenuNumber, menu_title);
        }

        if (bLastItem || bFirstItem) {
            int nWidth = 0;
            if (screen_isColor()) {
                nWidth = 300;
            } else {
                int nTemp = 0;
                ScrGetLcdSize(&nWidth, &nTemp);
            }
            {
                int nStrWidth = screen_arabicFont_getStringWidth((unsigned char *)temp);
                int nSpaceWidth = screen_arabicFont_getStringWidth((unsigned char *)" ");
                while (nSpaceWidth > 0 && (nStrWidth + nSpaceWidth < nWidth) && (strlen(temp) + 2u < sizeof(temp))) {
                    strcat(temp, " ");
                    nStrWidth += nSpaceWidth;
                }
            }
        }
        display_copy_bounded(result, 256u, temp);
    }
}

void displayShowMenuTitle(const char *szMenuTitle) {
    char szTemp[64];
    snprintf(szTemp, sizeof(szTemp), " %s", szMenuTitle ? szMenuTitle : "");
    screen_showStringOnCenter(0, szTemp);
}

void dis_ClearScreen_New(void) {
    screen_clear();
}

void dis_ShowTextFromRight2(int nLine, int nRow, const char *szText) {
    displayShowTextFromRight(nLine, nRow, szText);
}

static void dsp_if_clear(void)                                                { screen_clear(); }
static void dsp_if_clear_line(int32_t line)                                   { screen_clearLine((int)line); }
static void dsp_if_set_backlight(uint8_t mode)                                { screen_setBackLight(mode); }
static void dsp_if_set_icon(uint8_t icon, uint8_t mode)                       { screen_icon_set(icon, mode); }
static bool dsp_if_is_color(void)                                             { return (screen_isColor() != 0); }
static int32_t dsp_if_max_cols(void)                                          { return (int32_t)screen_getMaximumColumn(); }
static int32_t dsp_if_max_rows(void)                                          { return (int32_t)screen_getMaximumRow(); }
static int32_t dsp_if_char_width(void)                                        { return (int32_t)screen_getCharacterWidth(); }
static int32_t dsp_if_row_height(void)                                        { return (int32_t)screen_getRowHeight(); }
static void dsp_if_draw_text(int32_t line, int32_t col, const char *text)     { displayShowText((int)line, (int)col, text); }
static void dsp_if_draw_aligned(const char *text, int32_t line, int32_t al)   { displayMessage(text, (int)line, (int)al); }
static void dsp_if_draw_center(int32_t line, const char *text)                { screen_showStringOnCenter((int)line, text); }
static void dsp_if_draw_highlight(int32_t line, int32_t col, const char *t)   { displayShowTextHightlight((int)line, (int)col, t); }
static void dsp_if_draw_title(const char *title)                              { displayShowMenuTitle(title); }
static void dsp_if_show_menu(Menu *menu)                                      { displayShowMenu(menu); }
static int32_t dsp_if_draw_image(const char *file_name, int32_t line)         { return (int32_t)displayImage(file_name, (int)line); }
static int32_t dsp_if_start_gif(int32_t x, int32_t y, char *file_name)        { return (int32_t)display_gif_start((int)x, (int)y, file_name); }
static int32_t dsp_if_stop_gif(int32_t gif_id)                                { return (int32_t)display_gif_stop((int)gif_id); }
static void dsp_if_beep_error(void)                                           { displayBeepNotOk(); }

static const display_ops_t s_display_ops = {
    dsp_if_clear,
    dsp_if_clear_line,
    dsp_if_set_backlight,
    dsp_if_set_icon,
    dsp_if_is_color,
    dsp_if_max_cols,
    dsp_if_max_rows,
    dsp_if_char_width,
    dsp_if_row_height,
    dsp_if_draw_text,
    dsp_if_draw_aligned,
    dsp_if_draw_center,
    dsp_if_draw_highlight,
    dsp_if_draw_title,
    dsp_if_show_menu,
    dsp_if_draw_image,
    dsp_if_start_gif,
    dsp_if_stop_gif,
    dsp_if_beep_error
};

const display_ops_t *display_ops_get(void) {
    return &s_display_ops;
}
