#include "../game/ov020_duel.h"

extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

void func_ov020_021d3f54(int player, int slot, int kind) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    if (index == 0) {
        return;
    }
    do {
        Ov020Node *node = &data_ov020_0227fb74[index];

        index = node->next;
        if (node->kind == kind) {
            int source = node->pair;

            Ov020_DestroySlotBySourceId((u8)source, (u8)((u16)source >> 8), 0, 0);
        }
    } while (index != 0);
}
