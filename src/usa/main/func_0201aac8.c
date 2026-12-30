#include "../game/background_load.h"
#include "../game/graphics_file.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

extern void func_02048508(const void *start, unsigned int size);
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int func_0201aac8(GraphicsLoadRequest *load, SpriteBlock *sprites) {
    char *data = sprites->data;
    char *tiles = data + ((sprites->tableSize + 3) & ~3);

    if (sprites->tableSize != 0) {
        load->spriteData = data;
        load->spriteCount = (u32)sprites->tableSize / sprites->entrySize;
        load->unk14 = sprites->unk09;
        load->format = sprites->format;
        load->unk18 = sprites->unk18;
    }
    if (load->tileOffset != -1 && sprites->tileSize != 0) {
        func_02048508(tiles, sprites->tileSize);
        switch (load->layer) {
        case 4:
            GX_LoadOBJ(tiles, load->tileOffset, sprites->tileSize);
            break;
        case 9:
            GXS_LoadOBJ(tiles, load->tileOffset, sprites->tileSize);
            break;
        }
    }
    return 0;
}
