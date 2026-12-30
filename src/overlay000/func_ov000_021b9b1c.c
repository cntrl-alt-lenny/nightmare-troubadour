#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0xc];
    u16 unkc;
    u16 unke;
} GraphicsFile;

typedef struct {
    u32 tag;
    int size;
} Block;

typedef struct {
    Block header;
    u8 unk8, unk9, unka;
    char padb[5];
    int unk10;
    u8 unk14[];
} ImageBlock;

typedef struct {
    Block header;
    int unk8;
    u8 unkc[];
} PaletteBlock;

typedef struct {
    char pad0[0xc];
    u16 unkc;
    char pade[6];
    int unk14;
    char pad18[4];
    u16 unk1c;
    char pad1e[6];
    int unk24;
    int unk28;
    char pad2c[4];
    u16 unk30;
    char pad32[6];
    int unk38;
    char pad3c[0xc];
} Texture;

int func_ov000_021b9b1c(GraphicsFile *file, Texture *texture, ImageBlock **image, PaletteBlock **palette)
{
    int offset = file->unkc;
    int count = file->unke;
    int total = 0;
    Block *block;
    int i;

    MI_CpuClear32(texture, 0x48);
    block = (Block *)((char *)file + offset);
    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case 0x544c4150: {
            PaletteBlock *pal = (PaletteBlock *)block;
            int colors = pal->unk8;
            u8 *data = pal->unkc;

            *palette = pal;
            texture->unk30 = (colors * 2 + 7) >> 3;
            texture->unk38 = data - (u8 *)texture;
            total += colors * 2;
            break;
        }
        case 0x45474d49: {
            ImageBlock *img = (ImageBlock *)block;
            int size = img->unk10;
            u8 *data = img->unk14;

            *image = img;
            if (img->unk8 == 5) {
                int width = 1 << (img->unk9 + 3);
                int height = 1 << (img->unka + 3);
                size = width * height / 4;
                texture->unk24 = data - (u8 *)texture;
                texture->unk28 = data + ((size + 3) & ~3) - (u8 *)texture;
                texture->unk1c = (size + 7) >> 3;
                total += size + size / 2;
            } else {
                texture->unk14 = data - (u8 *)texture;
                texture->unkc = (size + 7) >> 3;
                total += size;
            }
            break;
        }
        }
        block = (Block *)((char *)block + block->size);
    }
    return total;
}
