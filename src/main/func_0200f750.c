typedef unsigned int u32;

typedef struct VramBlock {
    struct VramBlock *next;
    char pad4[4];
    const void *source;
    u32 unkc_0 : 12;
    u32 address : 20;
    u32 size;
} VramBlock;

typedef struct {
    const void *colours;
    u32 size;
    u32 address;
} ModelPalette;

typedef struct {
    u32 start;
    u32 end;
} VramRange;

typedef struct {
    char pad0[0x910];
    VramBlock *palettes;
} VramLists;

typedef struct {
    char pad0[0x1930];
    VramRange paletteRange;
} TextureVram;

extern VramLists data_02184128;
extern TextureVram gTextureVram;

u32 func_0200f750(ModelPalette *palette) {
    TextureVram *vram = &gTextureVram;
    u32 size;
    u32 start;
    VramBlock *block = data_02184128.palettes;
    VramBlock *next;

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
