#include "../game/object3d.h"

struct VramBlock *func_0200fd84(ModelTexture *query) {
    TextureVram *vram = &gTextureVram;
    struct VramBlock *block;
    u32 i;

    /* Type 5 textures have their own list outside the address ranges. */
    if (query->format == 5) {
        for (block = vram->compressed; block != 0; block = block->next) {
            if (block->address == query->address) {
                return block;
            }
        }
    } else {
        for (i = 0; i < vram->rangeCount; i++) {
            for (block = vram->textures[i]; block != 0; block = block->next) {
                if (block->address == query->address) {
                    return block;
                }
            }
        }
    }
    return 0;
}
