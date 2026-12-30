#include "../game/ov020_duel.h"

int Ov020_FindSlotEffectIndexByValue(int player, int slot, int effectId, int value) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];
        u16 kind = node->kind;
        u16 next = node->next;

        if (kind < 6 && node->effectId == effectId && node->value == value) {
            return index;
        }
        index = next;
    }
    return 0;
}
