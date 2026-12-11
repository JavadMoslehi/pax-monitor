#ifndef APP_CONFIG_DYNAMIC_PASSWORD_H
#define APP_CONFIG_DYNAMIC_PASSWORD_H

#include "app/time/date_time_type.h"

typedef struct {
	unsigned char has_been_entered_wrong_by_user;
	char wrong_times_by_user;
	DateTime startingLockDateTime;
	DateTime endingLockDateTime;
} dynamic_password;

#endif /* APP_CONFIG_DYNAMIC_PASSWORD_H */
