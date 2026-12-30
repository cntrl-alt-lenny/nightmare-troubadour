#ifndef GAME_GRAPHICS_FILE_H_
#define GAME_GRAPHICS_FILE_H_

#include "game/types.h"

typedef struct GraphicsFile {
    char unk00[12];
    u16 headerSize, count;
} GraphicsFile;
typedef struct {
    u32 tag;
    int length;
} GraphicsBlock;
typedef struct {
    char unk00[0xc];
    int mapSize;
    char unk10[0xc];
    u16 map[1];
} BackgroundBlock;
typedef struct {
    char unk00[0xc];
    int tableSize;
    char unk10[0x10];
    char data[1];                    /* 0x20: tiles follow the word-aligned table */
} SpriteBlock;

extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern int Layer_GetSpriteLayer(int engine);

extern char *GraphicsFile_GetBackgroundTiles(GraphicsFile *file);
extern char *GraphicsFile_GetSpriteTiles(GraphicsFile *file);
extern void GraphicsLoad_CopyMap(const void *src, int layer, unsigned int target,
    unsigned int size);

#endif /* GAME_GRAPHICS_FILE_H_ */
