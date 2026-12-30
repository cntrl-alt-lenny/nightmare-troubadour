#include "game/object3d.h"

typedef struct {
    char pad0[0x910];
    struct VramBlock *palettes;
} VramLists;

extern VramLists data_02184128;

u32 func_0200f750(ModelPalette *palette) {
    TextureVram *vram = &gTextureVram;
    u32 size;
    u32 start;
    struct VramBlock *block = data_02184128.palettes;
    struct VramBlock *next;

    if (block == 0) {
        return vram->paletteRange.start;
    }
    start = vram->paletteRange.start;
    size = palette->size;
    if (size <= block->address - start) {
        goto alignAddress;
    }
    for (next = block->next; next != 0; next = next->next) {
        start = block->address + block->size;
        if (size <= next->address - start) {
            goto alignAddress;
        }
        block = next;
    }
    start = block->address + block->size;
    if (size > vram->paletteRange.end - start) {
        return 0x80000;
    }
alignAddress: /* All successful gap searches share the same aligned return. */
    if (start & 0xf) {
        start = (start + 0xe) & ~0xf;
    }
    return start;
}
