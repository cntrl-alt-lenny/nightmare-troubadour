typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GraphicsFile GraphicsFile;

typedef struct {
    GraphicsFile *file;
    u16 width;
    u16 height;
    u32 unk8_0 : 1;
    u32 unk8_1 : 1;
} Struct_0226ba38;

typedef struct {
    char pad0[8];
    u8 format;
    char pad9[0xb];
    u16 unk14;
    u16 unk16;
} BackgroundBlock;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern Struct_0226ba38 data_ov015_0226ba38;
extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);
extern void *func_02006d98(const char *path, int mode);
extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);

void func_ov015_02266344(const char *path) {
    Struct_0226ba38 *image = &data_ov015_0226ba38;
    BackgroundBlock *block;

    if (image->file != 0) {
        GraphicsFile *file = image->file;

        func_02007320(file);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)file);
    }
    image->file = func_02006d98(path, 4);
    block = GraphicsFile_FindBlock(image->file, 'BGDT');
    if (block->format != 0) {
        image->unk8_0 = 1;
    } else {
        image->unk8_0 = 0;
    }
    if (block->format != 0) {
        image->unk8_1 = 1;
    }
    image->width = block->unk14;
    image->height = block->unk16;
}
