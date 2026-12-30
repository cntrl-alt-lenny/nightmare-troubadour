#include "../game/ov000_shared.h"
#include "../game/ov015_shared.h"

void func_ov015_02276010(int value) {
    Ov015Work *work = &data_ov015_0227f108;

    data_ov015_02280108.unk48C_25 = value;
    if (value != 0) {
        work->unk14BC = 0xff;
        work->unk14C0 = work->unk1458 - 0x94000 - work->unk1448;
        work->unk14C4 = work->unk145C - 0x51000 - work->unk144C;
    }
}
