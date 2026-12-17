#include <posapi.h>
#include "pal/net/pal_network_io.h"

int pal_net_cellular_init(const unsigned char *pin)
{
    return WlInit(pin);
}

int pal_net_cellular_select(unsigned char slot)
{
    return WlSelSim(slot);
}

void pal_net_cellular_logout(void)
{
    WlPppLogout();
}
