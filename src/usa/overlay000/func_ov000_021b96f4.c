/* The other tables that lie between these are the ones of func_ov000_021ba888. */

#include "../game/ov000_shared.h"

Ov000_021bb7a0 *func_ov000_021b96f4(int index) {
    Ov000_0225a858 *work = &data_ov000_022718b8;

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
