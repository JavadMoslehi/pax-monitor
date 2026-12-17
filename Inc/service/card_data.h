#ifndef SERVICE_CARD_DATA_H
#define SERVICE_CARD_DATA_H
const char *card_get_issuer_bank_name_utf8(const char *bin);
void common_extract_card_number(char *track2, char *cardno);
void common_extract_emv_card_number(char *track2, char *cardno);
void common_extract_expire_date(char *track2, char *expiredate);
void common_format_track2_data(char *track2, char *output);
#endif
