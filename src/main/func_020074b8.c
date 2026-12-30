#include "game/main_shared.h"

typedef struct MemoryBlock {
    void *block;
    u32 group : 8;
    int next : 24;
} MemoryBlock;

typedef struct MemoryState {
    u8 pad0[0x18];
    int unk18;
} MemoryState;

extern MemoryBlock data_02094f80[];
extern int data_02096f80[];
extern MemoryState data_02094f64;

extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void func_020075e4(void);

void func_020074b8(void) {
    int group;

    for (group = 0; group < 3; group++) {
        MemoryBlock *blocks;
        int index = data_02096f80[group];
        int next;

        if (index != -1) {
            blocks = data_02094f80;
            for (;;) {
                next = data_02094f80[index].next;
                NNS_FndFreeToExpHeap(data_02096f64.unk2c, data_02094f80[index].block);
                blocks[index].block = 0;
                blocks[index].next = -1;
                data_02094f64.unk18--;
                if (next == -1) {
                    break;
                }
                index = next;
            }
        }
    }
    func_020075e4();
}
