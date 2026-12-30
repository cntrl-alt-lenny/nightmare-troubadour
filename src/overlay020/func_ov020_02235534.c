#include "game/ov020_player.h"
#include "game/ov020_turn_view.h"

extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);

int func_ov020_02235534(int player) {
    u32 card;
    u32 slot = data_ov020_0228204c.scanIndex;

    while (slot <= 4) {
        card = Ov020_GetSlot(player, slot)->card.id;

        if (Ov020_IsCardActiveAt(player, slot, 0xfbd) != 0) {
            func_ov020_021ddc08(player, card, slot);
            Ov020_ReturnSlotToHandBySourceCardId(player, slot, 0, 0);
            data_ov020_0228204c.scanIndex++;
            return 0;
        }
        slot = data_ov020_0228204c.scanIndex + 1;
        data_ov020_0228204c.scanIndex = slot;
    }
    return 1;
}
