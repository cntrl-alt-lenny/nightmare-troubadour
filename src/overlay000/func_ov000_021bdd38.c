#include "game/ov000_object.h"

Ov000TextureNode *func_ov000_021bdd38(void)
{
    Ov000TextureNode *node;

    for (node = data_ov000_0225a850.unk4; node != 0; node = node->next) {
        if (node->next == 0)
            return node;
    }
    return 0;
}
