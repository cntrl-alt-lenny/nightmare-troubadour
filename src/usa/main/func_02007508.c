#include "../game/memory.h"

void func_02007508(void) {
    MemoryState *p = &data_020936a4;
    int i;

    for (i = 0; i < 4; i++) {
        p->unk201c[i] = -1;
    }
}
