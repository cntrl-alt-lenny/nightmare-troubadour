#include "../game/object3d.h"
typedef unsigned int u32;


VramBlock *func_0200fd3c(ModelPalette *query) {
    VramBlock *node;
    int skip;

    for (node = data_02182868.palettes; node != 0; node = node->next) {
        skip = node->notShared;
        if (skip == 0) {
            if (node->source == query->colours) {
                return node;
            }
            /* The original tests the same flag again. This branch is unreachable. */
            if (skip != 0) {
                if (node->address == query->address) {
                    return node;
                }
            }
        }
    }
    return 0;
}
