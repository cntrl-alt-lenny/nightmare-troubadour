#include "../game/library_objects.h"
#include <nitro/mi.h>
#include "../game/graphics_file.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 tag;
    int size;
} Block;

int func_ov000_021b7a70(GraphicsFile *file, G3dTex *texture, ImageBlock **image, PaletteBlock **palette)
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
            texture->plttSize = (colors * 2 + 7) >> 3;
            texture->plttDataOffset = data - (u8 *)texture;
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
                texture->tex4x4DataOffset = data - (u8 *)texture;
                texture->tex4x4IndexOffset = data + ((size + 3) & ~3) - (u8 *)texture;
                texture->tex4x4Size = (size + 7) >> 3;
                total += size + size / 2;
            } else {
                texture->texDataOffset = data - (u8 *)texture;
                texture->texSize = (size + 7) >> 3;
                total += size;
            }
            break;
        }
        }
        block = (Block *)((char *)block + block->size);
    }
    return total;
}
