#include "../game/main_shared.h"
#include <nnsys/fnd_heap.h>
#include "../game/scene2d.h"

extern void func_02007458(void *arg0, int arg1);

CellAnimation *func_0201bde4(int count) {
    CellAnimation *animations = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, count * sizeof(CellAnimation), 4);

    if (animations != 0) {
        func_02007458(animations, 0);
    }
    return animations;
}
