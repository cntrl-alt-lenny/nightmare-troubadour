#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);

int func_ov020_021d5658(Ov020Effect *effect, int player, int slot) {
    u32 mask = 1 << (slot + player * 16);
    int owner = Ov020_GetSlot(player, slot)->card.player;
    int flags = (owner == player) ? 0x20000 : 0;

    return (mask & Ov020_MoveSlotsByEffect(effect, mask, 0xd, flags)) != 0;
}
