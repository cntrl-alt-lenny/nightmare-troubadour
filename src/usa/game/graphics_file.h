#ifndef GAME_GRAPHICS_FILE_H_
#define GAME_GRAPHICS_FILE_H_

#include "game/types.h"

/* File tags are read as little-endian words. GraphicsFile_FindBlock accepts them
 * in reading order instead, for example 'BGDT'. */
enum {
    BLOCK_PALETTE = 0x544c4150, BLOCK_BACKGROUND = 0x54444742, BLOCK_SPRITES = 0x444a424f,
    BLOCK_IMAGE = 0x45474d49        /* 'IMGE' */
};
typedef struct GraphicsFile {
    char unk00[12];
    u16 headerSize, count;
} GraphicsFile;
typedef struct {
    u32 tag;
    int length;
} GraphicsBlock;
typedef struct {
    GraphicsBlock unk00;
    int count;
    u16 colours[1];
} PaletteBlock;
typedef struct {
    GraphicsBlock unk00;
    u8 format, subformat, entrySize, unk0b;
    int mapSize;
    u16 width, height;
    int unk14, tileSize;
    u16 map[];                      /* mapSize bytes, followed by the aligned tiles */
} BackgroundBlock;
typedef struct {
    GraphicsBlock unk00;
    u8 format, unk09, entrySize, unk0b;
    int tableSize;
    char unk10[8];
    u16 unk18, unk1a;
    int tileSize;
    char data[1];                    /* 0x20: tiles follow the word-aligned table */
} SpriteBlock;
typedef struct {
    GraphicsBlock unk00;
    u8 format;                      /* of the hardware, IMAGE_FORMAT_4X4 is handled apart */
    u8 width, height;               /* 8 << n texels */
    char unk0b;
    u16 pixelWidth, pixelHeight;
    int size;                       /* of the data, in bytes */
    char data[1];                   /* 0x14 */
} ImageBlock;
/* Texture format 5 of the hardware: compressed blocks of 4 x 4 texels, with a second table of half
 * the size that has its own place in video memory. */
#define IMAGE_FORMAT_4X4 5

extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern int Layer_GetSpriteLayer(int engine);

extern char *GraphicsFile_GetBackgroundTiles(GraphicsFile *file);
extern char *GraphicsFile_GetSpriteTiles(GraphicsFile *file);
extern void GraphicsLoad_CopyMap(const void *src, int layer, void *target,
    unsigned int size);

#endif /* GAME_GRAPHICS_FILE_H_ */
