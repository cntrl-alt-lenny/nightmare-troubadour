#include "../game/ov020_duel.h"

typedef struct {
    u16 unk0;
    u16 pad2[3];
} Unk_022821fa;

extern Unk_022821fa data_ov020_0227fe1a[];
extern int Ov020_FindFreeEffectNode(int player);

void func_ov020_021bb6c0(int player, int slot, int kindAndParameter, int pair, int value) {
    int newIndex;
    u16 *tail;
    u16 index;
    u8 kind;
    u8 parameter;
    Ov020Node *node;

    newIndex = Ov020_FindFreeEffectNode(player);
    node = &data_ov020_0227fe14[newIndex];
    tail = &Ov020_GetSlot(player, slot)->chain;
    index = *tail;
    while (index != 0) {
        tail = &data_ov020_0227fe1a[index].unk0;
        index = data_ov020_0227fe1a[index].unk0;
    }
    *tail = newIndex;

    kind = kindAndParameter & 0xf;
    parameter = (kindAndParameter & 0xf0) >> 4;
    node->kind = kind;
    node->parameter = parameter;
    node->pair = pair;
    node->value = value;
    node->next = 0;
}
