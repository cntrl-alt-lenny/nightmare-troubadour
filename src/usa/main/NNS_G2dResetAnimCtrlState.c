#include "../game/scene2d.h"
#include "game/animation_data.h"

void NNS_G2dResetAnimCtrlState(AnimationControl *control) {
    if ((control->speed > 0) ^ control->backwards) {
        control->frame = control->sequence->frames + control->sequence->loopStartFrame;
    } else {
        control->frame = control->sequence->frames + control->sequence->frameCount - 1;
    }
    control->time = 0;
}
