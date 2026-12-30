#include "../game/main_shared.h"
#include "../game/memory.h"

extern MemoryBlock data_020936c0[];
extern int data_020956c0[];

extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void func_02007508(void);

void func_020073dc(void) {
    int group;

    for (group = 0; group < 3; group++) {
        MemoryBlock *blocks;
        int index = data_020956c0[group];
        int next;

        if (index != -1) {
            blocks = data_020936c0;
            for (;;) {
                next = data_020936c0[index].next;
                NNS_FndFreeToExpHeap(data_020956a4.unk2c, data_020936c0[index].block);
                blocks[index].block = 0;
                blocks[index].next = -1;
                data_020936a4.unk18--;
                if (next == -1) {
                    break;
                }
                index = next;
            }
        }
    }
    func_02007508();
}
