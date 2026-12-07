#include "hps/base/hps_policy.h"

/* ==================== Built-in Policies ==================== */

bool hps_char_any(char ch)         { (void)ch; return true; }
bool hps_char_ascii(char ch)       { return ((unsigned char)ch) <= 0x7Fu; }
bool hps_char_printable(char ch)   { const unsigned char u = (unsigned char)ch; return (u >= 0x20u && u <= 0x7Eu); }
bool hps_char_graphical(char ch)   { const unsigned char u = (unsigned char)ch; return (u >= 0x21u && u <= 0x7Eu); }
bool hps_char_digit(char ch)       { return (ch >= '0' && ch <= '9'); }
bool hps_char_alpha_lower(char ch) { return (ch >= 'a' && ch <= 'z'); }
bool hps_char_alpha_upper(char ch) { return (ch >= 'A' && ch <= 'Z'); }
bool hps_char_alpha(char ch)       { return hps_char_alpha_lower(ch) || hps_char_alpha_upper(ch); }
bool hps_char_alnum(char ch)       { return hps_char_alpha(ch) || hps_char_digit(ch); }
bool hps_char_alnum_space(char ch) { return hps_char_alnum(ch) || (ch == ' '); }
bool hps_char_hex_upper(char ch)   { return hps_char_digit(ch) || (ch >= 'A' && ch <= 'F'); }
bool hps_char_hex_lower(char ch)   { return hps_char_digit(ch) || (ch >= 'a' && ch <= 'f'); }
bool hps_char_hex(char ch)         { return hps_char_hex_upper(ch) || hps_char_hex_lower(ch); }
bool hps_char_ipv4(char ch)        { return hps_char_digit(ch) || (ch == '.'); }
bool hps_char_phone(char ch)       { return hps_char_digit(ch) || (ch == '+') || (ch == '-') || (ch == ' '); }
bool hps_char_identifier(char ch)  { return hps_char_alnum(ch) || (ch == '_') || (ch == '-'); }

bool hps_elem_any(const void *elem)        { (void)elem; return true; }
bool hps_elem_u8_nonzero(const void *elem) { return elem && (*(const unsigned char *)elem != 0u); }
bool hps_elem_u8_ascii(const void *elem)   { return elem && (*(const unsigned char *)elem <= 0x7Fu); }
