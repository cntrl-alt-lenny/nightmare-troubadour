#include "game/sound.h"

extern int Div(int num, int denom);

void func_020317c0(SoundStreamPlayer *player, int target, int frames) {
    SoundRamp *ramp = &player->pan;
    int value = target << 8;
    int step;

    ramp->target = value;
    ramp->frames = frames;
    if (frames == 0) {
        return;
    }
    step = Div(value - ramp->current, frames);
    if (step == 0) {
        step = 1;
    }
    ramp->step = step;
}
