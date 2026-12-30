#include "game/object3d.h"
typedef unsigned int u32;


VramBlock *func_0200fe74(ModelPalette *palette) {
    VramBlock *block = data_02184128.palettes;

    if (block != 0) {
        u32 address = palette->address;

        do {
            if (block->address == address) {
                return block;
            }
            block = block->next;
        } while (block != 0);
    }
    return 0;
}
