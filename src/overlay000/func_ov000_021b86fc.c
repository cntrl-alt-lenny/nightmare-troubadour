#include "game/ov000_shared.h"

extern Ov000Work data_ov000_0225a6fc;

void func_ov000_021b86fc(int arg0) {
    Ov000Work *work = &data_ov000_0225a6fc;

    work->unk140_0 = (short)arg0;
    if (arg0 == 4) {
        work->unk13e = 0xffff;
    }
}
