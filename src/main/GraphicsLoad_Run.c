typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

enum {
    BLOCK_PALETTE = 0x544c4150,
    BLOCK_BACKGROUND = 0x54444742,
    BLOCK_SPRITES = 0x444a424f
};

typedef struct {
    char pad0[0xc];
    u16 headerSize;
    u16 count;
} GraphicsFile;

typedef struct {
    u32 tag;
    int length;
} GraphicsBlock;

typedef struct {
    GraphicsFile *file;
    char pad4[0xc];
    s16 paletteOffset;
} GraphicsLoadRequest;

extern int func_0201b54c(GraphicsLoadRequest *load, GraphicsBlock *block);
extern int func_0201ad74(GraphicsLoadRequest *load, GraphicsBlock *block);
extern int func_0201ac7c(GraphicsLoadRequest *load, GraphicsBlock *block);

int GraphicsLoad_Run(GraphicsLoadRequest *load) {
    GraphicsFile *header = load->file;
    int count = header->count;
    GraphicsBlock *block = (GraphicsBlock *)((char *)header + header->headerSize);
    int i;

    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case BLOCK_PALETTE:
            if (load->paletteOffset != -1) {
                func_0201b54c(load, block);
            }
            break;
        case BLOCK_BACKGROUND:
            func_0201ad74(load, block);
            break;
        case BLOCK_SPRITES:
            func_0201ac7c(load, block);
            break;
        }
        block = (GraphicsBlock *)((char *)block + block->length);
    }
    return 0;
}
