#include "app/protocol/tms_comm_params.h"
#include "app/config/terminal_config.h"
#include "hal/device/hal_hw_spec.h"

uint8_t tms_communication_parameters_get_connection_type() {
	uint8_t by_connection_type = CONN_TYPE_GPRS;
	switch (terminal_config_get_connection_type()) {
	case CONNECTION_TYPE_GPRS:
		by_connection_type = CONN_TYPE_GPRS;
		break;

	case CONNECTION_TYPE_HDLC:
		by_connection_type = CONN_TYPE_PPP;
		break;

	case CONNECTION_TYPE_LAN:
		by_connection_type = CONN_TYPE_ETHERNET;
		break;

	case CONNECTION_TYPE_WIFI:
		by_connection_type = CONN_TYPE_WIFI;
		break;

	default:
		switch (g_device_model) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			by_connection_type = CONN_TYPE_GPRS;
			break;
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			by_connection_type = CONN_TYPE_ETHERNET;
			break;
		}
		break;
	}
	return by_connection_type;
}
