#include "../game/ov020_duel.h"

Ov020Node *Ov020_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov020Node *, void *), void *context) {
    u16 index = Ov020_GetSlot(player, slot)->chain;
    Ov020Node *node;

    while (index != 0) {
        node = &data_ov020_0227fe14[index];
        index = node->next;
        if (test(node, context) != 0) {
            return node;
        }
    }
    return 0;
}
