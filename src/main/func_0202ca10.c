#include "game/sound_ramp.h"

extern int Div(int num, int denom);

int func_0202ca10(SoundRamp *ramp, int target, int frames) {
    int value = target << 8;
    int step;

    ramp->target = value;
    ramp->frames = frames;
    if (frames == 0) {
        ramp->current = value;
        return 0;
    }
    step = Div(value - ramp->current, frames);
    if (step == 0) {
        step = 1;
    }
    ramp->step = step;
    return 1;
}
