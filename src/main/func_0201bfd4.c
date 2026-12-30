#include "game/main_shared.h"
#include <nnsys/fnd_heap.h>
#include "game/scene2d.h"

extern void func_02007564(void *arg0, int arg1);

CellAnimation *func_0201bfd4(int count) {
    CellAnimation *animations = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, count * sizeof(CellAnimation), 4);

    if (animations != 0) {
        func_02007564(animations, 0);
    }
    return animations;
}
