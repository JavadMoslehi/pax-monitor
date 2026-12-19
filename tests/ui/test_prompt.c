#include "pal/ui/pal_display.h"
#include "hal/device/hal_lcd.h"
#include <assert.h>

static int clears;
static int draws;

void ScrClrLine(unsigned char top, unsigned char bottom)
{
    assert(top == 6 && bottom == 8);
    ++clears;
}

int screen_get_character_width(void) { return 12; }
int screen_get_row_height(void) { return 36; }
void screen_arabic_font_set_align(unsigned char align) { (void)align; }

unsigned char screen_arabic_font_display_string_at_coordinate(unsigned char *s,
                                                             unsigned short x, unsigned short y)
{
    assert(s && x == 0 && y == 108);
    ++draws;
    return 0;
}

int main(void)
{
    display_get_text_center_new(3, "25,952");
    display_get_text_center_new(3, "259,525");
    assert(clears == 2 && draws == 2);
    return 0;
}
