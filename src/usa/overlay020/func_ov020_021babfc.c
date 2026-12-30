#include "../game/ov020_duel.h"

int func_ov020_021babfc(int player, int slot) {
    u16 index;
    int count = 0;

    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];

        index = node->next;
        if (node->kind >= 10) {
            u32 source = node->pair;
            u16 place = source;

            if (Ov020_GetSlot(source & 0xff, (place >> 8) & 0xff)->card.id != 0) {
                count++;
            }
        }
    }
    return count;
}
