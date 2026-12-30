#include "../game/cell_animation.h"

extern void func_02034694(CellAnimation *anim);
extern int func_02033500(AnimationControl *control, int step);
struct CellAnimation;

void NNS_G2dTickCellAnimation(CellAnimation *animation, int step) {
    int r = func_02033500(&animation->control, step);

    if (r == 0) {
        return;
    }
    func_02034694(animation);
}
