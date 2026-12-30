#include <nitro/mi.h>
#include <nnsys/fnd_heap.h>
#include "../game/ov000_object.h"
#include "../game/main_shared.h"

extern void func_02007458(void *block, int group);

extern Ov000TextureNode *func_ov000_021bbb90(void);

Ov000TextureNode *func_ov000_021bbaf4(Ov000TextureNode *source)
{
    Ov000TextureList *list = &data_ov000_0226f6d0;
    Ov000TextureNode *last;
    Ov000TextureNode *node;

    node = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, sizeof(Ov000TextureNode), 4);
    if (node != 0)
        func_02007458(node, 0);
    last = func_ov000_021bbb90();
    MI_CpuClear32(node, sizeof(Ov000TextureNode));
    if (last != 0) {
        last->next = node;
        node->prev = last;
    } else {
        list->unk4 = node;
        node->prev = 0;
    }
    node->unk0 = source->unk0;
    node->unk4 = source->unk4;
    node->unk6 = 1;
    return node;
}
