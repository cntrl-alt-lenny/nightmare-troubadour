typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 y : 8, affineMode : 2, mode : 2, mosaic : 1, colours256 : 1, shape : 2;
    u32 x : 9, unk25 : 7;
    u32 tile : 10, priority : 2, palette : 4, affine : 16;
} Sprite;

typedef struct SpriteCell SpriteCell;

typedef struct {
    int a, b, c, d;
} SpriteMatrix;

extern Sprite data_021883c0[32];

extern int Layer_GetSpriteLayer(int engine);
extern int func_0201b860(int layer);
extern u32 NNS_G2dMakeCellToOams(Sprite *out, u32 count, const SpriteCell *cell,
    const SpriteMatrix *m, const int offset[2], u16 idx, int dbl);
extern Sprite *func_020060f0(int engine, int order);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);

Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, u16 affine,
    int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset,
    int paletteOffset, int mode, int mosaic) {
    int shift;
    int palette;
    Sprite *result;
    int count;
    int i;
    int baseTile;

    shift = func_0201b860(Layer_GetSpriteLayer(engine)) + 5;
    baseTile = pictureOffset >> shift;
    if (paletteOffset >= 0x200) {
        palette = paletteOffset >> 9;
    } else {
        palette = paletteOffset >> 5;
    }
    count = NNS_G2dMakeCellToOams(data_021883c0, 32, cell, matrix, position, affine, doubleSize);
    for (i = 0; i < count; i++) {
        result = func_020060f0(engine, order);
        MIi_CpuCopy16(&data_021883c0[count - i - 1], result, 6);
        result->tile += baseTile;
        result->palette += palette;
        result->priority = priority;
        result->mosaic = mosaic;
        result->mode = mode;
    }
    return result;
}
