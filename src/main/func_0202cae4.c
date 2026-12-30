#include "game/sound_ramp.h"

void func_0202cae4(SoundRamp *ramp, int value) {
    ramp->target = value << 8;
    ramp->current = ramp->target;
    ramp->frames = 0;
    ramp->step = 0;
}
