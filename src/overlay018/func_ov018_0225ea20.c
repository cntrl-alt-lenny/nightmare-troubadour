#include "game/ov018_shared.h"

typedef unsigned int u32;
typedef int s32;

extern Ov018_022602c0 data_ov018_022602c0;

#define ABS(x) ((x) >= 0 ? (x) : -(x))

void func_ov018_0225ea20(int index, int fast)
{
    Ov018_022602c0 *state = &data_ov018_022602c0;
    int target = (index << 7) + 0x40;
    int delta;

    state->unk2c4_0 = state->unk2c0;
    state->unk2c4_11 = target - state->unk2c0;
    if (ABS(delta = state->unk2c4_11) < 2) {
        state->unk2c0 = target;
        return;
    }
    if (delta < 0) {
        delta = -delta;
    }
    if (delta > 0x100) {
        state->unk2c4_11 -= 0x200;
    }
    if (fast) {
        state->unk2c4_11 += state->unk2c4_11 / 8;
    }
    state->unk2bc = 0x100000;
}
