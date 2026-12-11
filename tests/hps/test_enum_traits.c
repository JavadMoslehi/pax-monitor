#include "hps/base/hps_status.h"
#include "hps/net/hps_net_status.h"
#include "hps/iso8583/iso8583_len_type.h"
#include "hps/ui/hps_rgb_color.h"

int main(void)
{
    hps_status_t status = HPS_OK;
    hps_net_status_t network_status = HPS_NET_OK;
    iso8583_len_type_t length = ISO_LEN_FIXED;
    RgbColor rgb = RGB_COLOR_BLACK;

    if (!hps_status_from_name("HPS_ERR_BUSY", &status) || status != HPS_ERR_BUSY) {
        return 1;
    }
    if (hps_status_from_name("unrecognized", &status) || status != HPS_ERR_BUSY) {
        return 2;
    }
    if (!hps_net_status_from_i32(-5, &network_status) ||
        network_status != HPS_NET_ERR_TIMEOUT ||
        hps_net_status_is_valid((hps_net_status_t)-40)) {
        return 3;
    }
    if (!iso8583_len_type_next(ISO_LEN_FIXED, &length) || length != ISO_LEN_LVAR) {
        return 4;
    }
    if (!rgb_color_from_name("RGB_COLOR_AQUA", &rgb) || rgb != RGB_COLOR_CYAN) {
        return 5;
    }
    return 0;
}
