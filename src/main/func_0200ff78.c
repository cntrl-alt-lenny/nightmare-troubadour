typedef unsigned int u32;

typedef struct VramBlock {
    struct VramBlock *next;
    char pad4[4];
    const void *source;
    u32 unkc_0 : 12;
    u32 address : 20;
} VramBlock;

typedef struct {
    char format;
    char pad1[0x17];
    u32 address;
} ModelTexture;

typedef struct {
    char pad0[0x1900];
    VramBlock *textures[3];
    VramBlock *compressed;
    VramBlock *palettes;
    u32 rangeCount;
} TextureVram;

extern TextureVram gTextureVram;

VramBlock *func_0200ff78(ModelTexture *query) {
    TextureVram *vram = &gTextureVram;
    VramBlock *block;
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
