#include "../game/main_shared.h"
#include <nnsys/fnd_heap.h>

typedef struct {
    char pad0[0x54];
} CellAnimation;

extern void func_02007458(void *arg0, int arg1);

CellAnimation *func_0201bde4(int count) {
    CellAnimation *animations = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, count * sizeof(CellAnimation), 4);

    if (animations != 0) {
        func_02007458(animations, 0);
    }
    return animations;
}
