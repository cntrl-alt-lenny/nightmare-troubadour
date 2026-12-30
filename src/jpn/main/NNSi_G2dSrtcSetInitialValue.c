#include <nitro/mi.h>
#include "../game/library_objects.h"

void NNSi_G2dSrtcSetInitialValue(G2dSrtControl *control) {

    MI_CpuClear16(&control->scaleX, 24);
    control->scaleX = 0x1000;
    control->scaleY = 0x1000;
}
