#ifndef ISO8583_PAD_H
#define ISO8583_PAD_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ISO_PAD_NONE         = 0,
    ISO_PAD_LEFT_ZERO    = 1,
    ISO_PAD_RIGHT_F      = 2,
    ISO_PAD_RIGHT_ZERO   = 3,
    ISO_PAD_RIGHT_SPACE  = 4,
    ISO_PAD_LEFT_SPACE   = 5,
    ISO_PAD_LEFT_F       = 6
} iso8583_pad_t;

#define ISO8583_PAD_INIT ISO_PAD_NONE

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_PAD_H */
