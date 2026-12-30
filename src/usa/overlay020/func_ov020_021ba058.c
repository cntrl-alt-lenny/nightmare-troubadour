#include "../game/ov020_duel.h"

int func_ov020_021ba058(int player, int slot, int effectId) {
    int sum = 0;
    u16 index = Ov020_GetSlot(player, slot)->chain;

    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];

        index = node->next;
        if (node->kind < 6) {
            if (node->pair == effectId) {
                sum += node->value;
            }
        }
    }
    return sum;
}
