#include "../game/cell_animation.h"

extern void func_02034654(CellAnimation *anim);

struct CellAnimation;

void NNS_G2dSetCellAnimationSequence(void *animation, const void *sequence) {
    NNS_G2dBindAnimCtrl(animation, sequence);
    func_02034654(animation);
}
