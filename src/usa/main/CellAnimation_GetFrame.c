#include "../game/cell_animation.h"

u32 CellAnimation_GetFrame(CellAnimation *sprite) {
    return NNS_G2dGetAnimCtrlCurrentFrame(&sprite->control);
}
