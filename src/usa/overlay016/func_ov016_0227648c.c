#include "../game/ov016_shared.h"

typedef unsigned int u32;

void func_ov016_0227648c(int value) {
    Ov016Work *work = &data_ov016_022800a0;
    int i;

    for (i = 0; i < 2; i++) {
        work->unk7bc[i].active = value;
    }
}
