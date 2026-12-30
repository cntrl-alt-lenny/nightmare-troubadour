#include "game/ov016_shared.h"

typedef unsigned int u32;

extern Ov016Work data_ov016_02269080;

void func_ov016_0225f46c(int value) {
    Ov016Work *work = &data_ov016_02269080;
    int i;

    for (i = 0; i < 2; i++) {
        work->unk7bc[i].unk0_0 = value;
    }
}
