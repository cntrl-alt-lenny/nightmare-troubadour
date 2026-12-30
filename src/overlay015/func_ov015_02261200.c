#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;

void func_ov015_02261200(int value) {
    Ov015Work *work = &data_ov015_0226a4a8;

    data_ov015_0226b4a8.unk48C_25 = value;
    if (value != 0) {
        work->unk14BC = 0xff;
        work->unk14C0 = work->unk1458 - 0x94000 - work->unk1448;
        work->unk14C4 = work->unk145C - 0x51000 - work->unk144C;
    }
}
