#include "../game/ov020_effect.h"

extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);

int func_ov020_021d5358(int player, int slot) {
    Ov020Effect effect = {0};
    u32 mask = 1 << (slot + player * 16);

    effect.player = player;
    return (mask & Ov020_MoveSlotsByEffect(&effect, mask, 0xe, 0x20)) != 0;
}
