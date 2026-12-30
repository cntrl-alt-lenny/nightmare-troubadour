#include "../game/main_shared.h"

extern void func_02007244(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

int func_0200e940(void *block) {
    if (block == 0) {
        return 0;
    }
    func_02007244(block);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, block);
    return 1;
}
