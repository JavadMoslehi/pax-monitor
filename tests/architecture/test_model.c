#include <assert.h>
#include "pal/device/pal_model.h"

int main(void)
{
    /* Indexed by the deployed numeric model ID, including zero and unknown. */
    static const unsigned char expected[] = {
        0, 11, 7, 10, 1, 0, 8, 9, 8, 9, 0, 1, 0
    };
    unsigned int i;
    for (i = 0; i < sizeof(expected); ++i) {
        pal_model_features_t f = pal_model_features_make((int)i);
        unsigned int flags = (f.color ? 1u : 0u) | (f.fixed_link ? 2u : 0u) |
            (f.reconnect_before_followup ? 4u : 0u) |
            (f.reconnect_on_low_power ? 8u : 0u);
        assert(flags == expected[i]);
    }
    assert(!pal_model_features_make(-1).color);
    return 0;
}
