#include "game/memory_clear.h"
#include "game/graphics_file.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 tag;
    int size;
} Block;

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
    int offset = file->headerSize;
    int count = file->count;
    int total = 0;
    Block *block;
    int i;

    MI_CpuClear32(texture, 0x48);
    block = (Block *)((char *)file + offset);
    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case 0x544c4150: {
            PaletteBlock *pal = (PaletteBlock *)block;
            int colors = pal->count;
            u8 *data = (u8 *)pal->colours;

            *palette = pal;
            texture->unk30 = (colors * 2 + 7) >> 3;
            texture->unk38 = data - (u8 *)texture;
            total += colors * 2;
            break;
        }
        case 0x45474d49: {
            ImageBlock *img = (ImageBlock *)block;
            int size = img->size;
            u8 *data = (u8 *)img->data;

            *image = img;
            if (img->format == 5) {
                int width = 1 << (img->width + 3);
                int height = 1 << (img->height + 3);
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
