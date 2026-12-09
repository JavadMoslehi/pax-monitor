#ifndef ISO8583_LEN_TYPE_H
#define ISO8583_LEN_TYPE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ISO_LEN_FIXED  = 0, /* No prefix. */
    ISO_LEN_LVAR   = 1,
    ISO_LEN_LLVAR  = 2,
    ISO_LEN_LLLVAR = 3
} iso8583_len_type_t;

#define ISO8583_LEN_TYPE_INIT ISO_LEN_FIXED

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_LEN_TYPE_H */
