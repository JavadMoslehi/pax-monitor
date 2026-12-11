#ifndef PAL_CARD_PAL_APDU_COMMAND_H
#define PAL_CARD_PAL_APDU_COMMAND_H


#ifdef __cplusplus
extern "C" {
#endif

#define COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH 512
typedef struct {
    unsigned char Command[4];
    unsigned short Lc;
    unsigned char DataIn[COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH];
    unsigned short Le;
} command_apdu;
#ifdef __cplusplus
}
#endif

#endif
