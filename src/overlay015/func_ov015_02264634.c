#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;

int func_ov015_02264634(int x, int y) {
    Ov015Work *work = &data_ov015_0226a4a8;

    if (data_ov015_0226b4a8.unk448 < x && work->unk1448 + 0x100000 > x
        && work->unk144C < y && work->unk144C + 0x100000 > y) {
        return 1;
    }
    return 0;
}
