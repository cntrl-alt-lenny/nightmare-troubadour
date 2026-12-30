#include "../game/ov020_duel.h"

int func_ov020_021ba308(int player, int slot, int effectId) {
    int count = 0;
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];
        u16 kind = node->kind;

        index = node->next;
        if (kind < 6 && node->effectId == effectId) {
            count++;
        }
    }
    return count;
}
