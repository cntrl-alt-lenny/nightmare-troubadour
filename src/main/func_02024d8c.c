#include "game/script_objects.h"

typedef struct {
    int x;
    int y;
} Vec2;

extern int func_0201c010(int arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

int func_02024d8c(ScriptSprite *sprite) {
    Vec2 pos;
    ScriptAnimationData *data = &sprite->animated.data;
    ScriptCellSet *set = &sprite->animated.set;
    CellAnimation *cell;
    int i;

    pos.x = (sprite->pos.x >> 4) << 12;
    pos.y = (sprite->pos.y >> 4) << 12;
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
        func_0201c010(sprite->screen == 0 ? 1 : 2, cell->currentCell, &pos, 0, 0, 0, sprite->order,
            sprite->priority, data->pictureOffset, data->paletteOffset, 0, 0);
    }
    return 1;
}
