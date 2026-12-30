#include "game/main_shared.h"
#include "game/ov000_shared.h"

extern Ov000_0225a844 *data_ov000_0225a844;
extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

int func_ov000_021ba73c(Ov000_0225a844 *node)
{
    Ov000_0225a844 **head = &data_ov000_0225a844;
    Ov000_0225a844 *next = node->unkC;
    Ov000_0225a844 *prev = node->unk8;

    if (next != 0) {
        if (prev != 0) {
            next->unk8 = prev;
            prev->unkC = next;
        } else {
            *head = next;
            next->unk8 = 0;
        }
    } else {
        if (prev != 0)
            prev->unkC = 0;
        else
            *head = 0;
    }
    func_02007320(node);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)node);
    return 1;
}
