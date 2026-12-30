#include "game/ov000_shared.h"

extern Ov000_0225a844 *data_ov000_0225a844;

Ov000_0225a844 *func_ov000_021ba844(void)
{
    Ov000_0225a844 *node;

    for (node = data_ov000_0225a844; node != 0; node = node->unkC) {
        if (node->unkC == 0)
            return node;
    }
    return 0;
}
