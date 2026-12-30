#include "../game/ov020_duel.h"

u16 func_ov020_021ba65c(int player, int slot, int sourceId, int requireActive) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    if (index != 0) {
        do {
            Ov020Node *node = &data_ov020_0227fb74[index];

            index = node->next;
            if (node->kind >= 6) {
                int source = node->pair;
                int sourcePlayer = (u8)source;
                int sourceSlot = (u8)((u16)source >> 8);

                if (sourceId == Ov020_GetSlot(sourcePlayer, sourceSlot)->card.id) {
                    if (requireActive == 0 ||
                        (~((Ov020_GetSlot(sourcePlayer, sourceSlot)->flags >> 1) & 1) &
                         (Ov020_GetSlot(sourcePlayer, sourceSlot)->faceUp &
                          ~((Ov020_GetSlot(sourcePlayer, sourceSlot)->flags >> 5) & 1)))) {
                        return source;
                    }
                }
            }
        } while (index != 0);
    }
    return 0xffff;
}
