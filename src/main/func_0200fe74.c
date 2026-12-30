typedef unsigned int u32;

typedef struct VramBlock {
    struct VramBlock *next;
    char pad4[4];
    const void *source;
    u32 unkc_0 : 12;
    u32 address : 20;
} VramBlock;

typedef struct {
    const void *colours;
    char pad4[4];
    u32 address;
} ModelPalette;

typedef struct {
    char pad0[0x910];
    VramBlock *palettes;
} TextureVram;

extern TextureVram data_02184128;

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
