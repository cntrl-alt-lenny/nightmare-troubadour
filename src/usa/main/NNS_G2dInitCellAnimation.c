#include "../game/cell_animation.h"

void NNS_G2dInitCellAnimation(CellAnimation *animation, const void *sequence, CellBank *cellBank) {
    animation->cellBank = cellBank;
    animation->transferHandle = -1;
    NNSi_G2dSrtcInitControl((G2dSrtControl *)&animation->transform, 1);
    NNS_G2dInitAnimCtrl(&animation->control);
    NNS_G2dSetCellAnimationSequence(animation, sequence);
}
