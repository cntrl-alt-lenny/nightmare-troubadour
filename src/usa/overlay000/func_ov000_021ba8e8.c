#include "../game/ov000_shared.h"

int func_ov000_021ba8e8(int id) {
    Ov000_0225a858 *state = &data_ov000_022718b8;

    switch (id) {
    case 0:
        return state->unk26B4;
    case 1:
        return state->unk26B8;
    case 2:
        return state->unk26BC;
    case 4:
        return state->unk26C0;
    }
    return 0;
}
