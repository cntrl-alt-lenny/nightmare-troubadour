#include <nnsys/fnd_heap.h>
#include "../game/ov000_object.h"
#include "../game/main_shared.h"

extern void *func_ov000_021b7008(void *texture);
extern void func_02007244(void *node);

int func_ov000_021bbb70(Ov000TextureNode *node) {
    Ov000TextureList *list = &data_ov000_022718b0;
    Ov000TextureNode *next = node->next;
    Ov000TextureNode *prev = node->prev;

    if (next != 0) {
        if (prev != 0) {
            next->prev = prev;
            prev->next = next;
        } else {
            list->unk4 = next;
            next->prev = 0;
        }
    } else if (prev != 0) {
        prev->next = 0;
    } else {
        list->unk4 = 0;
    }
    func_ov000_021b7008((void *)node->unk0);
    func_02007244((void *)node);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, node);
    return 1;
}
