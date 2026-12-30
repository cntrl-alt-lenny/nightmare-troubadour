#include "game/ov000_shared.h"

extern Ov000_0225a858 data_ov000_0225a858;

int func_ov000_021bc994(int id) {
    Ov000_0225a858 *state = &data_ov000_0225a858;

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
