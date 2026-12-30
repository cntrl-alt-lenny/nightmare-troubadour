#include "game/main_shared.h"
#include "game/memory.h"

extern MemoryBlock data_02094f80[];
extern int data_02096f80[];

extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_02007418(int group) {
    MemoryBlock *blocks = data_02094f80;
    int index = data_02096f80[group];
    int next;

    data_02096f80[group] = -1;
    if (index == -1) {
        return;
    }
    for (;;) {
        next = blocks[index].next;
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, blocks[index].block);
        data_02094f80[index].block = 0;
        data_02094f80[index].next = -1;
        data_02094f64.unk18--;
        if (next == -1) {
            break;
        }
        index = next;
    }
}
