typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsFile {
    char pad00[12];
    u16 headerSize, count;
} GraphicsFile;

typedef struct {
    u32 tag;
    int length;
} GraphicsBlock;

typedef struct {
    GraphicsBlock block;
    u8 format, subformat, entrySize, pad0b;
    int mapSize;
    u16 width, height;
    int unk14, tileSize;
} BackgroundBlock;

extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);

int func_0201b59c(GraphicsFile *file) {
    BackgroundBlock *background = GraphicsFile_FindBlock(file, 'BGDT');

    return background != 0 ? background->tileSize : 0;
}
