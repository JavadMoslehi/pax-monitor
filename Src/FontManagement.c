#include "FontManagement.h"

unsigned int fontManagement_arabic_openFontFile(unsigned char *fontFileName) {
    return (unsigned int)font_open_file((const char *)fontFileName);
}

void fontManagement_arabic_closeFontFile(unsigned int fontFileHandle) {
    font_close_file((uint32_t)fontFileHandle);
}

unsigned char fontManagement_arabic_selectScreenFont(unsigned int fontFileHandle, unsigned char fontIndex) {
    return (unsigned char)font_select_raw(FONT_TARGET_DISPLAY, (uint32_t)fontFileHandle, (uint8_t)fontIndex);
}

unsigned char fontManagement_arabic_selectPrinterFont(unsigned int fontFileHandle, unsigned char fontIndex) {
    return (unsigned char)font_select_raw(FONT_TARGET_PRINTER, (uint32_t)fontFileHandle, (uint8_t)fontIndex);
}

char fontManagement_arabic_getDisplay(int index) {
    return (char)font_resolve_display_index((uint8_t)index);
}

char fontManagement_arabic_convertCharacterToAscii(char c) {
    return font_char_to_ascii(c);
}

char fontManagement_arabic_convertCharacterToPaxPS(char c) {
    return font_char_to_pax_ps(c);
}

void fontManagement_arabic_convertStringToAscii(char *szText, int nLen, int bRev) {
    font_str_to_ascii(szText, (int32_t)nLen, (bRev != 0));
}

void fontManagement_arabic_convertStringToPaxPS(char *szText, int nLen, int bRev) {
    font_str_to_pax_ps(szText, (int32_t)nLen, (bRev != 0));
}

unsigned int fontManagement_utf8ToPaxPS(const char *utf8, char *outCp1256, unsigned int outCap) {
    return (unsigned int)font_utf8_to_pax_ps(utf8, outCp1256, (uint32_t)outCap);
}

void fontManagement_arabic_selectFont(int bScr, int nNewIndex) {
    font_select(bScr ? FONT_TARGET_DISPLAY : FONT_TARGET_PRINTER, (uint8_t)nNewIndex);
}

int fontManagement_arabic_initialize(void) {
    return (int)font_init();
}

void fontManagement_arabic_cleanUp(void) {
    font_deinit();
}

void fontManagement_arabic_changeD210Font(void) {
    font_toggle_display_density();
}

unsigned int fontManagement_paxPsToUtf8(const char *cp1256, char *outUtf8, unsigned int outCap) {
    return (unsigned int)font_pax_ps_to_utf8(cp1256, outUtf8, (uint32_t)outCap);
}

char *fontManagement_utf8ToPaxPSRing(const char *utf8) {
    static char s_ring[8][128];
    static unsigned int s_slot = 0u;
    char *buf = s_ring[s_slot & 7u];
    s_slot = (s_slot + 1u) & 7u;
    buf[0] = '\0';
    if (!utf8 || utf8[0] == '\0') {
        return buf;
    }
    font_utf8_to_pax_ps(utf8, buf, (uint32_t)sizeof(s_ring[0]));
    return buf;
}
