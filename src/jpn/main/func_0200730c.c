#include "../game/main_shared.h"
#include "../game/memory.h"

extern MemoryBlock data_02093660[];
extern int data_02095660[];

extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_0200730c(int group) {
    MemoryBlock *blocks = data_02093660;
    int index = data_02095660[group];
    int next;

    data_02095660[group] = -1;
    if (index == -1) {
        return;
    }
    for (;;) {
        next = blocks[index].next;
        NNS_FndFreeToExpHeap(data_02095644.unk2c, blocks[index].block);
        data_02093660[index].block = 0;
        data_02093660[index].next = -1;
        data_02093644.unk18--;
        if (next == -1) {
            break;
        }
        index = next;
    }
}
