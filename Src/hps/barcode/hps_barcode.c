#include "hps/barcode/hps_barcode.h"

static const char widths[107][8] = {
    "212222",    "222122",    "222221",    "121223",    "121322",    "131222",    "122213",
    "122312",    "132212",    "221213",    "221312",    "231212",    "112232",    "122132",
    "122231",    "113222",    "123122",    "123221",    "223211",    "221132",    "221231",
    "213212",    "223112",    "312131",    "311222",    "321122",    "321221",    "312212",
    "322112",    "322211",    "212123",    "212321",    "232121",    "111323",    "131123",
    "131321",    "112313",    "132113",    "132311",    "211313",    "231113",    "231311",
    "112133",    "112331",    "132131",    "113123",    "113321",    "133121",    "313121",
    "211331",    "231131",    "213113",    "213311",    "213131",    "311123",    "311321",
    "331121",    "312113",    "312311",    "332111",    "314111",    "221411",    "431111",
    "111224",    "111422",    "121124",    "121421",    "141122",    "141221",    "112214",
    "112412",    "122114",    "122411",    "142112",    "142211",    "241211",    "221114",
    "413111",    "241112",    "134111",    "111242",    "121142",    "121241",    "114212",
    "124112",    "124211",    "411212",    "421112",    "421211",    "212141",    "214121",
    "412121",    "111143",    "111341",    "131141",    "114113",    "114311",    "411113",
    "411311",    "113141",    "114131",    "311141",    "411131",    "211412",    "211214",
    "211232",    "2331112"
};

static void dot(hps_bitmap_t *b, size_t x, size_t y, unsigned int scale)
{
    size_t i, j;
    for (j = y * scale; j < (y + 1u) * scale; ++j) {
        for (i = x * scale; i < (x + 1u) * scale; ++i) {
            b->data[j * b->stride + i / 8u] |= (uint8_t)(128u >> (i % 8u));
        }
    }
}

static void linear(const uint8_t *data, size_t n, unsigned int scale, hps_bitmap_t *b)
{
    size_t i, j, x = 10u, y, check = 104u, code, k;
    for (i = 0u; i < n + 3u; ++i) {
        if (i == 0u) code = 104u;
        else if (i <= n) {
            code = (size_t)data[i - 1u] - 32u;
            check = (check + i * code) % 103u;
        } else code = (i == n + 1u) ? check : 106u;
        for (j = 0u; j < 7u && widths[code][j] != 0; ++j) {
            for (k = 0u; k < (size_t)(widths[code][j] - '0'); ++k) {
                if ((j % 2u) == 0u) {
                    for (y = 0u; y < 32u; ++y) dot(b, x, y, scale);
                }
                ++x;
            }
        }
    }
}

/* Reed-Solomon over GF(256), primitive polynomial 0x11d. */
static uint8_t multiply(unsigned int a, unsigned int b)
{
    unsigned int i, product = 0u;
    for (i = 0u; i < 8u; ++i) {
        if ((b & 1u) != 0u) product ^= a;
        b >>= 1u;
        a <<= 1u;
        if (a >= 256u) a ^= 0x11du;
    }
    return (uint8_t)product;
}

static void parity(uint8_t *words, unsigned int count, unsigned int degree)
{
    uint8_t gen[30] = {0};
    uint8_t *rem = words + count;
    unsigned int i, j, root = 1u, factor;
    gen[degree - 1u] = 1u;
    for (i = 0u; i < degree; ++i) {
        for (j = 0u; j < degree; ++j) {
            gen[j] = multiply(gen[j], root);
            if (j + 1u < degree) gen[j] ^= gen[j + 1u];
        }
        root = multiply(root, 2u);
    }
    for (i = 0u; i < count; ++i) {
        factor = words[i] ^ rem[0];
        for (j = 0u; j < degree; ++j) {
            rem[j] = (uint8_t)((j + 1u < degree ? rem[j + 1u] : 0u) ^ multiply(gen[j], factor));
        }
    }
}

#define SIDE 37
typedef uint8_t matrix_t[SIDE][SIDE];
/* 0 free, 1 fixed light, 2 fixed dark. */
static void target(matrix_t m, int side, int x, int y, int radius)
{
    int i, j, d;
    for (i = -radius; i <= radius; ++i) {
        for (j = -radius; j <= radius; ++j) {
            if (x+i >= 0 && x+i < side && y+j >= 0 && y+j < side) {
                d = i*i > j*j ? i*i : j*j;
                m[y+j][x+i] = (uint8_t)((radius == 4 ? (d == 4 || d == 16) : d == 1) ? 1 : 2);
            }
        }
    }
}

static void fixed(matrix_t m, int s)
{
    int i;
    uint8_t v;
    for (i = 0; i < s; ++i) m[6][i] = m[i][6] = (uint8_t)(2 - i % 2);
    target(m,s,3,3,4);
    target(m,s,s-4,3,4);
    target(m,s,3,s-4,4);
    if (s > 21) target(m,s,s-7,s-7,2);
    /* Format BCH for L, mask 0, including the fixed XOR mask. */
    for (i = 0; i < 15; ++i) {
        v = (uint8_t)(1u + ((0x77c4u >> (unsigned int)i) & 1u));
        if (i < 8) m[i < 6 ? i : i+1][8] = v;
        else m[8][i == 8 ? 7 : 14-i] = v;
        if (i < 8) m[8][s-1-i] = v;
        else m[s-15+i][8] = v;
    }
    m[s-8][8] = 2u;
}

static void qr(const uint8_t *data, unsigned int n, int s, unsigned int count,
               unsigned int degree, unsigned int scale, hps_bitmap_t *b)
{
    matrix_t m = {{0}};
    uint8_t words[135] = {0};
    unsigned int i, bit = 0u, black;
    int x, y, right, row, col, up = 1;
    words[0] = (uint8_t)(0x40u | (n >> 4u));
    words[1] = (uint8_t)(n << 4u);
    for (i = 0u; i < n; ++i) {
        words[i+1u] |= (uint8_t)(data[i] >> 4u);
        words[i+2u] = (uint8_t)((unsigned int)data[i] << 4u);
    }
    for (i = n + 2u; i < count; ++i)
        words[i] = (uint8_t)(((i-n) % 2u == 0u) ? 0xec : 0x11);
    parity(words,count,degree);
    fixed(m,s);
    for (right = s-1; right > 0; right -= 2) {
        if (right == 6) --right;
        for (row = 0; row < s; ++row) {
            y = up ? s-1-row : row;
            for (col = 0; col < 2; ++col) {
                x = right-col;
                if (m[y][x] == 0u) {
                    black = bit < 8u*(count+degree) ?
                        ((unsigned int)words[bit/8u] >> (7u-bit%8u)) & 1u : 0u;
                    if ((x+y)%2 == 0) black ^= 1u;
                    m[y][x] = (uint8_t)(black+1u);
                    ++bit;
                }
            }
        }
        up = !up;
    }
    for (y = 0; y < s; ++y)
        for (x = 0; x < s; ++x)
            if (m[y][x] == 2u) dot(b,(size_t)x+4u,(size_t)y+4u,scale);
}

hps_status_t hps_barcode_make(hps_barcode_kind_t kind, const uint8_t *data,
    size_t length, unsigned int scale, hps_bitmap_t *out)
{
    static const unsigned int counts[5] = {19u,34u,55u,80u,108u};
    static const unsigned int degrees[5] = {7u,10u,15u,20u,26u};
    size_t w, h, stride, i;
    unsigned int v = 0u;
    if (out == NULL) return HPS_ERR_NULL_ARG;
    out->width = out->height = out->stride = 0u;
    if (data == NULL || out->data == NULL) return HPS_ERR_NULL_ARG;
    if (length == 0u || scale == 0u || scale > 8u) return HPS_ERR_OUT_OF_RANGE;
    if (kind == HPS_CODE128_B) {
        if (length > 64u) return HPS_ERR_OUT_OF_RANGE;
        for (i = 0u; i < length; ++i)
            if (data[i] < 32u || data[i] > 126u) return HPS_ERR_INVALID_ARG;
        w = (55u + 11u * length) * scale;
        h = 32u * scale;
    } else if (kind == HPS_QR_L) {
        if (length > 106u) return HPS_ERR_OUT_OF_RANGE;
        while (v < 4u && length > counts[v]-2u) ++v;
        w = (29u + 4u*v)*scale;
        h = w;
    } else return HPS_ERR_UNSUPPORTED;
    stride = (w + 7u)/8u;
    if (h > out->capacity / stride) return HPS_ERR_OVERFLOW;
    out->width = w;
    out->height = h;
    out->stride = stride;
    for (i = 0u; i < h*stride; ++i) out->data[i] = 0u;
    if (kind == HPS_CODE128_B) linear(data,length,scale,out);
    else qr(data,(unsigned int)length,21+4*(int)v,counts[v],degrees[v],scale,out);
    return HPS_OK;
}
