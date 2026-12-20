#include "hal/ui/hal_raster.h"
#include "hps/memory/hps_memory.h"

typedef struct { unsigned char width; uint32_t rows[24]; } glyph_t;
typedef struct { unsigned short code; short form[4]; } letter_t;
#include "raster_font.h"

#define MAX_CHARS 512
static bool enabled;
void hal_raster_enable(bool on) { enabled = on; }
bool hal_raster_enabled(void) { return enabled; }

bool hal_raster_begin(hps_bitmap_t *b, size_t width, size_t height)
{
    size_t stride;
    if (!b || !b->data || !width || width > 384u || !height || height > 384u) return false;
    stride = (width+7u)/8u;
    if (height > b->capacity/stride) return false;
    b->width = width;
    b->height = height;
    b->stride = stride;
    hps_memset(b->data,0,stride*height);
    return true;
}

static int lookup(unsigned code)
{
    int lo = 0, hi = (int)(sizeof(letters)/sizeof(letters[0]));
    while (lo < hi) {
        int mid = lo + (hi-lo)/2;
        if (letters[mid].code == code) return mid;
        if (letters[mid].code < code) lo = mid+1;
        else hi = mid;
    }
    return '?' - ' ';
}

/* Persian/Latin single-line layout. Keep numeric and ASCII runs in reading order. */
static int layout(const char *text, unsigned short *ids, int *width)
{
    const unsigned char *p = (const unsigned char *)text;
    int i, n = 0, rtl = 0, prev = 0;
    unsigned short run[MAX_CHARS];
    if (!p) return -1;
    while (*p && n < MAX_CHARS) {
        unsigned c = *p++;
        if (c >= 0x80u) {
            unsigned k = c >= 240u ? 3u : c >= 224u ? 2u : 1u;
            if (c < 194u || c > 244u) return -1;
            c &= 63u >> k;
            while (k > 0u) {
                if ((*p & 192u) != 128u) return -1;
                c = c*64u + (*p++ & 63u);
                --k;
            }
        }
        if (c == 0x200cu) { run[n++] = 0xffffu; continue; }
        if (c == 0x200fu || c == 0x200eu || (c >= 0x64bu && c <= 0x65fu)) continue;
        if (c == 10u || c == 13u) continue;
        if (c >= 0x621u && c < 0x6ffu && !(c >= 0x660u && c <= 0x669u) && c < 0x6f0u)
            rtl = 1;
        run[n++] = (unsigned short)lookup(c);
    }
    if (*p) return -1;
    *width = 0;
    for (i = 0; i < n; ++i) {
        int next, form, g;
        if (run[i] == 0xffffu) { ids[i] = 0xffffu; prev = 0; continue; }
        next = i+1 < n && run[i+1] != 0xffffu && letters[run[i]].form[2] >= 0 &&
               letters[run[i+1]].form[1] >= 0;
        form = prev + next*2;
        g = letters[run[i]].form[form];
        if (g < 0) g = letters[run[i]].form[0];
        if (g < 0) g = letters['?'-' '].form[0];
        ids[i] = (unsigned short)g;
        *width += glyphs[g].width;
        prev = next;
    }
    if (rtl) {
        for (i = 0; i < n; ++i) {
            if (run[i] != 0xffffu) {
                unsigned int c = letters[run[i]].code;
                if (c == '(' || c == ')')
                    ids[i] = (unsigned short)letters[lookup(c == '(' ? ')' : '(')].form[0];
            }
        }
        /* Reverse Latin runs first, then reverse the line. */
        for (i = 0; i < n;) {
            int a = i, b;
            while (i < n && run[i] != 0xffffu && ((letters[run[i]].code < 128 && letters[run[i]].code != '(' && letters[run[i]].code != ')') ||
                   (letters[run[i]].code >= 0x6f0 && letters[run[i]].code <= 0x6f9) ||
                   (letters[run[i]].code >= 0x660 && letters[run[i]].code <= 0x669))) ++i;
            if (a == i) { ++i; continue; }
            b = i-1;
            while (a <= b && (letters[run[a]].code == ' ' || letters[run[a]].code == ':')) ++a;
            while (a <= b && letters[run[b]].code == ' ') --b;
            while (a < b) {
                unsigned short t = ids[a];
                ids[a++] = ids[b]; ids[b--] = t;
            }
        }
        for (i = 0; i < n/2; ++i) {
            unsigned short t = ids[i];
            ids[i] = ids[n-1-i]; ids[n-1-i] = t;
        }
    }
    return n;
}

int hal_raster_width(const char *text)
{
    unsigned short ids[MAX_CHARS];
    int width;
    return layout(text,ids,&width) < 0 ? -1 : width;
}

static void pixel(hps_bitmap_t *b, int x, int y)
{
    b->data[(size_t)y*b->stride + (size_t)x/8u] |= (uint8_t)(128u >> ((unsigned)x%8u));
}

bool hal_raster_text(hps_bitmap_t *b, int top, int height, const char *text,
                     char alignment, bool selected)
{
    unsigned short ids[MAX_CHARS];
    int n, width, left, x, y, i, w, h, start = 0;
    if (!b || !b->data || b->width < 16u || b->width > 384u || b->height > 384u ||
        b->stride != (b->width+7u)/8u || b->height > b->capacity/b->stride ||
        top < 0 || top > (int)b->height || height < 8 || height > (int)b->height-top) return false;
    n = layout(text,ids,&width);
    if (n < 0) return false;
    w = width < (int)b->width-10 ? width : (int)b->width-10;
    h = height < 24 ? height : 24;
    left = alignment == 'R' ? (int)b->width-w-5 : alignment == 'L' ? 5 : ((int)b->width-w)/2;
    for (i = 0; i < n && w > 0; ++i) {
        const glyph_t *g;
        if (ids[i] == 0xffffu) continue;
        g = &glyphs[ids[i]];
        for (x = start*w/width; x < (start+g->width)*w/width; ++x) {
            int gx = ((x+1)*width-1)/w - start;
            for (y = 0; y < h; ++y)
                if ((g->rows[(y*24+12)/h] >> (unsigned)gx) & 1u)
                    pixel(b,left+x,top+(height-h)/2+y);
        }
        start += g->width;
    }
    if (selected) {
        for (y = 1; y < height-1; ++y) {
            int inset = (y == 1 || y == height-2) ? 5 : (y == 2 || y == height-3) ? 3 : 2;
            for (x = inset; x < (int)b->width-inset; ++x)
                b->data[(size_t)(top+y)*b->stride+(size_t)x/8u] ^= (uint8_t)(128u >> ((unsigned)x%8u));
        }
    }
    return true;
}
