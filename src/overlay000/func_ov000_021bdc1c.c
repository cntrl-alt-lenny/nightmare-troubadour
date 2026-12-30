#include "game/ov000_object.h"

typedef struct {
    char pad0[0x2c];
    char *unk2C;
} Heaps;

extern Heaps data_02096f64;
extern void *func_ov000_021b90b4(Ov000Texture *texture);
extern void func_02007320(Ov000TextureNode *node);
extern void NNS_FndFreeToExpHeap(char *o, void *p);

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
    func_ov000_021b90b4(node->unk0);
    func_02007320(node);
    NNS_FndFreeToExpHeap(data_02096f64.unk2C, node);
    return 1;
}
