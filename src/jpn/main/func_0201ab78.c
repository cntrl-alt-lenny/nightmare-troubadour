#include "../game/graphics_file.h"
#include "../game/background_load.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

extern void func_020484c8(const void *start, unsigned int size);
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

enum {
    LAYER_BG0,
    LAYER_BG1,
    LAYER_BG2,
    LAYER_BG3,
    LAYER_DB_BG0 = 5,
    LAYER_DB_BG1,
    LAYER_DB_BG2,
    LAYER_DB_BG3
};

extern void func_0201af58(GraphicsLoadRequest *load, BackgroundBlock *block);
extern void GX_LoadBG2Scr(const void *src, unsigned int offset, u32 size);
extern void Vram_LoadSubBg2Map(const void *src, int offset, u32 size);
extern void Vram_LoadSubBg3Map(const void *src, int offset, u32 size);
extern void Vram_LoadBg0Tiles(void *a, int b, u32 c);
extern void GX_LoadBG1Char(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBG2Char(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBG3Char(const void *src, unsigned int offset, u32 size);
extern void Vram_LoadSubBg0Tiles(void *a, int b, u32 c);
extern void GXS_LoadBG1Char(const void *src, unsigned int offset, u32 size);
extern void Vram_LoadSubBg2Tiles(void *a, int b, u32 c);
extern void Vram_LoadSubBg3Tiles(void *a, int b, u32 c);

int func_0201ab78(GraphicsLoadRequest *load, BackgroundBlock *block) {
    char *tiles = (char *)block->map + ((block->mapSize + 3) & ~3);

    load->format = block->format;
    load->subformat = block->subformat;
    load->mapWidth = (u8)block->width;
    load->mapHeight = (u8)block->height;
    if (block->format != 0) {
        load->largePalette = 1;
    } else {
        load->largePalette = 0;
    }
    if (load->tileMap != (u16 *)-1) {
        /* A map larger than 32 tiles is split over the screen blocks of 0x800 bytes. */
        if (load->right > 32 || load->bottom > 32) {
            GraphicsLoadRequest area = *load;

            if (area.right > 32) {
                area.right = 32;
            }
            if (area.bottom > 32) {
                area.bottom = 32;
            }
            func_0201af58(&area, block);
            if (load->right > 32) {
                area = *load;
                area.left = 32;
                if (area.bottom > 32) {
                    area.bottom = 32;
                }
                area.tileMap = (u16 *)0x800;
                func_0201af58(&area, block);
            }
            if (load->bottom > 32) {
                area = *load;
                area.top = 32;
                if (area.right > 32) {
                    area.right = 32;
                }
                area.tileMap = (u16 *)0x1000;
                func_0201af58(&area, block);
                if (load->right > 32) {
                    area = *load;
                    area.left = 32;
                    area.top = 32;
                    area.tileMap = (u16 *)0x1800;
                    func_0201af58(&area, block);
                }
            }
        } else {
            func_0201af58(load, block);
        }
    }
    if (load->tileOffset != -1 && !load->skipTiles && block->tileSize != 0) {
        func_020484c8(tiles, block->tileSize);
        /* From format 10 on this data goes to where a layer has its map, not its tiles. */
        if (block->format >= 10) {
            switch (load->layer) {
            case LAYER_BG2:
                GX_LoadBG2Scr(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_BG3:
                GX_LoadBG3Scr(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG2:
                Vram_LoadSubBg2Map(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG3:
                Vram_LoadSubBg3Map(tiles, load->tileOffset, block->tileSize);
                break;
            }
        } else {
            switch (load->layer) {
            case LAYER_BG0:
                Vram_LoadBg0Tiles(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_BG1:
                GX_LoadBG1Char(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_BG2:
                GX_LoadBG2Char(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_BG3:
                GX_LoadBG3Char(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG0:
                Vram_LoadSubBg0Tiles(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG1:
                GXS_LoadBG1Char(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG2:
                Vram_LoadSubBg2Tiles(tiles, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG3:
                Vram_LoadSubBg3Tiles(tiles, load->tileOffset, block->tileSize);
                break;
            }
        }
    }
    return 0;
}
