#include "../game/cell_animation.h"

extern void func_02034654(CellAnimation *anim);
extern int func_020334c0(AnimationControl *control, int step);
struct CellAnimation;

void NNS_G2dTickCellAnimation(CellAnimation *animation, int step) {
    int r = func_020334c0(&animation->control, step);

    if (r == 0) {
        return;
    }
    func_02034654(animation);
}
