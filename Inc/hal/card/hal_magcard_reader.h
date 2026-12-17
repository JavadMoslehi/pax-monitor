#ifndef _MAGNETICCARDREADER_H_
#define _MAGNETICCARDREADER_H_

#include "hps/base/hps_common.h"

bool magnetic_card_reader_is_swiped();
int magnetic_card_reader_open(void);
void magnetic_card_reader_close(void);
int magnetic_card_reader_read(char* outputTrack2);
int magnetic_card_reader_try_read(char* outputTrack2);
void magnetic_card_reader_reset();

#endif // _MAGNETICCARDREADER_H_
