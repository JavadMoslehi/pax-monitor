#ifndef APP_CONFIG_HDLC_H
#define APP_CONFIG_HDLC_H
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"


typedef struct { 
	hps_cstr_field(telephone_number1, 16);
	hps_cstr_field(telephone_number2, 16);
	hps_vec_storage(nii, unsigned char, 5);
	unsigned char tone_status;
	unsigned char baudrate;
	hps_vec_storage(reserved, char, 27);
} dialup_settings_t;

#endif /* APP_CONFIG_HDLC_H */
