#include "app/i18n/text.h"
#include "hal/net/wifi_ui.h"
#include "app/ui/app_ui.h"
#include "app/ui/utility.h"
#include "app/i18n/language.h"
#include "hal/device/hal_keyboard.h"
#include "hal/device/hal_lcd.h"
#include "hal/ui/hal_display.h"

static int wifi_select_ap_from_list(const void *ap_list, int ap_count, wifi_read_ssid_fn read_ssid) {
    enum { ROWS_PER_PAGE = 3 };
    int selected = 0;

    if (!ap_list || ap_count <= 0) {
        return -1;
    }
    for (;;) {
        int start = (selected / ROWS_PER_PAGE) * ROWS_PER_PAGE;
        int i;

        screen_clear();
        show_message_box(TXT(SELECT_A_WI_FI_NETWORK_2),
                         NULL, 0, UNKHOWN, 0);
        for (i = start; i < start + ROWS_PER_PAGE && i < ap_count; ++i) {
            hps_cstr_field(line, 23);
            hps_cstr_field(ssid, 15);
            read_ssid(ap_list, i, ssid, sizeof(ssid));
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
            if (key == KBD_ENTER) {
                return selected;
            }
            if (key == KBD_CANCEL) {
                return -1;
            }
            if (key == KBD_DOWN && selected + 1 < ap_count) {
                ++selected;
                break;
            }
            if (key == KBD_UP && selected > 0) {
                --selected;
                break;
            }
            timer_create_delay(100);
        }
    }
}

static int wifi_notify(wifi_ui_event_t event, int status)
{
    switch (event) {
    case WIFI_UI_OPEN_ERROR:
        return show_message_box(TXT(WARNING), TXT(COULD_NOT_START_WI_FI), MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
    case WIFI_UI_SCANNING:
        return show_message_box(TXT(PLEASE_WAIT), TXT(SCANNING_FOR_WI_FI_NETWORKS), 0, BOTTOM, 0);
    case WIFI_UI_NO_NETWORK:
        return show_message_box(TXT(WARNING), TXT(NO_WI_FI_NETWORKS_FOUND), MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
    case WIFI_UI_CONNECTING:
        return show_message_box(TXT(PLEASE_WAIT), TXT(CONNECTING_TO_WI_FI), 0, BOTTOM, 0);
    case WIFI_UI_CONNECT_ERROR:
        return show_message_box(TXT(COULD_NOT_CONNECT_TO_WI_FI), NULL, 0, BOTTOM, DIALOG_SHOW_SLEEP);
    case WIFI_UI_LINK_ERROR:
        return show_message_box(status == -2 ? TXT(WI_FI_DID_NOT_GET_AN_IP_ADDRESS)
                                   : TXT(COULD_NOT_CONNECT_TO_WI_FI), NULL, 0, BOTTOM, DIALOG_SHOW_SLEEP);
    case WIFI_UI_SAVE_ERROR:
        return show_message_box(TXT(WI_FI_CONNECTED_BUT_SETTINGS_COULD_NOT_BE_SAVED),
                         NULL, MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
    }
    return 0;
}

const wifi_ui_t wifi_ui = {
    wifi_select_ap_from_list, ui_ente_wifi_pass, wifi_notify
};
