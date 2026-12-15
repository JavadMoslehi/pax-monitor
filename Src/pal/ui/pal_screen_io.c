#include "hps/string/hps_fixed_str.h"
#include "pal/ui/pal_font_internal.h"
#include <posapi.h>
#include "pal/ui/pal_screen_io.h"
#include "pal/sdk/arabic_farsi_api.h"
#include "hps/memory/hps_memory.h"
#include "pal/ui/pal_font.h"

void pal_screen_clear(void)
{
    ScrCls();
}

void pal_screen_backlight(unsigned char mode)
{
    ScrBackLight(mode);
}

void pal_screen_cursor(unsigned char x, unsigned char y)
{
    ScrGotoxy(x, y);
}

unsigned char pal_screen_select_font(unsigned char size)
{
    return ScrFontSet(size);
}

void pal_screen_draw_logo(unsigned char *image)
{
    ScrDrLogo(image);
}

void pal_screen_clear_rect(int left, int top, int right, int bottom)
{
    ScrClrRect(left, top, right, bottom);
}

void pal_screen_size(int *width, int *height)
{
    ScrGetLcdSize(width, height);
}

int pal_screen_set_foreground(unsigned int color)
{
    return CLcdSetFgColor(color);
}

int pal_screen_set_background(unsigned int color)
{
    return CLcdSetBgColor(color);
}

int pal_screen_clear_rows(unsigned int first, unsigned int last)
{
    return CLcdClrLine(first, last);
}

int pal_screen_start_animation(int x, int y, const char *path)
{
    return CLcdBgDrawGif(x, y, path);
}

int pal_screen_stop_animation(unsigned int animation)
{
    return CLcdBgClrGif(animation);
}

unsigned char pal_screen_write_at(unsigned short x, unsigned short y, unsigned char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrPrintAtXY(x, y, (unsigned char *)encoded);
}

unsigned char pal_screen_write(unsigned char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrPrint((unsigned char *)encoded);
}

unsigned char pal_screen_write_at_x(unsigned short x, unsigned char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrPrintAtX(x, (unsigned char *)encoded);
}

unsigned char pal_screen_write_at_y(unsigned short y, unsigned char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrPrintAtY(y, (unsigned char *)encoded);
}

unsigned short pal_screen_set_left_indent(unsigned short indent)
{
    return ArScrLeftIndent(indent);
}

unsigned short pal_screen_set_right_indent(unsigned short indent)
{
    return ArScrRightIndent(indent);
}

unsigned short pal_screen_set_line_spacing(unsigned short spacing)
{
    return ArScrLineSpacing(spacing);
}

void pal_screen_set_double_width(unsigned char enabled)
{
    ArScrDoubleWidth(enabled);
}

void pal_screen_set_double_height(unsigned char enabled)
{
    ArScrDoubleHeight(enabled);
}

void pal_screen_optimize_line_height(unsigned char enabled, unsigned char max_blank)
{
    ArScrLineHeightOptimize(enabled, max_blank);
}

void pal_screen_set_reverse(unsigned char enabled, unsigned char fill)
{
    ArScrReverse(enabled, fill);
}

int pal_screen_text_width(unsigned char *text)
{
    hps_cstr_field(encoded, 255);
    font_prepare_pax_text((const char *)text, encoded, sizeof(encoded));
    return ArScrGetStrWidth((unsigned char *)encoded);
}

void pal_screen_align(unsigned char align)
{
    switch (align) {
    case PAL_TEXT_ALIGN_LEFT: ArScrAlign(AR_ALIGN_LEFT); break;
    case PAL_TEXT_ALIGN_CENTER: ArScrAlign(AR_ALIGN_CENTER); break;
    default: ArScrAlign(AR_ALIGN_RIGHT); break;
    }
}

void pal_screen_set_icon(unsigned char icon, unsigned char mode)
{
    ScrSetIcon(icon, mode);
}

int pal_screen_dimensions(unsigned int *width, unsigned int *height)
{
    ST_LCD_INFO info;
    int status;
    hps_zero_obj(info);
    status = CLcdGetInfo(&info);
    *width = info.width;
    *height = info.height;
    return status;
}

int pal_screen_draw_text(unsigned int x, unsigned int y, const char *text)
{
    return CLcdTextOut(x, y, "%s", text);
}

int pal_screen_print_text(const char *text)
{
    return Lcdprintf("%s", text);
}
