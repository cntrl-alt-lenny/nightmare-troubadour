#include "../game/ov000_shared.h"

void func_ov000_021b6550(int arg0) {
    Ov000Work *work = &data_ov000_0226f57c;

    work->mode = (short)arg0;
    if (arg0 == 4) {
        work->unk13e = 0xffff;
    }
}
