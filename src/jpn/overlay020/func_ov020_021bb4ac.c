#include "../game/ov020_duel.h"

extern void Ov020_DeleteEffectNode(int index);

void func_ov020_021bb4ac(int player, int slot, u16 source, int removeAll) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fb74[index];
        u16 next = node->next;

        if (node->kind >= 6 && node->effectId == source) {
            Ov020_DeleteEffectNode(index);
            if (!removeAll) {
                return;
            }
        }
        index = next;
    }
}
