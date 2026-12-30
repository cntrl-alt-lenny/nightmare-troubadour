#include "../game/main_shared.h"

extern void func_02007244(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_02006c94(void *arg0) {
    func_02007244(arg0);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, arg0);
}
