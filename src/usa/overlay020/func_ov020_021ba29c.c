#include "../game/ov020_duel.h"

int func_ov020_021ba29c(int player, int slot, int effectId, int wantedKind) {
    int count = 0;
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];
        u16 kind = node->kind;

        index = node->next;
        if (kind < 6 && node->effectId == effectId && kind == wantedKind) {
            count++;
        }
    }
    return count;
}
