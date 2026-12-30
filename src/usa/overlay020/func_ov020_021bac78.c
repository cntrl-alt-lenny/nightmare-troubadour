#include "../game/ov020_duel.h"

extern u32 Card_GetType(int id);
extern int Ov020_IsUnaffectedBySpell(int player, int slot, int arg2);

int func_ov020_021bac78(int player, int slot, int sourceId, int sourcePlayer) {
    u16 index;
    int count = 0;

    if (Card_GetType(sourceId) == 0x16) {
        if (Ov020_IsUnaffectedBySpell(player, slot, player != sourcePlayer) != 0) {
            return 0;
        }
    }
    index = Ov020_GetSlot(player, slot)->chain;
    while (index != 0) {
        Ov020Node *node = &data_ov020_0227fe14[index];
        u32 kind = node->kind;
        u32 source = data_ov020_0227fe14[index].pair;

        index = node->next;
        if (kind >= 6 && kind <= 11) {
            u16 place = source;
            int fromPlayer = source & 0xff;
            int fromSlot = (place >> 8) & 0xff;
            int id = Ov020_GetSlot(fromPlayer, fromSlot)->card.id;

            if (sourcePlayer == fromPlayer) {
                if (((Ov020_GetSlot(fromPlayer, fromSlot)->flags >> 5) & 1) == 0 && id == sourceId) {
                    count++;
                }
            }
        }
    }
    return count;
}
