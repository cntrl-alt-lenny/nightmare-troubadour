#include "../game/main_shared.h"
#include "../game/memory.h"

extern MemoryBlock data_020936c0[];
extern int data_020956c0[];

extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_0200733c(int group) {
    MemoryBlock *blocks = data_020936c0;
    int index = data_020956c0[group];
    int next;

    data_020956c0[group] = -1;
    if (index == -1) {
        return;
    }
    for (;;) {
        next = blocks[index].next;
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, blocks[index].block);
        data_020936c0[index].block = 0;
        data_020936c0[index].next = -1;
        data_020936a4.unk18--;
        if (next == -1) {
            break;
        }
        index = next;
    }
}
