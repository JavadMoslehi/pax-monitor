#ifndef APP_CONFIG_DYNAMIC_PASSWORD_H
#define APP_CONFIG_DYNAMIC_PASSWORD_H

#include "hps/time/hps_datetime_type.h"

typedef struct {
	unsigned char has_been_entered_wrong_by_user;
	char wrong_times_by_user;
	hps_datetime_t startingLockDateTime;
	hps_datetime_t endingLockDateTime;
} dynamic_password;

#endif /* APP_CONFIG_DYNAMIC_PASSWORD_H */
