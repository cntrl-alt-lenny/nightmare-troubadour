#include "../game/sprite_cell.h"
#include <nitro/mi.h>

extern unsigned int func_020342a8(Sprite *out, unsigned int count, const SpriteCell *cell,
        const SpriteMatrix *matrix, const int offset[2], unsigned short idx, int dbl);
typedef unsigned short u16;
typedef unsigned int u32;

extern Sprite data_02186a00[32];

extern int Layer_GetSpriteLayer(int engine);
extern int func_0201b664(int layer);
extern Sprite *func_02005fe8(int engine, int order);

Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, u16 affine,
    int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset,
    int paletteOffset, int mode, int mosaic) {
    int shift;
    int palette;
    Sprite *result;
    int count;
    int i;
    int baseTile;

    shift = func_0201b664(Layer_GetSpriteLayer(engine)) + 5;
    baseTile = pictureOffset >> shift;
    if (paletteOffset >= 0x200) {
        palette = paletteOffset >> 9;
    } else {
        palette = paletteOffset >> 5;
    }
    count = func_020342a8(data_02186a00, 32, cell, matrix, position, affine, doubleSize);
    for (i = 0; i < count; i++) {
        result = func_02005fe8(engine, order);
        MIi_CpuCopy16(&data_02186a00[count - i - 1], result, 6);
        result->tile += baseTile;
        result->palette += palette;
        result->priority = priority;
        result->mosaic = mosaic;
        result->mode = mode;
    }
    return result;
}
