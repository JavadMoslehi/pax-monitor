#include <posapi.h>
#include "build/product_version.h"
#include "pal/monitor/pal_system.h"

const APPINFO AppInfo = {
	"PosApp Application",
	"APP-TEST",
	VERSION_APN,//"2.4",
	"KICCC - IT Section",
	"User Friendly Application for Monitor POS Devices",
	"",
	0,
	0,
	0,
	""
};

int event_main(ST_EVENT_MSG *msg) {
	pal_system_init();
	return 0;
}

