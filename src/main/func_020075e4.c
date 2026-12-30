#include "game/memory.h"

void func_020075e4(void) {
    MemoryState *p = &data_02094f64;
    int i;

    for (i = 0; i < 4; i++) {
        p->unk201c[i] = -1;
    }
}
