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

typedef struct {
    void *file;
    void *cells;
    u16 *map;
    u32 tileOffset;
    s16 paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 format : 2;
    u16 subformat : 2;
    u16 largePalette : 1;
    u16 priority : 2;
    u16 shapeSize : 4;
    u16 mapWidth : 7;
    u16 mapHeight : 7;
    u16 useArea : 1;
    u16 unk16_15 : 1;
    u32 x : 7;
    u32 y : 7;
    u32 unk18_14 : 18;
    char pad1c[4];
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
} GraphicsLoadRequest;

typedef struct {
    u32 tag;
    int length;
    u8 format;
    u8 subformat;
    u8 entrySize;
    u8 pad0b;
    int mapSize;
    u16 width;
    u16 height;
    int unk14;
    int tileSize;
    union {
        u16 map[1];
        u32 wideMap[1];
    } data;
} BackgroundBlock;

extern void func_0201b154(GraphicsLoadRequest *load, BackgroundBlock *block);
extern void DC_FlushRange(const void *start, u32 size);
extern void GX_LoadBG2Scr(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBG3Scr(void *src, int offset, u32 size);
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

int func_0201ad74(GraphicsLoadRequest *load, BackgroundBlock *block) {
    char *tiles = (char *)block->data.map + ((block->mapSize + 3) & ~3);

    load->format = block->format;
    load->subformat = block->subformat;
    load->mapWidth = (u8)block->width;
    load->mapHeight = (u8)block->height;
    if (block->format != 0) {
        load->largePalette = 1;
    } else {
        load->largePalette = 0;
    }
    if (load->map != (u16 *)-1) {
        /* A map larger than 32 tiles is split over the screen blocks of 0x800 bytes. */
        if (load->right > 32 || load->bottom > 32) {
            GraphicsLoadRequest area = *load;

            if (area.right > 32) {
                area.right = 32;
            }
            if (area.bottom > 32) {
                area.bottom = 32;
            }
            func_0201b154(&area, block);
            if (load->right > 32) {
                area = *load;
                area.left = 32;
                if (area.bottom > 32) {
                    area.bottom = 32;
                }
                area.map = (u16 *)0x800;
                func_0201b154(&area, block);
            }
            if (load->bottom > 32) {
                area = *load;
                area.top = 32;
                if (area.right > 32) {
                    area.right = 32;
                }
                area.map = (u16 *)0x1000;
                func_0201b154(&area, block);
                if (load->right > 32) {
                    area = *load;
                    area.left = 32;
                    area.top = 32;
                    area.map = (u16 *)0x1800;
                    func_0201b154(&area, block);
                }
            }
        } else {
            func_0201b154(load, block);
        }
    }
    if (load->tileOffset != -1 && !load->unk16_15 && block->tileSize != 0) {
        DC_FlushRange(tiles, block->tileSize);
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
