#include "../game/cell_animation.h"

extern void func_02034654(CellAnimation *anim);

void G2d_ApplyCellFrame(CellAnimation *sprite, int frame) {
    int valid = NNS_G2dSetAnimCtrlCurrentFrame(&sprite->control, frame);

    if (valid == 0) {
        return;
    }
    func_02034654(sprite);
}
