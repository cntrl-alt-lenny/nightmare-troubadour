#include "../game/ov020_slot_stats.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_021dbb4c(int player, u16 a, int b);
extern int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);

int func_ov020_022333d4(int player) {
    u32 card;
    u32 slot = data_ov020_0227fc6c.scanIndex;

    while (slot <= 4) {
        card = Ov020_GetSlot(player, slot)->card.id;

        if (Ov020_IsCardActiveAt(player, slot, 0xfbd) != 0) {
            func_ov020_021dbb4c(player, card, slot);
            Ov020_ReturnSlotToHandBySourceCardId(player, slot, 0, 0);
            data_ov020_0227fc6c.scanIndex++;
            return 0;
        }
        slot = data_ov020_0227fc6c.scanIndex + 1;
        data_ov020_0227fc6c.scanIndex = slot;
    }
    return 1;
}
