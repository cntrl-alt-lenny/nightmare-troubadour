typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    void *file;
    void *cells;
    u16 *map;
    u32 tileOffset;
    s16 paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 unk14_4 : 5;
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

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void DC_FlushRange(void *start, u32 size);
extern u32 _u32_div_f(u32 a, u32 b);
extern void GraphicsLoad_CopyMap(const void *src, int layer, void *target, u32 size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void *AllocBlock(int size, int align, int group) {
    void *block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, align);

    if (block != 0) {
        func_02007564(block, group);
    }
    return block;
}

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

void func_0201b154(GraphicsLoadRequest *load, BackgroundBlock *block) {
    u16 *src = block->data.map;
    u16 *scratch = AllocBlock(0x2000, 4, 0);
    int paletteShift;
    int firstTile;
    int i;

    if (block->mapSize != 0) {
        paletteShift = load->largePalette ? 9 : 5;
        DC_FlushRange(src, block->mapSize);
        firstTile = load->tileOffset / (u32)((load->largePalette + 1) << 5);
        if (block->entrySize == 4) {
            u32 *wide = (u32 *)src;

            for (i = 0; i < load->mapWidth * load->mapHeight; i++) {
                scratch[i] = (((firstTile + wide[i]) & 0x3ff) | (u16)(wide[i] >> 16)) +
                    ((load->paletteOffset >> paletteShift) << 12);
            }
            src = scratch;
        } else if (firstTile | load->paletteOffset) {
            for (i = 0; i < load->mapWidth * load->mapHeight; i++) {
                scratch[i] = firstTile + src[i] + ((load->paletteOffset >> paletteShift) << 12);
            }
            src = scratch;
        }
        if (!load->useArea) {
            load->right = load->mapWidth;
            load->bottom = load->mapHeight;
        }
        if (load->mapWidth == 32 && !load->useArea) {
            GraphicsLoad_CopyMap(src, load->layer, load->map, load->mapHeight * (load->mapWidth * 2));
        } else {
            for (i = 0; i < load->bottom - load->top; i++) {
                GraphicsLoad_CopyMap(&src[block->width * (i + load->top) + load->left], load->layer,
                    &load->map[load->x + (i + load->y) * 32], (load->right - load->left) * 2);
            }
        }
    }
    FreeBlock(scratch);
}
