#include "pal/monitor/pal_timer.h"
#include "pal/net/pal_wifi.h"
#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"
#include "hps/encoding/hps_hex.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "app/terminal/terminal.h"
#include "pal/monitor/pal_system.h"
#include "pal/monitor/pal_serial.h"
#include "pal/monitor/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "app/protocol/monitor_ecd_bridge.h"


/* Legacy record used only to load existing TMS and dial-up settings. */
typedef struct {
    hps_cstr_field(tpdu, 4);
    hps_cstr_field(transaction_telephone, 15);
    hps_cstr_field(transaction_ip, 16);
    hps_cstr_field(transaction_port, 5);
    hps_cstr_field(response, 799);
    hps_cstr_field(tmp_min_amount, 12);
    unsigned char update_status;
    hps_cstr_field(tms_telephone, 16);
    hps_cstr_field(tms_ip, 16);
    unsigned short tms_port;
    hps_cstr_field(tms_username, 16);
    hps_cstr_field(tms_password, 16);
    hps_cstr_field(month_day_hour_minute_string_of_last_connection, 8);
    hps_datetime_t lastConnet;
    hps_cstr_field(management_code, 11);
    hps_cstr_field(advertising_text, 191);
} terminal_management_disk_t;

unsigned char g_tms_update_pending;
hps_cstr_field(g_management_dial_prefix, 11);
hps_cstr_field(g_tms_telephone, 16);
hps_cstr_field(g_tms_ip, 16);
unsigned short g_tms_port;
hps_cstr_field(g_tms_username, 16);
hps_cstr_field(g_tms_password, 16);

void terminal_get_management_endpoint(unsigned char connection,
                                      const char **host, unsigned short *port)
{
    const char *address = g_terminal_network_settings.gprs.host_ip;
    unsigned short endpoint_port = g_terminal_network_settings.gprs.host_port;

    if (connection == CONNECTION_TYPE_LAN) {
        address = g_terminal_network_settings.lan.host_ip;
        endpoint_port = g_terminal_network_settings.lan.host_port;
    }
    *host = address[0] ? address : SERVER_IP_CSTR;
    *port = endpoint_port ? endpoint_port : SERVER_PORT_U16;
}

const char *terminal_get_management_telephone(void)
{
    const char *telephone = g_terminal_network_settings.hdlc.telephone_number1;
    return telephone[0] ? telephone : "81094000";
}

bool terminal_connect_to_tms(void) {	
	LOG_DBG(LOG_MOD_TMS, "Go to Tms");
	int n_ret;
	while (true) {
		if ((n_ret = tms_remote_download()) == 0) {
			g_tms_update_pending = false;
			terminal_save_management();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("عملیات TMS انجام شد", "TMS operation completed"));
			pal_system_reboot();
		}
		else if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("عملیات TMS ناموفق بود", "TMS operation failed"), TR("دوباره تلاش کنید", "Try again"))) {
			break;
		}
	}
	return (0 == n_ret);
}
bool terminal_connect_to_tms_and_downloading_and_installing(void) {
	LOG_DBG(LOG_MOD_TMS, "TMS update pending: %s", string_boolalpha(g_tms_update_pending));
	int32_t result = false;
	//uint8_t tryNumber = 3;
	uint8_t try_number = (terminal_config_configuration_server_get_today_try_count() > 0) ? terminal_config_configuration_server_get_today_try_count() : 0;
	LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
	//while (tryNumber--/*true*/) {
	while (try_number--/*true*/) {
		result = tms_download();
		LOG_DBG(LOG_MOD_TMS, "tms_download() result: %d", result);
		switch (result) {
		case TMS_RESULT_DOWNLOAD_SUCCESS:
			LOG_DBG(LOG_MOD_TMS, "TMS update pending: %s", string_boolalpha(g_tms_update_pending));
			g_tms_update_pending = false;
			LOG_DBG(LOG_MOD_TMS, "TMS update pending: %s", string_boolalpha(g_tms_update_pending));
			terminal_save_management();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("عملیات TMS انجام شد", "TMS operation completed"));
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
			pal_system_reboot();
			break;

		case TMS_RESULT_USER_CANCELED:
			LOG_DBG(LOG_MOD_TMS, "Canceled by user for continuting, TMS update pending: %s", string_boolalpha(g_tms_update_pending));
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
			try_number = 0;
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
			terminal_config_configuration_server_set_today_try_count(0);
			terminal_config_save_file();
			break;

		default:
			if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("عملیات TMS ناموفق بود", "TMS operation failed"), TR("دوباره تلاش کنید", "Try again"))) {
				LOG_MARK(LOG_MOD_TMS);
				LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
				try_number = 0;
				LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
				return result;
			}
			break;
		}
	}
	LOG_DBG(LOG_MOD_TMS, "tms_download() result: %d", result);
	LOG_DBG(LOG_MOD_TMS, "TMS update pending: %s", string_boolalpha(g_tms_update_pending));
	return result;
}

static bool terminal_exchange_management(transaction_t *transaction, unsigned function_code, const char *stage) {
	const char *error;
	const char *failure_phase;

	transaction->reference.stan = terminal_config_management_stan();
	if (transaction->reference.stan <= 0) {
		transaction->result.communication_error = COMM_ERR_NOSETTING;
		failure_phase = "save_stan";
		error = TR("ذخیره شماره پیگیری انجام نشد", "Could not save STAN");
		goto failed;
	}
	LOG_INFO(LOG_MOD_TERM_CHG, "0800 connecting: function=%u stan=%d mac_source=%s",
	         function_code, transaction->reference.stan,
	         terminal_config_has_working_keys() ? "working" : "initial");

	if (!net_connect()) {
		transaction->result.communication_error = COMM_ERR_NOSERVER;
		error = TR("اتصال به سرور برقرار نشد", "Could not connect to server");
		failure_phase = "connect";
	} else {
		LOG_INFO(LOG_MOD_TERM_CHG, "0800 transport connected: "
			"function=%u stan=%d; "
			"starting message exchange",
		         function_code,
			transaction->reference.stan);

		if (net_send(transaction)) {
			if (transaction->result.action_code == 0) {
				LOG_INFO(LOG_MOD_TERM_CHG, "0800 response accepted: function=%u stan=%d response_code=%02d",
				         function_code, transaction->reference.stan, transaction->result.action_code);
				return true;
			}
			LOG_ERR(LOG_MOD_TERM_CHG, 
				"transaction->result.action_code: %02d",
				transaction->result.action_code);
			failure_phase = "response";
			error = TR("درخواست توسط سرور رد شد", "Server rejected the request");
		} else {
			failure_phase = "exchange";
			if (transaction->result.communication_error == COMM_ERR_RECEIVETIMEOUT) {
				failure_phase = "receive_timeout";
				error = TR("مهلت دریافت پاسخ تمام شد", "Server response timed out");
			} else {
				error = TR("تبادل پیام با سرور ناموفق بود", "Server message exchange failed");
			}
		}
	}

failed:
	LOG_ERR(LOG_MOD_TERM_CHG, "0800 stopped: function=%u stan=%d stage=%s comm_error=%d response_code=%d",
	        function_code, transaction->reference.stan, failure_phase,
	        (int)transaction->result.communication_error, transaction->result.action_code);
	(void)failure_phase;
	(void)function_code;
	net_disconnect();
	g_connect_to_management = 0;
	net_post_disconnect();
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, stage, error);
	return false;
}

/* Only the idle scheduler observes this gate. Menu requests remain immediate. */
static bool management_failed;
static bool preparation_failed;
static bool probe_pending;
static uint32_t last_probe_ms;
static unsigned char last_probe_network;
static unsigned char failed_network;
static uint32_t management_failed_ms;

bool terminal_management_auto_ready(void)
{
    const unsigned char network = terminal_config_get_connection_type();
    const uint32_t now = pal_timer_get_count();
    long state = 0;
    if (probe_pending && network == last_probe_network &&
        (uint32_t)(now - last_probe_ms) < 1000u) return false;
    last_probe_ms = now;
    last_probe_network = network;
    probe_pending = true;
    if (management_failed && network == failed_network &&
        (uint32_t)(now - management_failed_ms) < (preparation_failed && network != CONNECTION_TYPE_HDLC ? 10000u : 300000u))
        return false;
    if (management_failed && preparation_failed && network == failed_network &&
        network == CONNECTION_TYPE_GPRS && pal_net_cellular_check() != 0)
        return false;
    if (network == CONNECTION_TYPE_WIFI)
        return pal_wifi_poll_saved_link() == SUCCESSFULL;
    if (network == CONNECTION_TYPE_LAN)
        return pal_net_ethernet_get(NULL, NULL, NULL, NULL, &state) == 0 && (state & 1L) != 0;
    return true;
}

static int terminal_run_management(unsigned char updating_mode, bool b_do_print) {
	const bool keys_only = updating_mode == TERMINAL_CONFIG_GET_KEYS_ONLY;
    if (keys_only && !terminal_has_business_id()) return false;
	(void)b_do_print;
	m_force_disconnect = true;
	g_connect_to_management = 1;
	if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
		LOG_INFO(LOG_MOD_TERM_CHG, "Terminal configuration started: network=dialup");
	}
	else {
		const char* host;
		uint16_t port;
		unsigned char connection = terminal_config_get_connection_type();
		terminal_get_management_endpoint(connection, &host, &port);
		LOG_INFO(LOG_MOD_TERM_CHG,
			"Terminal configuration started: "
			"network: %s "
			"transport: %s "
			"endpoint: %s:%u",
			net_connection_type_name(connection),
			terminal_config_get_ssl_status() ? "tls" : "tcp",
			host,
			(unsigned int)port);
	}
	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1,
	               terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS
	                   ? TR("در حال آماده‌سازی اتصال سیم‌کارت", "Preparing mobile data")
	                   : TR("آماده‌سازی اتصال شبکه", "Preparing network connection"));
	if ((terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI &&
         pal_wifi_poll_saved_link() != SUCCESSFULL) || !net_preconnect(false)) {
        preparation_failed = true;
		LOG_ERR(LOG_MOD_TERM_CHG, "0800 stopped: function=%u stage=network_prepare network=%s",
                keys_only ? 996u : 995u,
		        net_connection_type_name(terminal_config_get_connection_type()));
		g_connect_to_management = 0;
		net_post_disconnect();
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("شبکه آماده اتصال نیست", "Network is not ready"));
		return false;
	}


    transaction_t terminal_information;
    if (!keys_only) {
    	terminal_information = transaction_make(isoManagement, ECD_MGMT_PROC_GET_INFO);
    	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("دریافت اطلاعات پایانه", "Get terminal information"));
    	if (!terminal_exchange_management(&terminal_information, 995u, TR("دریافت اطلاعات پایانه", "Get terminal information"))) {
    		LOG_ERR(LOG_MOD_TERM_CHG, "terminal_information not successfull");
    		return false;
    	}
    	net_disconnect();

    	if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC && !net_preconnect(false)) {
    		LOG_ERR(LOG_MOD_TERM_CHG, "0800 stopped: function=996 stage=network_prepare network=dialup");
    		g_connect_to_management = 0;
    		net_post_disconnect();
    		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("دریافت کلیدهای پایانه", "Get terminal keys"),
    		               TR("تماس با مرکز برقرار نشد", "Could not dial the server"));
    		return false;
    	}

    }
	transaction_t terminal_key = transaction_make(isoManagement, ECD_MGMT_PROC_GET_KEYS);
	hps_cstr_copy_padded(terminal_key.terminal_id, keys_only ? terminal_config_get_main_terminal_id() : terminal_information.terminal_id, sizeof(terminal_key.terminal_id) - 1);

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("دریافت کلیدهای پایانه", "Get terminal keys"));
	if (!terminal_exchange_management(&terminal_key, 996u, TR("دریافت کلیدهای پایانه", "Get terminal keys"))) {
		LOG_ERR(LOG_MOD_TERM_CHG, "Error in recieving get terminal keys");
		return false;
	}

	net_disconnect();
	g_connect_to_management = 0;
	net_post_disconnect();
	if (!terminal_config_save_file()) {
		LOG_ERR(LOG_MOD_TERM_CHG, "Terminal configuration stopped: stage=save_settings");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("ذخیره تنظیمات انجام نشد", "Could not save settings"));
		return false;
	}
	LOG_INFO(LOG_MOD_TERM_CHG, "Terminal configuration complete: keys_only=%d settings_saved=1", (int)keys_only);
	show_message_box(TR("راه اندازی پایانه انجام شد", "Terminal setup complete"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_ANY_KEY);
	return true;
}

int terminal_connect_to_management(unsigned char mode, bool print)
{
    const unsigned char network = terminal_config_get_connection_type();
    int result;
    preparation_failed = false;
    result = terminal_run_management(mode, print);
    management_failed = !result;
    if (!result) {
        failed_network = network;
        management_failed_ms = pal_timer_get_count();
    }
    return result;
}

static bool terminal_read_management_record(terminal_management_disk_t *record)
{
    file_management *file = file_management_open_file(FILE_NAME_OF_MANAGEMENT_CENTER);
    bool loaded;

    if (!file) return false;
    loaded = file_management_read_from_file(file, record, sizeof(*record)) == sizeof(*record);
    file_management_close_file(file);
    return loaded;
}

bool terminal_load_management(void)
{
    terminal_management_disk_t record;
    bool loaded = terminal_read_management_record(&record);

    if (!loaded) hps_zero_obj(record);
    hps_copy_obj(g_tms_update_pending, record.update_status);
    hps_copy_obj(g_management_dial_prefix, record.management_code);
    hps_copy_obj(g_tms_telephone, record.tms_telephone);
    hps_copy_obj(g_tms_ip, record.tms_ip);
    hps_copy_obj(g_tms_port, record.tms_port);
    hps_copy_obj(g_tms_username, record.tms_username);
    hps_copy_obj(g_tms_password, record.tms_password);
    hps_secure_zero(&record, sizeof(record));
    return loaded;
}

void terminal_save_management(void)
{
    terminal_management_disk_t record;
    file_management *file;

    if (!terminal_read_management_record(&record)) hps_zero_obj(record);
    hps_copy_obj(record.update_status, g_tms_update_pending);
    hps_copy_obj(record.management_code, g_management_dial_prefix);
    hps_copy_obj(record.tms_telephone, g_tms_telephone);
    hps_copy_obj(record.tms_ip, g_tms_ip);
    hps_copy_obj(record.tms_port, g_tms_port);
    hps_copy_obj(record.tms_username, g_tms_username);
    hps_copy_obj(record.tms_password, g_tms_password);
    file = file_management_open_file(FILE_NAME_OF_MANAGEMENT_CENTER);
    if (!file) file = file_management_create_file(FILE_NAME_OF_MANAGEMENT_CENTER);
    if (!file || file_management_write_in_file(file, &record, sizeof(record)) != sizeof(record)) {
        LOG_WARN(LOG_MOD_CONFIG, "Could not save legacy TMS settings");
    }
    if (file) file_management_close_file(file);
    hps_secure_zero(&record, sizeof(record));
}
void merchant_reset_app_all(void) {
	transaction_set_ok_last_transaction();
	m_force_disconnect = true;
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("تراکنش موفق", "Transaction successful"));
}
void merchant_print_cnn_settings(void) {
	hps_cstr_field(sz_buffer, 1000);
	hps_cstr_define(tmp, 9);
	hps_cstr_define(tmp_baudrate, 9);
	DEBUGDWORD(terminal_config_get_connection_type());

	switch (g_device_model) {
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		hps_cstr_field(sz_subnet, 16);
		hps_cstr_field(sz_gateway, 16);
		hps_cstr_field(sz_local_ip, 16);

		bool bDHCP = hps_cstr_compare(g_terminal_network_settings.lan.sub_network_mask, "255.255.255.255") == 0;
		if (bDHCP) {
			pal_net_ethernet_get(sz_local_ip, sz_subnet, sz_gateway, 0, 0);
		}
		//=========================================================================================
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
			hps_cstr_copy(tmp, sizeof(tmp), "Dial");
		}
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
			hps_cstr_copy(tmp, sizeof(tmp), "LAN");
		}
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			hps_cstr_copy(tmp, sizeof(tmp), "GPRS");
		}
		else {
			hps_cstr_copy(tmp, sizeof(tmp), "UNKHOWN!");
		}

		switch (g_terminal_network_settings.hdlc.baudrate) {
		case 0:
			hps_cstr_copy(tmp_baudrate, sizeof(tmp_baudrate), "1200");
			break;
		case 1:
			hps_cstr_copy(tmp_baudrate, sizeof(tmp_baudrate), "2400");
			break;
		case 2:
			hps_cstr_copy(tmp_baudrate, sizeof(tmp_baudrate), "9600");
			break;
		default:
			hps_cstr_copy(tmp_baudrate, sizeof(tmp_baudrate), "UNKHOWN");
			break;

		}
		//sprintf(szBuffer,
		//	"Dial Settings\n			\
		//	Tel Number 1: %s\n			\
		//	Tel Number 2: %s\n			\
		//	Centre Code: %s\n			\
		//	Baudrate: %s\n				\
		//								\
		//	GPRS Settings\n				\
		//	Host IP: %s\n				\
		//	Host Port: %d\n				\
		//	SSL: %s\n					\
		//	APN: %s\n					\
		//								\
		//	Active Connection: %s \n\n\n",
		//	//======================================================================================================
		//	terminalConfig.hdlc.telephoneNumber1,
		//	terminalConfig.hdlc.telephoneNumber2,
		//	tmp_baudrate,
		//	//======================================================================================================
		//	terminalConfig.gprs.hostIP,
		//	terminalConfig.gprs.hostPort,
		//	terminalConfig.sslStatus ? "Yes" : "No",
		//	terminalConfig.gprs.apn,
		//	//======================================================================================================
		//	tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "GPRS"*/);




		//Lan Settings\nHost IP : %s\nHost Port : %d\nSSL : %s\nDHCP : %s\nLocal IP : %s\nLocal Port : %d\nGateway : %s\nSubnet : %s\n

		hps_cstr_format(sz_buffer, sizeof(sz_buffer),
			"Dial Settings\n			\
			Tel Number 1: %s\n			\
			Tel Number 2: %s\n			\
			Centre Code: %s\n			\
			Baudrate: %s\n				\
										\
			Lan Settings\n				\
			Host IP : %s\n				\
			Host Port : %d\n			\
			SSL : %s\n					\
			DHCP : %s\n					\
			Local IP : %s\n				\
			Local Port : %d\n			\
			Gateway : %s\n				\
			Subnet : %s\n				\
										\
			GPRS Settings\n				\
			Host IP: %s\n				\
			Host Port: %d\n				\
			SSL: %s\n					\
			APN: %s\n					\
										\
			Active Connection: %s \n\n\n",
			//======================================================================================================
			g_terminal_network_settings.hdlc.telephone_number1,
			g_terminal_network_settings.hdlc.telephone_number2,
			g_management_dial_prefix,
			tmp_baudrate,
			//======================================================================================================
			g_terminal_network_settings.lan.host_ip,
			g_terminal_network_settings.lan.host_port,
			terminal_config_get_ssl_status() ? "Yes" : "No",
			bDHCP ? "Yes" : "No",
			bDHCP ? sz_local_ip : g_terminal_network_settings.lan.local_ip,
			g_terminal_network_settings.lan.local_port,
			bDHCP ? sz_gateway : g_terminal_network_settings.lan.broadcast_ip_address,
			bDHCP ? sz_subnet : g_terminal_network_settings.lan.sub_network_mask,
			//=====================================================================================
			g_terminal_network_settings.gprs.host_ip,
			g_terminal_network_settings.gprs.host_port,
			terminal_config_get_ssl_status() ? "Yes" : "No",
			g_terminal_network_settings.gprs.apn,
			//======================================================================================================
			tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "GPRS"*/);
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		hps_cstr_field(sz_subnet, 16);
		hps_cstr_field(sz_gateway, 16);
		hps_cstr_field(sz_local_ip, 16);
		
		bool bDHCP = hps_cstr_compare(g_terminal_network_settings.lan.sub_network_mask, "255.255.255.255") == 0;
		if (bDHCP) {
			pal_net_ethernet_get(sz_local_ip, sz_subnet, sz_gateway, 0, 0);
		}
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC)
			hps_cstr_copy(tmp, sizeof(tmp), "Dial");
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN)
			hps_cstr_copy(tmp, sizeof(tmp), "LAN");
		else
			hps_cstr_copy(tmp, sizeof(tmp), "UNKHOWN!");
		
		switch (g_terminal_network_settings.hdlc.baudrate) {
		case 0:
			hps_cstr_copy(tmp_baudrate, sizeof(tmp_baudrate), "1200");
			break;
		case 1:
			hps_cstr_copy(tmp_baudrate, sizeof(tmp_baudrate), "2400");
			break;
		case 2:
			hps_cstr_copy(tmp_baudrate, sizeof(tmp_baudrate), "9600");
			break;
		default:
			hps_cstr_copy(tmp_baudrate, sizeof(tmp_baudrate), "UNKHOWN");
			break;
		
		}
		
		hps_cstr_format(sz_buffer, sizeof(sz_buffer), "Lan Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nDHCP: %s\nLocal IP: %s\nLocal Port: %d\nGateway: %s\nSubnet: %s\nDial Settings\nTel Number 1: %s\nTel Number 2: %s\nCentre Code: %s\nBaudrate: %s\nActive Connection: %s\n\n\n",
			g_terminal_network_settings.lan.host_ip, g_terminal_network_settings.lan.host_port, terminal_config_get_ssl_status() ? "Yes" : "No", bDHCP ? "Yes" : "No", bDHCP ? sz_local_ip : g_terminal_network_settings.lan.local_ip, g_terminal_network_settings.lan.local_port,
			bDHCP ? sz_gateway : g_terminal_network_settings.lan.broadcast_ip_address, bDHCP ? sz_subnet : g_terminal_network_settings.lan.sub_network_mask, g_terminal_network_settings.hdlc.telephone_number1, g_terminal_network_settings.hdlc.telephone_number2,
			g_management_dial_prefix, tmp_baudrate, tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "Lan"*/);
	}
	break;
	case DEVICE_MODEL_D210_COLOR:
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
			hps_cstr_format(sz_buffer, sizeof(sz_buffer), "WIFI Settings \nSSL: %s\nlocal IP: %s\nActive Connection: WIFI",
				terminal_config_get_ssl_status() ? "Yes" : "No", g_terminal_network_settings.wifi.local_ip);
		}
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			hps_cstr_format(sz_buffer, sizeof(sz_buffer), "GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s\nActive Connection: GPRS",
				g_terminal_network_settings.gprs.host_ip, g_terminal_network_settings.gprs.host_port, terminal_config_get_ssl_status() ? "Yes" : "No", g_terminal_network_settings.gprs.apn);
		}
		break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			hps_cstr_format(sz_buffer, sizeof(sz_buffer), "GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s\nActive Connection: GPRS",
				g_terminal_network_settings.gprs.host_ip, g_terminal_network_settings.gprs.host_port, terminal_config_get_ssl_status() ? "Yes" : "No", g_terminal_network_settings.gprs.apn);
		}
		break;
	default:
		hps_cstr_format(sz_buffer, sizeof(sz_buffer),
			"GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s",
			g_terminal_network_settings.gprs.host_ip,
			g_terminal_network_settings.gprs.host_port,
			terminal_config_get_ssl_status() ? "Yes" : "No",
			g_terminal_network_settings.gprs.apn);
		break;
	}
	
	printer_print_line(sz_buffer, 'c');
	printer_print_shaparak_logo(true);
	printform_print_force(false, false);
}
bool merchant_set_confirmation_transaction_status() {
	if (ui_change_confirmation_transaction_status()) {
		terminal_config_save_file();
		return true;
	}
	return false;	
}


