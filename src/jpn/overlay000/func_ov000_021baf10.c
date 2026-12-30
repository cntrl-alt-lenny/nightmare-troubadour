#include "../game/ov000_shared.h"

void func_ov000_021baf10(int arg0, int arg1) {
    Ov000_0225a858 *state = &data_ov000_0226f6d8;

    if (!data_ov000_022716d8.unk6D8_0) {
        return;
    }
    if (arg0 != state->unk26D0) {
        return;
    }
    state->unk25B8[state->unk2678++] = arg1;
}
