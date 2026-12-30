typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 tag;
    int length;
    u8 format;
    u8 unk9;
    u8 entrySize;
    u8 padB;
    u32 tableSize;
    char pad10[8];
    u16 unk18;
    u16 pad1A;
    u32 tileSize;
    char data[1];
} SpriteBlock;

typedef struct {
    void *file;
    void *spriteData;
    char pad8[4];
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 format : 2;
    u16 unk14_7 : 5;
    u16 unk14_12 : 4;
    u16 pad16;
    u32 unk18_0 : 17;
    u32 unk18_17 : 7;
    u32 unk18_24 : 8;
} GraphicsLoadRequest;

extern void DC_FlushRange(void *start, u32 size);
extern void GX_LoadOBJ(void *src, int off, u32 len);
extern void GXS_LoadOBJ(void *src, int off, u32 len);

int func_0201ac7c(GraphicsLoadRequest *load, SpriteBlock *sprites) {
    char *data = sprites->data;
    char *tiles = data + ((sprites->tableSize + 3) & ~3);

    if (sprites->tableSize != 0) {
        load->spriteData = data;
        load->spriteCount = sprites->tableSize / sprites->entrySize;
        load->unk14_12 = sprites->unk9;
        load->format = sprites->format;
        load->unk18_17 = sprites->unk18;
    }
    if (load->tileOffset != -1 && sprites->tileSize != 0) {
        DC_FlushRange(tiles, sprites->tileSize);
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
