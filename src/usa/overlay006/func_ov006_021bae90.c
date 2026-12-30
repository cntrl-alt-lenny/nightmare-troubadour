#include "../game/main_shared.h"
#include <nitro/mi.h>
#include <nnsys/fnd_heap.h>
#include "../game/ov006_shared.h"

extern void func_02007488(void *block, int group);

Ov006_021bd748 *func_ov006_021bae90(Ov006_021bb7dc *unusedMenu) {
    Ov006_021bd748 *node = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, sizeof(*node), 4);

    if (node != 0) {
        func_02007488(node, 0);
    }
    MI_CpuClear32(node, sizeof(*node));
    return node;
}
