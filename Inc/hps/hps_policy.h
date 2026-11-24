#ifndef HPS_POLICY_H
#define HPS_POLICY_H

/*
 * hps_policy.h — Reusable, domain-agnostic character & element policies.
 *
 * Character policy signature:  bool (*hps_char_policy_fn)(char ch)
 * Element policy signature:    bool (*hps_elem_policy_fn)(const void *elem)
 *
 * Policies are plain function pointers, so sharing one policy across dozens
 * of typed fields adds zero duplicated code to flash/ROM.
 */

#include "hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef bool (*hps_char_policy_fn)(char ch);
typedef bool (*hps_elem_policy_fn)(const void *elem);

/* Built-in ASCII character policies (locale-independent, signed-char safe) */
bool hps_char_any(char ch);
bool hps_char_ascii(char ch);
bool hps_char_printable(char ch);
bool hps_char_graphical(char ch);
bool hps_char_digit(char ch);          /* '0'..'9' */
bool hps_char_alpha_lower(char ch);    /* 'a'..'z' */
bool hps_char_alpha_upper(char ch);    /* 'A'..'Z' */
bool hps_char_alpha(char ch);          /* 'A'..'Z', 'a'..'z' */
bool hps_char_alnum(char ch);          /* alpha or digit */
bool hps_char_alnum_space(char ch);    /* alnum or ' ' */
bool hps_char_hex_upper(char ch);      /* '0'..'9', 'A'..'F' */
bool hps_char_hex_lower(char ch);      /* '0'..'9', 'a'..'f' */
bool hps_char_hex(char ch);            /* '0'..'9', 'A'..'F', 'a'..'f' */
bool hps_char_ipv4(char ch);           /* '0'..'9', '.' */
bool hps_char_phone(char ch);          /* '0'..'9', '+', '-', ' ' */
bool hps_char_identifier(char ch);     /* alnum, '_', '-' */

/* Built-in generic element policies */
bool hps_elem_any(const void *elem);
bool hps_elem_u8_nonzero(const void *elem);
bool hps_elem_u8_ascii(const void *elem);

#ifdef __cplusplus
}
#endif

#endif /* HPS_POLICY_H */
