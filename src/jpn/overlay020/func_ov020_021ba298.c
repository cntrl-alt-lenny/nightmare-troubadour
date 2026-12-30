#include "../game/ov020_duel.h"

Ov020Node *func_ov020_021ba298(int player, int slot, int effectId, int kind) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fb74[index];

        index = node->next;
        if (node->kind < 6 && node->effectId == effectId && node->kind == kind) {
            return node;
        }
    }
    return 0;
}
