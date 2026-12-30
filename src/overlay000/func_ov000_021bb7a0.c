/* The other tables that lie between these are the ones of func_ov000_021bc934. */

#include "game/ov000_shared.h"

extern Ov000_0225a858 data_ov000_0225a858;

Ov000_021bb7a0 *func_ov000_021bb7a0(int index) {
    Ov000_0225a858 *work = &data_ov000_0225a858;

    switch (index) {
    case 0:
        return work->unk0;
    case 1:
        return work->unk1248;
    case 2:
        return work->unk1478;
    case 4:
        return work->unk150C;
    case 3:
    default:
        return 0;
    }
}
