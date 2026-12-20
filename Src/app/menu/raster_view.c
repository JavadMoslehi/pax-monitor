#include "app/menu/raster_view.h"
#include "pal/storage/pal_storage.h"
#include "pal/ui/pal_bitmap.h"
#include "pal/printer/pal_printer.h"
#include "hal/device/hal_lcd.h"
#include "app/i18n/language.h"
#include "hps/memory/hps_memory.h"

/* Owned by the UI loop. Clear after synchronous transfer (may contain a PIN). */
static uint8_t pixels[320u*320u/8u];
static hps_bitmap_t page = { pixels, sizeof(pixels), 0u, 0u, 0u };
static int lines;
static bool valid;

static bool read_flag(const char *name)
{
    file_management *f = file_management_open_file(name);
    uint8_t value = 0u;
    if (!f) return false;
    if (file_management_read_from_file(f,&value,1) != 1) value = 0u;
    file_management_close_file(f);
    return value == 1u;
}

void raster_settings_load(void)
{
    hal_raster_enable(read_flag("RasterUi"));
}

bool raster_toggle(void)
{
    const char *name = "RasterUi";
    uint8_t value = (uint8_t)!hal_raster_enabled();
    file_management *f = file_management_create_file(name);
    int n;
    if (!f) return false;
    n = file_management_write_in_file(f,&value,1);
    file_management_close_file(f);
    if (n != 1 || read_flag(name) != (value != 0u)) return false;
    hal_raster_enable(value != 0u);
    return true;
}

bool raster_page_open(int count)
{
    int w = 0, h = 0;
    valid = false;
    if (!hal_raster_enabled() || count < 1 || count > 8) return false;
    screen_get_size(&w,&h);
    if (w < 96 || h < count*12 || w > 320 || h > 320) return false;
    lines = count;
    valid = hal_raster_begin(&page,(size_t)w,(size_t)(h-h%8));
    return valid;
}

void raster_page_line(int row, const char *text, bool selected)
{
    int height;
    if (!valid || row < 0 || row >= lines) { valid = false; return; }
    height = (int)page.height / lines;
    valid = hal_raster_text(&page,row*height,height,text,'C',selected);
}

bool raster_page_show(void)
{
    bool ok = valid && pal_bitmap_present(&page,0,0);
    hps_secure_zero(pixels,sizeof(pixels));
    valid = false;
    return ok;
}

bool raster_menu(Menu *menu, int visible)
{
    char title[2*MENU_TITLE_LENGTH+1], label[2*MENU_TITLE_LENGTH+16];
    int row, top = menu->top_index;
    if (!raster_page_open(visible+1)) return false;
    if (menu->selected_index >= top+visible) top = menu->selected_index-visible+1;
    if (top > menu->selected_index) top = menu->selected_index;
    if (top < 1) top = 1;
    menu->top_index = top;
    raster_page_line(0,menu_get_rendered_title(menu,title,sizeof(title)),false);
    for (row = 0; row < visible && top+row <= (int)menu->submenu.length; ++row) {
        Menu *child = menu->submenu.data[top+row-1];
        if (!child) continue;
        menu_get_rendered_title(child,title,sizeof(title));
        hps_cstr_format(label,sizeof(label),"%d. %s",top+row,title);
        raster_page_line(row+1,label,top+row == menu->selected_index);
    }
    return raster_page_show();
}

bool raster_code_demo(hps_barcode_kind_t kind, bool paper)
{
    static const uint8_t demo[] = "123456";
    int w = 384, h = 192;
    unsigned int scale;
    bool ok;
    unsigned char status;
    if (!paper) screen_get_size(&w,&h);
    if (w < 32 || h < 32) return false;
    scale = (unsigned int)(kind == HPS_CODE128_B ? w/121 : (w<h?w:h)/29);
    if (scale > 6u) scale = 6u;
    if (hps_barcode_make(kind,demo,sizeof(demo)-1u,scale,&page) != HPS_OK ||
        page.width > (size_t)w || page.height > (size_t)h) return false;
    if (paper) {
        ok = printer_initialize() == 0 && pal_bitmap_print(&page) == 0;
        if (ok) { printer_feed_printing_paper(48); ok = printer_flush(&status) != 0; }
    } else {
        screen_clear();
        ok = pal_bitmap_present(&page,(w-(int)page.width)/2,(h-(int)page.height)/2);
    }
    hps_secure_zero(pixels,sizeof(pixels));
    return ok;
}
