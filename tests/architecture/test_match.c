#include <assert.h>
#include "app/protocol/monitor_ecd_bridge.h"

int main(void)
{
    payment_exchange_t a = {0};
    payment_exchange_t b = {0};
    assert(!monitor_ecd_is_matching_response(NULL));
    assert(!monitor_ecd_is_matching_response(&a));
    a.tx_stan = a.rx_stan = 50;
    a.request_ready = a.response_ready = true;
    a.tx_tid[0] = a.rx_tid[0] = '1';
    b = a;
    b.rx_stan++;
    assert(!monitor_ecd_is_matching_response(&b));
    assert(monitor_ecd_is_matching_response(&a));
    b.tx_stan++;
    b.rx_tid[0] = '2';
    assert(!monitor_ecd_is_matching_response(&b));
    b.tx_is_info = true;
    assert(monitor_ecd_is_matching_response(&b));
    b.rx_stan++;
    assert(!monitor_ecd_is_matching_response(&b));
    assert(monitor_ecd_is_matching_response(&a));
    return 0;
}
