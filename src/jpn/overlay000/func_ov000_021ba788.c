#include "../game/ov000_shared.h"

Ov000_021bb7a0 *func_ov000_021ba788(int id) {
    Ov000_0225a858 *state = &data_ov000_0226f6d8;

    switch (id) {
    case 0:
        return state->unk0;
    case 1:
        return state->unk1090;
    case 2:
        return state->unk1400;
    case 4:
        return state->unk14F0;
    }
    return 0;
}
