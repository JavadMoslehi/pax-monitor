#ifndef HAL_CARD_ICC_COMMAND_H
#define HAL_CARD_ICC_COMMAND_H
#include "hps/container/hps_fixed_vec.h"


typedef struct {

	hps_vec_storage(data_in, unsigned char, 512);
	hps_vec_storage(command, unsigned char, 5 + 1);
	hps_vec_storage(data_out, unsigned char, 512);

	unsigned char com_type;

	unsigned short data_in_len;  // absolute data in len
	unsigned short command_len; // absolute Command len
	unsigned short Lc;
	unsigned short le;
	unsigned short len_out;

	unsigned char  SWA;
	unsigned char  SWB;

} icc_command;

#endif /* HAL_CARD_ICC_COMMAND_H */
