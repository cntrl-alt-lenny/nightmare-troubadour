#include "../game/memory.h"

void func_020074d8(void) {
    MemoryState *p = &data_02093644;
    int i;

    for (i = 0; i < 4; i++) {
        p->unk201c[i] = -1;
    }
}
