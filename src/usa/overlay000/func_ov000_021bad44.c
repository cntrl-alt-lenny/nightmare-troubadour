#include "../game/ov000_shared.h"

int func_ov000_021bad44(int id, int index) {
    Ov000_0225a858 *state = &data_ov000_022718b8;

    switch (id) {
    case 0:
        return state->unk0[index].unk0;
    case 1:
        return state->unk1090[index].unk0;
    case 2:
        return state->unk1400[index].unk0;
    case 4:
        return state->unk14F0[index].unk0;
    }
    return 0;
}
