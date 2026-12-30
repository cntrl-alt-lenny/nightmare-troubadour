#include "game/main_shared.h"

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_02006d70(void *arg0) {
    func_02007320(arg0);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, arg0);
}
