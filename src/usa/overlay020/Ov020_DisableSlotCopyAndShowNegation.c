#include "../game/ov020_player.h"

extern void func_ov020_021d1dc0(int player, int slot, int disabled);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy) {
    if (area <= 10) {
        if (copy == Ov020_GetSlot(player, area)->card.player + (Ov020_GetSlot(player, area)->card.index << 1)) {
            func_ov020_021d1dc0(player, area, 1);
        }
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x42), (u16)area, (u16)copy, 0);
}
