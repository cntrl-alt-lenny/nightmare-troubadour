#include "../game/main_shared.h"
#include <nitro/mi.h>
#include "../game/ov000_shared.h"
#include <nnsys/fnd_heap.h>

extern void func_02007458(void *block, int group);

Ov000_0225a844 *func_ov000_021b8608(int (*callback)(void *), void *arg)
{
    Ov000_0225a844 **head = &data_ov000_0226f6c4;
    Ov000_0225a844 *node;
    Ov000_0225a844 *last;

    node = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, sizeof(Ov000_0225a844), 4);
    if (node != 0)
        func_02007458(node, 0);
    last = func_ov000_021b8698();
    MI_CpuClear32(node, sizeof(Ov000_0225a844));
    if (last != 0) {
        last->unkC = node;
        node->unk8 = last;
    } else {
        *head = node;
        node->unk8 = 0;
    }
    node->unk0 = callback;
    node->unk4 = arg;
    return node;
}
