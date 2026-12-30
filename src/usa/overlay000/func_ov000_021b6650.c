#include "../game/ov000_shared.h"

void func_ov000_021b6650(int arg0) {
    Ov000Work *work = &data_ov000_0227175c;

    work->mode = (short)arg0;
    if (arg0 == 4) {
        work->unk13e = 0xffff;
    }
}
