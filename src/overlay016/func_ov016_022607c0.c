#include "game/ov016_shared.h"

typedef unsigned int u32;

extern Ov016Work data_ov016_02269080;

void func_ov016_022607c0(void) {
    Ov016Work *work = &data_ov016_02269080;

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
