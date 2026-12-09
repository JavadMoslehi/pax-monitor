#ifndef ISO8583_FIELD_CONTENT_H
#define ISO8583_FIELD_CONTENT_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ISO_CONTENT_ANY = 0, /* Opaque/profile-defined bytes or packed symbols. */
    ISO_CONTENT_A,
    ISO_CONTENT_N,
    ISO_CONTENT_XN,
    ISO_CONTENT_S,
    ISO_CONTENT_AN,
    ISO_CONTENT_AS,
    ISO_CONTENT_NS,
    ISO_CONTENT_ANS,
    ISO_CONTENT_ANP,
    ISO_CONTENT_B,
    ISO_CONTENT_P,
    ISO_CONTENT_Z
} iso8583_field_content_t;

#define ISO8583_FIELD_CONTENT_INIT ISO_CONTENT_ANY

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_FIELD_CONTENT_H */
