#ifndef HAL_CARD_ICC_COMMAND_H
#define HAL_CARD_ICC_COMMAND_H


typedef struct {

	unsigned char  data_in[512];
	unsigned char command[5 + 1];
	unsigned char  data_out[512];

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
