#include <assert.h>
#include <string.h>
#include "hal/card/hal_command_apdu.h"
#include "hal/card/hal_response_apdu.h"

static void check_clear(const void *p, size_t n)
{
    size_t i;
    const unsigned char *bytes = p;
    for (i = 0; i < n; ++i) assert(bytes[i] == 0u);
}

int main(void)
{
    command_apdu cmd;
    response_apdu rsp;
    unsigned char data[COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH];
    memset(&cmd, 0x55, sizeof(cmd));
    memset(&rsp, 0xaa, sizeof(rsp));
    memset(data, 0x23, sizeof(data));
    command_apdu_reset(&cmd);
    response_apdu_reset(&rsp);
    check_clear(&cmd, sizeof(cmd));
    check_clear(&rsp, sizeof(rsp));
    assert(command_apdu_create_case3(&cmd, 0, 1, 2, 3, sizeof(data), data) == &cmd);
    assert(cmd.Lc == sizeof(data) && memcmp(cmd.DataIn, data, sizeof(data)) == 0);
    assert(command_apdu_create_case3(&cmd, 0, 1, 2, 3, sizeof(data)+1, data) == NULL);
    assert(command_apdu_create_case4(&cmd, 0, 1, 2, 3, 1, NULL, 0) == NULL);
    assert(command_apdu_create_case1(&cmd, 0, 1, 2, 3) == &cmd);
    check_clear(cmd.DataIn, sizeof(cmd.DataIn));
    return 0;
}
