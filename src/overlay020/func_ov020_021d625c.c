#include "game/ov020_duel.h"

extern int func_ov020_021bbe8c(Ov020Node *node, int a);
extern void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_QueueRemoveLinksFromSlotToMonsters(int sourcePlayer, int sourceSlot);

void func_ov020_021d625c(int player, int slot, int unused) {
    u16 index = Ov020_GetSlot(player, slot)->chain;

    if (index != 0) {
        do {
            Ov020Node *node = &data_ov020_022821f4[index];

            index = node->next;
            if (func_ov020_021bbe8c(node, -1)) {
                int source = node->pair;

                Ov020_QueueRemoveSlotLinkBySource(player, slot, source, 0);
                Ov020_DestroySlotBySourceId((u8)source, (u8)((u16)source >> 8), 0, 0);
            }
        } while (index != 0);
    }
    if (slot < 5) {
        Ov020_QueueRemoveLinksFromSlotToMonsters(player, slot);
    }
}
