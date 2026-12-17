#include "app/tx/transaction.h"
#include "app/config/terminal_config.h"
#include <assert.h>
#include <limits.h>
#include <string.h>

int main(void)
{
    transaction_t tx = {0};
    char out[8];
    size_t i;
    memset(tx.amount, 'X', sizeof(tx.amount));
    assert(transaction_set_amount(&tx, "12") == 0);
    assert(memcmp(tx.amount, "12", 2) == 0);
    for (i = 2; i < sizeof(tx.amount); ++i) {
        assert(tx.amount[i] == 0);
    }
    assert(terminal_config_set_data_key("AB") == 0);
    memset(out, 'X', sizeof(out));
    assert(terminal_config_get_data_key(out, INT_MIN) == -2);
    assert(terminal_config_get_data_key(out, 0) == -2);
    assert(terminal_config_get_data_key(out, 2) == -2);
    assert(memcmp(out, "XXXXXXXX", sizeof(out)) == 0);
    assert(terminal_config_get_data_key(out, 7) == 0);
    assert(memcmp(out, "AB\0\0\0\0\0X", sizeof(out)) == 0);
    return 0;
}
