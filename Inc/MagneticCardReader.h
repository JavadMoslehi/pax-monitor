#ifndef _MAGNETICCARDREADER_H_
#define _MAGNETICCARDREADER_H_

#include "../Inc/Common.h"
#include "../Inc/Keyboard.h"
#include <posapi.h>
#include "../Inc/CommonTypes.h"

bool magneticCardReader_isSwiped();
int magneticCardReader_open(void);
void magneticCardReader_close(void);
int magneticCardReader_read(char* outputTrack2);
int magneticCardReader_readWithoutWaitting(char* outputTrack2);
void magneticCardReader_reset();
#endif // _MAGNETICCARDREADER_H_
