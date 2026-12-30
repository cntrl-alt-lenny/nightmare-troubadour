#include "../game/main_shared.h"

extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

int func_0200e900(void *block) {
    if (block == 0) {
        return 0;
    }
    func_02007214(block);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
    return 1;
}
