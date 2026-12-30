#include "../game/sprite_cell.h"
#include "../game/script_objects.h"

extern Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, unsigned short affine,
    int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset,
    int paletteOffset, int mode, int mosaic);

int func_02024b9c(ScriptSprite *sprite) {
    int pos[2];
    ScriptAnimationData *data = &sprite->animated.data;
    ScriptCellSet *set = &sprite->animated.set;
    CellAnimation *cell;
    int i;

    pos[0] = (u32)(sprite->pos.x >> 4) << 12;
    pos[1] = (u32)(sprite->pos.y >> 4) << 12;
    for (i = 0; i < SCRIPT_SPRITE_CELLS; i++) {
        if (i >= data->animationCount) {
            continue;
        }
        if (!(set->mask & (1 << i))) {
            continue;
        }
        cell = set->cellAnimations[i];
        if (cell == 0) {
            continue;
        }
        func_0201be20(sprite->screen == 0 ? 1 : 2, cell->currentCell, pos, 0, 0, 0, sprite->order,
            sprite->priority, data->pictureOffset, data->paletteOffset, 0, 0);
    }
    return 1;
}
