#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov000_shared.h"

extern void func_02007244(void *p);

void func_ov000_021b8504(void)
{
    Ov000_0225a844 *node = data_ov000_022718a4;
    Ov000_0225a844 *next;

    while (node != 0) {
        next = node->unkC;
        func_02007244(node);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, node);
        node = next;
    }
}
