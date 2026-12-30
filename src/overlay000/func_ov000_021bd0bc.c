#include "game/ov000_shared.h"

extern Ov000_0225c858 data_ov000_0225c858;
extern Ov000_0225a858 data_ov000_0225a858;

void func_ov000_021bd0bc(int arg0, int arg1) {
    Ov000_0225a858 *state = &data_ov000_0225a858;

    if (!data_ov000_0225c858.unk6D8_0) {
        return;
    }
    if (arg0 != state->unk26D0) {
        return;
    }
    state->unk25B8[state->unk2678++] = arg1;
}
