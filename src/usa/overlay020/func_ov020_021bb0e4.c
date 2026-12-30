#include "../game/ov020_duel.h"

extern void Ov020_DeleteEffectNode(int index);
extern void func_ov020_021bb5f0(int player, int slot, u16 source, int removeAll);

void func_ov020_021bb0e4(int player, int slot) {
    Ov020Slot *entry;
    int index;
    int next;
    int id;
    int j;
    int i;

    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return;
    }
    entry = Ov020_GetSlot(player, slot);
    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];

        next = node->next;
        switch (node->kind) {
        case 2:
        case 3:
        case 7:
        case 9:
            Ov020_DeleteEffectNode(index);
            break;
        }
        index = next;
    }
    id = Ov020_GetSlot(player, slot)->card.id;
    if (id == 0x1343 || id == 0x1743) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                func_ov020_021bb5f0(i, j, (u8)player | ((u8)slot << 8), 1);
            }
        }
    }
    entry->counter = 0;
    Ov020_GetSlot(player, slot)->flags &= ~0x10;
}
