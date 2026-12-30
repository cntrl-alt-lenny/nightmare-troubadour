#include "../game/ov000_shared.h"

Ov000_0225a844 *func_ov000_021b8798(void)
{
    Ov000_0225a844 *node;

    for (node = data_ov000_022718a4; node != 0; node = node->unkC) {
        if (node->unkC == 0)
            return node;
    }
    return 0;
}
