#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"
#include <posapi.h>
#include "app/base/primitive_types.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "pal/monitor/pal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "pal/sdk/UI.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
#include "pal/sdk/Wifi.h"

/* ==========================================================================
 * 1. Low-Level PAX Wi-Fi Module Wrappers
 * ========================================================================== */

int wifi_open_wifi_module(void) {
    return WifiOpen();
}

int wifi_close_wifi_module(void) {
    return WifiClose();
}

int wifi_scan(ST_WIFI_AP *outputWifiInformation, int number_of_wifi_information) {
    return WifiScan(outputWifiInformation, number_of_wifi_information);
}

int wifi_connect_to_wifi_information(ST_WIFI_AP *wifiInformation, ST_WIFI_PARAM *wifiParameter) {
    return WifiConnect(wifiInformation, wifiParameter);
}

int wifi_get_current_status_of_wifi_information(ST_WIFI_AP *outputWifiInformation) {
    return WifiCheck(outputWifiInformation);
}

int wifi_dis_connect_from_current_wifi_information(void) {
    return WifiDisconnect();
}

int wifi_copy_ip_address_format_for_wifi(unsigned char *destination_ip_address, unsigned char *source_ip_address) {
    int i;
    int j = 0;
    int count = 0;
    hps_vec_storage(tmp, unsigned char, 4);

    if (!destination_ip_address || !source_ip_address) {
        return FAIL;
    }

    hps_zero_obj(tmp);
    for (i = 0; i < 16; ++i) {
        if (source_ip_address[i] != '.' && source_ip_address[i] != '\0') {
            if (j < 3) {
                tmp[j++] = source_ip_address[i];
            }
        } else {
            if (count < 4) {
                destination_ip_address[count++] = (unsigned char)hps_cstr_to_int((char *)tmp);
            }
            hps_zero_obj(tmp);
            j = 0;
            if (source_ip_address[i] == '\0') {
                break;
            }
        }
    }
    return SUCCESSFULL;
}

int wifi_is_connected_wifi_information(void) {
    ST_WIFI_AP ap;
    hps_zero_obj(ap);
    return (wifi_get_current_status_of_wifi_information(&ap) > 0) ? SUCCESSFULL : FAIL;
}

/* ==========================================================================
 * 2. Decoupled Wi-Fi Configuration State & Persistence Hook
 * ========================================================================== */
static wifi_connection_config_t      s_wifi_cfg;
static unsigned char             s_wifi_dhcp_flag = DHCP_IP;
static const wifi_config_ops_t  *s_wifi_cfg_ops   = NULL;
static bool s_wifi_auto_enabled = true;
static bool s_wifi_poll_started;
static bool s_wifi_link_ready;
static bool s_wifi_associating;
static bool s_wifi_retry_pending;
static bool s_wifi_waiting_for_ip;
static bool s_wifi_dhcp_started;
static uint32_t s_wifi_last_poll;
static uint32_t s_wifi_attempt_time;

void wifi_bind_config_ops(const wifi_config_ops_t *ops) {
    s_wifi_cfg_ops = ops;
    if (s_wifi_cfg_ops && s_wifi_cfg_ops->load_config) {
        s_wifi_cfg_ops->load_config(&s_wifi_cfg, &s_wifi_dhcp_flag);
    }
}

int wifi_set_wifi_connection_config(wifi_connection_config_t *cfg)
{
    if (!cfg || !s_wifi_cfg_ops || !s_wifi_cfg_ops->save_config ||
        !s_wifi_cfg_ops->save_config(cfg)) {
        return FAIL;
    }
    s_wifi_cfg = *cfg;
    return SUCCESSFULL;
}

void wifi_get_wifi_connection_config(wifi_connection_config_t *cfg) {
    if (!cfg) return;
    if (s_wifi_cfg_ops && s_wifi_cfg_ops->load_config) {
        s_wifi_cfg_ops->load_config(&s_wifi_cfg, &s_wifi_dhcp_flag);
    }
    *cfg = s_wifi_cfg;
}

void wifi_reset_wifi_connection_config(void) {
    hps_zero_obj(s_wifi_cfg);
    if (s_wifi_cfg_ops && s_wifi_cfg_ops->reset_config) {
        s_wifi_cfg_ops->reset_config();
    }
}

/* ==========================================================================
 * 3. Modular DRY Helpers for Connection, DHCP, AP Selection & Config Save
 * ========================================================================== */

static void wifi_build_connect_param(const ST_WIFI_AP *apInfo,
                                   const char *password,
                                   const wifi_connection_config_t *cfg,
                                   unsigned char dhcp_status,
                                   ST_WIFI_PARAM *outParam) {
    hps_zero_obj(*outParam);

    if (dhcp_status == STATIC_IP && cfg) {
        outParam->DhcpEnable = 0;
        wifi_copy_ip_address_format_for_wifi((unsigned char *)outParam->Ip, (unsigned char *)cfg->local_ip_address);
        wifi_copy_ip_address_format_for_wifi((unsigned char *)outParam->Mask, (unsigned char *)cfg->sub_network_mask);
        wifi_copy_ip_address_format_for_wifi((unsigned char *)outParam->Gate, (unsigned char *)cfg->gate_way);
        if (cfg->dns1[0] != '\0') {
            wifi_copy_ip_address_format_for_wifi((unsigned char *)outParam->Dns, (unsigned char *)cfg->dns1);
        }
    } else {
        outParam->DhcpEnable = 1;
    }

    if (apInfo && password && password[0] != '\0') {
        if (apInfo->SecMode == WLAN_SEC_WEP) {
            outParam->Wep.Idx = 0;
            hps_cstr_copy_padded(outParam->Wep.Key[0], password, sizeof(outParam->Wep.Key[0]));
            outParam->Wep.KeyLen = (int)hps_cstr_length(password);
            if (outParam->Wep.KeyLen > (int)sizeof(outParam->Wep.Key[0])) {
                outParam->Wep.KeyLen = (int)sizeof(outParam->Wep.Key[0]);
            }
        } else if (apInfo->SecMode != WLAN_SEC_UNSEC) {
            hps_cstr_copy_padded(outParam->Wpa, password, sizeof(outParam->Wpa));
        }
    }
}

static int wifi_wait_for_association_and_ip(ST_WIFI_AP *apInfo,
                                        unsigned char dhcp_status,
                                        unsigned char *out_signal_level,
                                        unsigned char allow_cancel,
                                        wifi_connection_config_t *outCfg) {
    int status = 0;
    int tries = 0;
    hps_cstr_define(ip, 19);
    hps_cstr_define(mask, 19);
    hps_cstr_define(gw, 19);
    hps_cstr_define(dns, 19);

    while (tries++ < 100) {
        if (allow_cancel && keyboard_get_key() == KBD_CANCEL) {
            LOG_WARN(LOG_MOD_WIFI, "Wi-Fi association canceled by user");
            return -1;
        }
        status = wifi_get_current_status_of_wifi_information(apInfo);
        if (status > 0) {
            break;
        }
        if (status < 0) {
            LOG_ERR(LOG_MOD_WIFI, "Wi-Fi association failed: sdk_status=%d", status);
            return -1;
        }
        timer_create_delay(150);
    }

    if (status == 0) {
        LOG_WARN(LOG_MOD_WIFI, "Wi-Fi association timed out before the AP connected");
        return -1;
    }

    if (out_signal_level) {
        *out_signal_level = (unsigned char)status;
    }

    RouteSetDefault(PAL_NET_ROUTE_WIFI);

    if (dhcp_status == DHCP_IP) {
        int dhcp_tries = 0;
        bool dhcp_triggered = false;
        while (dhcp_tries++ < 40) {
            if (allow_cancel && keyboard_get_key() == KBD_CANCEL) {
                LOG_WARN(LOG_MOD_WIFI, "Wi-Fi DHCP canceled by user");
                return -1;
            }
            hps_zero_obj(ip);
            hps_zero_obj(mask);
            hps_zero_obj(gw);
            hps_zero_obj(dns);
            if (NetDevGet(PAL_NET_ROUTE_WIFI, ip, mask, gw, dns) == 0 &&
                ip[0] != '\0' && hps_cstr_compare(ip, "0.0.0.0") != 0) {
                break;
            }
            if (!dhcp_triggered && dhcp_tries == 10) {
                RouteSetDefault(PAL_NET_ROUTE_WIFI);
                DhcpStart();
                dhcp_triggered = true;
            }
            timer_create_delay(150);
        }
    } else {
        NetDevGet(PAL_NET_ROUTE_WIFI, ip, mask, gw, dns);
    }

    if (outCfg) {
        if (ip[0] != '\0') {
            hps_cstr_copy_padded(outCfg->local_ip_address, ip, sizeof(outCfg->local_ip_address) - 1u);
            outCfg->local_ip_address[sizeof(outCfg->local_ip_address) - 1u] = '\0';
        }
        if (mask[0] != '\0') {
            hps_cstr_copy_padded(outCfg->sub_network_mask, mask, sizeof(outCfg->sub_network_mask) - 1u);
            outCfg->sub_network_mask[sizeof(outCfg->sub_network_mask) - 1u] = '\0';
        }
        if (gw[0] != '\0') {
            hps_cstr_copy_padded(outCfg->gate_way, gw, sizeof(outCfg->gate_way) - 1u);
            outCfg->gate_way[sizeof(outCfg->gate_way) - 1u] = '\0';
        }
        if (dns[0] != '\0') {
            hps_cstr_copy_padded(outCfg->dns1, dns, sizeof(outCfg->dns1) - 1u);
            outCfg->dns1[sizeof(outCfg->dns1) - 1u] = '\0';
        }
    }

    if (ip[0] == '\0' || hps_cstr_compare(ip, "0.0.0.0") == 0) {
        LOG_ERR(LOG_MOD_WIFI, "Wi-Fi link has no usable IPv4 address: dhcp=%u", (unsigned int)(dhcp_status == DHCP_IP));
        return -2;
    }

    LOG_INFO(LOG_MOD_WIFI, "Wi-Fi link ready: signal=%d ip=%s mask=%s gateway=%s",
             status, ip, mask, gw);
    return status;
}

static int wifi_save_verified_config(wifi_connection_config_t *targetCfg,
                                    const wifi_connection_config_t *assignedCfg,
                                    const ST_WIFI_AP *apInfo,
                                    const char *password,
                                    unsigned char dhcp_status) {
    wifi_connection_config_t toSave;
    hps_zero_obj(toSave);

    if (apInfo) {
        hps_cstr_copy_n(toSave.ssid, sizeof(toSave.ssid), (const char *)apInfo->Ssid, sizeof(apInfo->Ssid));
        toSave.secure_mode_status = (unsigned char)apInfo->SecMode;
    }
    if (password) {
        hps_cstr_copy_padded(toSave.password, password, sizeof(toSave.password) - 1u);
    }

    if (dhcp_status == STATIC_IP && targetCfg) {
        hps_memcpy(toSave.local_ip_address, targetCfg->local_ip_address, sizeof(toSave.local_ip_address));
        hps_memcpy(toSave.gate_way, targetCfg->gate_way, sizeof(toSave.gate_way));
        hps_memcpy(toSave.sub_network_mask, targetCfg->sub_network_mask, sizeof(toSave.sub_network_mask));
        hps_memcpy(toSave.dns1, targetCfg->dns1, sizeof(toSave.dns1));
    } else if (assignedCfg) {
        hps_memcpy(toSave.local_ip_address, assignedCfg->local_ip_address, sizeof(toSave.local_ip_address));
        hps_memcpy(toSave.gate_way, assignedCfg->gate_way, sizeof(toSave.gate_way));
        hps_memcpy(toSave.sub_network_mask, assignedCfg->sub_network_mask, sizeof(toSave.sub_network_mask));
        hps_memcpy(toSave.dns1, assignedCfg->dns1, sizeof(toSave.dns1));
    }

    if (targetCfg) {
        *targetCfg = toSave;
    }
    return wifi_set_wifi_connection_config(&toSave);
}

static int wifi_select_ap_from_list(const ST_WIFI_AP *ap_list, int ap_count) {
    enum { ROWS_PER_PAGE = 3 };
    int selected = 0;

    if (!ap_list || ap_count <= 0) {
        return -1;
    }
    for (;;) {
        int start = (selected / ROWS_PER_PAGE) * ROWS_PER_PAGE;
        int i;

        screen_clear();
        show_message_box(TR("شبکه وای فای را انتخاب کنید", "Select a Wi-Fi network"),
                         NULL, NULL, UNKHOWN, NULL);
        for (i = start; i < start + ROWS_PER_PAGE && i < ap_count; ++i) {
            hps_cstr_field(line, 23);
            hps_cstr_field(ssid, 15);
            hps_cstr_copy_n(ssid, sizeof(ssid), (const char *)ap_list[i].Ssid, sizeof(ap_list[i].Ssid));
            hps_cstr_format(line, sizeof(line), "%d-%s", i + 1, ssid);
            if (i == selected) {
                display_show_text_hightlight(i - start + 1, 0, line);
            } else {
                display_show_text(i - start + 1, 0, line);
            }
        }

        timer_start(&g_menu_timer);
        for (;;) {
            char key;
            if (timer_is_timed_out(&g_menu_timer)) {
                return -1;
            }
            key = keyboard_get_key();
            if (key == KEYENTER) {
                return selected;
            }
            if (key == KBD_CANCEL) {
                return -1;
            }
            if (key == KEYDOWN && selected + 1 < ap_count) {
                ++selected;
                break;
            }
            if (key == KEYUP && selected > 0) {
                --selected;
                break;
            }
            timer_create_delay(100);
        }
    }
}

/* ==========================================================================
 * 4. High-Level Wi-Fi Orchestrators (Clean, Short, Easy to Debug)
 * ========================================================================== */

int wifi_search_network(wifi_connection_config_t *thisWifiConnectionConfig,
                       unsigned char dhcp_status,
                       unsigned char *signal_level,
                       unsigned char first_time_flag,
                       unsigned char hidden_flag,
                       unsigned char idle_flag) {
    ST_WIFI_AP apList[32];
    ST_WIFI_PARAM wifiParam;
    wifi_connection_config_t assignedCfg;
    hps_cstr_define(wifi_password, 63);
    int selected_idx = 0;
    int ret;
    int gif_no = 0;

    (void)hidden_flag;
    hps_memset(apList, 0, sizeof(apList));
    hps_zero_obj(assignedCfg);
    display_gif_stop(0);

    wifi_close_wifi_module();
    if (wifi_open_wifi_module() != 0) {
        show_message_box(TR("توجه", "Warning"), TR("وای فای روشن نشد", "Could not start Wi-Fi"), MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
        wifi_close_wifi_module();
        return FAIL;
    }

    if (first_time_flag == true) {
        int ap_count;
        screen_clear();
        gif_no = show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("جستجوی شبکه های وای فای", "Scanning for Wi-Fi networks"), 0, BOTTOM, 0);
        ap_count = wifi_scan(apList, 32);
        display_gif_stop(gif_no);
        if (ap_count <= 0) {
            LOG_WARN(LOG_MOD_WIFI, "Wi-Fi scan found no usable network: scan_rc=%d", ap_count);
            show_message_box(TR("توجه", "Warning"), TR("شبکه وای فای یافت نشد", "No Wi-Fi networks found"), MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
            wifi_close_wifi_module();
            return FAIL;
        }

        selected_idx = wifi_select_ap_from_list(apList, ap_count);
        if (selected_idx < 0) {
            LOG_INFO(LOG_MOD_WIFI, "Wi-Fi setup ended without a network selection");
            wifi_close_wifi_module();
            return FAIL;
        }

        if (apList[selected_idx].SecMode != WLAN_SEC_UNSEC) {
            if (!ui_ente_wifi_pass(wifi_password)) {
                LOG_INFO(LOG_MOD_WIFI, "Wi-Fi password entry ended without confirmation");
                wifi_close_wifi_module();
                return FAIL;
            }
            screen_clear();
            gif_no = show_message_box(TR("در حال بارگذاری ...", "Please Wait"), TR("در حال اتصال به وای فای", "Connecting to Wi-Fi"), 0, BOTTOM, 0);
        }
    } else if (thisWifiConnectionConfig) {
        hps_cstr_copy_padded(apList[0].Ssid, thisWifiConnectionConfig->ssid, sizeof(apList[0].Ssid));
        apList[0].SecMode = thisWifiConnectionConfig->secure_mode_status;
        hps_cstr_copy_padded(wifi_password, thisWifiConnectionConfig->password, sizeof(wifi_password) - 1u);
    }

    wifi_build_connect_param(&apList[selected_idx], wifi_password, thisWifiConnectionConfig, dhcp_status, &wifiParam);
    ret = wifi_connect_to_wifi_information(&apList[selected_idx], &wifiParam);
    if (ret != 0) {
        LOG_ERR(LOG_MOD_WIFI, "Wi-Fi connect request failed: sdk_rc=%d", ret);
        display_gif_stop(gif_no);
        show_message_box(TR("اتصال وای فای برقرار نشد", "Could not connect to Wi-Fi"), NULL, 0, BOTTOM, DIALOG_SHOW_SLEEP);
        wifi_close_wifi_module();
        return FAIL;
    }

    ret = wifi_wait_for_association_and_ip(&apList[selected_idx], dhcp_status, signal_level,
                                       (unsigned char)(!idle_flag), &assignedCfg);
    display_gif_stop(gif_no);
    if (ret < 0) {
        screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
        show_message_box(ret == -2 ? TR("آدرس آی پی دریافت نشد", "Wi-Fi did not get an IP address")
                                   : TR("اتصال وای فای برقرار نشد", "Could not connect to Wi-Fi"), NULL, 0, BOTTOM, DIALOG_SHOW_SLEEP);
        wifi_close_wifi_module();
        return FAIL;
    }

    screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)(signal_level ? *signal_level : 1));
    if (idle_flag) {
        return SUCCESSFULL;
    }

    if (wifi_save_verified_config(thisWifiConnectionConfig, &assignedCfg, &apList[selected_idx],
                                  wifi_password, dhcp_status) != SUCCESSFULL) {
        LOG_WARN(LOG_MOD_WIFI, "Wi-Fi connected but settings could not be saved");
        show_message_box(TR("وای فای وصل شد ولی تنظیمات ذخیره نشد", "Wi-Fi connected, but settings could not be saved"),
                         NULL, MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
    }
    pal_wifi_enable_saved_link();
    return SUCCESSFULL;
}

/* WifiConnect starts association. The idle loop checks its progress later. */
#define WIFI_LINK_POLL_MS 250u
#define WIFI_LINK_RETRY_MS 400u
#define WIFI_LINK_ASSOC_TIMEOUT_MS 12000u
#define WIFI_LINK_IP_TIMEOUT_MS 18000u
#define WIFI_LINK_CONNECT_TIMEOUT_MS 30000u
#define WIFI_LINK_DHCP_KICK_MS 300u

static int wifi_start_saved_association(const wifi_connection_config_t *cfg)
{
    ST_WIFI_AP ap;
    ST_WIFI_PARAM parameters;

    hps_zero_obj(ap);
    hps_cstr_copy_padded((char *)ap.Ssid, cfg->ssid, sizeof(ap.Ssid));
    ap.SecMode = cfg->secure_mode_status;
    wifi_build_connect_param(&ap, cfg->password, cfg, s_wifi_dhcp_flag, &parameters);

    (void)wifi_close_wifi_module();
    if (wifi_open_wifi_module() != 0) {
        return FAIL;
    }
    return wifi_connect_to_wifi_information(&ap, &parameters);
}

static bool wifi_read_saved_link_address(wifi_connection_config_t *cfg)
{
    wifi_connection_config_t live = *cfg;

    if (NetDevGet(PAL_NET_ROUTE_WIFI, live.local_ip_address, live.sub_network_mask,
                  live.gate_way, live.dns1) != 0 ||
        live.local_ip_address[0] == '\0' ||
        hps_cstr_compare(live.local_ip_address, "0.0.0.0") == 0) {
        return false;
    }

    /* DHCP lease details are live state. Credentials and static settings are persisted. */
    *cfg = live;
    return true;
}

static int wifi_poll_link(bool immediate)
{
    const uint32_t now = pal_timer_get_count();
    wifi_connection_config_t cfg;
    ST_WIFI_AP ap;
    hps_cstr_field(connected_ssid, sizeof(ap.Ssid));
    int signal;

    if (!s_wifi_auto_enabled) {
        return FAIL;
    }
    if (!immediate && s_wifi_poll_started &&
        (uint32_t)(now - s_wifi_last_poll) < WIFI_LINK_POLL_MS) {
        return s_wifi_link_ready ? SUCCESSFULL : FAIL;
    }
    s_wifi_poll_started = true;
    s_wifi_last_poll = now;

    wifi_get_wifi_connection_config(&cfg);
    if (cfg.ssid[0] == '\0') {
        return FAIL;
    }

    hps_zero_obj(ap);
    signal = wifi_get_current_status_of_wifi_information(&ap);
    hps_cstr_copy_n(connected_ssid, sizeof(connected_ssid), (const char *)ap.Ssid, sizeof(ap.Ssid));
    if (signal > 0 && hps_cstr_compare(connected_ssid, cfg.ssid) == 0) {
        if (!s_wifi_link_ready) {
            (void)RouteSetDefault(PAL_NET_ROUTE_WIFI);
        }
        if (wifi_read_saved_link_address(&cfg)) {
            if (!s_wifi_link_ready) {
                LOG_INFO(LOG_MOD_WIFI, "Saved Wi-Fi link ready: signal=%d ip=%s",
                         signal, cfg.local_ip_address);
            }
            s_wifi_link_ready = true;
            s_wifi_waiting_for_ip = false;
            s_wifi_dhcp_started = false;
            s_wifi_associating = false;
            s_wifi_retry_pending = false;
            screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)signal);
            return SUCCESSFULL;
        }
        /* DHCP keeps its own longer window once the AP is associated. */
        if (!s_wifi_waiting_for_ip) {
            s_wifi_waiting_for_ip = true;
            s_wifi_associating = true;
            s_wifi_attempt_time = now;
        }
        if (s_wifi_dhcp_flag == DHCP_IP && !s_wifi_dhcp_started &&
            (uint32_t)(now - s_wifi_attempt_time) >= WIFI_LINK_DHCP_KICK_MS) {
            (void)DhcpStart();
            s_wifi_dhcp_started = true;
        }
    } else if (s_wifi_waiting_for_ip) {
        s_wifi_waiting_for_ip = false;
        s_wifi_associating = false;
    }

    if (s_wifi_link_ready) {
        LOG_INFO(LOG_MOD_WIFI, "Wi-Fi link lost; reconnecting to the saved network");
        s_wifi_link_ready = false;
        screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
    }
    if (s_wifi_associating) {
        const uint32_t timeout = s_wifi_waiting_for_ip
            ? WIFI_LINK_IP_TIMEOUT_MS : WIFI_LINK_ASSOC_TIMEOUT_MS;

        if ((uint32_t)(now - s_wifi_attempt_time) < timeout) {
            return FAIL;
        }
        (void)wifi_close_wifi_module();
        s_wifi_associating = false;
        s_wifi_waiting_for_ip = false;
        s_wifi_retry_pending = true;
        s_wifi_attempt_time = now;
    }
    if (s_wifi_retry_pending &&
        (uint32_t)(now - s_wifi_attempt_time) < WIFI_LINK_RETRY_MS) {
        return FAIL;
    }

    s_wifi_attempt_time = now;
    s_wifi_dhcp_started = false;
    s_wifi_associating = wifi_start_saved_association(&cfg) == 0;
    s_wifi_retry_pending = !s_wifi_associating;
    return FAIL;
}

int pal_wifi_poll_saved_link(void)
{
    return wifi_poll_link(false);
}

int pal_wifi_connect_saved(void)
{
    wifi_connection_config_t cfg;
    uint32_t start;

    wifi_get_wifi_connection_config(&cfg);
    if (!s_wifi_auto_enabled || cfg.ssid[0] == '\0') {
        return FAIL;
    }

    start = pal_timer_get_count();
    do {
        if (wifi_poll_link(true) == SUCCESSFULL) {
            return SUCCESSFULL;
        }
        timer_create_delay(WIFI_LINK_POLL_MS);
    } while ((uint32_t)(pal_timer_get_count() - start) < WIFI_LINK_CONNECT_TIMEOUT_MS);
    return FAIL;
}

void pal_wifi_enable_saved_link(void)
{
    s_wifi_auto_enabled = true;
    s_wifi_poll_started = false;
    s_wifi_link_ready = false;
    s_wifi_associating = false;
    s_wifi_retry_pending = false;
    s_wifi_waiting_for_ip = false;
    s_wifi_dhcp_started = false;
}

int wifi_close_wifi(void)
{
    pal_wifi_enable_saved_link();
    s_wifi_auto_enabled = false;
    (void)wifi_dis_connect_from_current_wifi_information();
    (void)wifi_close_wifi_module();
    screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
    return SUCCESSFULL;
}

int wifi_is_established_network(void)
{
    ST_WIFI_AP ap;
    int level;

    hps_zero_obj(ap);
    level = s_wifi_auto_enabled ? wifi_get_current_status_of_wifi_information(&ap) : FAIL;
    screen_icon_set(SCREEN_ICON_WIFI, level > 0 ? (unsigned char)level : SCREEN_ICON_DISABLE);
    return level > 0 ? SUCCESSFULL : FAIL;
}

int pal_wifi_resume(void)
{
    return pal_wifi_poll_saved_link() == SUCCESSFULL;
}
