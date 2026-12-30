#include "../game/ov020_duel.h"

int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot) {
    u16 index;

    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fb74[index];
        u32 kind = node->kind;

        index = node->next;
        if (kind >= 6) {
            int source = node->pair;
            u8 side = source;
            u8 position = (u16)source >> 8;

            if (side == sourcePlayer && position == sourceSlot) {
                return kind;
            }
        }
    }
    return 0;
}
