#include "pal/sdk/Font.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "config/terminal_config.h"
#include "hal/device/hal_lcd.h"
#include <string.h>

uint32_t g_display_font_handle = 0u;
uint32_t g_printer_font_handle = 0u;

static const char s_font_convert_table[] = {
    0x8D, 0xC2, 0x8E, 0xC6, 0x8F, 0xC1, 0x90, 0xC7, 0x91, 0xC7,
    0x92, 0xC8, 0x93, 0xC8, 0x94, 0x81, 0x95, 0x81, 0x96, 0xCA,
    0x97, 0xCA, 0x98, 0xCB, 0x99, 0xCB, 0x9A, 0xCC, 0x9B, 0xCC,
    0x9C, 0x8D, 0x9D, 0x8D, 0x9E, 0xCD, 0x9F, 0xCD, 0xA0, 0xCE,
    0xA1, 0xCE, 0xA2, 0xCF, 0xA3, 0xD0, 0xA4, 0xD1, 0xA5, 0xD2,
    0xA6, 0x8E, 0xA7, 0xD3, 0xA8, 0xD3, 0xA9, 0xD4, 0xAA, 0xD4,
    0xAB, 0xD5, 0xAC, 0xD5, 0xAD, 0xD6, 0xAE, 0xD6, 0xAF, 0xD8,
    0xE0, 0xD9, 0xE1, 0xDA, 0xE2, 0xDA, 0xE3, 0xDA, 0xE4, 0xDA,
    0xE5, 0xDB, 0xE6, 0xDB, 0xE7, 0xDB, 0xE8, 0xDB, 0xE9, 0xDD,
    0xEA, 0xDD, 0xEB, 0xDE, 0xEC, 0xDE, 0xED, 0xDF, 0xEE, 0xDF,
    0xEF, 0x90, 0xF0, 0x90, 0xF1, 0xE1, 0xF2, 0xE1, 0xF3, 0xE1,
    0xF4, 0xE3, 0xF5, 0xE3, 0xF6, 0xE4, 0xF7, 0xE4, 0xF8, 0xE6,
    0xF9, 0xE5, 0xFA, 0xE5, 0xFB, 0xE5, 0xFC, 0xED, 0xFD, 0xED,
    0xFE, 0xED,
    0x80, 0x30, 0x81, 0x31, 0x82, 0x32, 0x83, 0x33, 0x84, 0x34,
    0x85, 0x35, 0x86, 0x36, 0x87, 0x37, 0x88, 0x38, 0x89, 0x39,
    '(', ')',
    ')', '('
};

static uint8_t s_lut_to_pax_ps[256];
static uint8_t s_lut_to_ascii[256];
static bool    s_lut_ready = false;

static void font_ensure_lut(void) {
    uint32_t i;
    if (s_lut_ready) return;
    for (i = 0u; i < 256u; ++i) {
        s_lut_to_pax_ps[i] = (uint8_t)i;
        s_lut_to_ascii[i]  = (uint8_t)i;
    }
    for (i = 0u; i < (uint32_t)(sizeof(s_font_convert_table) / 2u); ++i) {
        uint8_t a = (uint8_t)s_font_convert_table[i * 2u];
        uint8_t p = (uint8_t)s_font_convert_table[i * 2u + 1u];
        s_lut_to_pax_ps[a] = p;
        s_lut_to_ascii[p]  = a;
    }
    s_lut_ready = true;
}

static void font_apply_lut_in_place(char *text, int32_t len, bool reverse, const uint8_t lut[256]) {
    int32_t scan;
    if (!text) return;
    scan = (len >= 0) ? len : (int32_t)strlen(text);
    if (scan <= 0) return;
    if (reverse) {
        int32_t lo = 0;
        int32_t hi = scan - 1;
        while (lo < hi) {
            uint8_t c_lo = lut[(uint8_t)text[lo]];
            uint8_t c_hi = lut[(uint8_t)text[hi]];
            text[lo++] = (char)c_hi;
            text[hi--] = (char)c_lo;
        }
        if (lo == hi) {
            text[lo] = (char)lut[(uint8_t)text[lo]];
        }
    } else {
        int32_t i;
        for (i = 0; i < scan; ++i) {
            text[i] = (char)lut[(uint8_t)text[i]];
        }
    }
}

char font_char_to_ascii(char c) {
    font_ensure_lut();
    return (char)s_lut_to_ascii[(uint8_t)c];
}

char font_char_to_pax_ps(char c) {
    font_ensure_lut();
    return (char)s_lut_to_pax_ps[(uint8_t)c];
}

void font_str_to_ascii(char *text, int32_t len, bool reverse) {
    font_ensure_lut();
    font_apply_lut_in_place(text, len, reverse, s_lut_to_ascii);
}

void font_str_to_pax_ps(char *text, int32_t len, bool reverse) {
    font_ensure_lut();
    font_apply_lut_in_place(text, len, reverse, s_lut_to_pax_ps);
}

uint32_t font_open_file(const char *file_name) {
    if (!file_name) return (uint32_t)AR_PARA_ERROR;
    return ArFontOpen((unsigned char *)file_name);
}

void font_close_file(uint32_t handle) {
    ArFontClose(handle);
}

uint8_t font_resolve_display_index(uint8_t size_index) {
    switch (deviceModel) {
    case DEVICE_MODEL_S80_MONO:
    case DEVICE_MODEL_S58_MONO:
    case DEVICE_MODEL_D210_COLOR:
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S80_COLOR:
    case DEVICE_MODEL_S90_COLOR:
    case DEVICE_MODEL_S58_COLOR:
    case DEVICE_MODEL_S80_COLOR_GPRS:
    case DEVICE_MODEL_S80_MONO_GPRS:
        return (uint8_t)(terminalConfig.reserved[11] ? (2u + size_index) : size_index);
    case DEVICE_MODEL_S910_MONO:
        return size_index;
    case DEVICE_MODEL_S90_MONO:
    default:
        return (uint8_t)(2u + size_index);
    }
}

uint8_t font_select_raw(font_target target, uint32_t handle, uint8_t raw_index) {
    if (target == FONT_TARGET_PRINTER) {
        return ArPrnFontSelect(handle, raw_index);
    }
    return ArScrFontSelect(handle, raw_index);
}

uint8_t font_select(font_target target, uint8_t size_index) {
    if (target == FONT_TARGET_PRINTER) {
        return ArPrnFontSelect(g_printer_font_handle, size_index);
    }
    return ArScrFontSelect(g_display_font_handle, font_resolve_display_index(size_index));
}

int32_t font_init(void) {
    g_display_font_handle = font_open_file("DSPFONT.FONT");
    if (g_display_font_handle == (uint32_t)AR_OPENFILE_ERROR ||
        g_display_font_handle == (uint32_t)AR_PARA_ERROR) {
        LOG_ERR(LOG_MOD_UI, "Failed to open DSPFONT.FONT (err=%u)", (unsigned int)g_display_font_handle);
        return 0;
    }

    switch (deviceModel) {
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S90_COLOR:
    case DEVICE_MODEL_S90_MONO:
    case DEVICE_MODEL_S80_COLOR:
    case DEVICE_MODEL_S58_COLOR:
    case DEVICE_MODEL_D210_COLOR:
    case DEVICE_MODEL_S80_COLOR_GPRS:
        font_select(FONT_TARGET_DISPLAY, FONT_SIZE_08);
        break;
    case DEVICE_MODEL_S910_MONO:
    case DEVICE_MODEL_S80_MONO:
    case DEVICE_MODEL_S58_MONO:
    case DEVICE_MODEL_S80_MONO_GPRS:
    default:
        font_select(FONT_TARGET_DISPLAY, FONT_SIZE_16);
        break;
    }

    g_printer_font_handle = font_open_file("PRNBOLD.FONT");
    if (g_printer_font_handle == (uint32_t)AR_OPENFILE_ERROR ||
        g_printer_font_handle == (uint32_t)AR_PARA_ERROR) {
        LOG_ERR(LOG_MOD_PRINTER, "Failed to open PRNBOLD.FONT (err=%u)", (unsigned int)g_printer_font_handle);
        return 0;
    }

    font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
    return 1;
}

void font_deinit(void) {
    font_close_file(g_display_font_handle);
    font_close_file(g_printer_font_handle);
}

void font_toggle_display_density(void) {
    terminalConfig.reserved[11] = terminalConfig.reserved[11] ? 0x00 : 0x01;
    terminal_config_save_file();

    switch (deviceModel) {
    case DEVICE_MODEL_D210_COLOR:
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S90_COLOR:
    case DEVICE_MODEL_S90_MONO:
    case DEVICE_MODEL_S80_COLOR:
    case DEVICE_MODEL_S58_MONO:
    case DEVICE_MODEL_S58_COLOR:
    case DEVICE_MODEL_S910_MONO:
    case DEVICE_MODEL_S80_COLOR_GPRS:
        font_select(FONT_TARGET_DISPLAY, FONT_SIZE_16);
        break;
    case DEVICE_MODEL_S80_MONO:
    case DEVICE_MODEL_S80_MONO_GPRS:
    default:
        font_select(FONT_TARGET_DISPLAY, FONT_SIZE_08);
        break;
    }
}

uint32_t font_pax_ps_to_utf8(const char *cp1256, char *outUtf8, uint32_t outCap);

static const font_ops_t s_font_ops = {
    font_init,
    font_deinit,
    font_open_file,
    font_close_file,
    font_select,
    font_select_raw,
    font_resolve_display_index,
    font_toggle_display_density,
    font_char_to_ascii,
    font_char_to_pax_ps,
    font_str_to_ascii,
    font_str_to_pax_ps,
    font_utf8_to_pax_ps
};

const font_ops_t *font_ops_get(void) {
    return &s_font_ops;
}

uint32_t font_utf8_to_pax_ps(const char *utf8, char *outCp1256, uint32_t outCap) {
	unsigned int i = 0u;
	unsigned int o = 0u;
	if (!utf8 || !outCp1256 || outCap == 0u) {
		return 0u;
	}
	while (utf8[i] != '\0' && (o + 1u) < outCap) {
		unsigned char c0 = (unsigned char)utf8[i];

		/* Direct ASCII (English letters, digits, punctuation) */
		if (c0 < 0x80u) {
			outCp1256[o++] = (char)c0;
			i += 1u;
			continue;
		}

		/* 2-byte UTF-8 sequence (Persian & Arabic block U+0600..U+06FF) */
		if ((c0 & 0xE0u) == 0xC0u && utf8[i + 1u] != '\0') {
			unsigned char c1 = (unsigned char)utf8[i + 1u];
			unsigned int cp = ((unsigned int)(c0 & 0x1Fu) << 6) | (unsigned int)(c1 & 0x3Fu);
			unsigned char out = '?';

			switch (cp) {
			case 0x0621u: out = 0xC1u; break; /* ء */
			case 0x0622u: out = 0xC2u; break; /* آ */
			case 0x0623u: out = 0xC3u; break; /* أ */
			case 0x0624u: out = 0xC4u; break; /* ؤ */
			case 0x0625u: out = 0xC5u; break; /* إ */
			case 0x0626u: out = 0xC6u; break; /* ئ */
			case 0x0627u: out = 0xC7u; break; /* ا */
			case 0x0628u: out = 0xC8u; break; /* ب */
			case 0x0629u: out = 0xC9u; break; /* ة */
			case 0x062Au: out = 0xCAu; break; /* ت */
			case 0x062Bu: out = 0xCBu; break; /* ث */
			case 0x062Cu: out = 0xCCu; break; /* ج */
			case 0x062Du: out = 0xCDu; break; /* ح */
			case 0x062Eu: out = 0xCEu; break; /* خ */
			case 0x062Fu: out = 0xCFu; break; /* د */
			case 0x0630u: out = 0xD0u; break; /* ذ */
			case 0x0631u: out = 0xD1u; break; /* ر */
			case 0x0632u: out = 0xD2u; break; /* ز */
			case 0x0633u: out = 0xD3u; break; /* س */
			case 0x0634u: out = 0xD4u; break; /* ش */
			case 0x0635u: out = 0xD5u; break; /* ص */
			case 0x0636u: out = 0xD6u; break; /* ض */
			case 0x0637u: out = 0xD8u; break; /* ط */
			case 0x0638u: out = 0xD9u; break; /* ظ */
			case 0x0639u: out = 0xDAu; break; /* ع */
			case 0x063Au: out = 0xDBu; break; /* غ */
			case 0x0641u: out = 0xDDu; break; /* ف */
			case 0x0642u: out = 0xDEu; break; /* ق */
			case 0x0643u: /* ك */
			case 0x06A9u: out = 0xDFu; break; /* ک */
			case 0x0644u: out = 0xE1u; break; /* ل */
			case 0x0645u: out = 0xE3u; break; /* م */
			case 0x0646u: out = 0xE4u; break; /* ن */
			case 0x0647u: out = 0xE5u; break; /* ه */
			case 0x0648u: out = 0xE6u; break; /* و */
			case 0x0649u: out = 0xECu; break; /* ى */
			case 0x064Au: /* ي */
			case 0x06CCu: out = 0xEDu; break; /* ی */
			case 0x067Eu: out = 0x81u; break; /* پ */
			case 0x0686u: out = 0x8Du; break; /* چ */
			case 0x0698u: out = 0x8Eu; break; /* ژ */
			case 0x06AFu: out = 0x90u; break; /* گ */
			case 0x060Cu: out = 0xA1u; break; /* ، */
			case 0x061Bu: out = 0xBAu; break; /* ؛ */
			case 0x061Fu: out = 0xBFu; break; /* ؟ */
			default:
				if (cp >= 0x06F0u && cp <= 0x06F9u) {
					out = (unsigned char)('0' + (cp - 0x06F0u)); /* ۰..۹ */
				}
				else if (cp >= 0x0660u && cp <= 0x0669u) {
					out = (unsigned char)('0' + (cp - 0x0660u)); /* ٠..٩ */
				}
				break;
			}
			outCp1256[o++] = (char)out;
			i += 2u;
			continue;
		}

		/* 3-byte UTF-8 sequence (e.g. ZWNJ U+200C -> space for PAX font) */
		if ((c0 & 0xF0u) == 0xE0u && utf8[i + 1u] != '\0' && utf8[i + 2u] != '\0') {
			if (c0 == 0xE2u && (unsigned char)utf8[i + 1u] == 0x80u && (unsigned char)utf8[i + 2u] == 0x8Cu) {
				outCp1256[o++] = ' ';
			}
			i += 3u;
			continue;
		}

		i += 1u;
	}
	outCp1256[o] = '\0';
	return o;
}

uint32_t font_pax_ps_to_utf8(const char *cp1256, char *outUtf8, uint32_t outCap) {
	unsigned int i = 0u, o = 0u;
	if (!cp1256 || !outUtf8 || outCap == 0u) return 0u;
	while (cp1256[i] != '\0') {
		unsigned char b = (unsigned char)cp1256[i++];
		unsigned int cp = 0u;
		if (b < 0x80u) {
			if ((o + 1u) >= outCap) break;
			outUtf8[o++] = (char)b;
			continue;
		}
		switch (b) {
		case 0x81u: cp = 0x067Eu; break; case 0x8Du: cp = 0x0686u; break;
		case 0x8Eu: cp = 0x0698u; break; case 0x90u: cp = 0x06AFu; break;
		case 0x98u: case 0xAAu: case 0xDFu: cp = 0x06A9u; break;
		case 0xA1u: cp = 0x060Cu; break; case 0xBAu: cp = 0x061Bu; break;
		case 0xBFu: cp = 0x061Fu; break; case 0xC1u: cp = 0x0621u; break;
		case 0xC2u: cp = 0x0622u; break; case 0xC3u: cp = 0x0623u; break;
		case 0xC4u: cp = 0x0624u; break; case 0xC5u: cp = 0x0625u; break;
		case 0xC6u: cp = 0x0626u; break; case 0xC7u: cp = 0x0627u; break;
		case 0xC8u: cp = 0x0628u; break; case 0xC9u: cp = 0x0629u; break;
		case 0xCAu: cp = 0x062Au; break; case 0xCBu: cp = 0x062Bu; break;
		case 0xCCu: cp = 0x062Cu; break; case 0xCDu: cp = 0x062Du; break;
		case 0xCEu: cp = 0x062Eu; break; case 0xCFu: cp = 0x062Fu; break;
		case 0xD0u: cp = 0x0630u; break; case 0xD1u: cp = 0x0631u; break;
		case 0xD2u: cp = 0x0632u; break; case 0xD3u: cp = 0x0633u; break;
		case 0xD4u: cp = 0x0634u; break; case 0xD5u: cp = 0x0635u; break;
		case 0xD6u: cp = 0x0636u; break; case 0xD8u: cp = 0x0637u; break;
		case 0xD9u: cp = 0x0638u; break; case 0xDAu: cp = 0x0639u; break;
		case 0xDBu: cp = 0x063Au; break; case 0xDDu: cp = 0x0641u; break;
		case 0xDEu: cp = 0x0642u; break; case 0xE1u: cp = 0x0644u; break;
		case 0xE3u: cp = 0x0645u; break; case 0xE4u: cp = 0x0646u; break;
		case 0xE5u: cp = 0x0647u; break; case 0xE6u: cp = 0x0648u; break;
		case 0xECu: case 0xEDu: cp = 0x06CCu; break;
		default:
			if ((o + 1u) >= outCap) { outUtf8[o] = '\0'; return o; }
			outUtf8[o++] = '?';
			continue;
		}
		if ((o + 2u) >= outCap) break;
		outUtf8[o++] = (char)(0xC0u | ((cp >> 6) & 0x1Fu));
		outUtf8[o++] = (char)(0x80u | (cp & 0x3Fu));
	}
	outUtf8[o] = '\0';
	return o;
}

void fontManagement_arabic_convertStringToPaxPS(char *str, int len, int mode) {
    font_str_to_pax_ps(str, (int32_t)len, mode != 0);
}

#define FONT_PAX_RING_SLOTS 8u
#define FONT_PAX_RING_BUF_LEN 128u

const char *fontManagement_utf8ToPaxPSRing(const char *utf8) {
    static char s_ring[FONT_PAX_RING_SLOTS][FONT_PAX_RING_BUF_LEN];
    static unsigned int s_slot = 0u;
    char *dst;

    if (!utf8) {
        return "";
    }
    dst = s_ring[s_slot % FONT_PAX_RING_SLOTS];
    s_slot = (s_slot + 1u) % FONT_PAX_RING_SLOTS;
    dst[0] = '\0';
    (void)font_utf8_to_pax_ps(utf8, dst, FONT_PAX_RING_BUF_LEN);
    return dst;
}
