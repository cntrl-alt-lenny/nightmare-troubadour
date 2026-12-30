#include "game/main_shared.h"
#include "game/ov000_shared.h"

extern Ov000_0225a844 *data_ov000_0225a844;
extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

void func_ov000_021ba5b0(void)
{
    Ov000_0225a844 *node = data_ov000_0225a844;
    Ov000_0225a844 *next;

    while (node != 0) {
        next = node->unkC;
        func_02007320(node);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)node);
        node = next;
    }
}
