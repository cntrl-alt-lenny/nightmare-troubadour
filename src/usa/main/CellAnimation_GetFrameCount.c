#include "../game/cell_animation.h"

u16 CellAnimation_GetFrameCount(CellAnimation *sprite) {
    return sprite->control.sequence->frameCount;
}
