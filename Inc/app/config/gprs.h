#ifndef APP_CONFIG_GPRS_H
#define APP_CONFIG_GPRS_H
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"


typedef struct {
	hps_cstr_field(apn, 16);
	hps_cstr_field(host_ip, 16);
	unsigned short host_port;
	unsigned short local_port;
	hps_vec_storage(reserved, char, 29);
	unsigned char saved_setup_type; /* Explicit network selection stored by the setup wizard. */
} cellular_settings_t;

#endif /* APP_CONFIG_GPRS_H */
