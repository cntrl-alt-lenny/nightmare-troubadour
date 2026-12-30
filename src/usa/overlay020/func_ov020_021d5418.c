#include "../game/ov020_effect.h"

extern u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags);

int func_ov020_021d5418(Ov020Effect *effect, int player, int slot, int otherPlayer, int kind) {
    int mask = 1 << (slot + player * 16);

    return (Ov020_MoveSlotsByEffect(effect, mask, kind, player != otherPlayer ? 0x20000 : 0)
            & mask) != 0;
}
