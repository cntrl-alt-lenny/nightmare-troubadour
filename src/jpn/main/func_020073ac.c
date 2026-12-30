#include "../game/main_shared.h"
#include "../game/memory.h"

extern MemoryBlock data_02093660[];
extern int data_02095660[];

extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void func_020074d8(void);

void func_020073ac(void) {
    int group;

    for (group = 0; group < 3; group++) {
        MemoryBlock *blocks;
        int index = data_02095660[group];
        int next;

        if (index != -1) {
            blocks = data_02093660;
            for (;;) {
                next = data_02093660[index].next;
                NNS_FndFreeToExpHeap(data_02095644.unk2c, data_02093660[index].block);
                blocks[index].block = 0;
                blocks[index].next = -1;
                data_02093644.unk18--;
                if (next == -1) {
                    break;
                }
                index = next;
            }
        }
    }
    func_020074d8();
}
