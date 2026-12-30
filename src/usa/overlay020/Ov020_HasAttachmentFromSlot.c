#include "../game/ov020_duel.h"

int Ov020_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player, int targetSlot) {
    u16 index;

    index = Ov020_GetSlot(player, targetSlot)->chain;
    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];

        index = node->next;
        if (node->kind >= 10) {
            u32 source = node->pair;
            u16 place = source;
            int side = source & 0xff;
            int slot = (place >> 8) & 0xff;

            if (side == sourcePlayer && slot == sourceSlot) {
                return 1;
            }
        }
    }
    return 0;
}
