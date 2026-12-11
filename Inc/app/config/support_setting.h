#ifndef APP_CONFIG_SUPPORT_SETTING_H
#define APP_CONFIG_SUPPORT_SETTING_H

#include "app/config/dynamic_password.h"

typedef struct {
	int static_password;
	dynamic_password dynamicPassword;
	//char secretPassword[5 + 1];
} support_setting;

#endif /* APP_CONFIG_SUPPORT_SETTING_H */
