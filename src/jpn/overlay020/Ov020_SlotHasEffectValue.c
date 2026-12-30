#include "../game/ov020_duel.h"

int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fb74[index];

        index = node->next;
        if (node->kind < 6 && node->pair == effectId && node->value == value) {
            return 1;
        }
    }
    return 0;
}
