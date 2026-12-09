#ifndef ISO8583_LENGTH_ENCODING_H
#define ISO8583_LENGTH_ENCODING_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ISO_LENGTH_ASCII = 0,
    ISO_LENGTH_BCD,
    ISO_LENGTH_UINT8,
    ISO_LENGTH_UINT16_BE
} iso8583_length_encoding_t;

#define ISO8583_LENGTH_ENCODING_INIT ISO_LENGTH_ASCII

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_LENGTH_ENCODING_H */
