#include "../game/ov020_display_commands.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId);

int func_ov020_02232dac(int player) {
    u32 slot = data_ov020_0227f9cc.scanIndex;

    while (slot <= 4) {
        Ov020_GetSlot(player, slot);
        if (Ov020_SlotHasEffect(player, slot, 0x1619) != 0) {
            Ov020_QueueShowCardEffect(player, 0x1619);
            Ov020_ReturnSlotToHandBySourceCardId(player, slot, 0, 0x1619);
            data_ov020_0227f9cc.scanIndex++;
            return 0;
        }
        slot = data_ov020_0227f9cc.scanIndex + 1;
        data_ov020_0227f9cc.scanIndex = slot;
    }
    return 1;
}
