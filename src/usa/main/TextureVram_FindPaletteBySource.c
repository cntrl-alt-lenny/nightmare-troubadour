#include "../game/object3d.h"
typedef unsigned int u32;


VramBlock *TextureVram_FindPaletteBySource(ModelPalette *palette) {
    VramBlock *block = data_02182868.palettes;

    if (block != 0) {
        const void *source = palette->colours;

        do {
            if (block->source == source) {
                return block;
            }
            block = block->next;
        } while (block != 0);
    }
    return 0;
}
