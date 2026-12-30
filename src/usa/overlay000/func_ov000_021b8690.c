#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov000_shared.h"

extern void func_02007244(void *p);

int func_ov000_021b8690(Ov000_0225a844 *node)
{
    Ov000_0225a844 **head = &data_ov000_022718a4;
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
    func_02007244(node);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, node);
    return 1;
}
