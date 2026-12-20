#include <assert.h>
#include "pal/device/pal_system.h"
#include "pal/ui/pal_display.h"
#include <posapi.h>

static unsigned int calls;
void BeepF(uchar mode, ushort duration)
{
    assert(calls < 4u);
    assert(mode == ((calls % 2u) ? 0u : 4u));
    assert(duration == ((calls % 2u) ? 400u : 200u));
    ++calls;
}

int main(void)
{
    pal_system_beep_freq(4u, 200u);
    assert(calls == 1u);
    display_beep_not_ok();
    assert(calls == 4u);
    return 0;
}
