#include "../game/ov020_duel.h"

extern void Ov020_DeleteEffectNode(int index);

void func_ov020_021bb56c(int player, int slot, int effectId, int removeAll) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];
        u16 next = node->next;

        if (node->kind < 6 && node->effectId == effectId) {
            Ov020_DeleteEffectNode(index);
            if (!removeAll) {
                return;
            }
        }
        index = next;
    }
}
