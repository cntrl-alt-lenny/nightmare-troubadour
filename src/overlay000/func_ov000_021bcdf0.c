#include "game/ov000_shared.h"

extern Ov000_0225a858 data_ov000_0225a858;

int func_ov000_021bcdf0(int id, int index) {
    Ov000_0225a858 *state = &data_ov000_0225a858;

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
