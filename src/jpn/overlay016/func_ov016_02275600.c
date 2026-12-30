#include "../game/ov016_shared.h"

typedef unsigned int u32;

void func_ov016_02275600(void) {
    Ov016Work *work = &data_ov016_0227dec0;

    work->unk898_8 = 0xff;
    switch (work->unk897) {
    case 0:
        work->unk898_16 = 2;
        break;
    case 3:
        work->unk898_16 = 1;
        break;
    }
}
