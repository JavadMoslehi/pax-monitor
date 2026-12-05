#include "../Inc/MagneticCardReader.h"
#include "pal/pal_magcard.h"



bool magneticCardReader_isSwiped() {
	return (pal_magcard_swiped() == 0);
}
int magneticCardReader_open(void) {
	pal_magcard_open();
	return 1;
}
void magneticCardReader_close(void) {
	pal_magcard_close();
}
int magneticCardReader_read(char* outputTrack2) {
	Timer timer;
	timer_start(timer_timer(&timer, 0, 15 SECONDS));
	//magneticCardReader_reset();
	while (pal_magcard_swiped() != 0) {// no swipe?
		if (keyboard_isPressedCancleKey()) {// if cancel is pressed just return		
			return 0;
		}
		if (timer_isTimedOut(&timer)) {// if timeout's been reached return BUGGY
			return 0;
		}
	}
	unsigned char uRet = pal_magcard_read(0, (unsigned char*)outputTrack2, 0);
	if (!uRet) {// ERROR reading card
		// any error handling
		return 0;
	}
	return (uRet & 0x02); // if Track2 data has been read successfully
}
int magneticCardReader_readWithoutWaitting(char* outputTrack2) {
	unsigned char uRet;
	if (pal_magcard_swiped() != 0) {// no swipe? just return
		return 0;
	}

	

	uRet = pal_magcard_read(0, (unsigned char *)outputTrack2, 0);
	

	magneticCardReader_reset();

	if (!uRet) {// ERROR reading card
		// any error handling
		return 0;
	}
	return (uRet & 0x02); // if Track2 data has been read successfully
}
void magneticCardReader_reset() {
	pal_magcard_reset();
}


