#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov000_shared.h"

extern void func_02007214(void *p);

void func_ov000_021b8404(void)
{
    Ov000_0225a844 *node = data_ov000_0226f6c4;
    Ov000_0225a844 *next;

    while (node != 0) {
        next = node->unkC;
        func_02007214(node);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, node);
        node = next;
    }
}
