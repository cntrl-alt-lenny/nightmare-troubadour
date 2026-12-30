#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;

void func_ov015_02261130(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int time;
    int x;
    int y;

    if (!data_ov015_0226b4a8.unk48C_25) {
        return;
    }
    time = work->unk14BC;
    x = work->unk1458 - 0x94000;
    y = work->unk145C - 0x51000;
    time -= 4;
    if (time < 0) {
        time = 0;
    }
    work->unk1448 = x - work->unk14C0 * time / 255;
    work->unk144C = y - work->unk14C4 * time / 255;
    work->unk14BC = time;
}
