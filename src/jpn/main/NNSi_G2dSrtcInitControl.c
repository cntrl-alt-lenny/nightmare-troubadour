#include "../game/cell_animation.h"

void NNSi_G2dSrtcInitControl(G2dSrtControl *control, int type) {
    control->type = type;
    NNSi_G2dSrtcSetInitialValue(control);
}
