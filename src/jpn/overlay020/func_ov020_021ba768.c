#include "../game/ov020_duel.h"
#include "../game/ov020_battle.h"

u16 func_ov020_021ba768(int sourcePlayer, int sourceSlot) {
    u16 index;
    int i;

    for (i = 0; i < 2; i++) {
        index =gOv020_Battle.savedSlots[i].chain;

        while (index != 0) {
            Ov020Node *node = &data_ov020_0227fb74[index];

            index = node->next;
            if (node->kind >= 6) {
                int source =node->pair;
                u8 side = source;
                u8 slot = (u16)source >> 8;

                if (side == sourcePlayer && slot == sourceSlot) {
                    if (i == 0) {
                        return (u8)gOv020_Battle.player | ((u8)gOv020_Battle.slot << 8);
                    }
                    return (u8)gOv020_Battle.other | ((u8)gOv020_Battle.otherSlot << 8);
                }
            }
        }
    }
    return 0xffff;
}
