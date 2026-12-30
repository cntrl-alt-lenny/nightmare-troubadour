#include "../game/ov020_duel.h"

extern u32 Card_GetType(int id);
extern int Card_IsMonster(int id);

int func_ov020_021bac88(int player, int slot, int sourceId, int mask) {
    u16 index;
    int count = 0;

    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fb74[index];

        index = node->next;
        if (node->kind >= 6 && node->kind <= 11) {
            u32 source = node->pair;
            u16 place = source;
            int fromPlayer = source & 0xff;
            int fromSlot = (place >> 8) & 0xff;
            int id = Ov020_GetSlot(fromPlayer, fromSlot)->card.id;

            if (id != sourceId) {
                continue;
            }
            if ((Ov020_GetSlot(fromPlayer, fromSlot)->flags >> 5) & 1) {
                continue;
            }
            if ((mask & ((player != fromPlayer) + 1)) > 0) {
                if (Card_GetType(id) == 0x16) {
                    continue;
                }
                if (fromSlot >= 5 && fromSlot <= 10 && Card_IsMonster(id) != 0) {
                    continue;
                }
            }
            count++;
        }
    }
    return count;
}
