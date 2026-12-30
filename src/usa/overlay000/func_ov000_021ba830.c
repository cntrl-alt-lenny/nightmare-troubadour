#include "../game/ov000_shared.h"

void func_ov000_021ba830(int id, int count) {
    Ov000_0225a858 *state = &data_ov000_022718b8;

    switch (id) {
    case 0:
        state->unk26B4 = count;
        break;
    case 1:
        state->unk26B8 = count;
        break;
    case 2:
        state->unk26BC = count;
        break;
    case 4:
        state->unk26C0 = count;
        break;
    }
}
