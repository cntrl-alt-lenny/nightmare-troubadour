#include "../game/cell_animation.h"

/* Gives the control a sequence and resets it (NNS_G2dResetAnimCtrlState). */
void NNS_G2dBindAnimCtrl(void *animation, const void *sequence) {
    ((AnimationControl *)animation)->sequence = (SpriteSequence *)sequence;
    NNS_G2dResetAnimCtrlState((AnimationControl *)animation);
}
