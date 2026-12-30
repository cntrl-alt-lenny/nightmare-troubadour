#include "game/ov000_object.h"
#include "game/main_shared.h"

extern HeapInfo data_02096f64;
extern void *func_ov000_021b90b4(void *texture);
extern void func_02007320(void *node);
extern void NNS_FndFreeToExpHeap(char *o, int p);

int func_ov000_021bdc1c(Ov000TextureNode *node) {
    Ov000TextureList *list = &data_ov000_0225a850;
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
    func_ov000_021b90b4((void *)node->unk0);
    func_02007320((void *)node);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)node);
    return 1;
}
