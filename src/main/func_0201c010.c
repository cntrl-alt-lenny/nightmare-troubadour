#include "game/sprite_cell.h"
#include <nitro/mi.h>
typedef unsigned short u16;
typedef unsigned int u32;

extern Sprite data_021883c0[32];

extern int Layer_GetSpriteLayer(int engine);
extern int func_0201b860(int layer);
extern Sprite *func_020060f0(int engine, int order);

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
