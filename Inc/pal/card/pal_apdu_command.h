#ifndef PAL_CARD_PAL_APDU_COMMAND_H
#define PAL_CARD_PAL_APDU_COMMAND_H
#include "hps/container/hps_fixed_vec.h"


#ifdef __cplusplus
extern "C" {
#endif

#define COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH 512
typedef struct {
    hps_vec_storage(Command, unsigned char, 4);
    unsigned short Lc;
    hps_vec_storage(DataIn, unsigned char, COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH);
    unsigned short Le;
} command_apdu;
#ifdef __cplusplus
}
#endif

#endif
