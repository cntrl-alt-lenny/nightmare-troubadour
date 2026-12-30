#include "../game/main_shared.h"

extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_02006c64(void *arg0) {
    func_02007214(arg0);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, arg0);
}
